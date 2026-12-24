/* 0x80048C78-0x8004A0F4. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern u8 lbl_80200009;

#define F48C78(p, o) (*(f32 *)((u8 *)(p) + (o)))

#define W48C78(p, o) (*(s32 *)((u8 *)(p) + (o)))

#define P48C78(p, o) (*(u8 **)((u8 *)(p) + (o)))

extern f32 PSVECMag(void *);
extern u32 HSD_Rand();
extern f32 PSVECMag(void *);
extern f32 PSVECMag(void *);
extern f32 PSVECMag(void *);
typedef struct LstHead { s32 pad0; s32 pad4; struct LstNode *list; struct LstEnt *res; s32 cnt; } LstHead;
typedef struct LstNode { struct LstEnt *ent; s32 pad4; struct LstNode *next; } LstNode;
typedef struct LstEnt { s32 pad0[3]; struct LstEnt *chain; s32 pad10[8]; s32 flags; } LstEnt;
typedef struct F7NodeA { s32 unk0; struct F7NodeA *prev; struct F7NodeA *next; s32 unkC; f32 f10, f14, f18, f1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; } F7NodeA;
typedef struct F7ListA { s32 unk0; s32 unk4; F7NodeA *tail; s32 unkC; s32 unk10; s32 count; } F7ListA;
s32 fn_800083E8(s32 n);
s32 fn_8008F5E8(s32, s32, s32, s32);
extern char lbl_801AA480[];
extern s32 GObj_Create(s32, s32, s32);
extern void fn_801631CC(s32, s32, s32);
extern void GObj_SetupGXLink(s32, void *, s32, s32);
s32 *fn_80007F88(s32, void *, s32);
extern u8 lbl_801A8D78[];
extern s16 lbl_801AA1F8[];
extern f32 lbl_802008A0;
typedef struct { s32 pad[3]; s32 n; s32 pad2[3]; struct { u8 pad[0x38]; char *objs; } *g; } St49834;
extern void HSD_JObjSetFlags(void *, int);
extern void HSD_JObjClearFlags(void *, int);
extern void PSMTXCopy(void *, void *);
typedef struct EVt { u8 pad[0x40]; void *f40; } EVt;
typedef struct EObj { EVt *vt; u8 pad4[0x10]; u32 f14; void *f18; u8 pad1C[0x68]; void *f84; } EObj;
typedef struct ESlot { u32 flags; u8 pad4[0xA4]; EObj *obj; void *link; } ESlot;
typedef struct EOwner { u32 flags; u8 pad4[0x2C]; void *f30; s32 count; ESlot *slots; } EOwner;
void fn_80006D40(f32 *v, f32 *w, f32 k);
s32 *fn_80007F88(s32 arg0, void *arg1, s32 arg2);
s32 fn_800083E8(s32 arg0);
s32 fn_80008544(s32 arg0, s32 arg1, s32 arg2);
void fn_800085D0();
void *fn_80008628(u32 arg0);

struct EOwner;
s32 *fn_80010700(s32 *arg0, s32 arg1);
void fn_80011750(EOwner *p);
extern void PSMTXCopy(void *dst, void *src);
void fn_80012E54(void *arg0, u32 arg1);
void fn_80012F8C(void *arg0, void *arg1);
void fn_8001708C(s32 a0, s32 arg1);
void fn_8001729C(F7NodeA *a, F7ListA *b);
void fn_800172F4(F7NodeA *a, F7ListA *b);
f32 fn_80017730(LstHead *arg0);
void *fn_80017C74(char *arg0, s32 arg1, s32 arg2, s32 arg3, LstHead *arg4);
extern s32 fn_800083E8(s32);
extern f32 PSVECMag(void *);
extern u32 HSD_Rand();
extern u32 HSD_Rand();
f32 PSVECMag(void *);
void fn_80047078(s32 arg0);
void fn_80047678(void *arg0, s32 arg1);
extern s32 fn_800492D4();
typedef struct {
    f32 x, y, z;
} ShardVec;
typedef struct {
    u32 flags;
    u8 *mtx;
    u8 pad8[0x14];
    f32 unk1C;
    f32 x, y, z, w;
    u8 pad30[0x10];
} ShardEntry;
typedef struct ShardHit {
    u8 pad0[0xC];
    struct ShardHit *next;
    u8 pad10[0x24];
    s32 num;
    s32 unk38;
    ShardEntry *entries;
} ShardHit;
typedef struct {
    u8 pad0[0x18];
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    ShardHit *hits;
    s32 unk28;
} ShardHitWork;
typedef struct {
    u32 flags;
    ShardVec pos;
    u8 pad10[0x24];
    ShardVec rot;
    u8 pad40[0x34];
    f32 mtx[3][4];
    u8 padA4[4];
    u8 *bone;
    u8 padAC[8];
} ShardPart;
typedef struct {
    u32 flags;
    u8 pad4[0x28];
    u32 gobj;
    void *root;
    s32 num;
    ShardPart *parts;
} ShardModel;
typedef struct {
    s32 state;
    s32 unk4;
    s32 unk8;
    s32 num;
    s32 timer;
    s32 frame;
    char *owner;
    ShardModel *model;
    s32 unk20;
    u8 node[0x30];
    s32 unk54;
    s32 unk58;
    s32 unk5C;
    ShardEntry *entries;
    ShardEntry entryBuf[32];
    s32 unk864;
    s32 bounces[32];
    f32 gravity[32];
    f32 rotX[32];
    f32 rotZ[32];
    ShardVec unkA68[32];
    ShardVec vel[32];
} ShardWork;
typedef struct {
    u8 pad0[0x18];
    ShardModel *model;
    u8 pad1C[4];
    ShardModel *altModel;
    u8 pad24[4];
    s32 *shardModels[14];
    s32 shardCount;
} ShardOwner;
typedef struct {
    s32 flags;
    u8 pad4[8];
    s16 partNo;
    u8 padE[8];
    s16 modelNo;
} ShardParam;

static inline void getMtxPos(f32 *mtx, ShardVec *pos) {
    pos->x = mtx[3];
    pos->y = mtx[7];
    pos->z = mtx[11];
}

static inline void subVec(ShardVec *dst, ShardVec *src) {
    dst->x -= src->x;
    dst->y -= src->y;
    dst->z -= src->z;
}

static inline void initShardVel(ShardWork *work, s32 n, s32 type, f32 len) {
    switch (type) {
    case 0:
    case 1:
    case 2:
        work->vel[n].x = -(f32)(-0.2 + (0.4 * (s32)HSD_Rand()) / 65536.0);
        work->vel[n].y = -((-0.1 / 30.0) * len + (f32)(-0.7000000000000001 + ((-0.5 - -0.7000000000000001) * (s32)HSD_Rand()) / 65536.0));
        work->vel[n].z = -((0.2 / 30.0) * len + (f32)(0.4 + (0.6 * (s32)HSD_Rand()) / 65536.0));
        break;
    case 3:
        work->vel[n].x = -(f32)(-0.5 + (s32)HSD_Rand() / 65536.0);
        work->vel[n].y = -((-0.5 / 30.0) * len + (f32)(-1.0 + (0.5 * (s32)HSD_Rand()) / 65536.0));
        work->vel[n].z = -((0.5 / 30.0) * len + (f32)(0.5 + (4.5 * (s32)HSD_Rand()) / 65536.0));
        break;
    }
}

s32 fn_80048C78(ShardOwner *owner, ShardParam *param, s32 type) {
    ShardVec v;
    f32 base[3];
    ShardPart *part;
    ShardModel *model;
    ShardWork *work;
    s32 i;
    s32 partNo;
    u8 *bone;
    s32 n;
    ShardEntry *entry;
    f32 len;

    if (owner->shardModels[param->modelNo] == NULL) {
        return 0;
    }
    model = (ShardModel *)fn_80010700(owner->shardModels[param->modelNo], -1);
    if (model == NULL) {
        return 0;
    }
    owner->shardCount++;
    work = (ShardWork *)fn_80007F88(6, fn_800492D4, 0xD68);
    if (work == NULL) {
        return 0;
    }
    model->flags |= 0x20000;
    model->flags |= 0x20;
    if (model->gobj == 0) {
        model->gobj = GObj_Create(0x8000, 0x1E, 0x80);
        fn_801631CC(model->gobj, lbl_80200009, (s32)model->root);
        GObj_SetupGXLink(model->gobj, (void *)fn_80012E54, 0x14, 0x80);
        fn_80012F8C((void *)model->gobj, model);
    }
    work->state = 0;
    work->unk4 = 0;
    work->frame = 0;
    work->timer = 0x258;
    work->owner = (char *)owner;
    work->model = model;
    work->unk8 = param->flags;
    work->unk20 = (s32)param;
    model = owner->model;
    if (param->flags & 0x10) {
        model = owner->altModel;
    }
    partNo = param->partNo;
    HSD_JObjClearFlagsAll(work->model->root, 0x10);
    work->num = work->model->num;
    fn_8001729C((F7NodeA *)work->node, (F7ListA *)(lbl_801AA480 + 0x18));
    fn_800172F4((F7NodeA *)work->node, (F7ListA *)(lbl_801AA480 + 0x18));
    work->unk54 = 0x2004;
    work->unk58 = 0x20;
    work->entries = work->entryBuf;
    fn_8001708C((s32)work->node, 2);
    getMtxPos((f32 *)(model->parts[partNo].bone + 0x44), (ShardVec *)&base);
    PSMTXCopy(model->parts[partNo].bone + 0x44, work->model->parts[0].mtx);
    work->model->parts[0].flags |= 0x1E0;
    fn_80011750((void *)work->model);
    n = 0;
    for (i = 1; i < work->num; i++) {
        part = &work->model->parts[i];
        bone = part->bone;
        if (bone != NULL) {
            HSD_JObjClearFlags(bone, 0x10);
            part->flags |= 4;
            part->pos.x = 0.0f;
            part->pos.y = 0.0f;
            part->pos.z = 0.0f;
            part->rot.x = 0.0f;
            part->rot.y = 0.0f;
            part->rot.z = 0.0f;
            work->bounces[n] = 0;
            entry = &work->entries[n];
            entry->flags = 4;
            entry->flags |= 0x800;
            if (bone + 0x44 != 0) {
                entry->mtx = bone + 0x44;
            }
            entry->x = 0.0f;
            entry->y = 0.0f;
            entry->z = 0.0f;
            entry->w = 4.0f;
            v.x = *(f32 *)(bone + 0x50);
            v.y = *(f32 *)(bone + 0x60);
            v.z = *(f32 *)(bone + 0x70);
            subVec(&v, (ShardVec *)&base);
            len = PSVECMag(&v);
            work->vel[n].x = 0.0f;
            work->vel[n].y = 0.0f;
            work->vel[n].z = 0.0f;
            if (len > 40.0) {
                len = 30.0f;
            }
            switch (type) {
            case 0:
            case 1:
            case 2:
                work->vel[n].x = -(f32)(-0.2 + (0.4 * (s32)HSD_Rand()) / 65536.0);
                work->vel[n].y = -((-0.1 / 30.0) * len + (f32)(-0.7000000000000001 + ((-0.5 - -0.7000000000000001) * (s32)HSD_Rand()) / 65536.0));
                work->vel[n].z = -((0.2 / 30.0) * len + (f32)(0.4 + (0.6 * (s32)HSD_Rand()) / 65536.0));
                break;
            case 3:
                work->vel[n].x = -(f32)(-0.5 + (s32)HSD_Rand() / 65536.0);
                work->vel[n].y = -((-0.5 / 30.0) * len + (f32)(-1.0 + (0.5 * (s32)HSD_Rand()) / 65536.0));
                work->vel[n].z = -((0.5 / 30.0) * len + (f32)(0.5 + (4.5 * (s32)HSD_Rand()) / 65536.0));
                break;
            }
            work->gravity[n] = -(0.05 + (0.5 / 30.0) * (30.0 - len));
            work->rotX[n] = 2.0f + (3.0f * (f32)(s32)HSD_Rand()) / 65536.0f;
            work->rotZ[n] = 2.0f + (3.0f * (f32)(s32)HSD_Rand()) / 65536.0f;
            if (HSD_Rand() & 1) {
                work->rotX[n] = -work->rotX[n];
            }
            if (HSD_Rand() & 1) {
                work->rotZ[n] = -work->rotZ[n];
            }
            part->flags |= 0x1C0;
            n++;
        }
    }
    fn_80011750((void *)work->model);
    return 0;
}

typedef struct {
    u8 pad0[0x54];
    s32 unk54;
    s32 unk58;
    s32 unk5C;
    s32 unk60;
    s32 unk64;
    u8 pad68[0x400];
    f32 unk468;
    u8 pad46C[0x3F8];
    u8 *unk864;
    u8 pad868[0x6F8];
    ShardVec hitDir;
} ShardGame;

static inline u32 isLandingHit(u32 flags) {
    return !(flags & 0x4000) && (flags & 0x8000);
}

static inline void normalizeVec(ShardVec *dst, ShardVec *src) {
    f32 len = PSVECMag(src);
    if (0.0f != len) {
        f32 scale = 1.0f / len;
        dst->x = src->x * scale;
        dst->y = src->y * scale;
        dst->z = src->z * scale;
    }
}

s32 fn_800492D4(ShardWork *work, u32 arg1) {
    extern u32 lbl_8019A858[];
    extern void HSD_JObjClearFlags(void *, s32);
    extern void HSD_JObjSetFlags(void *, s32);
    extern void HSD_JObjSetFlagsAll(void *, s32);
    extern void *fn_80017C74(char *, s32, s32, s32, LstHead *);
    extern f32 fn_80017730(LstHead *);
    extern void PSMTXInverse(void *, void *);
    extern void PSMTXMultVecSR(void *, ShardVec *, ShardVec *);
    extern void fn_80006D40(f32 *, f32 *, f32);
    extern void fn_80047678(s32, s32);
    extern void fn_80047078(s32);
    extern void *fn_8016BC70(s32, s32, s32);
    extern void psSetUserFunc(s32, u32);
    extern void fn_80008544(s32, s32, s32);
    extern void fn_800085D0(void *);
    extern void fn_80011750(void *);
    s32 state;
    f32 mtx[3][4];
    ShardVec push;
    ShardVec dir;
    u8 *first;
    ShardPart *part;
    s32 i;
    s32 n;
    u8 *bone;
    u32 flags;

    if (arg1 != 0) {
        if (arg1 & 1) {
            work->state = 0xF0;
            return 1;
        }
        if ((arg1 & 0x800) && ((ShardGame *)lbl_801A8D78)->unk58 == 0x3E9) {
            work->state = 0xF0;
            return 1;
        }
        return 0;
    }
    state = work->state;
    switch (state) {
    case 0:
        work->state++;
    case 1:
        if (lbl_801AA1F8[0] == 0) {
            ShardHitWork *hitWork;
            ShardGame *game;

            work->timer--;
            if (work->timer <= 0) {
                work->state = 0xF0;
            }
            n = 0;
            first = work->model->parts[0].bone;
            if (first == NULL) {
                break;
            }
            hitWork = (ShardHitWork *)lbl_801AA480;
            game = (ShardGame *)lbl_801A8D78;
            for (i = 1; i < work->num; i++) {
                flags = 0;
                part = &work->model->parts[i];
                bone = part->bone;
                if (bone != NULL) {
                    HSD_JObjClearFlags(bone, 0x10);
                    if (work->frame > 2 && fn_80017C74((char *)work->node, n, 4, 0, (LstHead *)(lbl_801AA480 + 0x18)) != NULL) {
                        ShardHit *hit;
                        ShardEntry *entry;
                        s32 k;
                        for (hit = hitWork->hits; hit != NULL; hit = hit->next) {
                            entry = hit->entries;
                            for (k = 0; k < hit->num; k++, entry++) {
                                if ((entry->flags & 3) == 0 && 0.0f != entry->unk1C) {
                                    flags |= entry->flags & 0xF000;
                                }
                            }
                        }
                        if (!isLandingHit(flags)) {
                            fn_80017730((LstHead *)(lbl_801AA480 + 0x18));
                            PSMTXInverse(first + 0x44, mtx);
                            normalizeVec(&dir, (ShardVec *)(lbl_801A8D78 + 0xF60));
                            PSMTXMultVecSR(mtx, (ShardVec *)(lbl_801A8D78 + 0xF60), &push);
                            PSMTXMultVecSR(mtx, &dir, &dir);
                            fn_80006D40(&work->vel[n].x, &dir.x, 0.2f);
                            part->pos.x += push.x;
                            part->pos.y += push.y;
                            part->pos.z += push.z;
                            if (dir.y > 0.8f) {
                                if ((n == 1 || n == 4) && work->bounces[n] < 4) {
                                    fn_80047678(work->unk20, 3);
                                }
                                work->bounces[n]++;
                            }
                            work->rotX[n] = -work->rotX[n];
                            work->rotZ[n] = -work->rotZ[n];
                        } else if (work->bounces[n] != 0x3E8) {
                            char *e;
                            work->bounces[n] = 0x3E8;
                            e = fn_8016BC70(0, 0, 0xE);
                            *(f32 *)(e + 0x24) = *(f32 *)(bone + 0x50);
                            *(f32 *)(e + 0x28) = *(f32 *)(bone + 0x60);
                            *(f32 *)(e + 0x2C) = *(f32 *)(bone + 0x70);
                            *(f32 *)(e + 8) = -6.0f;
                            psSetUserFunc((s32)e, lbl_8019A858[1]);
                            game->unk54 = 0;
                            game->unk58 = 0x16;
                            game->unk864 = bone + 0x44;
                            game->unk64 = 3;
                            game->unk468 = 1.4f;
                            fn_80008544(0x10, 0x800, 1);
                            if (n == 1 || n == 4) {
                                fn_80047078(5);
                            }
                        }
                    }
                    if (work->bounces[n] > 4) {
                        if (work->bounces[n] >= 8) {
                            HSD_JObjSetFlags(bone, 0x10);
                            if (work->timer > 0x3C) {
                                work->timer = 0x3C;
                            }
                        } else if (work->frame & 1) {
                            HSD_JObjSetFlags(bone, 0x10);
                        }
                    }
                    if (work->bounces[n] < 0x3E8) {
                        part->rot.x += 0.017453292f * work->rotX[n];
                        part->rot.z += 0.017453292f * work->rotZ[n];
                        work->vel[n].y += work->gravity[n];
                        part->pos.x += work->vel[n].x;
                        part->pos.y += work->vel[n].y;
                        part->pos.z += work->vel[n].z;
                        work->vel[n].x *= 0.99f;
                        work->vel[n].y *= 0.99f;
                        work->vel[n].z *= 0.99f;
                        part->flags |= 0x1C0;
                    }
                    n++;
                }
            }
            work->frame++;
        }
        fn_80011750(work->model);
        break;
    case 0xF0:
        if (work->model != NULL) {
            HSD_JObjSetFlagsAll(work->model->root, 0x10);
            work->model->flags &= ~0x20000;
        }
        work->state = 0xF1;
    case 0xF1:
        *(s32 *)(work->owner + 0x60) -= 1;
        fn_800085D0(work);
        break;
    }
    return 0;
}

extern f32 lbl_802008A0;
s32 fn_80049834(St49834 *arg0, s32 arg1) {
    s32 i;
    f32 z = lbl_802008A0;
    for (i = 1; i < arg0->n; i++) {
        char *p = arg0->g->objs + i * 0xB4;
        void *q = *(void **)(p + 0xA8);
        if (q != NULL) {
            if (arg1 != 0) {
                HSD_JObjSetFlags(q, 0x10);
            } else {
                HSD_JObjClearFlags(q, 0x10);
            }
            *(f32 *)(p + 4) = z;
            *(f32 *)(p + 8) = z;
            *(f32 *)(p + 0xC) = z;
            *(f32 *)(p + 0x34) = z;
            *(f32 *)(p + 0x38) = z;
            *(f32 *)(p + 0x3C) = z;
            *(u32 *)p |= 0x1C0;
        }
    }
    return 0;
}

typedef struct {
    f32 x, y, z;
} Vec498EC;
typedef struct {
    u32 flags;
    u8 *mtx;
    u8 pad8[0x18];
    f32 x, y, z, w;
    u8 pad30[0x10];
} Entry498EC;
typedef struct {
    u32 flags;
    Vec498EC pos;
    u8 pad10[0x24];
    Vec498EC rot;
    u8 pad40[0x68];
    u8 *bone;
    u8 padAC[8];
} Part498EC;
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 num;
    s32 unk10;
    s32 unk14;
    char *unk18;
    s32 *model;
    s32 unk20;
    u8 node[0x30];
    s32 unk54;
    s32 unk58;
    s32 unk5C;
    Entry498EC *entries;
    Entry498EC entryBuf[32];
    s32 unk864;
    s32 unk868[32];
    f32 unk8E8[32];
    f32 unk968[32];
    f32 unk9E8[32];
    Vec498EC unkA68[32];
    Vec498EC unkBE8[32];
} Fx498EC;
extern s32 fn_80049C80(u8 *arg0, u32 arg1);
s32 fn_800498EC(char *arg0, s32 *arg1, f32 *arg2) {
    Fx498EC *work;
    s32 i;
    s32 n;
    void *t = fn_80008628((u32)fn_80049C80);

    if (t != NULL) {
        **(s32 **)((char *)t + 0x18) &= ~0x100;
        *(s32 *)((char *)t + 0x10) = 0x1E0;
        return -1;
    }
    work = (Fx498EC *)fn_80007F88(6, (void *)fn_80049C80, 0xD68);
    if (work == NULL) {
        return 0;
    }
    n = 0;
    work->unk0 = 0;
    work->unk4 = 1;
    work->unk14 = 0;
    work->unk10 = 0x1E0;
    work->unk18 = arg0;
    work->model = arg1;
    *arg1 |= 0x20;
    work->num = *(s32 *)((char *)work->model + 0x34);
    fn_8001729C((F7NodeA *)work->node, (F7ListA *)(lbl_801AA480 + 0x18));
    fn_800172F4((F7NodeA *)work->node, (F7ListA *)(lbl_801AA480 + 0x18));
    work->unk54 = 0x2004;
    work->unk58 = 0x20;
    work->entries = work->entryBuf;
    fn_8001708C((s32)work->node, 2);
    fn_80049834((void *)work, 0);
    fn_80011750((void *)work->model);
    for (i = 1; i < work->num; i++) {
        Part498EC *part = (Part498EC *)(*(char **)((char *)work->model + 0x38) + i * 0xB4);
        u8 *bone = part->bone;
        if (bone != NULL) {
            Entry498EC *entry;
            Vec498EC v;
            f32 len;

            part->flags |= 4;
            work->unk868[n] = 0;
            entry = &work->entries[n];
            entry->flags = 4;
            entry->flags |= 0x800;
            if (bone + 0x44 != 0) {
                entry->mtx = bone + 0x44;
            }
            entry->x = 0.0f;
            entry->y = 0.0f;
            entry->z = 0.0f;
            entry->w = 2.0f;
            v.x = *(f32 *)(bone + 0x50);
            v.y = *(f32 *)(bone + 0x60);
            v.z = *(f32 *)(bone + 0x70);
            v.x -= arg2[0];
            v.y -= arg2[1];
            v.z -= arg2[2];
            v.y = 0.0f;
            len = PSVECMag((f32 *)&v);
            v.x *= 0.01f;
            v.y *= 0.01f;
            v.z *= 0.01f;
            work->unkBE8[n].x = v.x;
            work->unkBE8[n].y = v.y;
            work->unkBE8[n].z = v.z;
            if (len > 40.0) {
                len = 40.0f;
            }
            work->unkBE8[n].y = 0.0125 * len;
            work->unk8E8[n] = -0.1f;
            part->pos.x = 0.0f;
            part->pos.y = 0.0f;
            part->pos.z = 0.0f;
            part->rot.x = 0.0f;
            part->rot.y = 0.0f;
            part->rot.z = 0.0f;
            work->unk968[n] = 0.1f + (1.9f * (f32)(s32)HSD_Rand()) / 65536.0f;
            work->unk9E8[n] = 0.1f + (1.9f * (f32)(s32)HSD_Rand()) / 65536.0f;
            if (HSD_Rand() & 1) {
                work->unk968[n] = -work->unk968[n];
            }
            if (HSD_Rand() & 1) {
                work->unk9E8[n] = -work->unk9E8[n];
            }
            part->flags |= 0x1C0;
            n++;
        }
    }
    fn_80011750((void *)work->model);
    return 0;
}

extern f32 lbl_80200950;
extern f32 lbl_80200964;
extern f32 lbl_8020098C;
extern f32 lbl_80200990;
extern f32 lbl_80200994;
s32 fn_80049C80(u8 *arg0, u32 arg1) {
    f32 c0, c1, c2;
    u8 *p, *q;
    u8 *ent;
    u8 *lst;
    u8 *pos;
    s32 i, any, idx;
    if (arg1 != 0) {
        if (arg1 & 1) {
            *(s32 *)arg0 = 0xF0;
            return 1;
        }
        if ((arg1 & 0x800) && *(s32 *)(lbl_801A8D78 + 0x58) == 0x3E9) {
            fn_80049834((void *)arg0, 0);
            fn_80011750(*(void **)(arg0 + 0x1C));
            *(s32 *)arg0 = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (*(s32 *)arg0) {
    case 0:
        *(s32 *)arg0 = *(s32 *)arg0 + 1;
        *(s32 *)(arg0 + 0x14) = 0;
    case 1:
        if (lbl_801AA1F8[0] == 0) {
            *(s32 *)(arg0 + 0x10) = *(s32 *)(arg0 + 0x10) - 1;
            if (*(s32 *)(arg0 + 0x10) <= 0) {
                fn_80049834((void *)arg0, 1);
                fn_80011750(*(void **)(arg0 + 0x1C));
                **(u32 **)(arg0 + 0x18) |= 0x100;
                *(s32 *)arg0 = 0xF0;
                break;
            }
            if (**(u32 **)(arg0 + 0x18) & 0x10) {
                *(s32 *)(lbl_801A8D78 + 0x60) = 9;
                *(f32 *)(lbl_801A8D78 + 0x460) = lbl_8020098C;
                fn_800083E8(0x400);
            }
            c0 = lbl_80200964;
            c1 = lbl_80200994;
            c2 = lbl_80200990;
            p = arg0;
            q = arg0;
            lst = (u8 *)lbl_801AA480 + 0x18;
            pos = lbl_801A8D78 + 0xF60;
            any = 0;
            idx = 0;
            for (i = 1; i < *(s32 *)(arg0 + 0xC); i++) {
                u32 h;
                ent = *(u8 **)(*(u8 **)(arg0 + 0x1C) + 0x38) + i * 0xB4;
                h = *(u32 *)(ent + 0xA8);
                if (h != 0) {
                    HSD_JObjClearFlags((void *)h, 0x10);
                    if (**(u32 **)(arg0 + 0x18) & 0x10) {
                        if (*(s32 *)(arg0 + 0x14) > 0x1E) {
                            if (fn_80017C74((char *)arg0 + 0x24, idx, 4, 0, (void *)lst) != 0) {
                                if (idx == 0) {
                                    fn_8008F5E8(0x300, 0x403, 0x7F00, 0);
                                }
                                *(s32 *)(p + 0x868) = *(s32 *)(p + 0x868) + 1;
                                if (*(s32 *)(p + 0x868) < 3) {
                                    any = 1;
                                }
                                fn_80017730((void *)lst);
                                *(f32 *)(ent + 4) = *(f32 *)(ent + 4) + *(f32 *)(pos + 0);
                                *(f32 *)(ent + 8) = *(f32 *)(ent + 8) + *(f32 *)(pos + 4);
                                *(f32 *)(ent + 0xC) = *(f32 *)(ent + 0xC) + *(f32 *)(pos + 8);
                                *(f32 *)(q + 0xBEC) = c2 * -*(f32 *)(q + 0xBEC);
                                *(f32 *)(p + 0x968) = -*(f32 *)(p + 0x968);
                                *(f32 *)(p + 0x9E8) = -*(f32 *)(p + 0x9E8);
                                if (*(s32 *)(arg0 + 0x10) > 0x3C) {
                                    *(s32 *)(arg0 + 0x10) = 0x3C;
                                }
                            } else {
                                any = 1;
                            }
                        } else {
                            any = 1;
                        }
                        if (*(s32 *)(p + 0x868) != 0 && (*(s32 *)(arg0 + 0x14) & 1)) {
                            HSD_JObjSetFlags((void *)h, 0x10);
                        }
                        *(f32 *)(ent + 0x34) = c0 * *(f32 *)(p + 0x968) + *(f32 *)(ent + 0x34);
                        *(f32 *)(ent + 0x3C) = c0 * *(f32 *)(p + 0x9E8) + *(f32 *)(ent + 0x3C);
                        *(f32 *)(q + 0xBEC) = *(f32 *)(q + 0xBEC) + *(f32 *)(p + 0x8E8);
                        *(f32 *)(ent + 4) = *(f32 *)(ent + 4) + *(f32 *)(q + 0xBE8);
                        *(f32 *)(ent + 8) = *(f32 *)(ent + 8) + *(f32 *)(q + 0xBEC);
                        *(f32 *)(ent + 0xC) = *(f32 *)(ent + 0xC) + *(f32 *)(q + 0xBF0);
                    } else {
                        any = 1;
                        *(f32 *)(ent + 0x34) = c0 * (*(f32 *)(p + 0x968) * c1) + *(f32 *)(ent + 0x34);
                        *(f32 *)(ent + 0x3C) = c0 * (*(f32 *)(p + 0x9E8) * c1) + *(f32 *)(ent + 0x3C);
                        if (__fabs(*(f32 *)(ent + 0x34)) > c0) {
                            *(f32 *)(p + 0x968) = -*(f32 *)(p + 0x968);
                        }
                        if (__fabs(*(f32 *)(ent + 0x3C)) > c0) {
                            *(f32 *)(p + 0x9E8) = -*(f32 *)(p + 0x9E8);
                        }
                    }
                    idx++;
                    p += 4;
                    *(u32 *)ent |= 0x1C0;
                    q += 0xC;
                }
            }
            if (any == 0) {
                **(u32 **)(arg0 + 0x18) |= 0x100;
                fn_80049834((void *)arg0, 1);
                *(s32 *)arg0 = 0xF0;
            }
            if (**(u32 **)(arg0 + 0x18) & 0x10) {
                *(s32 *)(arg0 + 0x14) = *(s32 *)(arg0 + 0x14) + 1;
            }
        }
        fn_80011750(*(void **)(arg0 + 0x1C));
        break;
    case 0xF0:
        *(s32 *)(lbl_801A8D78 + 0x60) = 9;
        *(f32 *)(lbl_801A8D78 + 0x460) = lbl_80200950;
        fn_800083E8(0x400);
        *(s32 *)arg0 = 0xF1;
    case 0xF1:
        fn_800085D0(arg0);
        break;
    }
    return 0;
}
