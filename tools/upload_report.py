#!/usr/bin/env python3

###
# Uploads the objdiff progress report of a pushed commit to ByteMatch
# (https://bytematch.dev/TechLovin/bloody-roar-r-primal-fury-gble52). CI cannot build
# the report, since the build needs the original main.dol, so it is sent from here.
# Only report.json is sent, never the DOL.
#
# Usage:
#   python3 tools/upload_report.py
#
# The token is the project's upload token from https://bytematch.dev (manage page). It is
# read from $BYTEMATCH_TOKEN, or from ~/.config/bytematch/<repository name>.token.
# To upload after every push to main: git config core.hooksPath tools/hooks
# Builds the commit (default: the tip of origin/main) in a temporary checkout, so
# uncommitted work neither blocks the upload nor ends up in the report. The tool
# paths come from the last `python configure.py` run here (build.ninja).
###

import argparse
import gzip
import json
import os
import re
import shlex
import subprocess
import sys
import tarfile
import tempfile
import time
import urllib.error
import urllib.parse
import urllib.request

script_dir = os.path.dirname(os.path.realpath(__file__))
root_dir = os.path.abspath(os.path.join(script_dir, ".."))

PROJECT = "TechLovin/bloody-roar-r-primal-fury-gble52"
SITE = "https://bytematch.dev"


TOKEN_FILE = os.path.join(
    os.environ.get("XDG_CONFIG_HOME") or os.path.expanduser("~/.config"), "bytematch", PROJECT.split("/")[1] + ".token"
)


def git(*args: str) -> str:
    return subprocess.check_output(["git", *args], cwd=root_dir, text=True).strip()


def read_token() -> str:
    token = os.environ.get("BYTEMATCH_TOKEN", "")
    if not token and os.path.exists(TOKEN_FILE):
        with open(TOKEN_FILE, encoding="utf-8") as f:
            token = f.read()
    return token.strip()


def is_ancestor(commit: str, of: str) -> bool:
    return not subprocess.run(
        ["git", "merge-base", "--is-ancestor", commit, of], cwd=root_dir, stderr=subprocess.DEVNULL
    ).returncode


def wait_for_push(commit: str, remote_branch: str, timeout: int) -> None:
    """Waits until the remote branch holds the commit. Asks the remote, so it can't disturb the running push."""
    remote, branch = remote_branch.split("/", 1)
    deadline = time.monotonic() + timeout
    while True:
        result = subprocess.run(
            ["git", "ls-remote", remote, f"refs/heads/{branch}"], cwd=root_dir, stdout=subprocess.PIPE, text=True
        )
        tip = result.stdout.split()[:1]
        if tip and is_ancestor(commit, tip[0]):
            return
        if time.monotonic() > deadline:
            sys.exit(f"{commit[:9]} did not reach {remote_branch} in {timeout} s: nothing uploaded.")
        time.sleep(5)


def configure_args() -> list:
    """Arguments of the last configure.py run, with local paths made absolute."""
    try:
        with open(os.path.join(root_dir, "build.ninja"), encoding="utf-8") as f:
            # ninja continues long lines with a trailing "$"
            text = re.sub(r"\$\n\s*", "", f.read())
    except FileNotFoundError:
        sys.exit("No build.ninja: run python configure.py first.")
    match = re.search(r"^configure_args = ?(.*)$", text, re.M)
    args = shlex.split(match.group(1)) if match else []
    return [
        os.path.join(root_dir, a) if not a.startswith("-") and os.path.exists(os.path.join(root_dir, a)) else a
        for a in args
    ]


