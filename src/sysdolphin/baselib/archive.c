/* 0x801588A4-0x80159278. File name as in Melee's sysdolphin, whose compiled functions are identical (docs/library_functions.tsv). */
#include "common.h"
#include "sysdolphin/baselib/archive.h"
#include "sysdolphin/baselib/memory.h"
#include "dolphin/dvd.h"
#include "dolphin/os.h"
#include "string.h"

#define ROUND_UP_32(x) (((x) + 0x1F) & ~0x1F)


static inline char *archiveGetExtern(HSD_Archive *archive, u32 i) {
    if ((s32) i < 0 || archive->header.nb_extern <= i) {
        return NULL;
    }
    return archive->symbols + archive->extern_info[i].symbol;
}

static inline void *archiveGetPublic(HSD_Archive *archive, const char *symbols) {
    u32 i;

    for (i = 0; i < archive->header.nb_public; i++) {
        if (strcmp(archive->symbols + archive->public_info[i].symbol, symbols) == 0) {
            return archive->data + archive->public_info[i].offset;
        }
    }
    return NULL;
}

static inline void Locate(HSD_Archive *archive) {
    u32 i;
    u32 *p;

    for (i = 0; i < archive->header.nb_reloc; i++) {
        p = (u32 *) (archive->data + archive->reloc_info[i].offset);
        *p += (u32) archive->data;
    }
}

s32 HSD_ArchiveParse(HSD_Archive *archive, u8 *src, u32 file_size) {
    u32 offset;

    if (archive == NULL) {
        return -1;
    }
    memset(archive, 0, sizeof(HSD_Archive));
    archive->flags |= HSD_ARCHIVE_DONT_FREE;
    memcpy(archive, src, sizeof(HSD_ArchiveHeader));
    if (archive->header.file_size != file_size) {
        OSReport("HSD_ArchiveParse: byte-order mismatch! Please check data format\n");
        return -1;
    }
    offset = sizeof(HSD_ArchiveHeader);
    if (archive->header.data_size != 0) {
        archive->data = src + offset;
        offset = archive->header.data_size + offset;
    }
    if (archive->header.nb_reloc != 0) {
        archive->reloc_info = (HSD_ArchiveRelocationInfo *) (src + offset);
        offset += archive->header.nb_reloc * sizeof(HSD_ArchiveRelocationInfo);
    }
    if (archive->header.nb_public != 0) {
        archive->public_info = (HSD_ArchivePublicInfo *) (src + offset);
        offset += archive->header.nb_public * sizeof(HSD_ArchivePublicInfo);
    }
    if (archive->header.nb_extern != 0) {
        archive->extern_info = (HSD_ArchiveExternInfo *) (src + offset);
        offset += archive->header.nb_extern * sizeof(HSD_ArchiveExternInfo);
    }
    if (offset < archive->header.file_size) {
        archive->symbols = (char *) (src + offset);
    }
    archive->top_ptr = src;
    Locate(archive);
    return 0;
}

void *HSD_ArchiveGetPublicAddress(HSD_Archive *archive, const char *symbols) {
    u32 i;

    for (i = 0; i < archive->header.nb_public; i++) {
        if (strcmp(archive->symbols + archive->public_info[i].symbol, symbols) == 0) {
            return archive->data + archive->public_info[i].offset;
        }
    }
    return NULL;
}

char *HSD_ArchiveGetExtern(HSD_Archive *archive, s32 offset) {
    if (offset < 0 || archive->header.nb_extern <= offset) {
        return NULL;
    }
    return archive->symbols + archive->extern_info[offset].symbol;
}

void HSD_ArchiveLocateExtern(HSD_Archive *archive, const char *symbols, void *addr) {
    u32 offset = -1;
    u32 next;
    int i;

    for (i = 0; i < archive->header.nb_extern; i++) {
        if (strcmp(symbols, archive->symbols + archive->extern_info[i].symbol) == 0) {
            offset = archive->extern_info[i].offset;
            break;
        }
    }
    if (offset == -1) {
        return;
    }
    while (offset != -1 && offset < archive->header.data_size) {
        next = *(u32 *) (archive->data + offset);
        *(void **) (archive->data + offset) = addr;
        offset = next;
    }
}

