/* 0x800C5380-0x800C9390. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "dolphin/dvd.h"

extern u8 lbl_80200009;

static inline void fl_push(s32 **head, s32 *n) {
    *--n = (s32)*head;
    *head = n;
}

static inline void unlink_node_85D0(void **p)
{
    void **next = (void **)p[0];
    void **prev = (void **)p[1];
    prev[0] = next;
    next[1] = prev;
}

extern f32 PSVECMag(void *);
extern f32 PSVECMag(void *);
extern f32 PSVECMag(void *);
extern f32 cos(f32);
extern f32 sin(f32);
typedef struct C91Item { u32 flags; u8 pad4[0x34]; void *unk38; void (*unk3C)(void *); } C91Item;
typedef struct C91Node { C91Item *item; void *unk4; struct C91Node *next; } C91Node;
typedef struct C91List { u8 pad0[0xC]; C91Node *head; s32 count; s32 cur; } C91List;
typedef struct C91Arg { u8 pad0[0x2C]; C91List *list; } C91Arg;
typedef struct C91Glob { u8 pad[0x20]; u32 unk20; u32 unk24; } C91Glob;
extern char lbl_8019A830[];
typedef struct V3C5500 { f32 x, y, z; } V3C5500;

static inline void cross_C5500(V3C5500 *a, V3C5500 *b, V3C5500 *o) {
    f32 x = a->y * b->z - a->z * b->y;
    f32 y = a->z * b->x - a->x * b->z;
    f32 z = a->x * b->y - a->y * b->x;
    o->x = x; o->y = y; o->z = z;
}

extern f32 PSVECMag(void *);

static inline f32 fabs_bits(f32 v) {
    *(u32 *)&v &= 0x7FFFFFFF;
    return v;
}

/* one controller's state (lbl_801A8C74) */
typedef struct PadState {
    s32 unk0;
    f32 stickX, stickY;
    f32 subX, subY;
    f32 trigL, trigR;
    s32 unk1C;
    u32 unk20;
    u32 held;
    u32 unk28;
    u8 pad2C[0x14];
} PadState;

/* free camera: angles in degrees, distance, eye and interest */
typedef struct DebugCam {
    u8 pad0[8];
    f32 pitch;
    f32 yaw;
    f32 dist;
    f32 eye[3];
    f32 interest[3];
} DebugCam;

typedef union { u8 u8; u16 u16; u32 u32; f32 f32; } GXWGPipeF;
extern volatile GXWGPipeF GXWGFifoF : 0xCC008000;

#define PV_80091CEC(x, y, z, r, g, b, a) \
    GXWGFifoF.f32 = x; GXWGFifoF.f32 = y; GXWGFifoF.f32 = z; \
    GXWGFifoF.u8 = r; GXWGFifoF.u8 = g; GXWGFifoF.u8 = b; GXWGFifoF.u8 = a;
void GXBegin(u32, u32, u16);
void GXSetLineWidth(u32, u32);
typedef struct F7Rec { char pad[0xA8]; char *p; char pad2[0xB4 - 0xAC]; } F7Rec;
typedef struct F7Src { char pad[0x38]; F7Rec *recs; } F7Src;
s32 fn_800083E8(s32 n);
s32 fn_800C5ED8();
typedef struct { u8 pad0[0x98]; f32 f98; f32 f9C; f32 fA0; f32 fA4; f32 fA8; f32 fAC; } S7358B;
extern u8 lbl_8020000A;
extern s32 HSD_LObjLoadDesc(void *);
extern s32 GObj_Create(s32, s32, s32);
extern void fn_801631CC(s32, s32, s32);
extern void GObj_SetupGXLink(s32, void *, s32, s32);
extern s32 fn_8001A3C4(s32, s32);
extern u32 lbl_801A8C34[];
extern f32 *lbl_801FF46C;
extern void *fn_8000F478(s32, s32);
extern void strcpy(void *, u32 *);
extern s32 strlen(const char *);
extern void HSD_JObjWalkTree(void *, void *, int);
extern char lbl_801A8760[];
extern int fn_80007870();
extern s32 fn_80008924(const char *, ...);
extern u8 lbl_801A8D78[];
extern s16 lbl_801AA1F8[];
extern void __assert(void *, int, void *);
extern char lbl_801FD918, lbl_801FD920;
extern void HSD_JObjSetupMatrixSub(void *);
extern void HSD_JObjSetMtxDirtySub(void *);
extern void HSD_JObjAnimAll(void *);
extern void fn_80149CB0(void *);
extern void PSMTXCopy(void *, void *);
typedef struct EVt { u8 pad[0x40]; void *f40; } EVt;
typedef struct EObj { EVt *vt; u8 pad4[0x10]; u32 f14; void *f18; u8 pad1C[0x68]; void *f84; } EObj;
typedef struct ESlot { u32 flags; u8 pad4[0xA4]; EObj *obj; void *link; } ESlot;
typedef struct EOwner { u32 flags; u8 pad4[0x2C]; void *f30; s32 count; ESlot *slots; } EOwner;

static inline s32 eobj_check(EObj *o) {
    s32 r;
    if (o == NULL) {
        __assert(&lbl_801FD918, 0x232, &lbl_801FD920);
    }
    r = 0;
    if (!(o->f14 & 0x800000) && (o->f14 & 0x40)) {
        r = 1;
    }
    return r;
}

extern char lbl_801FEE00, lbl_801FEE08;

static inline s32 eobj_check3(EObj *o) {
    s32 r;
    if (o == NULL) {
        __assert(&lbl_801FEE00, 0x232, &lbl_801FEE08);
    }
    r = 0;
    if (!(o->f14 & 0x800000) && (o->f14 & 0x40)) {
        r = 1;
    }
    return r;
}

extern f32 *lbl_801FF46C;
extern f32 *lbl_801FF46C;
void fn_8000709C(void);
void fn_800070DC(void);
u8 fn_80007108(void);
void fn_800072EC(void);
void fn_80007420(void);
void fn_80007564(void);
void *memset(void *, int, unsigned long);
void fn_800077F8();
int fn_80007870();
s32 fn_80007DC4(s32 arg0, s32 arg1);
void fn_800082A8(void);
void fn_80008310(s32 a, s32 b);
s32 fn_800083E8(s32 arg0);
void fn_800087DC(s32 arg0, s32 arg1);
s32 fn_80008924(const char *fmt, ...);
s32 fn_80008AA0(s32 arg0, const char *fmt, ...);
void fn_80009DF8(void);
void fn_8000AC94(s32 arg0);
void fn_8000AD30(void);
s32 fn_8000AD80(void *arg);
extern void fn_800077F8(void *, s32);
s32 fn_8000EDFC(u32 arg0, u32 arg1);
void *fn_8000F478(s32 arg0, s32 flags);

struct EOwner;
void *fn_80010210(void *arg0, s32 arg1, s32 arg2);
void fn_80010494(u32 arg0);
typedef struct Sub75D4 {
    u32 flags;
    u8 pad[0x70];
    f32 v[12];
} Sub75D4;
typedef struct Obj75D4 {
    u32 flags;
    u8 pad0[0x28];
    s32 unk2C;
    s32 unk30;
    s32 count;
    Sub75D4 *arr;
} Obj75D4;
void *fn_80010210(void *, s32, s32);
extern void fn_80010494(u32);
extern s32 fn_800C8FB4(s32, void *, void *, void *, void *);
s32 fn_8001066C(s32 *arg0, s32 arg1);
s32 *fn_80010700(s32 *arg0, s32 arg1);
void fn_80011750(EOwner *p);
extern void PSMTXCopy(void *dst, void *src);
extern s32 fn_80163504(s32);
extern M2C_UNK GObj_InitUserData(void *, s32, void *, void *);
s32 fn_80013C70(void *a0, s32 arg1);
void fn_80013E00(void *arg0);
s32 fn_8001A3C4(s32 arg0, s32 arg1);
extern u8 lbl_801A8C74[];
extern s32 fn_800083E8(s32);
extern void *memset(void *, int, u32);
s32 sprintf(char *s, const char *fmt, ...);
extern f32 PSVECMag(void *);
f32 PSVECMag(void *);
void PSVECScale(void *, void *, f32);
void HSD_CObjSetEyePosition(s32, f32 *);
void HSD_CObjSetInterest(s32, f32 *);
extern void *fn_8000F478(s32, s32);
extern u8 lbl_80200009;
extern u8 lbl_8020000A;
extern u8 lbl_8020000B;
extern void strcpy(void *, u32 *);
extern s32 fn_8001A3C4(s32, s32);
extern void fn_800C56D0(f32 *, f32 *);
extern void GXClearVtxDesc(void);
extern void GXSetVtxDesc(s32, s32);
extern void GXSetVtxAttrFmt(s32, s32, s32, s32, u8);
extern void GXSetNumTexGens(s32);
extern void GXSetTevOrder(s32, s32, s32, s32);
extern void GXSetNumTevStages(s32);
extern s32 *lbl_801FFFEC;
extern f32 lbl_80201300;
typedef struct FileMenu {
    char names[24][24];
    s32 depth;
    s32 cursor;
    f32 y;
    s32 count;
    s32 selected;
    s32 mode;
    char path[0x78];
} FileMenu;

static inline void str_join(char *dst, char *a, char *b) {
    extern void strcpy(void *, void *);
    extern void strcat(void *, void *);
    strcpy(dst, a);
    strcat(dst, b);
}

