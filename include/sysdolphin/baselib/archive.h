#ifndef SYSDOLPHIN_BASELIB_ARCHIVE_H
#define SYSDOLPHIN_BASELIB_ARCHIVE_H

#include "common.h"

/* The structs and their names are Melee's. */
typedef struct HSD_ArchiveHeader {
    u32 file_size;
    u32 data_size;
    u32 nb_reloc;
    u32 nb_public;
    u32 nb_extern;
    u8 version[4];
    u32 pad[2];
} HSD_ArchiveHeader; /* size 0x20 */

typedef struct HSD_ArchiveRelocationInfo {
    u32 offset;
} HSD_ArchiveRelocationInfo;

/* A symbol the file defines: where it is in the data and where its name is in the symbols. */
typedef struct HSD_ArchivePublicInfo {
    u32 offset;
    u32 symbol;
} HSD_ArchivePublicInfo;

/* A symbol the file needs from another one. The words to set form a chain, each holding the offset of the next. */
typedef struct HSD_ArchiveExternInfo {
    u32 offset;
    u32 symbol;
} HSD_ArchiveExternInfo;

typedef struct HSD_Archive {
    /* 0x00 */ HSD_ArchiveHeader header;
    /* 0x20 */ u8 *data;
    /* 0x24 */ HSD_ArchiveRelocationInfo *reloc_info;
    /* 0x28 */ HSD_ArchivePublicInfo *public_info;
    /* 0x2C */ HSD_ArchiveExternInfo *extern_info;
    /* 0x30 */ char *symbols;
    /* 0x34 */ struct HSD_Archive *next;
    /* 0x38 */ char *name;
    /* 0x3C */ u32 flags;
    /* 0x40 */ void *top_ptr;
} HSD_Archive; /* size 0x44 */

#define HSD_ARCHIVE_DONT_FREE 1 /* the parts lie in one block that belongs to the caller; the name is a GUESS */

typedef HSD_Archive *(*CreateArchiveFn)(const char *, void *);

HSD_Archive *archiveLoadFile(const char *name);
s32 HSD_ArchiveParse(HSD_Archive *archive, u8 *src, u32 file_size);
void *HSD_ArchiveGetPublicAddress(HSD_Archive *archive, const char *symbols);
char *HSD_ArchiveGetExtern(HSD_Archive *archive, s32 offset);
void HSD_ArchiveLocateExtern(HSD_Archive *archive, const char *symbols, void *addr);
void archiveFree(HSD_Archive *archive);
void archiveLoadExterns(HSD_Archive *archive, HSD_Archive *head, CreateArchiveFn create, void *ctx);
void archiveLinkExterns(HSD_Archive *archive, HSD_Archive *head);

#endif