HSD_Archive *archiveLoadFile(const char *name) {
    u32 fi[15];
    HSD_Archive *archive;
    u32 size, off;
    u32 length;

    OSReport("Trying to open file %s\n", name);
    if (!DVDOpen((char *) name, (DVDFileInfo *) fi)) {
        OSReport("Cannot open file.\n");
        return NULL;
    }
    archive = (HSD_Archive *) HSD_MemAlloc(sizeof(HSD_Archive));
    if (archive != NULL) {
        memset(archive, 0, sizeof(HSD_Archive));
        if ((u32) DVDReadPrio((DVDFileInfo *) fi, archive, 0x20, 0, 2) != 0x20) {
            OSReport("Error occured when reading file (header).");
            goto fail;
        }
        length = fi[13];
        if (archive->header.file_size != length) {
            OSReport("Unexpected binary file size. Broken file or binary order mismatch\n");
            goto fail;
        }
        off = 0x20;
        size = archive->header.data_size;
        archive->data = (u8 *) HSD_MemAlloc(ROUND_UP_32(size));
        if (archive->data == NULL) goto fail;
        archive->top_ptr = NULL;
        if (DVDReadPrio((DVDFileInfo *) fi, archive->data, ROUND_UP_32(size), off, 2) < size) {
            OSReport("Error occured when reading file (data body).");
            goto fail;
        }
        off += size;
        if (archive->header.nb_reloc != 0) {
            size = archive->header.nb_reloc * sizeof(HSD_ArchiveRelocationInfo);
            archive->reloc_info = (HSD_ArchiveRelocationInfo *) HSD_MemAlloc(ROUND_UP_32(size));
            if (archive->reloc_info == NULL) goto fail;
            if (DVDReadPrio((DVDFileInfo *) fi, archive->reloc_info, ROUND_UP_32(size), off, 2) < size) {
                OSReport("Error occured when reading file (reloc table).");
                goto fail;
            }
            off += size;
        }
        if (archive->header.nb_public != 0) {
            size = archive->header.nb_public * sizeof(HSD_ArchivePublicInfo);
            archive->public_info = (HSD_ArchivePublicInfo *) HSD_MemAlloc(ROUND_UP_32(size));
            if (archive->public_info == NULL) goto fail;
            if (DVDReadPrio((DVDFileInfo *) fi, archive->public_info, ROUND_UP_32(size), off, 2) < size) {
                OSReport("Error occured when reading file (public table).");
                goto fail;
            }
            off += size;
        }
        if (archive->header.nb_extern != 0) {
            size = archive->header.nb_extern * sizeof(HSD_ArchiveExternInfo);
            archive->extern_info = (HSD_ArchiveExternInfo *) HSD_MemAlloc(ROUND_UP_32(size));
            if (archive->extern_info == NULL) goto fail;
            if (DVDReadPrio((DVDFileInfo *) fi, archive->extern_info, ROUND_UP_32(size), off, 2) < size) {
                OSReport("Error occured when reading file (extern table).");
                goto fail;
            }
            off += size;
        }
        size = archive->header.file_size - off;
        if (size != 0) {
            archive->symbols = (char *) HSD_MemAlloc(ROUND_UP_32(size));
            if (archive->symbols == NULL) goto fail;
            if (DVDReadPrio((DVDFileInfo *) fi, archive->symbols, ROUND_UP_32(size), off, 2) < size) {
                OSReport("Error occured when reading file (symbol).");
                goto fail;
            }
        }
        size = strlen(name);
        archive->name = (char *) HSD_MemAlloc(size + 1);
        if (archive->name != NULL) {
            memcpy(archive->name, name, size + 1);
            Locate(archive);
            return archive;
        }
    }
fail:
    DVDClose((DVDFileInfo *) fi);
    if (archive != NULL) {
        archiveFree(archive);
    }
    return NULL;
}

void archiveFree(HSD_Archive *archive) {
    if (archive != NULL) {
        if (!(archive->flags & HSD_ARCHIVE_DONT_FREE)) {
            if (archive->data != NULL) HSD_Free(archive->data);
            if (archive->reloc_info != NULL) HSD_Free(archive->reloc_info);
            if (archive->public_info != NULL) HSD_Free(archive->public_info);
            if (archive->extern_info != NULL) HSD_Free(archive->extern_info);
            if (archive->symbols != NULL) HSD_Free(archive->symbols);
            if (archive->name != NULL) HSD_Free(archive->name);
        }
        HSD_Free(archive);
    }
}

HSD_Archive *archiveLoadDefault(const char *name) {
    return archiveLoadFile(name);
}

static char archiveExternName[0x400];
static char archiveLinkName[0x400];

void archiveLoadExterns(HSD_Archive *archive, HSD_Archive *head, CreateArchiveFn create, void *ctx) {
    HSD_Archive *loaded;
    char *c;
    char *name;
    HSD_Archive *cur;
    HSD_Archive *prev;
    u32 i;

    if (head == NULL) {
        head = archive;
    }
    if (create == NULL) {
        create = (CreateArchiveFn) archiveLoadDefault;
        ctx = head;
    }
    for (i = 0; i < archive->header.nb_extern; i++) {
        name = archiveGetExtern(archive, i);
        if (name != NULL) {
            strcpy(archiveExternName, name);
            c = strchr(archiveExternName, ':');
            if (c != NULL) {
                *c = 0;
            }
            prev = NULL;
            for (cur = head; cur != NULL; cur = cur->next) {
                if (strcmp(cur->name, archiveExternName) == 0) {
                    break;
                }
                prev = cur;
            }
            if (cur == NULL) {
                loaded = create(archiveExternName, ctx);
                if (loaded != NULL) {
                    loaded->next = NULL;
                    if (prev != NULL) {
                        prev->next = loaded;
                    }
                    archiveLoadExterns(loaded, head, create, ctx);
                }
            }
        }
    }
}

void archiveLinkExterns(HSD_Archive *archive, HSD_Archive *head) {
    void *addr;
    char *c;
    u32 i;
    HSD_Archive *cur;
    char *name;

    if (head == NULL) {
        head = archive;
    }
    for (; archive != NULL; archive = archive->next) {
        for (i = 0; i < archive->header.nb_extern; i++) {
            name = archiveGetExtern(archive, i);
            if (name != NULL) {
                strcpy(archiveLinkName, name);
                c = strchr(archiveLinkName, ':');
                if (c != NULL) {
                    *c = 0;
                    c++;
                }
                for (cur = head; cur != NULL; cur = cur->next) {
                    if (strcmp(cur->name, archiveLinkName) == 0) {
                        if (c != NULL) {
                            addr = archiveGetPublic(cur, c);
                        } else {
                            addr = cur->data;
                        }
                        HSD_ArchiveLocateExtern(archive, name, addr);
                    }
                }
            }
        }
    }
}