static inline void file_menu_list(FileMenu *menu, char *data) {
    extern s32 lbl_801FEE3C;
    extern s32 lbl_801FEE40;
    extern char lbl_801FEE44[4];
    extern char lbl_801FEE48[8];
    extern char lbl_801FEE50[8];
    extern char lbl_801FEE58[8];
    extern char lbl_801FEE60[4];
    extern f64 pow(f64, f64);
    extern s32 DVDOpenDir(void *, void *);
    extern s32 DVDReadDir(void *, void *);
    extern void DVDCloseDir(void *);
    extern void strcpy(void *, void *);
    DVDDir dir;
    DVDDirEntry entry;
    char path[0x78];
    s32 color;
    s32 n;
    s32 i;

    fn_800087DC(0x140, 0x30);
    fn_80008AA0(0xFFFF00FF, data + 0x9C4, ((char (*)[12])(data + 0x994))[menu->mode]);
    if (*(f32 *)(lbl_801A8C74 + 0x14) > 0.0f) {
        menu->y += 10.0 * pow(*(f32 *)(lbl_801A8C74 + 0x14), lbl_801FEE3C);
    }
    if (*(f32 *)(lbl_801A8C74 + 0x18) > 0.0f) {
        menu->y -= 10.0 * pow(*(f32 *)(lbl_801A8C74 + 0x18), lbl_801FEE40);
    }
    fn_800087DC(0x1E, (s32)menu->y);
    memset(path, 0, 0x78);
    for (i = 1; i <= menu->depth; i++) {
        str_join(path, path, menu->names[i]);
        str_join(path, path, lbl_801FEE44);
    }
    fn_80008924(data + 0x9D4, path);
    if (!DVDOpenDir(path, &dir)) {
        return;
    }
    n = 0;
    color = menu->cursor == n ? 0xFF4040FF : -1;
    if (menu->depth != 0) {
        fn_80008AA0(color, lbl_801FEE48);
        if (menu->cursor == n && (*(u32 *)(lbl_801A8C74 + 0x20) & 0x100)) {
            menu->depth--;
        }
        if (*(u32 *)(lbl_801A8C74 + 0x20) & 0x200) {
            menu->depth--;
            menu->cursor = 0;
        }
    } else {
        fn_80008AA0(color, lbl_801FEE50);
    }
    n++;
    while (DVDReadDir(&dir, &entry)) {
        color = n == menu->cursor ? 0xFF4040FF : -1;
        if (entry.isDir == 1) {
            fn_80008AA0(color, lbl_801FEE58, entry.name);
            if (n == menu->cursor && (*(u32 *)(lbl_801A8C74 + 0x20) & 0x100)) {
                menu->cursor = 0;
                menu->depth++;
                strcpy(menu->names[menu->depth], entry.name);
            }
        } else {
            fn_80008AA0(color, lbl_801FEE60, entry.name);
            if (n == menu->cursor && (*(u32 *)(lbl_801A8C74 + 0x20) & 0x100)) {
                menu->selected = 1;
                str_join(menu->path, path, entry.name);
            }
        }
        n++;
    }
    menu->count = n - 1;
    if (*(u32 *)(lbl_801A8C74 + 0x20) & 8) {
        menu->cursor--;
    }
    if (*(u32 *)(lbl_801A8C74 + 0x20) & 4) {
        menu->cursor++;
    }
    if (menu->cursor < 0) {
        menu->cursor = menu->count;
    }
    if (menu->cursor > menu->count) {
        menu->cursor = 0;
    }
    if (*(u32 *)(lbl_801A8C74 + 0x20) & 1) {
        menu->mode--;
    }
    if (*(u32 *)(lbl_801A8C74 + 0x20) & 2) {
        menu->mode++;
    }
    if (menu->mode < 0) {
        menu->mode = 2;
    }
    if (menu->mode > 2) {
        menu->mode = 0;
    }
    DVDCloseDir(&dir);
}

void fn_800C5380(f32 *out, f32 x, f32 y) {
    s32 xi = (s32)(lbl_80201300 * x);
    s32 yi = (s32)(lbl_80201300 * y);
    s32 a = (xi + 2) >> 2;
    s32 b = (yi + 2) >> 2;
    f32 s = lbl_801FF46C[a & 0x3FFF];
    out[0] = -s * lbl_801FF46C[(b + 0x1000) & 0x3FFF];
    out[1] = lbl_801FF46C[(a + 0x1000) & 0x3FFF];
    out[2] = s * lbl_801FF46C[b & 0x3FFF];
}

void fn_800C540C(f32 *out, s32 x, s32 y) {
    s32 a = (x + 2) >> 2;
    s32 b = (y + 2) >> 2;
    f32 s = lbl_801FF46C[a & 0x3FFF];
    out[0] = -s * lbl_801FF46C[(b + 0x1000) & 0x3FFF];
    out[1] = lbl_801FF46C[(a + 0x1000) & 0x3FFF];
    out[2] = s * lbl_801FF46C[b & 0x3FFF];
}

void fn_800C546C(f32 *out, s32 x, s32 y) {
    s32 a = (x + 2) >> 2;
    f32 s = lbl_801FF46C[a & 0x3FFF];
    s32 b;
    out[0] = lbl_801FF46C[(a + 0x1000) & 0x3FFF];
    b = (y + 2) >> 2;
    out[1] = s * lbl_801FF46C[b & 0x3FFF];
    out[2] = -s * lbl_801FF46C[(b + 0x1000) & 0x3FFF];
}

void fn_800C54CC(void *arg0, void *arg1, void *arg2, f32 farg0) {
    extern f32 lbl_80201318;
    f32 temp_f3;

    temp_f3 = lbl_80201318 - farg0;
    M2C_FIELD(arg0, f32 *, 0) = (f32) ((farg0 * M2C_FIELD(arg1, f32 *, 0)) + (temp_f3 * M2C_FIELD(arg2, f32 *, 0)));
    M2C_FIELD(arg0, f32 *, 4) = (f32) ((farg0 * M2C_FIELD(arg1, f32 *, 4)) + (temp_f3 * M2C_FIELD(arg2, f32 *, 4)));
}

void fn_800C5500(f32 *out, f32 *in) {
    extern f32 PSVECMag(void *);
    extern f32 lbl_80201304;
    extern f32 lbl_80201318;
    extern f32 lbl_8020131C;
    V3C5500 a, c, b;
    V3C5500 *pa = &a;
    f32 len;
    pa->x = in[0];
    pa->y = in[1];
    pa->z = in[2];
    if (fabs_bits(pa->y) > lbl_8020131C) {
        c.x = lbl_80201318;
        c.z = c.y = lbl_80201304;
    } else {
        c.x = lbl_80201304;
        c.y = lbl_80201318;
        c.z = lbl_80201304;
    }
    cross_C5500(&c, pa, &c);
    len = PSVECMag(&c);
    if (lbl_80201304 != len) {
        len = lbl_80201318 / len;
        c.x *= len; c.y *= len; c.z *= len;
    }
    cross_C5500(&c, pa, &b);
    len = PSVECMag(&b);
    if (lbl_80201304 != len) {
        len = lbl_80201318 / len;
        b.x *= len; b.y *= len; b.z *= len;
    }
    out[0] = c.x; out[4] = c.y; out[8] = c.z;
    out[1] = pa->x; out[5] = pa->y; out[9] = pa->z;
    out[2] = b.x; out[6] = b.y; out[10] = b.z;
}

void fn_800C56D0(f32 *arg0, f32 *arg1) {
    extern f32 PSVECMag(void *);
    extern f32 lbl_80201304;
    extern f32 lbl_80201318;
    extern f32 lbl_8020131C;
    V3C5500 c, a, b;
    V3C5500 *pc = &c;
    f32 len;

    len = PSVECMag(arg1);
    if (lbl_80201304 != len) {
        len = lbl_80201318 / len;
        pc->x = arg1[0] * len;
        pc->y = arg1[1] * len;
        pc->z = arg1[2] * len;
    }
    if (fabs_bits(pc->y) > lbl_8020131C) {
        a.x = lbl_80201318;
        a.z = a.y = lbl_80201304;
    } else {
        a.x = lbl_80201304;
        a.y = lbl_80201318;
        a.z = lbl_80201304;
    }
    cross_C5500(&a, pc, &a);
    len = PSVECMag(&a);
    if (lbl_80201304 != len) {
        len = lbl_80201318 / len;
        a.x *= len;
        a.y *= len;
        a.z *= len;
    }
    cross_C5500(&a, pc, &b);
    len = PSVECMag(&b);
    if (lbl_80201304 != len) {
        len = lbl_80201318 / len;
        b.x *= len;
        b.y *= len;
        b.z *= len;
    }
    arg0[0] = a.x;
    arg0[4] = a.y;
    arg0[8] = a.z;
    arg0[1] = pc->x;
    arg0[5] = pc->y;
    arg0[9] = pc->z;
    arg0[2] = b.x;
    arg0[6] = b.y;
    arg0[10] = b.z;
}

void fn_800C58D4(f32 *arg0, s32 arg1, f32 *arg2) {
    extern f32 lbl_80201304;
    extern f32 lbl_80201318;
    extern f32 lbl_8020131C;
    extern f32 PSVECMag(void *);
    V3C5500 a, b, c;
    V3C5500 *pa = &a;
    f32 len;
    pa->x = arg2[0];
    pa->y = arg2[1];
    pa->z = arg2[2];
    if (fabs_bits(pa->y) > lbl_8020131C) {
        b.x = lbl_80201318;
        b.z = b.y = lbl_80201304;
    } else {
        b.x = lbl_80201304;
        b.y = lbl_80201318;
        b.z = lbl_80201304;
    }
    cross_C5500(&b, pa, &b);
    len = PSVECMag(&b);
    if (lbl_80201304 != len) {
        len = lbl_80201318 / len;
        b.x *= len;
        b.y *= len;
        b.z *= len;
    }
    cross_C5500(&b, pa, &c);
    len = PSVECMag(&c);
    if (lbl_80201304 != len) {
        len = lbl_80201318 / len;
        c.x *= len;
        c.y *= len;
        c.z *= len;
    }
    if (arg1 == 0) {
        c.x = -c.x;
        c.y = -c.y;
        c.z = -c.z;
        arg0[0] = pa->x;
        arg0[4] = pa->y;
        arg0[8] = pa->z;
        arg0[1] = b.x;
        arg0[5] = b.y;
        arg0[9] = b.z;
        arg0[2] = c.x;
        arg0[6] = c.y;
        arg0[10] = c.z;
    } else if (arg1 == 1) {
        arg0[0] = b.x;
        arg0[4] = b.y;
        arg0[8] = b.z;
        arg0[1] = pa->x;
        arg0[5] = pa->y;
        arg0[9] = pa->z;
        arg0[2] = c.x;
        arg0[6] = c.y;
        arg0[10] = c.z;
    } else {
        arg0[0] = c.x;
        arg0[4] = c.y;
        arg0[8] = c.z;
        arg0[1] = b.x;
        arg0[5] = b.y;
        arg0[9] = b.z;
        arg0[2] = pa->x;
        arg0[6] = pa->y;
        arg0[10] = pa->z;
    }
}

s32 fn_800C5B7C(void *arg0, F7Src *arg1, s32 arg2) {
    s16 *p;
    if (*(u32 *)arg0 & 4) {
        p = *(s16 **)((char *)arg0 + 0x28);
    } else {
        p = *(s16 **)((char *)arg0 + 0x24);
    }
    if (arg2 < p[0]) {
        arg2 = p[arg2 + 1];
    }
    return (s32)arg1->recs[arg2].p + 0x44;
}