def build_report(commit: str, version: str) -> bytes:
    dol = os.path.join("orig", version, "sys", "main.dol")
    if not os.path.exists(os.path.join(root_dir, dol)):
        sys.exit(f"{dol} is missing.")
    with tempfile.TemporaryDirectory(prefix="bytematch-") as tmp:
        archive = os.path.join(tmp, "source.tar")
        tree = os.path.join(tmp, "tree")
        git("archive", "-o", archive, commit)
        with tarfile.open(archive) as tar:
            tar.extractall(tree)
        os.makedirs(os.path.dirname(os.path.join(tree, dol)), exist_ok=True)
        os.symlink(os.path.join(root_dir, dol), os.path.join(tree, dol))

        report = os.path.join("build", version, "report.json")
        dol_ok = os.path.join("build", version, "ok")
        steps = [
            [sys.executable, "configure.py", *configure_args()],
            # The first run splits the DOL and rewrites build.ninja; "ok" checks main.dol's hash.
            ["ninja", "--quiet", dol_ok, report],
        ]
        for step in steps:
            result = subprocess.run(step, cwd=tree, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
            if result.returncode:
                sys.exit(f"{result.stdout[-4000:]}\n{commit[:9]} does not build: nothing uploaded.")
        with open(os.path.join(tree, report), "rb") as f:
            return f.read()


def main() -> int:
    parser = argparse.ArgumentParser(description="Upload the progress report to ByteMatch.")
    parser.add_argument("--version", default="GBLE52", help="game version (default: %(default)s)")
    parser.add_argument("--remote-branch", default="origin/main", help="branch the commit must be on (default: %(default)s)")
    parser.add_argument("--commit", help="pushed commit to report (default: the tip of the remote branch)")
    parser.add_argument("--wait", type=int, metavar="SECONDS", help="wait for the push of --commit to finish (for the hook)")
    parser.add_argument("--dry-run", action="store_true", help="build and check, but don't upload")
    args = parser.parse_args()

    if args.wait is not None and not args.commit:
        parser.error("--wait needs --commit")
    token = read_token()
    if not token and not args.dry_run:
        sys.exit(f"No upload token: set BYTEMATCH_TOKEN or save it in {TOKEN_FILE}.")

    if args.wait is None:
        subprocess.run(["git", "fetch", "--quiet", *args.remote_branch.split("/", 1)], cwd=root_dir, check=True)
    commit = git("rev-parse", "--verify", f"{args.commit or args.remote_branch}^{{commit}}")
    if args.wait is not None:
        wait_for_push(commit, args.remote_branch, args.wait)
    elif not is_ancestor(commit, args.remote_branch):
        sys.exit(f"{commit[:9]} is not on {args.remote_branch}: push it first.")
    unpushed = int(git("rev-list", "--count", f"{args.remote_branch}..HEAD"))
    if unpushed and not args.commit:
        print(f"Note: {unpushed} local commits are not on {args.remote_branch} and are not in this report.")

    data = build_report(commit, args.version)
    measures = json.loads(data).get("measures", {})

    query = urllib.parse.urlencode(
        {
            "version": args.version,
            "commit": commit,
            "commit_message": git("log", "-1", "--format=%s", commit),
            "commit_timestamp": git("log", "-1", "--format=%cI", commit),
        }
    )
    url = f"{SITE}/api/v1/projects/{PROJECT}/reports?{query}"
    print(
        f"{commit[:9]} {args.version}: code {measures.get('matched_code_percent', 0):.2f}%, "
        f"data {measures.get('matched_data_percent', 0):.2f}% matched"
    )
    if args.dry_run:
        print(f"Dry run, not uploading to {url.split('?')[0]}")
        return 0

    request = urllib.request.Request(
        url,
        data=gzip.compress(data),
        method="POST",
        headers={
            "Authorization": f"Bearer {token}",
            "Content-Type": "application/json",
            "Content-Encoding": "gzip",
            # The site refuses Python's default "Python-urllib" client name (HTTP 403, error 1010).
            "User-Agent": "upload-report/1.0",
        },
    )
    try:
        with urllib.request.urlopen(request, timeout=300) as response:
            print(response.read().decode())
    except urllib.error.HTTPError as e:
        sys.exit(f"Upload failed: HTTP {e.code}: {e.read().decode(errors='replace')}")
    except urllib.error.URLError as e:
        sys.exit(f"Upload failed: {e.reason}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
