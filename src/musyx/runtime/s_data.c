/* musyx/runtime/s_data.c: 0x8012E9D0-0x8012F1E4. MusyX, the sound library; file and function names from the public MusyX source (AxioDL/musyx), whose compiled code matches (docs/library_functions.tsv). */
#include "common.h"

void dataInitStack(void) {
    extern s16 lbl_801FFD88;
    lbl_801FFD88 = 0;
}

typedef struct Chunk { s32 size; u16 id; u16 pad; } Chunk;
static inline Chunk *findChunk(s32 *hdr, s32 off, u16 id) {
    Chunk *r;
    Chunk *p;
    if (hdr == NULL) return NULL;
    p = (Chunk *)((char *)hdr + *(s32 *)((char *)hdr + off));
    for (;;) {
        s32 w;
        if (p->id == id) { r = p; break; }
        p = (Chunk *)((char *)p + p->size);
        w = p->size;
        if ((u32)(w + 0x10000) == 0xffff) { r = NULL; break; }
    }
    return r;
}

extern void dataInsertMacro(void *);
extern void dataRemoveMacro();
extern void dataInsertKeymap(void *);
extern void dataRemoveKeymap();
extern void dataInsertLayer(void *, u16);
extern void dataRemoveLayer();
extern void dataInsertCurve(void *);
extern void dataRemoveCurve();
extern void dataAddSampleReference();
extern void dataRemoveSampleReference();
void InsertData(u16 id, s32 *hdr, u8 type, u32 flag) {
    Chunk *c;
    switch (type) {
    case 0:
        if (flag == 0) {
            c = findChunk(hdr, 0, id);
            if (c != NULL) dataInsertMacro((char *)c + 8); else dataInsertMacro(NULL);
        } else dataRemoveMacro();
        break;
    case 2:
        id |= 0x4000;
        if (flag == 0) {
            c = findChunk(hdr, 8, id);
            if (c != NULL) dataInsertKeymap((char *)c + 8); else dataInsertKeymap(NULL);
        } else dataRemoveKeymap();
        break;
    case 3:
        id |= 0x8000;
        if (flag == 0) {
            c = findChunk(hdr, 12, id);
            if (c != NULL) dataInsertLayer((char *)c + 12, (u16)*(s32 *)((char *)c + 8)); else dataInsertLayer(NULL, 0);
        } else dataRemoveLayer();
        break;
    case 4:
        if (flag == 0) {
            c = findChunk(hdr, 4, id);
            if (c != NULL) dataInsertCurve((char *)c + 8); else dataInsertCurve(NULL);
        } else dataRemoveCurve();
        break;
    case 1:
        if (flag == 0) dataAddSampleReference(); else dataRemoveSampleReference();
        break;
    }
}

void ScanIDList(u16 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern void InsertData(u16, s32, s32, s32);
    u16 i;
    while (arg0[0] != 0xFFFF) {
        if (arg0[0] & 0x8000) {
            for (i = arg0[0] & 0x3FFF; i <= arg0[1]; i++) {
                InsertData(i, arg1, arg2, arg3);
            }
            arg0 += 2;
        } else {
            InsertData(*arg0++, arg1, arg2, arg3);
        }
    }
}

void ScanIDListReverse(u16 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern s32 InsertData();
    s32 i;
    u16 *p;

    if (arg0[0] != 0xFFFF) {
        p = arg0;
        while (p[0] != 0xFFFF) {
            p++;
        }
        p--;
        while (p >= arg0) {
            if (p != arg0) {
                if (p[-1] & 0x8000) {
                    for (i = (s16)p[0]; (s16)i >= (s16)(p[-1] & 0x3FFF); i--) {
                        InsertData(i, arg1, arg2, arg3);
                    }
                    p -= 2;
                } else {
                    InsertData(p[0], arg1, arg2, arg3);
                    p--;
                }
            } else {
                InsertData(p[0], arg1, arg2, arg3);
                p--;
            }
        }
    }
}