s32 fn_800C5BC4(void *arg0, F7Src *arg1, s32 arg2) {
    s16 *p;
    if (*(u32 *)arg0 & 4) {
        p = *(s16 **)((char *)arg0 + 0x28);
    } else {
        p = *(s16 **)((char *)arg0 + 0x24);
    }
    if (arg2 < p[0]) {
        arg2 = p[arg2 + 1];
    }
    return (s32)arg1->recs[arg2].p;
}

void fn_800C5C08(EObj *o) {
    s32 pad[2];
    if (o != NULL) {
        if (eobj_check3(o)) {
            HSD_JObjSetupMatrixSub(o);
        }
    }
}

void fn_800C5DA4(EOwner *, s32);
void fn_800C5C74(EOwner *p) {
    s32 off, i;
    EObj *o;
    ESlot *s;
    fn_800C5DA4(p, 0);
    if (lbl_801AA1F8[0] == 0 || !(p->flags & 0x08000000)) {
        if (p->flags & 0x20) {
            HSD_JObjWalkTree(p->f30, fn_800C5C08, 0);
        } else if (p->flags & 0x10) {
            i = 0;
            off = 0;
            for (; i < p->count; i++) {
                o = *(EObj **)((char *)p->slots + off + 0xA8);
                if (o != NULL) {
                    if (o != NULL) {
                        if (eobj_check3(o)) {
                            HSD_JObjSetupMatrixSub(o);
                        }
                    }
                }
                off += 0xB4;
            }
        }
    }
    if (p->slots != NULL) {
        s = p->slots;
        if (*(void **)((char *)s + 0xA8) != NULL) {
            PSMTXCopy(*(char **)((char *)s + 0xA8) + 0x44, (char *)p + 0x6C);
        }
    }
}

void fn_800C5DA4(EOwner *p, s32 arg1) {
    s32 off, i;
    ESlot *s;
    EObj *o;
    if (lbl_801AA1F8[0] == 0 || !(p->flags & 0x08000000)) {
        i = 0;
        off = 0;
        for (; i < p->count; i++) {
            s = (ESlot *)((char *)p->slots + off);
            o = s->obj;
            if (o != NULL) {
                if (!(s->flags & 2) && (s->flags & 0x1C0)) {
                    s->flags &= ~0x1C0;
                    if (o != NULL) {
                        if (!eobj_check3(o)) {
                            HSD_JObjSetMtxDirtySub(o);
                        }
                    }
                }
            }
            off += 0xB4;
        }
    }
    if (lbl_801AA1F8[0] == 0 || !(p->flags & 0x10000000)) {
        if (p->flags & 0x40) {
            HSD_JObjAnimAll(p->f30);
        } else {
            fn_80149CB0(p->f30);
        }
    }
}

s32 fn_800C5ED8() {
    extern void fn_8000709C(void);
    extern void fn_800070DC(void);
    extern void fn_80007108(void);
    extern void fn_800072EC(void);
    extern void fn_80007420(s32);
    extern void fn_80007564(void);
    extern void fn_800082A8(void);
    extern void fn_80008310(s32, s32);
    extern void fn_800083E8(s32);
    extern void fn_80009DF8(void);
    extern void fn_8000AC94(s32);
    extern void fn_8000AD30(void);
    extern s32 fn_8000AD80(void *);
    extern void fn_8000EDFC(s32, s32);
    extern void fn_800C6044(void);
    extern void fn_800C6074(void);
    extern void fn_800C9A70(void);
    extern void fn_800C9AA4(void);
    extern u8 HSD_PadGetRawQueueCount(void);
    extern void HSD_GObj_RunProcs(void);
    u8 *g;
    s32 *cnt;
    s32 *res;
    s32 neg;

    fn_800C9A70();
    fn_8000AC94(0);
    fn_80007420(0);
    fn_8000709C();
    fn_800C6044();
    g = lbl_801A8D78;
    res = (s32 *)(g + 0x4C);
    *res = 0;
    *(s32 *)(g + 0x50) = 0;
    cnt = (s32 *)(g + 0x3C);
    while (*res >= 0) {
        *cnt = HSD_PadGetRawQueueCount();
        neg = -1;
        while ((u32)*cnt != 0) {
            fn_80009DF8();
            if (fn_8000AD80(lbl_801A8C34) < 0) {
                fn_800083E8(1);
                *res = neg;
            }
            fn_80008310(0, 5);
            HSD_GObj_RunProcs();
            fn_80008310(5, 0x19);
            *cnt = *cnt - 1;
        }
        fn_80007108();
        *cnt = 0;
        fn_80009DF8();
        if (fn_8000AD80(lbl_801A8C34) < 0) {
            fn_800083E8(1);
            *res = -1;
        }
        fn_80008310(0, 5);
        HSD_GObj_RunProcs();
        fn_80008310(5, 0x19);
        fn_800072EC();
    }
    fn_800C6074();
    fn_800082A8();
    fn_800070DC();
    fn_80007564();
    fn_8000AD30();
    fn_800C9AA4();
    fn_8000EDFC(0xFF, 0x10000);
    return *res;
}

extern void fn_800C8E70(void);
extern void fn_800C6144(void);
extern void fn_800C6B20(void);
extern void fn_800C6BA4(void);
extern void fn_800C6E5C(void);
extern void fn_8016C370(int);
void fn_800C6044(void) {
    fn_800C8E70();
    fn_800C6144();
    fn_800C6B20();
    fn_800C6BA4();
    fn_800C6E5C();
}

void fn_800C6074(void) {
    u8 *p;
    void *q;
    s32 pad[6];
    while ((q = (void *)lbl_801FFFEC[0x28 / 4]) != 0) {
        HSD_GObjFree(q);
    }
    while ((p = (u8 *)lbl_801FFFEC[0x2C / 4]) != 0) {
        fn_8016C370(0);
        p[6] = 0xFF;
        HSD_GObjFree(p);
    }
    while ((q = (void *)lbl_801FFFEC[0x30 / 4]) != 0) {
        HSD_GObjFree(q);
    }
    while ((q = (void *)lbl_801FFFEC[0x34 / 4]) != 0) {
        HSD_GObjFree(q);
    }
    while ((q = (void *)lbl_801FFFEC[0x38 / 4]) != 0) {
        HSD_GObjFree(q);
    }
    while ((q = (void *)lbl_801FFFEC[0x40 / 4]) != 0) {
        HSD_GObjFree(q);
    }
}

extern char lbl_801997B0[], lbl_801FEE10;
extern f32 cos(f32);
extern f32 sin(f32);
extern f32 lbl_80201304, lbl_80201308, lbl_80201320, lbl_80201324;
extern void fn_800C631C(u8 *), fn_800C6800(void);
extern void fn_800C679C(void *);
extern void fn_800C6AF4(s32);
void fn_800C6144(void) {
    f32 v[3];
    char *o;
    char *p;
    int r;
    o = (char *)GObj_Create(0xC, 0xB, 0);
    r = HSD_CObjLoadDesc((s32)lbl_801997B0);
    fn_801631CC((s32)o, lbl_8020000B, r);
    GObj_SetupGXLinkMax(o, fn_800C679C, 0);
    p = (char *)fn_80007870(lbl_801A8760, 0x2C);
    memset(p, 0, 0x2C);
    GObj_InitUserData(o, 4, fn_800C6AF4, p);
    fn_800C8FB4(1, &lbl_801FEE10, o, fn_800C631C, 0);
    *(int *)(o + 0x24) = 0x40107C00;
    *(int *)(o + 0x20) = 0;
    *(f32 *)(p + 8) = lbl_80201304;
    *(f32 *)(p + 0xC) = lbl_80201320;
    *(f32 *)(p + 0x10) = lbl_80201324;
    v[0] = cos(lbl_80201308 * *(f32 *)(p + 8)) * cos(lbl_80201308 * *(f32 *)(p + 0xC));
    v[1] = sin(lbl_80201308 * *(f32 *)(p + 8));
    v[2] = cos(lbl_80201308 * *(f32 *)(p + 8)) * sin(lbl_80201308 * *(f32 *)(p + 0xC));
    PSVECScale(v, v, *(f32 *)(p + 0x10));
    PSVECAdd(p + 0x20, v, p + 0x14);
    HSD_CObjSetEyePosition(r, (f32 *)(p + 0x14));
    HSD_CObjSetInterest(r, (f32 *)(p + 0x20));
    GObj_SetupGXLink(GObj_Create(0xC, 0xB, 0), fn_800C6800, 0xC, 0);
    fn_8016C370(r);
}

