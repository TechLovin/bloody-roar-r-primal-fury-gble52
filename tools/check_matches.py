#!/usr/bin/env python3
"""Check what objdiff's match percentage leaves out.

A function can score 100% while its constants, jump tables or relocation targets
are wrong. For every function at 100% in the report, this compares those with
the original:

  table   jump table entries, i.e. wrong `case` labels
  const   constants, strings and other data the compiler generated
  symbol  a relocation that names another variable or function
  reloc   a relocation that only one side has
  unsure  data reached through a section symbol differs; it may belong to
          another function, so check by hand

It reads objects and the report, so build both first:

  ninja && ninja build/GBLE52/report.json && python tools/check_matches.py [text]

[text] limits the check to units or functions whose name contains it.
Exits with 1 if anything other than `unsure` is found.
"""

import argparse
import json
import re
import struct
import sys
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SHT_SYMTAB, SHT_RELA, SHT_NOBITS = 2, 4, 8
STT_FUNC, STT_SECTION = 2, 3


class Obj:
    """The parts of a big-endian ELF32 object needed here."""

    def __init__(self, path):
        d = self.data = path.read_bytes()
        shoff = struct.unpack_from(">I", d, 32)[0]
        shnum = struct.unpack_from(">H", d, 48)[0]
        self.sections = [struct.unpack_from(">10I", d, shoff + 40 * i) for i in range(shnum)]
        self.symbols = []  # (name, value, size, type, section)
        self.relocs = defaultdict(dict)  # section -> offset -> (symbol index, addend)
        symtab = next(s for s in self.sections if s[1] == SHT_SYMTAB)
        strtab = self.sections[symtab[6]][4]
        for i in range(symtab[5] // 16):
            name, value, size, info, _, shndx = struct.unpack_from(">IIIBBH", d, symtab[4] + 16 * i)
            end = d.index(b"\0", strtab + name)
            text = d[strtab + name : end].decode("latin1")
            self.symbols.append((text, value, size, info & 15, shndx))
        for s in self.sections:
            if s[1] == SHT_RELA:
                for i in range(s[5] // 12):
                    offset, info, addend = struct.unpack_from(">IIi", d, s[4] + 12 * i)
                    self.relocs[s[7]][offset] = (info >> 8, addend)
        self.functions = {s[0]: s for s in self.symbols if s[3] == STT_FUNC}

    def read(self, section, offset, size):
        s = self.sections[section]
        if s[1] == SHT_NOBITS:
            return bytes(size)
        return self.data[s[4] + offset : s[4] + min(offset + size, s[5])]

    def function_relocs(self, function):
        """Relocations by instruction. MWCC and dtk differ in the low two bits."""
        _, start, size, _, section = function
        return {
            (o - start) & ~3: r
            for o, r in self.relocs[section].items()
            if start <= o < start + size
        }


class Dol:
    def __init__(self, path):
        self.data = path.read_bytes()
        h = struct.unpack_from(">54I", self.data)
        self.sections = [(h[i], h[18 + i], h[36 + i]) for i in range(18)]

    def read(self, address, size):
        for offset, start, length in self.sections:
            if start <= address < start + length:
                o = offset + address - start
                return self.data[o : o + size]
        return bytes(size)  # .bss


def load_symbols(path):
    """name -> [(address, size)]; static names can occur more than once."""
    symbols = defaultdict(list)
    line_re = re.compile(r"(\S+) = \S+:0x([0-9A-F]+);(?:.*?\bsize:0x([0-9A-F]+))?")
    for line in path.read_text().splitlines():
        if m := line_re.match(line):
            symbols[m[1]].append((int(m[2], 16), int(m[3] or "0", 16)))
    return symbols


def check_function(src, target, name, address, symbols, dol):
    fn, target_fn = src.functions[name], target.functions[name]
    ours, theirs = src.function_relocs(fn), target.function_relocs(target_fn)
    # Addresses of this object's functions, for jump table entries.
    placed = [(f, symbols[n][0][0]) for n, f in src.functions.items() if len(symbols.get(n, ())) == 1]
    placed = [p for p in placed if p[0] is not fn] + [(fn, address)]

    def resolve(symbol, addend):
        _, value, _, _, section = symbol
        for f, base in placed:
            if f[4] == section and f[1] <= value + addend < f[1] + f[2]:
                return base + value + addend - f[1]
        known = symbols.get(symbol[0])
        return known[0][0] + addend if known else 0

    def filled(section, offset, size, place, depth=0):
        """Our data with pointers filled in, and whether it has any. A pointer to unnamed
        data (a string, a static) has no address of its own: it gets the original's if what
        both point at is the same, else 0."""
        data, has_pointers = bytearray(src.read(section, offset, size)), False
        for k in range(0, len(data) - 3, 4):
            if not (r := src.relocs[section].get(offset + k)):
                continue
            has_pointers = True
            to, addend = src.symbols[r[0]], r[1]
            pointer = resolve(to, addend)
            if not pointer and depth < 4 and 0 < to[4] < 0xFF00:
                there, start = int.from_bytes(dol.read(place + k, 4), "big"), to[1] + addend
                # It may be relative to the section, so look for the object it falls in.
                ends = [s[1] + s[2] for s in src.symbols if s[4] == to[4] and s[1] <= start < s[1] + s[2]]
                length = min(ends) - start if ends else 0
                if there and length and bytes(filled(to[4], start, length, there, depth + 1)[0]) == dol.read(there, length):
                    pointer = there
            data[k : k + 4] = struct.pack(">I", pointer)
        return data, has_pointers

    for at in sorted(ours.keys() | theirs.keys()):
        where = address + at
        if at not in ours or at not in theirs:
            # dtk writes a branch to the function's own start as a relocation.
            if at in theirs and target.symbols[theirs[at][0]][0] == name:
                continue
            yield "reloc", where, "only in the " + ("source" if at in ours else "original"), ""
            continue
        symbol, addend = src.symbols[ours[at][0]], ours[at][1]
        want, want_addend = target.symbols[theirs[at][0]], theirs[at][1]
        if symbol[0] == want[0] and addend == want_addend and symbol[4] == 0:
            continue
        places = [(a + want_addend, size - want_addend) for a, size in symbols.get(want[0], ())]
        if not places:
            if symbol[0] != want[0]:
                yield "symbol", where, symbol[0], want[0]
            continue
        generated = symbol[0].startswith("@") or symbol[3] == STT_SECTION or symbol[0].startswith("...")
        if symbol[0] in symbols and not generated:
            if not {a + addend for a, _ in symbols[symbol[0]]} & {a for a, _ in places}:
                yield "symbol", where, f"{symbol[0]}+{addend:#x}", f"{want[0]}+{want_addend:#x}"
            continue
        if symbol[4] == 0 or symbol[4] >= 0xFF00:
            yield "symbol", where, symbol[0], want[0]
            continue
        # Generated data: compare its contents, with pointers filled in.
        whole = symbol[0].startswith("...") or symbol[3] == STT_SECTION
        first = None
        for place, place_size in places:
            size = place_size if whole or not symbol[2] else symbol[2] - addend
            offset = symbol[1] + addend
            got, is_table = filled(symbol[4], offset, size, place)
            expected = dol.read(place, size)
            if whole:  # what follows our data is padding or belongs to unwritten functions
                expected = expected[: len(got)]
            if bytes(got) == expected:
                break
            kind = "unsure" if whole else "table" if is_table else "const"
            skip, note = 0, f" ({want[0]})"
            if kind != "table" and len(expected) > 8:
                pairs = enumerate(zip(got, expected))
                skip = next((i for i, (x, y) in pairs if x != y), min(len(got), len(expected))) & ~3
                note = f" ({want[0]}+{want_addend + skip:#x})"
            first = first or (kind, where, describe(kind, got[skip:]), describe(kind, expected[skip:]) + note)
        else:
            yield first


def describe(kind, data):
    if kind == "table":
        return " ".join(data[i : i + 4].hex() for i in range(0, len(data), 4))
    text = bytes(data[:32]).hex() + ("..." if len(data) > 32 else "")
    if len(data) in (4, 8):
        text += " = %.9g" % struct.unpack(">f" if len(data) == 4 else ">d", data)
    return text


def main():
    parser = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    parser.add_argument("filter", nargs="?", default="")
    parser.add_argument("--version", default="GBLE52")
    args = parser.parse_args()

    build = ROOT / "build" / args.version
    symbols = load_symbols(ROOT / "config" / args.version / "symbols.txt")
    dol = Dol(ROOT / "orig" / args.version / "sys" / "main.dol")
    checked, found, skipped = 0, Counter(), 0
    for unit in json.loads((build / "report.json").read_text())["units"]:
        name = unit["name"].removeprefix("main/")
        matched = [
            f
            for f in unit.get("functions", [])
            if f.get("fuzzy_match_percent", 0) == 100 and (args.filter in name or args.filter in f["name"])
        ]
        paths = build / "src" / (name + ".o"), build / "obj" / (name + ".o")
        if not matched:
            continue
        if not all(p.exists() for p in paths):
            skipped += len(matched)
            continue
        src, target = map(Obj, paths)
        for f in matched:
            if f["name"] not in src.functions or f["name"] not in target.functions:
                skipped += 1
                continue
            checked += 1
            address = int(f["metadata"]["virtual_address"])
            problems = {(p[0], *p[2:]): p for p in reversed(list(
                check_function(src, target, f["name"], address, symbols, dol)))}
            for kind in {p[0] for p in problems.values()}:
                found[kind] += 1
            for kind, where, got, want in sorted(problems.values(), key=lambda p: p[1]):
                print(f"{kind:6} {name} {f['name']} at {where:#010x}\n    source:   {got}\n    original: {want}")
    print(f"{checked} matched functions checked, {skipped} skipped; " + (
        ", ".join(f"{n} {k}" for k, n in sorted(found.items())) or "nothing found"))
    if checked == 0:
        sys.exit("nothing was checked: build the objects and the report first")
    sys.exit(any(k != "unsure" for k in found))


if __name__ == "__main__":
    main()