typedef struct { s32 next; u16 id; u16 kind; s32 o8; s32 oC; s32 o10; s32 o14; s32 o18; s32 o1C; } Fn8012EDCCInfo;
typedef struct { Fn8012EDCCInfo *info; s32 unk4; u8 *unk8; } Fn8012EDCCEntry;
extern s16 lbl_801FFD88;
extern u8 lbl_801FFCC0;
extern s32 hwTransAddr(s32);
extern u32 dataInsertSDir(s32, s32);
extern s32 dataInsertFX(u16, u8 *, u16);
extern void hwSyncSampleMem(void);
s32 sndPushGroup(u8 *a0, u16 a1, s32 arg2, s32 a3, s32 a4) {
    extern Fn8012EDCCEntry lbl_801EF548[];
    extern void ScanIDList(void *, s32, s32, s32);
    Fn8012EDCCInfo *p;
    u8 *arg0 = a0;
    u16 arg1 = a1;
    s32 arg3 = a3;
    s32 arg4 = a4;
    Fn8012EDCCEntry *tbl = lbl_801EF548;
    if (lbl_801FFCC0 != 0 && lbl_801FFD88 < 0x80) {
        p = (Fn8012EDCCInfo *)arg0;
        while ((u32)p->next != 0xFFFFFFFF) {
            if (p->id == arg1) {
                u8 *q;
                u16 *t;
                s32 n = lbl_801FFD88;
                tbl[n].info = p;
                tbl[n].unk8 = arg0;
                tbl[n].unk4 = arg3;
                q = arg0 + p->oC;
                if (dataInsertSDir(arg3, hwTransAddr(arg2)) != 0) {
                    ScanIDList(q, arg3, 1, 0);
                }
                ScanIDList(arg0 + p->o8, arg4, 0, 0);
                ScanIDList(arg0 + p->o10, arg4, 4, 0);
                ScanIDList(arg0 + p->o14, arg4, 2, 0);
                ScanIDList(arg0 + p->o18, arg4, 3, 0);
                if (p->kind == 1) {
                    t = (u16 *)(arg0 + p->o1C);
                    dataInsertFX(arg1, (u8 *)(t + 2), t[0]);
                }
                hwSyncSampleMem();
                ++lbl_801FFD88;
                return 1;
            }
            p = (Fn8012EDCCInfo *)(arg0 + p->next);
        }
    }
    return 0;
}

typedef struct { u32 pad0; u16 unk4; u16 unk6; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; } Fn8012EF3CInfo;
typedef struct { Fn8012EF3CInfo *info; s32 unk4; u8 *unk8; } Fn8012EF3CEntry;
extern void s3dKillEmitterByFXID(void *, u16);
extern void seqKillInstancesByGroupID(u16);
extern void synthKillVoicesByMacroReferences(void *);
extern void hwEnableIrq(void);
extern void dataRemoveSDir(s32);
extern void dataRemoveFX(u16);
s32 sndPopGroup(void) {
    extern Fn8012EF3CEntry lbl_801EF548[];
    extern void hwDisableIrq(void *, void *);
    extern void ScanIDListReverse(void *, int, int, int);
    extern void ScanIDList(void *, int, int, int);
    Fn8012EF3CInfo *info;
    s32 v;
    u8 *base;
    u16 *p;
    info = lbl_801EF548[--lbl_801FFD88].info;
    base = lbl_801EF548[lbl_801FFD88].unk8;
    v = lbl_801EF548[lbl_801FFD88].unk4;
    hwDisableIrq(&lbl_801EF548[lbl_801FFD88], lbl_801EF548);
    if (info->unk6 == 1) {
        p = (u16 *)(base + info->unk1C);
        s3dKillEmitterByFXID(p + 2, *p);
    } else {
        seqKillInstancesByGroupID(info->unk4);
    }
    synthKillVoicesByMacroReferences(base + info->unk8);
    hwEnableIrq();
    ScanIDListReverse(base + info->unkC, 0, 1, 1);
    dataRemoveSDir(v);
    ScanIDList(base + info->unk8, 0, 0, 1);
    ScanIDList(base + info->unk10, 0, 4, 1);
    ScanIDList(base + info->unk14, 0, 2, 1);
    ScanIDList(base + info->unk18, 0, 3, 1);
    if (info->unk6 == 1) {
        dataRemoveFX(info->unk4);
    }
    return 1;
}

typedef struct { u8 pad0[4]; u16 id; u16 unk6; u8 pad1[0x1C - 8]; s32 unk1C; s32 unk20; s32 unk24; } E12F;
typedef struct { E12F* e; s32 unk4; s32 unk8; } T12F;
typedef struct { u16 id; u8 pad[0x54 - 2]; } R12F;
extern s32 seqStartPlay(s32, s32, R12F*, s32, s32, s32, u16);
s32 seqPlaySong(u16 arg0, u16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5) {
    extern T12F lbl_801EF548[];
    extern void hwDisableIrq(void);
    T12F* tbl = lbl_801EF548;
    T12F* p = tbl;
    s32 i;
    for (i = 0; i < lbl_801FFD88; p++, i++) {
        if (arg0 == p->e->id) {
            E12F* e = tbl[i].e;
            if (e->unk6 == 0) {
                s32 base = tbl[i].unk8;
                s32 a = base + e->unk1C;
                s32 b = base + e->unk20;
                R12F* r = (R12F*)(base + e->unk24);
                s32 ret;
                while (r->id != 0xFFFF) {
                    if (r->id == arg1) {
                        if (arg4 != 0) {
                            ret = seqStartPlay(a, b, r, arg2, arg3, arg5, arg0);
                        } else {
                            hwDisableIrq();
                            ret = seqStartPlay(a, b, r, arg2, arg3, arg5, arg0);
                            hwEnableIrq();
                        }
                        return ret;
                    }
                    r++;
                }
                return -1;
            }
            return -1;
        }
    }
    return -1;
}

void sndSeqPlayEx(s32 a, s32 b, s32 c, s32 d, s32 e) {
    void seqPlaySong(s32, s32, s32, s32, s32, s32);
    seqPlaySong(a, b, c, d, 0, e);
}