void fn_800C631C(u8 *arg0) {
    extern s32 lbl_801FEE18, lbl_801FEE1C, lbl_801FEE20, lbl_801FEE24, lbl_801FEE28, lbl_801FEE2C;
    extern f32 lbl_80201304, lbl_80201308, lbl_80201318, lbl_80201328, lbl_8020132C, lbl_80201330;
    extern f64 lbl_80201338;
    extern f32 lbl_80201340;
    extern f64 lbl_80201348;
    extern f32 lbl_80201350, lbl_80201354;
    extern f64 lbl_80201358;
    extern f32 lbl_80201360, lbl_80201364, lbl_80201368, lbl_8020136C;
    extern f64 pow(f32, f64);
    extern f32 cos(f32);
    extern f32 sin(f32);
    extern void PSVECScale(void *, void *, f32);
    extern void PSVECAdd(void *, void *, void *);
    extern void HSD_CObjSetEyePosition(s32, void *);
    extern void HSD_CObjSetInterest(s32, void *);
    extern void fn_800087DC(s32, s32);
    extern f32 __fabs(f32);
    f32 pad[6];
    f32 v[3];
    f32 tmp;
    f32 speed;
    DebugCam *cam;
    s32 cobj;
    cobj = *(s32 *)(arg0 + 0x28);
    cam = *(DebugCam **)(arg0 + 0x2C);
    speed = lbl_80201318;
    if (((PadState *)lbl_801A8C74)[0].held & 0x100) {
        speed = lbl_80201328;
    }
    if (((PadState *)lbl_801A8C74)[0].held & 0x200) {
        speed *= lbl_8020132C;
    }
    if (((PadState *)lbl_801A8C74)[0].trigL > lbl_80201304) {
        cam->dist += lbl_80201330 * speed * pow(((PadState *)lbl_801A8C74)[0].trigL, (f64)lbl_801FEE18);
    }
    if (((PadState *)lbl_801A8C74)[0].trigR > lbl_80201304) {
        cam->dist -= lbl_80201330 * speed * pow(((PadState *)lbl_801A8C74)[0].trigR, (f64)lbl_801FEE1C);
    }
    if (cam->dist > lbl_80201338) {
        cam->dist = lbl_80201340;
    }
    if (cam->dist < lbl_80201348) {
        cam->dist = lbl_80201350;
    }
    if (((PadState *)lbl_801A8C74)[0].stickX > lbl_80201354) {
        cam->yaw -= speed * __fabs(lbl_80201358 * pow(((PadState *)lbl_801A8C74)[0].stickX, (f64)lbl_801FEE20));
    }
    if (((PadState *)lbl_801A8C74)[0].stickX < lbl_80201360) {
        cam->yaw += speed * __fabs(lbl_80201358 * pow(((PadState *)lbl_801A8C74)[0].stickX, (f64)lbl_801FEE24));
    }
    if (((PadState *)lbl_801A8C74)[0].stickY > lbl_80201354) {
        cam->pitch += speed * __fabs(lbl_80201358 * pow(((PadState *)lbl_801A8C74)[0].stickY, (f64)lbl_801FEE28));
    }
    if (((PadState *)lbl_801A8C74)[0].stickY < lbl_80201360) {
        cam->pitch -= speed * __fabs(lbl_80201358 * pow(((PadState *)lbl_801A8C74)[0].stickY, (f64)lbl_801FEE2C));
    }
    if (cam->pitch < lbl_80201364) {
        cam->pitch += lbl_80201368;
    }
    if (cam->pitch > lbl_8020136C) {
        cam->pitch -= lbl_80201368;
    }
    if (cam->yaw < lbl_80201364) {
        cam->yaw += lbl_80201368;
    }
    if (cam->yaw > lbl_8020136C) {
        cam->yaw -= lbl_80201368;
    }
    if (((PadState *)lbl_801A8C74)[0].held & 0x100) {
        tmp = cos(lbl_80201308 * (lbl_8020136C + cam->yaw));
        v[0] = cos(lbl_80201308 * cam->pitch) * tmp;
        v[1] = sin(lbl_80201308 * (lbl_8020136C + cam->pitch));
        tmp = sin(lbl_80201308 * (lbl_8020136C + cam->yaw));
        v[2] = cos(lbl_80201308 * cam->pitch) * tmp;
        PSVECScale(v, v, cam->dist);
        PSVECAdd(cam->eye, v, cam->interest);
    } else {
        tmp = cos(lbl_80201308 * cam->yaw);
        v[0] = cos(lbl_80201308 * cam->pitch) * tmp;
        v[1] = sin(lbl_80201308 * cam->pitch);
        tmp = sin(lbl_80201308 * cam->yaw);
        v[2] = cos(lbl_80201308 * cam->pitch) * tmp;
        PSVECScale(v, v, cam->dist);
        PSVECAdd(cam->interest, v, cam->eye);
    }
    HSD_CObjSetEyePosition(cobj, cam->eye);
    HSD_CObjSetInterest(cobj, cam->interest);
    fn_800087DC(0x14, 0x24);
}

void fn_800C679C(void *arg0) {
    M2C_UNK fn_800C9458(void *);
    M2C_UNK HSD_StateInvalidate(M2C_UNK);
    s32 HSD_CObjSetCurrent(s32);
    M2C_UNK HSD_CObjEndCurrent();
    M2C_UNK fn_8016351C(void *, M2C_UNK);
    s32 temp_r31;
    s32 pad[2];

    temp_r31 = *(s32 *)((u8 *)arg0 + 0x28);
    HSD_StateInvalidate(-1);
    if (HSD_CObjSetCurrent(temp_r31) != 0) {
        fn_8016351C(arg0, 7);
        HSD_CObjEndCurrent();
        fn_800C9458(arg0);
    }
}

