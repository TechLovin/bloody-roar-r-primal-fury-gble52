#ifndef SYSDOLPHIN_BASELIB_ARCHIVE_H
#define SYSDOLPHIN_BASELIB_ARCHIVE_H

#include "common.h"

typedef struct RelocFile {
    u32 size;
    u32 n4;
    u32 n8;
    u32 nC;
    u32 n10;
    u32 pad14[3];
    u32 data;
    u32 *reloc_info;
    u32 public_info;
    u32 extern_info;
    u32 symbols;
    u32 pad34[2];
    u32 flags;
    u8 *base;
} RelocFile;
typedef struct PoolEnt { s32 id; s32 off; } PoolEnt;
typedef struct PoolA {
    u8 pad0[4];
    u32 data_size;
    u8 pad8[8];
    u32 nb_extern;
    u8 pad14[0xC];
    s32 data;
    u8 pad24[8];
    PoolEnt *extern_info;
    s32 symbols;
} PoolA;
typedef struct PoolB {
    u8 pad0[0xC];
    u32 nb_public;
    u8 pad10[0x10];
    s32 data;
    u8 pad24[4];
    PoolEnt *public_info;
    u8 pad2C[4];
    s32 symbols;
} PoolB;
typedef struct Pool9100 {
    u8 pad0[0xC];
    u32 nb_public;
    u32 nb_extern;
    u8 pad14[0xC];
    s32 data;
    u8 pad24[4];
    PoolEnt *public_info;
    PoolEnt *extern_info;
    s32 symbols;
    struct Pool9100 *next;
    s32 name;
} Pool9100;
typedef Pool9100 *(*CreateArchiveFn)(char *, void *);

void *archiveLoadFile(const char *name);
s32 HSD_ArchiveParse(RelocFile *f, u8 *data, u32 size);
s32 HSD_ArchiveGetPublicAddress(PoolB *arg0, s32 arg1);
s32 HSD_ArchiveGetExtern(PoolA *arg0, s32 arg1);
void HSD_ArchiveLocateExtern(PoolA *arg0, s32 arg1, u32 arg2);
void archiveFree(void *arg0);
void archiveLoadExterns(Pool9100 *arg0, Pool9100 *head, CreateArchiveFn create, void *ctx);
void archiveLinkExterns(Pool9100 *arg0, Pool9100 *arg1);

#endif