extern s32 lbl_801FEE30;
extern f32 lbl_80201370;
void fn_800C6800(void) {
    s32 m[12];
    s32 a[2];
    s32 pad[8];
    s32 obj = HSD_CObjGetCurrent();
    f32 x, y, z, ym, yp, zm, zp, x2, y2, z2, yp2, d;
    f32 *p;

    pad[0] = 0;
    GXSetNumChans(1);
    GXSetChanCtrl(0, 0, 0, 1, 1, 2, 2);
    GXSetChanCtrl(2, 0, 0, 1, 1, 0, 2);
    a[0] = lbl_801FEE30;
    GXSetChanAmbColor(4, a);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOp(0, 4);
    GXSetTevOrder(0, 0xFF, 0xFF, 4);
    GXSetZMode(0, 7, 0);
    GXSetBlendMode(1, 4, 6, 5);
    HSD_CObjGetViewingMtx(obj, m);
    GXLoadPosMtxImm(m, 0);
    GXSetCurrentMtx(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetLineWidth(0xC, 0);
    GXBegin(0xA8, 0, 6);
    p = *(f32 **)(obj + 0x28);
    x = p[3]; z = p[5]; y = p[4];
    ym = y - lbl_80201370;
    PV_80091CEC(x - lbl_80201370, y, z, 255, 0, 0, 32)
    yp = y + lbl_80201370;
    zm = z - lbl_80201370;
    PV_80091CEC(x + lbl_80201370, y, z, 255, 0, 0, 255)
    zp = z + lbl_80201370;
    PV_80091CEC(x, ym, z, 0, 255, 0, 32)
    PV_80091CEC(x, yp, z, 0, 255, 0, 255)
    PV_80091CEC(x, y, zm, 0, 0, 255, 32)
    PV_80091CEC(x, y, zp, 0, 0, 255, 255)
    GXSetPointSize(0xC, 0, 0);
    GXBegin(0xB8, 0, 3);
    p = *(f32 **)(obj + 0x28);
    x2 = p[3]; z2 = p[5]; y2 = p[4];
    yp2 = y2 + lbl_80201370;
    PV_80091CEC(x2 + lbl_80201370, y2, z2, 255, 160, 160, 255)
    PV_80091CEC(x2, yp2, z2, 160, 255, 160, 255)
    PV_80091CEC(x2, y2, z2 + lbl_80201370, 160, 160, 255, 255)
    HSD_StateInvalidate(-1);
}

void fn_800C6AF4(s32 arg0) {
    extern char lbl_801A8760[];
    void fn_800077F8(void *, s32);
    fn_800077F8(lbl_801A8760, arg0);
}

void fn_800C6B20(void) {
    extern char lbl_8019982C[];
    extern u8 lbl_8020000A;
    void *GObj_Create(s32, s32, s32);
    s32 HSD_LObjLoadDesc(void *);
    void fn_801631CC(void *, u8, s32);
    void GObj_SetupGXLink(void *, void *, s32, s32);
    void HSD_LObjSetCurrentAll(s32);
    void HSD_GObj_LObjCallback();
    void *a;
    s32 n;
    a = GObj_Create(0xD, 0xC, 0);
    n = HSD_LObjLoadDesc(lbl_8019982C);
    fn_801631CC(a, lbl_8020000A, n);
    GObj_SetupGXLink(a, HSD_GObj_LObjCallback, 0xA, 0);
    HSD_LObjSetCurrentAll(n);
}

void fn_800C6BA4(void) {
    M2C_UNK fn_800C6BC4();
    fn_800C6BC4();
}

void fn_800C6BC4(void) {
    void *GObj_Create(s32, s32, s32);
    void GObj_SetupGXLink(void *, void *, s32, s32);
    void fn_800C6C04();
    void *a = GObj_Create(0xE, 0xD, 0);
    GObj_SetupGXLink(a, fn_800C6C04, 0xB, 0);
}

void fn_800C6C04(void) {
    M2C_UNK GXSetVtxDesc(M2C_UNK, M2C_UNK);
    M2C_UNK GXClearVtxDesc();
    M2C_UNK GXSetVtxAttrFmt(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK GXSetNumTexGens(M2C_UNK);
    M2C_UNK GXBegin(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK GXSetLineWidth(M2C_UNK, M2C_UNK);
    M2C_UNK GXSetTevOp(M2C_UNK, M2C_UNK);
    M2C_UNK GXSetTevOrder(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK GXSetNumTevStages(M2C_UNK);
    M2C_UNK GXLoadPosMtxImm(M2C_UNK *, M2C_UNK);
    M2C_UNK GXSetCurrentMtx(M2C_UNK);
    M2C_UNK HSD_CObjGetViewingMtx(M2C_UNK, M2C_UNK *);
    M2C_UNK HSD_CObjGetCurrent();
    M2C_UNK GXSetBlendMode(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK GXSetZMode(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK HSD_StateInvalidate(M2C_UNK);
    extern f32 lbl_80201304;
    extern f32 lbl_80201374;
    extern f64 lbl_80201378;
    extern f64 lbl_80201380;
    struct { f32 x, y, z; } a, b;
    f32 *pa = &a.x;
    f32 *pb = &b.x;
    M2C_UNK sp2C[3];
    s32 i;

    GXSetZMode(1, 1, 1);
    GXSetBlendMode(0, 0, 0, 0);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOp(0, 4);
    GXSetTevOrder(0, 0xFF, 0xFF, 4);
    GXSetCurrentMtx(0);
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), sp2C);
    GXLoadPosMtxImm(sp2C, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxAttrFmt(0, 9, 1, 1, 0);
    GXSetVtxAttrFmt(0, 0xB, 0, 1, 0);
    GXSetLineWidth(6, 0);
    GXBegin(0xA8, 0, 0x54);
    b.x = lbl_80201374; a.x = lbl_80201374;
    b.y = lbl_80201304; a.y = lbl_80201304;
    b.z = lbl_80201374; a.z = lbl_80201374;
    for (i = 0; i < 0x15; i++) {
        *(s8 *)0xCC008000 = (s8) pb[0];
        *(s8 *)0xCC008000 = (s8) pb[1];
        *(s8 *)0xCC008000 = (s8) pb[2];
        *(s8 *)0xCC008000 = 0x80;
        *(s8 *)0xCC008000 = 0x80;
        *(s8 *)0xCC008000 = 0x80;
        *(s8 *)0xCC008000 = (s8) (lbl_80201378 + (f64) pb[0]);
        *(s8 *)0xCC008000 = (s8) pb[1];
        *(s8 *)0xCC008000 = (s8) pb[2];
        *(s8 *)0xCC008000 = 0x80;
        *(s8 *)0xCC008000 = 0x80;
        *(s8 *)0xCC008000 = 0x80;
        *(s8 *)0xCC008000 = (s8) pa[0];
        *(s8 *)0xCC008000 = (s8) pa[1];
        *(s8 *)0xCC008000 = (s8) pa[2];
        *(s8 *)0xCC008000 = 0x80;
        *(s8 *)0xCC008000 = 0x80;
        *(s8 *)0xCC008000 = 0x80;
        *(s8 *)0xCC008000 = (s8) pa[0];
        *(s8 *)0xCC008000 = (s8) pa[1];
        *(s8 *)0xCC008000 = (s8) (lbl_80201378 + (f64) pa[2]);
        *(s8 *)0xCC008000 = 0x80;
        *(s8 *)0xCC008000 = 0x80;
        *(s8 *)0xCC008000 = 0x80;
        pb[2] = (f32) ((f64) pb[2] + lbl_80201380);
        pa[0] = (f32) ((f64) pa[0] + lbl_80201380);
    }
    HSD_StateInvalidate(-1);
}

void fn_800C6E5C(void) {
    M2C_UNK fn_800C6E84();
    M2C_UNK fn_800C8A90();
    M2C_UNK fn_800C8B94();
    fn_800C6E84();
    fn_800C8A90();
    fn_800C8B94();
}

void fn_800C6E84(void) {
    extern char lbl_801A8760[];
    extern char lbl_80199848[];
    extern char lbl_801FEE38;
    void *fn_80007870(void *, s32);
    void fn_800C8FB4(s32, void *, void *, void *, void *);
    void strcpy(void *, void *);
    void *memset(void *, s32, u32);
    void fn_800C6F04();
    void fn_800C732C();
    char *p = fn_80007870(lbl_801A8760, 0x2D0);
    fn_800C8FB4(0, lbl_80199848, p, fn_800C6F04, fn_800C732C);
    memset(p, 0, 0x2D0);
    strcpy(p + *(s32 *)(p + 0x240) * 0x18, &lbl_801FEE38);
}

void fn_800C6F04(FileMenu *menu) {
    extern char lbl_80198EC0[];
    extern u8 lbl_801A8C74[];
    extern s32 lbl_801FEE3C;
    extern s32 lbl_801FEE40;
    extern char lbl_801FEE44[4];
    extern char lbl_801FEE48[8];
    extern char lbl_801FEE50[8];
    extern char lbl_801FEE58[8];
    extern char lbl_801FEE60[4];
    extern f64 pow(f64, f64);
    extern s32 DVDOpenDir(void *, void *);
    extern s32 DVDReadDir(void *, void *);
    extern void DVDCloseDir(void *);
    extern void strcpy(void *, void *);
    char *data = lbl_80198EC0;
    DVDDir dir;
    DVDDirEntry entry;
    char path[0x78];
    s32 color;
    s32 n;
    s32 i;

    if (menu->selected != 0) {
        ((void (**)(FileMenu *))(data + 0x9B8))[menu->mode](menu);
        return;
    }
    fn_800087DC(0x140, 0x30);
    fn_80008AA0(0xFFFF00FF, data + 0x9C4, ((char (*)[12])(data + 0x994))[menu->mode]);
    if (*(f32 *)(lbl_801A8C74 + 0x14) > 0.0f) {
        menu->y += 10.0 * pow(*(f32 *)(lbl_801A8C74 + 0x14), lbl_801FEE3C);
    }
    if (*(f32 *)(lbl_801A8C74 + 0x18) > 0.0f) {
        menu->y -= 10.0 * pow(*(f32 *)(lbl_801A8C74 + 0x18), lbl_801FEE40);
    }
    fn_800087DC(0x1E, (s32)menu->y);
    memset(path, 0, 0x78);
    for (i = 1; i <= menu->depth; i++) {
        str_join(path, path, menu->names[i]);
        str_join(path, path, lbl_801FEE44);
    }
    fn_80008924(data + 0x9D4, path);
    if (!DVDOpenDir(path, &dir)) {
        return;
    }
    n = 0;
    color = menu->cursor == n ? 0xFF4040FF : -1;
    if (menu->depth != 0) {
        fn_80008AA0(color, lbl_801FEE48);
        if (menu->cursor == n && (*(u32 *)(lbl_801A8C74 + 0x20) & 0x100)) {
            menu->depth--;
        }
        if (*(u32 *)(lbl_801A8C74 + 0x20) & 0x200) {
            menu->depth--;
            menu->cursor = 0;
        }
    } else {
        fn_80008AA0(color, lbl_801FEE50);
    }
    n++;
    while (DVDReadDir(&dir, &entry)) {
        color = n == menu->cursor ? 0xFF4040FF : -1;
        if (entry.isDir == 1) {
            fn_80008AA0(color, lbl_801FEE58, entry.name);
            if (n == menu->cursor && (*(u32 *)(lbl_801A8C74 + 0x20) & 0x100)) {
                menu->cursor = 0;
                menu->depth++;
                strcpy(menu->names[menu->depth], entry.name);
            }
        } else {
            fn_80008AA0(color, lbl_801FEE60, entry.name);
            if (n == menu->cursor && (*(u32 *)(lbl_801A8C74 + 0x20) & 0x100)) {
                menu->selected = 1;
                str_join(menu->path, path, entry.name);
            }
        }
        n++;
    }
    menu->count = n - 1;
    if (*(u32 *)(lbl_801A8C74 + 0x20) & 8) {
        menu->cursor--;
    }
    if (*(u32 *)(lbl_801A8C74 + 0x20) & 4) {
        menu->cursor++;
    }
    if (menu->cursor < 0) {
        menu->cursor = menu->count;
    }
    if (menu->cursor > menu->count) {
        menu->cursor = 0;
    }
    if (*(u32 *)(lbl_801A8C74 + 0x20) & 1) {
        menu->mode--;
    }
    if (*(u32 *)(lbl_801A8C74 + 0x20) & 2) {
        menu->mode++;
    }
    if (menu->mode < 0) {
        menu->mode = 2;
    }
    if (menu->mode > 2) {
        menu->mode = 0;
    }
    DVDCloseDir(&dir);
}

void fn_800C732C(s32 arg0) {
    extern char lbl_801A8760[];
    void fn_800077F8(void *, s32);
    fn_800077F8(lbl_801A8760, arg0);
}

void fn_800C7358(u8 *arg0) {
    extern u8 lbl_801A8C74[];
    extern u8 lbl_801C62E0[];
    extern u8 lbl_80198EC0[];
    extern s32 lbl_801FEE68;
    extern s32 lbl_801FF818;
    extern char lbl_801FEE6C;
    extern char lbl_801FEE70;
    extern char lbl_801FEE78;
    extern f64 lbl_80201348;
    extern f32 lbl_80201350;
    extern void fn_800C75D4(void *, s32, void *);
    S7358B *b = (S7358B *)lbl_801C62E0;
    char *s = (char *)lbl_80198EC0;
    u32 *pad = (u32 *)(lbl_801A8C74 + 0x20);
    u32 flags = *pad;
    f32 *var;
    f32 *p1;
    f32 *p2;
    if (flags & 8) {
        lbl_801FF818 -= 1;
    }
    if (flags & 4) {
        lbl_801FF818 += 1;
    }
    switch (lbl_801FF818) {
    case 1:
        var = &b->f98;
        break;
    case 2:
        var = &b->f9C;
        break;
    case 3:
        var = &b->fA0;
        break;
    }
    switch (lbl_801FF818) {
    case 0:
        if (flags & 1) {
            lbl_801FEE68 -= 1;
        }
        if (flags & 2) {
            lbl_801FEE68 += 1;
        }
        if (lbl_801FEE68 < 1) {
            lbl_801FEE68 = 1;
        }
        break;
    case 1:
    case 2:
    case 3:
        if (flags & 1) {
            *var -= lbl_80201350;
        }
        if (*pad & 2) {
            *var += lbl_80201350;
        }
        *var += *(f32 *)(lbl_801A8C74 + 4);
        break;
    }
    fn_800087DC(0x28, 0x24);
    fn_80008924(s + 0x9EC, arg0 + 0x258);
    fn_80008924(&lbl_801FEE6C);
    fn_80008924(s + 0xA00);
    fn_80008924(&lbl_801FEE70, lbl_801FEE68);
    fn_80008924(s + 0xA0C);
    fn_80008924(s + 0xA18, b->f98);
    p1 = &b->f9C;
    fn_80008924(s + 0xA28, *p1);
    p2 = &b->fA0;
    fn_80008924(s + 0xA38, *p2);
    fn_80008924(&lbl_801FEE6C);
    fn_80008924(s + 0xA48);
    fn_800087DC(0x14, (lbl_801FF818 + 6) * 0xC);
    fn_80008924(&lbl_801FEE78);
    if (*pad & 0x100) {
        f64 k;
        *(s32 *)(arg0 + 0x250) = 0;
        k = lbl_80201348;
        b->fA4 = k * b->f98;
        b->fA8 = k * *p1;
        b->fAC = k * *p2;
        fn_800C75D4(arg0, lbl_801FEE68, &b->fA4);
    } else if (*pad & 0x200) {
        *(s32 *)(arg0 + 0x250) = 0;
    }
}

extern void fn_800C87AC(void *, s32);
extern void fn_800C77A8();
extern void fn_800C882C();
void fn_800C75D4(s32 arg0, s32 arg1, f32 *arg2) {
    extern s32 fn_8001066C(s32 *, s32, s32);
    extern s32 fn_80013C70(void *, s32, s32);
    s32 *h;
    Obj75D4 *o;
    s32 i;
    s32 *p;
    s32 j;
    f32 *v;
    u8 c;
    h = fn_80010210((void *)(arg0 + 0x258), 0, 0);
    if (h == 0) return;
    if (fn_8001066C(h, arg1, 0) == 0) {
        fn_80010494((u32)h);
    }
    for (i = 0; i < arg1; i++) {
        o = (Obj75D4 *)fn_80010700(h, -1);
        o->flags |= 0x20000;
        o->flags &= ~1;
        o->unk2C = GObj_Create(0xE, 0xD, 0);
        c = lbl_80200009;
        fn_801631CC(o->unk2C, c, o->unk30);
        GObj_SetupGXLink(o->unk2C, fn_800C87AC, 0xB, 0);
        p = (s32 *)fn_80007870(lbl_801A8760, 0x38);
        memset(p, 0, 0x38);
        p[0] = (s32)o;
        p[1] = fn_800C8FB4(2, (void *)(arg0 + 0x258), p, fn_800C77A8, fn_800C882C);
        o->flags |= 0x40;
        fn_80013C70(o, 0, 0);
        if (o->count != 0) {
            o->arr->flags |= 0x1E4;
            o->arr->flags &= ~0xA;
            v = (f32 *)((u8 *)o->arr + 0x74);
            v[3] = arg2[0];
            v[7] = arg2[1];
            v[11] = arg2[2];
            for (j = 1; j < o->count; j++) {
                *(u32 *)((u8 *)o->arr + j * 0xB4) |= 6;
            }
        }
    }
}

void fn_800C77A8(u8 *arg0) {
    extern u8 lbl_801A8C74[];
    extern char lbl_80198EC0[];
    extern s32 lbl_801FEE7C;
    extern s32 lbl_801FEE80;
    extern char lbl_801FEE84[4];
    extern f32 lbl_80201300;
    extern f32 lbl_80201304;
    extern f32 lbl_80201308;
    extern f32 lbl_80201330;
    extern f32 lbl_80201398;
    extern f64 lbl_80201390;
    extern f64 pow(f32, f64);
    extern void fn_80013E00(void *, f32);
    extern void fn_800C81D8(void *, void *, s32 *);
    extern void fn_800C8034(void *, void *, s32 *);
    extern void fn_800C9110(s32);
    char *s = lbl_80198EC0;
    u32 *fl = (u32 *)(lbl_801A8C74 + 0x20);
    s32 pad[2];
    s32 cnt;
    s32 *idx;
    u8 *e;
    f32 *v;
    u32 *w;
    s32 i0, i1;
    s32 mode;
    if (*fl & 0x200) {
        fn_800C9110(*(s32 *)(arg0 + 4));
        *fl &= ~0x200;
        return;
    }
    if (*(f32 *)(lbl_801A8C74 + 0x14) > lbl_80201304) {
        *(s32 *)(arg0 + 0x14) = (s32)(lbl_80201390 * pow(*(f32 *)(lbl_801A8C74 + 0x14), (f64)lbl_801FEE7C) + (f64)*(s32 *)(arg0 + 0x14));
    }
    if (*(f32 *)(lbl_801A8C74 + 0x18) > lbl_80201304) {
        *(s32 *)(arg0 + 0x14) = (s32)-(lbl_80201390 * pow(*(f32 *)(lbl_801A8C74 + 0x18), (f64)lbl_801FEE80) - (f64)*(s32 *)(arg0 + 0x14));
    }
    if (*fl & 8) {
        *(s32 *)(arg0 + 8) -= 1;
    }
    if (*fl & 4) {
        *(s32 *)(arg0 + 8) += 1;
    }
    mode = *(s32 *)(arg0 + 8);
    switch (mode) {
    case 0:
        idx = (s32 *)(arg0 + 0xC);
        break;
    case 1:
        idx = (s32 *)(arg0 + 0x10);
        break;
    }
    if (mode < 2) {
        if (*fl & 1) {
            *idx -= 1;
        }
        if (*fl & 2) {
            *idx += 1;
        }
        if (*idx < 0) {
            *idx = 0;
        }
        *(s32 *)(arg0 + 0xC) = *(s32 *)(arg0 + 0xC) % *(s32 *)(*(u8 **)arg0 + 0x34);
        *(s32 *)(arg0 + 0x10) = *(s32 *)(arg0 + 0x10) % 4;
    }
    if (*(s32 *)(*(u8 **)arg0 + 0x34) != 0) {
        s32 sel;
        e = *(u8 **)(*(u8 **)arg0 + 0x38) + *(s32 *)(arg0 + 0xC) * 0xB4;
        sel = *(s32 *)(arg0 + 0x10);
        switch (sel) {
        case 0:
            v = (f32 *)(e + 4);
            break;
        case 1:
            v = (f32 *)(e + 0x14);
            break;
        default:
            v = (f32 *)(arg0 + 0x18);
            break;
        }
        mode = *(s32 *)(arg0 + 8);
        if (mode >= 2 && mode <= 5) {
            switch (sel) {
            case 0:
            case 1:
                if (*fl & 1) {
                    *(f32 *)((u8 *)v + mode * 4 - 8) -= lbl_80201398;
                }
                if (*fl & 2) {
                    *(f32 *)((u8 *)v + *(s32 *)(arg0 + 8) * 4 - 8) += lbl_80201398;
                }
                break;
            case 2:
                if (*fl & 1) {
                    *(f32 *)((u8 *)v + mode * 4 - 8) -= lbl_80201330;
                }
                if (*fl & 2) {
                    *(f32 *)((u8 *)v + *(s32 *)(arg0 + 8) * 4 - 8) += lbl_80201330;
                }
                i0 = ((s32)(lbl_80201300 * v[0]) + 2) >> 2;
                i1 = ((s32)(lbl_80201300 * v[1]) + 2) >> 2;
                {
                    extern f32 *lbl_801FF46C;
                    f32 *tbl = lbl_801FF46C;
                    f32 a = *(f32 *)((char *)tbl + ((i0 * 4) & 0xFFFC));
                    *(f32 *)(arg0 + 0x28) = a * *(f32 *)((char *)tbl + ((i1 * 4) & 0xFFFC));
                    *(f32 *)(arg0 + 0x2C) = *(f32 *)((char *)tbl + (((i0 + 0x1000) * 4) & 0xFFFC));
                    *(f32 *)(arg0 + 0x30) = a * *(f32 *)((char *)tbl + (((i1 + 0x1000) * 4) & 0xFFFC));
                }
                *(f32 *)(arg0 + 0x34) = v[3];
                *(f32 *)(e + 0x24) = *(f32 *)(arg0 + 0x28);
                *(f32 *)(e + 0x28) = *(f32 *)(arg0 + 0x2C);
                *(f32 *)(e + 0x2C) = *(f32 *)(arg0 + 0x30);
            case 3:
                if (*fl & 1) {
                    *(f32 *)((u8 *)v + *(s32 *)(arg0 + 8) * 4 - 8) -= lbl_80201330;
                }
                if (*fl & 2) {
                    *(f32 *)((u8 *)v + *(s32 *)(arg0 + 8) * 4 - 8) += lbl_80201330;
                }
                *(f32 *)(e + 0x34) = lbl_80201308 * *(f32 *)(arg0 + 0x18);
                *(f32 *)(e + 0x38) = lbl_80201308 * *(f32 *)(arg0 + 0x1C);
                *(f32 *)(e + 0x3C) = lbl_80201308 * *(f32 *)(arg0 + 0x20);
                *(f32 *)(e + 0x40) = lbl_80201308 * *(f32 *)(arg0 + 0x24);
                break;
            }
            if ((*fl & 2) || (*fl & 1)) {
                *(u32 *)e |= 0x1C0;
                *(u32 *)e &= ~2;
            } else {
                *(u32 *)e |= 2;
                *(u32 *)e &= ~0x1C0;
            }
        }
    }
    if (*fl & 0x100) {
        fn_80013E00(*(void **)arg0, lbl_80201304);
    }
    {
        extern s16 lbl_801AA1F8[];
        if (lbl_801AA1F8[0] != 0) {
            *(u32 *)*(u8 **)arg0 &= ~0x40;
        } else {
            *(u32 *)*(u8 **)arg0 |= 0x40;
        }
    }
    {
        extern void fn_80011750(void *);
        fn_80011750(*(void **)arg0);
    }
    if (*(s32 *)(*(u8 **)arg0 + 0x34) == 0) {
        fn_800087DC(0x28, *(s32 *)(arg0 + 0x14) + 0x24);
        fn_80008924(s + 0xA8C);
        return;
    }
    fn_800087DC(0x14, *(s32 *)(arg0 + 0x14) + (*(s32 *)(arg0 + 8) + 3) * 0xC);
    fn_80008924(lbl_801FEE84);
    fn_800087DC(0x28, *(s32 *)(arg0 + 0x14) + 0x24);
    fn_80008924(s + 0xA98, *(s32 *)(arg0 + 0xC));
    fn_80008924(s + 0xAA8, s + *(s32 *)(arg0 + 0x10) * 0xC + 0xA5C);
    fn_80008924(s + 0xAB8, v[0], *(f32 *)(arg0 + 0x28), *(f32 *)(e + 0x34));
    fn_80008924(s + 0xAC8, v[1], *(f32 *)(arg0 + 0x2C), *(f32 *)(e + 0x38));
    fn_80008924(s + 0xAD8, v[2], *(f32 *)(arg0 + 0x2C), *(f32 *)(e + 0x3C));
    fn_80008924(s + 0xAE8, v[3], *(f32 *)(arg0 + 0x30), *(f32 *)(e + 0x40));
    w = *(u32 **)(e + 0xA8);
    cnt = 6;
    fn_80008924(s + 0xAF8);
    cnt += 1;
    fn_80008924(s + 0xB04, *(s32 *)(e + 0xA4));
    cnt += 1;
    fn_80008924(s + 0xB10, *(s32 *)(e + 0xA8));
    cnt += 1;
    fn_80008924(s + 0xB1C, *(s32 *)(e + 0xAC));
    cnt += 1;
    fn_80008924(s + 0xB28, *(s32 *)(e + 0xB0));
    cnt += 1;
    if (w != 0) {
        fn_80008924(s + 0xB34, w);
        cnt += 1;
        fn_80008924(s + 0xB44, w[2]);
        cnt += 1;
        fn_80008924(s + 0xB54, w[3]);
        cnt += 1;
        fn_80008924(s + 0xB64, w[4]);
        fn_80008924(s + 0xB74, cnt++, *(f32 *)((u8 *)w + 0x1C), *(f32 *)((u8 *)w + 0x20), *(f32 *)((u8 *)w + 0x24));
        fn_80008924(s + 0xB90, cnt++, *(f32 *)((u8 *)w + 0x2C), *(f32 *)((u8 *)w + 0x30), *(f32 *)((u8 *)w + 0x34));
        fn_80008924(s + 0xBAC, cnt++, *(f32 *)((u8 *)w + 0x38), *(f32 *)((u8 *)w + 0x3C), *(f32 *)((u8 *)w + 0x40));
        cnt += 1;
        fn_80008924(s + 0xBC8, w[0x7C / 4]);
        cnt += 1;
        if (w[0x7C / 4] != 0) {
            fn_80008924(s + 0xBD8);
            fn_800C81D8((void *)w[0x7C / 4], arg0 + 8, &cnt);
        }
    }
    w = *(u32 **)(e + 0xB0);
    while (w != 0) {
        fn_80008924(s + 0xBE4);
        cnt += 1;
        fn_80008924(s + 0xBF4, w[1]);
        cnt += 1;
        fn_80008924(s + 0xC00, w[2]);
        cnt += 1;
        fn_80008924(s + 0xC0C, w[3]);
        cnt += 1;
        fn_80008924(s + 0xC18, w[4]);
        cnt += 1;
        fn_80008924(s + 0xC24, w[5]);
        cnt += 1;
        if (w[2] != 0) {
            fn_80008924(s + 0xC30);
            fn_800C8034((void *)w[2], arg0 + 8, &cnt);
        }
        w = (u32 *)w[1];
    }
}

void fn_800C8034(u32 *p, s32 arg1, s32 *arg2) {
    extern char lbl_80198EC0[];
    extern void fn_800C81D8(void *, s32, s32 *);
    extern void fn_800C83AC(void *, s32, s32 *);
    extern void fn_800C84A0(void *, s32, s32 *);
    char *s = lbl_80198EC0;
    fn_80008924(s + 0xC3C);
    *arg2 += 1;
    fn_80008924(s + 0xC4C, p[1]);
    *arg2 += 1;
    fn_80008924(s + 0xC60, p[2]);
    *arg2 += 1;
    fn_80008924(s + 0xC74, p[3]);
    *arg2 += 1;
    fn_80008924(s + 0xC88, p[4]);
    *arg2 += 1;
    fn_80008924(s + 0xC9C, p[5]);
    *arg2 += 1;
    fn_80008924(s + 0xCB0, p[6]);
    *arg2 += 1;
    fn_80008924(s + 0xCC4, p[7]);
    *arg2 += 1;
    if (p[2] != 0) {
        fn_80008924(s + 0xCD8);
        fn_800C83AC((void *)p[2], arg1, arg2);
    }
    if (p[5] != 0) {
        fn_80008924(s + 0xCD8);
        fn_800C81D8((void *)p[5], arg1, arg2);
    }
    if (p[3] != 0) {
        fn_80008924(s + 0xCD8);
        fn_800C84A0((void *)p[3], arg1, arg2);
    }
}

void fn_800C81D8(void *a, s32 arg1, s32 *arg2) {
    extern f32 lbl_80201350;
    extern u8 lbl_801A8C74[];
    extern char lbl_80198EC0[];
    u8 *arg0 = a;
    char *s = lbl_80198EC0;
    f32 *p;
    s32 d = *(s32 *)arg1 - *arg2;
    switch (d) {
    case 2:
        p = (f32 *)(arg0 + 4);
        break;
    case 3:
        p = (f32 *)(arg0 + 8);
        break;
    case 4:
        p = (f32 *)(arg0 + 0xC);
        break;
    case 5:
        p = (f32 *)(arg0 + 0x10);
        break;
    }
    switch (d) {
    case 2:
    case 3:
    case 4:
    case 5:
        *p += *(f32 *)(lbl_801A8C74 + 4);
        if (*(u32 *)(lbl_801A8C74 + 0x20) & 2) {
            *p += lbl_80201350;
        }
        if (*(u32 *)(lbl_801A8C74 + 0x20) & 1) {
            *p -= lbl_80201350;
        }
        break;
    }
    fn_80008924(s + 0xCE4);
    *arg2 += 1;
    fn_80008924(s + 0xCF4, *(s32 *)arg0);
    *arg2 += 1;
    fn_80008924(s + 0xD0C, *(f32 *)(arg0 + 4));
    *arg2 += 1;
    fn_80008924(s + 0xD24, *(f32 *)(arg0 + 8));
    *arg2 += 1;
    fn_80008924(s + 0xD3C, *(f32 *)(arg0 + 0xC));
    *arg2 += 1;
    fn_80008924(s + 0xD54, *(f32 *)(arg0 + 0x10));
    *arg2 += 1;
    fn_80008924(s + 0xD6C, *(s32 *)(arg0 + 0x14));
    *arg2 += 1;
    fn_80008924(s + 0xD84, *(s32 *)(arg0 + 0x18));
    *arg2 += 1;
}

extern char lbl_80198EC0[];
extern void fn_800C81D8(void *, s32, s32 *);
void fn_800C83AC(u32 *p, s32 arg1, s32 *arg2) {
    char *s = lbl_80198EC0;
    while (p != NULL) {
        fn_80008924(s + 0x10A8);
        (*arg2)++;
        fn_80008924(s + 0x10B8, p[2]);
        (*arg2)++;
        fn_80008924(s + 0x10CC, p[3]);
        (*arg2)++;
        fn_80008924(s + 0x10E0, p[0x19]);
        (*arg2)++;
        if (p[0x19] != 0) {
            fn_80008924(s + 0x10F4);
            fn_800C81D8((void *)p[0x19], arg1, arg2);
        }
        p = (u32 *)p[2];
    }
}

void fn_800C84A0(u8 *arg0, s32 *arg1, s32 *arg2) {
    extern f32 lbl_80201350;
    extern f32 lbl_80201354;
    extern u8 lbl_801A8C74[];
    extern void fn_800C8668(void *);
    char *s = lbl_80198EC0;
    switch (*arg1 - *arg2) {
    case 1:
        fn_800C8668(arg0);
        break;
    case 2:
        fn_800C8668(arg0 + 4);
        break;
    case 3:
        fn_800C8668(arg0 + 8);
        break;
    case 4:
        if (*(u32 *)(lbl_801A8C74 + 0x20) & 2) {
            *(f32 *)(arg0 + 0xC) += lbl_80201354;
        }
        if (*(u32 *)(lbl_801A8C74 + 0x20) & 1) {
            *(f32 *)(arg0 + 0xC) -= lbl_80201354;
        }
        break;
    case 5:
        if (*(u32 *)(lbl_801A8C74 + 0x20) & 2) {
            *(f32 *)(arg0 + 0x10) += lbl_80201350;
        }
        if (*(u32 *)(lbl_801A8C74 + 0x20) & 1) {
            *(f32 *)(arg0 + 0x10) -= lbl_80201350;
        }
        break;
    }
    fn_80008924(s + 0x1100);
    *arg2 += 1;
    fn_80008924(s + 0x1114, *(s32 *)arg0);
    *arg2 += 1;
    fn_80008924(s + 0x112C, *(s32 *)(arg0 + 4));
    *arg2 += 1;
    fn_80008924(s + 0x1144, *(s32 *)(arg0 + 8));
    *arg2 += 1;
    fn_80008924(s + 0x115C, *(f32 *)(arg0 + 0xC));
    *arg2 += 1;
    fn_80008924(s + 0x1174, *(f32 *)(arg0 + 0x10));
    *arg2 += 1;
}

void fn_800C8668(u8 *arg0) {
    extern f32 lbl_8020139C;
    extern f32 lbl_802013A0;
    f32 *p;

    p = &((f32 *)lbl_801A8C74)[1];
    if (((f32 *)lbl_801A8C74)[1] > lbl_8020139C) {
        arg0[0]++;
    }
    if (*p < lbl_802013A0) {
        arg0[0]--;
    }
    p = &((f32 *)lbl_801A8C74)[2];
    if (((f32 *)lbl_801A8C74)[2] > lbl_8020139C) {
        arg0[1]++;
    }
    if (*p < lbl_802013A0) {
        arg0[1]--;
    }
    p = &((f32 *)lbl_801A8C74)[3];
    if (((f32 *)lbl_801A8C74)[3] > lbl_8020139C) {
        arg0[2]++;
    }
    if (*p < lbl_802013A0) {
        arg0[2]--;
    }
    p = &((f32 *)lbl_801A8C74)[4];
    if (((f32 *)lbl_801A8C74)[4] > lbl_8020139C) {
        arg0[3]++;
    }
    if (*p < lbl_802013A0) {
        arg0[3]--;
    }
    if (((s32 *)lbl_801A8C74)[8] & 2) {
        *(s32 *)arg0 = -1;
    }
    if (((s32 *)lbl_801A8C74)[8] & 1) {
        *(s32 *)arg0 = 0;
    }
}

void fn_800C87AC(void *arg0, s32 arg1) {
    M2C_UNK GXSetBlendMode(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK GXSetZMode(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK HSD_StateInvalidate(M2C_UNK);
    M2C_UNK HSD_JObjDispAll(s32, M2C_UNK, s32, M2C_UNK);
    s32 fn_80163504(s32);
    s32 temp_r31;

    GXSetZMode(1, 1, 1);
    GXSetBlendMode(1, 4, 1, 0);
    temp_r31 = M2C_FIELD(arg0, s32 *, 0x28);
    HSD_JObjDispAll(temp_r31, 0, fn_80163504(arg1), 0);
    HSD_StateInvalidate(-1);
}

extern s32 fn_800C8FB4(s32, void *, void *, void *, void *);
extern char lbl_8019A04C[];
extern char lbl_8019A060[];
extern char lbl_8019A078[];
extern char lbl_80199908[];
extern char lbl_801FEE6C[4];
extern void fn_800C89D4(void);
extern void fn_800C89D8(void);
extern void fn_800C89DC(s32);
void fn_800C882C(s32 *arg0) {
    fn_80010494(*arg0);
    fn_800077F8(lbl_801A8760, (s32)arg0);
}

void fn_800C886C(char *arg0) {
    fn_800087DC(0x28, 0x24);
    fn_80008924(lbl_8019A04C, arg0 + 0x258);
    fn_80008924(lbl_801FEE6C);
    fn_80008924(lbl_801FEE6C);
    fn_80008924(lbl_80199908);
    if (*(u32 *)(lbl_801A8C74 + 0x20) & 0x100) {
        *(s32 *)(arg0 + 0x250) = 0;
        fn_800C8914(arg0);
    } else if (*(u32 *)(lbl_801A8C74 + 0x20) & 0x200) {
        *(s32 *)(arg0 + 0x250) = 0;
    }
}

int fn_800C8914(char *arg0) {
    s32 r;
    s32 *p;
    r = fn_8001A3C4((s32)(arg0 + 0x258), 0);
    if (r != 0) {
        p = (s32 *)fn_80007870(lbl_801A8760, 0x2C);
        memset(p, 0, 0x2C);
        p[0] = r;
        p[1] = GObj_Create(0xA, 0xE, 0);
        GObj_SetupGXLink(p[1], fn_800C89D8, 0xC, 0);
        p[2] = fn_800C8FB4(2, arg0 + 0x258, p, fn_800C89D4, fn_800C89DC);
    }
}

void fn_800C89D4(void) {

}

void fn_800C89D8(void) {

}

void fn_800C89DC(s32 arg0) {
    extern char lbl_801A8760[];
    void fn_800077F8(void *, s32);
    fn_800077F8(lbl_801A8760, arg0);
}

void fn_800C8A08(char *arg0) {
    fn_800087DC(0x1E, 0x24);
    fn_80008924(lbl_8019A060, arg0 + 0x258);
    fn_80008924(lbl_8019A078);
    if (*(u32 *)(lbl_801A8C74 + 0x20) & 0x200) {
        *(s32 *)(arg0 + 0x250) = 0;
    } else if (*(u32 *)(lbl_801A8C74 + 0x20) & 0x100) {
        *(s32 *)(arg0 + 0x250) = 0;
    }
}

extern void psInitDataBank(u16, void *, s32, s32, s32);
void fn_800C8A90(void) {
    s32 i;
    char *s = lbl_80198EC0;
    u8 *o;
    s32 *v;
    o = fn_8000F478((s32)(s + 0x12DC), 4);
    if (o == 0) v = 0; else v = *(s32 **)(o + 0x34);
    psInitDataBank(((u16 *)v[0])[1], (void *)v[0], v[1], v[2], 0);
    o = fn_8000F478((s32)(s + 0x12EC), 4);
    if (o == 0) v = 0; else v = *(s32 **)(o + 0x34);
    psInitDataBank(((u16 *)v[0])[1], (void *)v[0], v[1], v[2], 0);
    i = 0;
    do {
        o = fn_8000F478((s32)(s + i * 0x10 + 0x11CC), 4);
        if (o == 0) v = 0; else v = *(s32 **)(o + 0x34);
        if (v) {
            psInitDataBank(((u16 *)v[0])[1], (void *)v[0], v[1], v[2], 0);
        }
        i++;
    } while (i < 0x10);
}

void fn_800C8B94(void) {
    extern char fn_800C8E1C[], fn_800C8C20[], fn_800C8E44[], lbl_8019A70C[], lbl_801A8760[];
    void *fn_80007870(void *, s32);
    void fn_800C8FB4(s32, void *, void *, void *, void *);
    void GObj_SetupGXLink(s32, void *, s32, s32);
    void *p;
    s32 h = GObj_Create(0x13, 0x10, 0);
    GObj_SetupGXLink(h, fn_800C8E1C, 0xD, 0);
    p = fn_80007870(lbl_801A8760, 0x18);
    memset(p, 0, 0x18);
    fn_800C8FB4(0, lbl_8019A70C, p, fn_800C8C20, fn_800C8E44);
}

extern void fn_80165BC8(s32, s32, s32);
extern char lbl_801FEE84[4];
void fn_800C8C20(s32 *arg0) {
    extern u8 lbl_801A8C74[];
    s32 *p;
    u32 *flags = (u32 *)(lbl_801A8C74 + 0x20);
    char *s = lbl_80198EC0;

    if (*flags & 8) {
        arg0[2]--;
    }
    if (*flags & 4) {
        arg0[2]++;
    }
    if (arg0[2] < 0) {
        arg0[2] = 2;
    }
    if (arg0[2] > 2) {
        arg0[2] = 0;
    }
    switch (arg0[2]) {
    case 0:
        p = &arg0[3];
        break;
    case 1:
        p = &arg0[4];
        break;
    case 2:
        p = &arg0[5];
        break;
    }
    if (*flags & 1) {
        *p -= 1;
    }
    if (*flags & 2) {
        *p += 1;
    }
    if (*p < 0) {
        *p = 0;
    }
    fn_800087DC(0x14, (arg0[2] + 3) * 0xC);
    fn_80008924(lbl_801FEE84);
    fn_800087DC(0x28, 0x24);
    fn_80008924(s + 0x185C, arg0[3]);
    fn_80008924(s + 0x1868, arg0[4]);
    fn_80008924(s + 0x1874, arg0[5]);
    fn_80008924(lbl_801FEE6C);
    fn_80008924(s + 0x1880);
    fn_80008924(s + 0x18A8);
    if (*flags & 0x100) {
        fn_8016BC70(arg0[3], arg0[4], arg0[5]);
    }
    if (*flags & 0x200) {
        fn_80165BC8(arg0[3], arg0[4], arg0[5]);
    }
    if (*flags & 0x40) {
        fn_8016A2A4();
    }
    if (*flags & 0x20) {
        fn_80165D98();
    }
}

void fn_800C8E1C(void) {
    M2C_UNK psDispParticles(M2C_UNK);
    psDispParticles(0xFFFF);
}

void fn_800C8E44(s32 arg0) {
    extern char lbl_801A8760[];
    void fn_800077F8(void *, s32);
    fn_800077F8(lbl_801A8760, arg0);
}

void fn_800C8E70(void) {
    extern char fn_800C91A4[], fn_800C8F24[], lbl_801A8760[];
    extern s32 lbl_801FF820;
    s32 fn_80007DC4(s32, s32);
    void HSD_GObj_SetupProc(s32, void *, s32);
    void GObj_InitUserData(s32, s32, void *, void *);
    void *fn_80007870(void *, s32);
    s32 h;
    s32 *p;
    lbl_801FF820 = fn_80007DC4(0x20, 0x44);
    h = GObj_Create(0xB, 0xA, 0);
    HSD_GObj_SetupProc(h, fn_800C91A4, 0);
    p = fn_80007870(lbl_801A8760, 0x18);
    GObj_InitUserData(h, 5, fn_800C8F24, p);
    p[0] = 0x80;
    p[1] = 1;
    p[2] = (s32)(p + 1);
    p[3] = (s32)(p + 1);
    p[5] = 0;
    p[4] = 0;
}

void fn_800C8F24(char *arg0) {
    extern char lbl_801A8760[];
    extern s32 lbl_801FF820;
    char *n = *(char **)(arg0 + 0xC);
    char *b;
    char *a;
    char *e;
    while ((e = *(char **)n) != (char *)1) {
        a = *(char **)(e + 8);
        b = *(char **)(e + 0xC);
        *(char **)(a + 8) = b;
        *(char **)(b + 4) = a;
        if (*(void **)(e + 0x40) != NULL) {
            (*(void (**)(s32))(e + 0x40))(*(s32 *)(e + 0x38));
        }
        n = *(char **)(n + 8);
    }
    fn_800077F8(lbl_801A8760, lbl_801FF820);
    fn_800077F8(lbl_801A8760, (s32)arg0);
}

s32 fn_800C8FB4(s32 arg0, void *arg1v, void *arg2v, void *arg3v, void *arg4v) {
    extern s32 **lbl_801FF820;
    extern char lbl_801FEE88;
    extern char *fn_80163148(s32, s32);
    extern void strcpy(void *, const char *);
    extern s32 strcmp(const char *, void *);
    extern void sprintf(void *, void *, s32, s32, s32, ...);
    char *node;
    char *arg1 = arg1v;
    s32 *cnt;
    s32 n;
    char *t;
    s32 *f;
    s32 *e;
    s32 pad[2];
    if ((u32)strlen(arg1) >= 0x20) {
        return 0;
    }
    t = fn_80163148(0xB, 0xA);
    if (t == NULL) {
        return 0;
    }
    cnt = *(s32 **)(t + 0x2C);
    f = *lbl_801FF820;
    if (f == NULL) {
        node = NULL;
    } else {
        node = (char *)(f + 1);
        *lbl_801FF820 = (s32 *)*f;
    }
    if (node == NULL) {
        return 0;
    }
    memset(node, 0, 0x44);
    *(s32 *)node = arg0;
    strcpy(node + 0x10, arg1);
    *(void **)(node + 0x38) = arg2v;
    *(void **)(node + 0x3C) = arg3v;
    n = 0;
    *(void **)(node + 0x40) = arg4v;
    *(char **)(cnt[3] + 4) = node + 4;
    *(char **)(node + 4) = node;
    *(s32 **)(node + 8) = cnt + 1;
    *(s32 *)(node + 0xC) = cnt[3];
    cnt[3] = (s32)(node + 4);
    cnt[4] = cnt[4] + 1;
    cnt = (s32 *)cnt[3];
    while ((e = (s32 *)*cnt) != (s32 *)1) {
        if (strcmp(arg1, (char *)e + 0x10) == 0) {
            n++;
        }
        cnt = (s32 *)cnt[2];
    }
    if (n > 1) {
        sprintf(node + 0x30, &lbl_801FEE88, 0x28, n, 0x29);
    }
    return (s32)node;
}

extern char *fn_80163148(s32, s32);
extern s32 **lbl_801FF820;
void fn_800C9110(char *arg0) {
    char *t = fn_80163148(0xB, 0xA);
    if (t != NULL) {
        s32 *cnt = *(s32 **)(t + 0x2C);
        unlink_node_85D0((void **)(arg0 + 8));
        if (*(void (**)(s32))(arg0 + 0x40) != NULL) {
            (*(void (**)(s32))(arg0 + 0x40))(*(s32 *)(arg0 + 0x38));
        }
        fl_push(lbl_801FF820, (s32 *)arg0);
        cnt[4]--;
    }
}

void fn_800C91A4(C91List *l) {
    C91Node *n;
    C91Item *it;
    s32 i;
    s32 pad[2];
    l = ((C91Arg *)l)->list;
    if (l->count != 0) {
        if (((C91Glob *)lbl_801A8C74)->unk24 & 0x400) {
            if (((C91Glob *)lbl_801A8C74)->unk20 & 8) {
                i = 0;
                for (n = l->head; (u32)n->item != 1; n = n->next) {
                    if (n->item->flags & 1) l->cur = i;
                    i++;
                }
            } else {
                if (((C91Glob *)lbl_801A8C74)->unk20 & 1) l->cur--;
                if (((C91Glob *)lbl_801A8C74)->unk20 & 2) l->cur++;
                if (l->cur < 0) l->cur = l->count - 1;
                if (l->cur >= l->count) l->cur = 0;
            }
        }
        i = 0;
        for (n = l->head; (u32)n->item != 1; n = n->next) {
            if (n->item->flags & 2) {
                n->item->flags &= ~2;
                l->cur = i;
            }
            i++;
        }
        n = l->head;
        for (i = 0; i < l->cur; i++) n = n->next;
        it = n->item;
        fn_800087DC(0x14, 0xC);
        fn_80008924(lbl_8019A830, (char *)it + 0x10, (char *)it + 0x30);
        if (!(((C91Glob *)lbl_801A8C74)->unk24 & 0x400)) {
            it->unk3C(it->unk38);
        }
    }
}
