/* 0x800E9068-0x800EBEF4. Original file name, from an assert; boundaries from constant pools. */
#include "common.h"

extern void DCStoreRange(void *, s32);
extern void *memcpy(void *, const void *, unsigned long);
extern void *memcpy(void *, const void *, u32);

static inline void cp8003F018(u32 n, void *src, void *dst) {
    memcpy(dst, src, n);
}

/* Read thread, its stack and its two message queues with their buffers. */
static u8 lbl_801CA390[0x310];
static u8 lbl_801CA6A0[0x2000];
static char lbl_801CC6A0[0x20];
static void *lbl_801CC6C0[0x10];
static char lbl_801CC700[0x20];
static void *lbl_801CC720[0x10];
s32 fn_800EB5F4(u8 *arg0, s32 arg1);
void fn_8017795C(void *, s32 *, s32);
void fn_80177E5C(void *, s32 *, s32, s32);
void fn_80177E80(void *, s32 *, s32, s32, s32);
typedef struct Slot800E9174 { s32 *unk0; s32 unk4; s32 unk8; u16 unkC; } Slot800E9174;
typedef struct { u32 a; u32 pos; s32 state; u32 pad; } Ent800EA;
typedef struct {
    u8 pad0[0x1C]; u32 unk1C;
    u8 pad1[0xF0-0x20]; Ent800EA *unkF0; u8 pad2[0xFC-0xF4]; void (*unkFC)(void *, u32, s32);
    u8 pad3[0x118-0x100]; u32 unk118;
    u8 pad4[0x12C-0x11C]; u32 unk12C;
    u8 pad5[0x138-0x130]; s32 unk138; s32 unk13C; s32 unk140; s32 unk144;
    u8 pad6[0x15C-0x148]; u16 unk15C;
    u8 pad7[0x162-0x15E]; u16 unk162; u16 unk164;
} Obj800EA;
typedef struct {
    u8 pad0[0x1C];
    u32 unk1C;
    u8 pad20[4];
    u32 unk24;
    u8 pad28[0x138 - 0x28];
    s64 unk138;
    s64 unk140;
    s64 unk148;
    u8 pad150[0x162 - 0x150];
    u16 unk162;
    u16 unk164;
} Unk800EAA88;
typedef struct FnObj800E9E00 {
    u8 pad0[0x1C]; u32 unk1C;
    u8 pad20[0xF0 - 0x20]; Ent800EA *unkF0;
    u8 padF4[0x12C - 0xF4]; u32 unk12C;
    u8 pad130[0x138 - 0x130]; s64 unk138; s64 unk140; s64 unk148;
    u8 pad150[0x162 - 0x150]; u16 unk162; u16 unk164;
} FnObj800E9E00;
extern s32 lbl_801FF8B4;
typedef struct Unk911F8 { struct Unk911F8 *prev; struct Unk911F8 *next; s32 a; u32 flags; s32 (*cb)(void); } Unk911F8;
extern f32 lbl_80201578;
extern f32 lbl_8020157C;
s64 OSGetTime();
int OSDisableInterrupts();
int OSRestoreInterrupts();

static inline void *q_pop(void **head) {
    void **n;
    int en = OSDisableInterrupts();
    n = *head;
    if (n != NULL) {
        *head = *n;
        *n = NULL;
    }
    OSRestoreInterrupts(en);
    return n;
}

static inline void q_push(void **head, void **n) {
    void **p;
    int en = OSDisableInterrupts();
    p = *head;
    if (p != NULL) {
        while (*p != NULL) p = *p;
        *n = NULL;
        *p = n;
    } else {
        *n = NULL;
        *head = n;
    }
    OSRestoreInterrupts(en);
}

typedef struct RingEnt {
    u8 pad0[4];
    u32 unk4;
    u8 pad8[4];
    u32 unkC;
} RingEnt;
typedef struct RingBuf {
    u8 pad0[0xF8];
    RingEnt *ents;
    u8 padFC[8];
    u32 unk104;
    u32 unk108;
    u32 unk10C;
    u32 unk110;
    u8 pad114[0x1C];
    u32 unk130;
    u8 pad134[0x2A];
    u16 unk15E;
    u16 unk160;
    u16 unk162;
    u16 unk164;
} RingBuf;
typedef struct RingOut {
    u8 pad0[4];
    u32 unk4;
    s32 unk8;
} RingOut;
extern void strcpy(void *, u32 *);
extern char lbl_801A8760[];
extern int fn_80007870();
void *memset(void *, int, unsigned long);
void fn_800077F8();
int fn_80007870();
extern void DVDClose(void *, s32);
extern void fn_800077F8(void *, s32);
void *memcpy(void *, const void *, unsigned long);
void *memcpy(void *, const void *, unsigned long);
extern void *memset(void *, int, u32);

#define memcpy(d, s, n) cp8003F018(n, s, d)

#undef memcpy

extern void strcpy(void *, u32 *);
extern s32 fn_800911F8(s32 arg0, Unk911F8 *arg1, u32 arg2, s32 (*arg3)(void));
extern void OSPanic(char *, int, char *, ...);
extern void *memset(void *, int, unsigned long);
s32 fn_800EACF0(void);

#pragma push
#pragma inline_depth(1000)
#pragma opt_strength_reduction on
#pragma auto_inline on
s32 fn_800E9068(u8 *a, u8 *b, u32 n) {
    extern int OSDisableInterrupts(void);
    extern void OSRestoreInterrupts(int);
    s32 ret;
    u32 i;
    u8 **e;
    u32 cnt;
    int lvl;
    lvl = OSDisableInterrupts();
    cnt = *(u32 *)(a + 0x12C);
    e = (u8 **)(b + 8);
    ret = -1;
    for (i = 2; i < cnt; i++, e++) {
        u8 *p = *e;
        u16 *q = (u16 *)(p + 0xC);
        u16 x = *(u16 *)(a + 0x15C);
        u16 y = *q;
        if (x == y) {
            if (n > *(u32 *)(p + 4)) {
                *q = *(u16 *)(a + 0x15A);
                *(u32 *)(*e + 8) = 0;
            }
        } else if ((s32)(y - x) != 1) {
            *q = *(u16 *)(a + 0x15A);
            *(u32 *)(*e + 8) = 0;
        }
    }
    e = (u8 **)(b + 8);
    for (i = 2; i < cnt; e++, i++) {
        if (*(u32 *)(*e + 8) == 0) {
            ret = i;
            break;
        }
    }
    OSRestoreInterrupts(lvl);
    return ret;
}
#pragma pop

typedef struct R9328Ent { u8 *a; u8 *b; u32 c; u32 d; } R9328Ent;
typedef struct R9328 {
    u8 pad0[0x18];
    u32 m18;
    u8 pad1C[0x3C - 0x1C];
    u8 m3C;
    u8 pad3D[0x6C - 0x3D];
    u32 m6C;
    u8 pad70[0xAC - 0x70];
    struct { u8 *p; u8 pad[0x14]; } ent[1];
    u8 padB4[0xF8 - 0xC4];
    R9328Ent *mF8;
    u8 padFC[4];
    s32 *m100;
    u8 *m104;
    u8 *m108;
    u8 *m10C;
    u8 *m110;
    u32 m114;
    u8 pad118[8];
    u32 m120;
    u8 pad124[4];
    u32 m128;
    u8 pad12C[4];
    u32 m130;
    u8 pad134[0x15E - 0x134];
    u16 m15E;
} R9328;

static inline s32 fn_800E9328_room(R9328 *arg0, u32 need) {
    u8 *a = arg0->m108;
    if ((a < arg0->m10C && (u32)(arg0->m10C - a) > need) ||
        (a > arg0->m10C && (u32)((arg0->m110 + (arg0->m10C - arg0->m104)) - a) > need)) {
        return 1;
    }
    return 0;
}

void fn_800E9174(u8 *arg0, u16 arg1, s32 arg2) {
    s32 sp14;
    Slot800E9174 **list;
    Slot800E9174 *s;
    s32 *p;
    s32 *data;
    s32 base;
    s32 idx;

    fn_800EB5F4(*(u8 **)(arg0 + 0x100), arg2);
    p = *(s32 **)(arg0 + 0x100);
    list = *(Slot800E9174 ***)(arg0 + 0xF4);
    base = *p;
    data = p + 1;
    while ((idx = fn_800E9068(arg0, (u8 *)list, *(u32 *)(arg0 + 0x118))) < 0) {
        OSReceiveMessage(lbl_801CC700, &sp14, 1);
    }
    switch (arg1) {
    case 0x10:
        s = list[idx];
        list[idx] = list[0];
        list[0] = list[1];
        list[1] = s;
        s->unk8 = 0;
        fn_8017795C(arg0 + 0xA0, data, (s32)s->unk0);
        s->unk4 = base + *(s32 *)(arg0 + 0x114);
        s->unkC = *(u16 *)(arg0 + 0x15A);
        s->unk8 = 1;
        break;
    case 0x20:
        s = list[idx];
        list[idx] = list[0];
        list[0] = list[1];
        list[1] = s;
        s->unk8 = 0;
        fn_80177E5C(arg0 + 0xA0, data, (s32)s->unk0, (s32)list[0]->unk0);
        s->unk4 = base + *(s32 *)(arg0 + 0x114);
        s->unkC = *(u16 *)(arg0 + 0x15A);
        s->unk8 = 1;
        break;
    case 0x30:
        s = list[idx];
        s->unk8 = 0;
        fn_80177E80(arg0 + 0xA0, data, (s32)s->unk0, (s32)list[0]->unk0, (s32)list[1]->unk0);
        s->unk4 = base + *(s32 *)(arg0 + 0x114);
        s->unkC = *(u16 *)(arg0 + 0x15A);
        s->unk8 = 1;
        break;
    }
    *(s32 *)(arg0 + 0x124) += 1;
}

void fn_800E9328(R9328 *arg0, u16 arg1, s32 arg2) {
    s32 sp1C;
    s32 *p = arg0->m100;
    s32 base;
    s32 *data;
    s32 size;
    u32 need;
    u8 *cur;
    R9328Ent *e;
    s32 rem;

    fn_800EB5F4((u8 *)p, arg2);
    p = arg0->m100;
    data = p + 1;
    base = *p;
    size = base * 4;
    need = size + 0x3C0;
    while (fn_800E9328_room(arg0, need) == 0) {
        OSReceiveMessage(lbl_801CC700, &sp1C, 1);
    }
    fn_80178410(data, arg0->m108, arg0->m3C, arg1, base, (u8 *)arg0 + 0xC0);
    cur = arg0->ent[arg0->m3C].p;
    if (arg0->m128 + 1 == arg0->m6C && arg0->m120 + 1 >= arg0->m18) {
        rem = 0x3C0 - ((cur - arg0->m104) % 0x3C0);
        if (rem != 0x3C0) {
            s32 i;
            for (i = 0; i < rem; i++) {
                *cur++ = 0;
            }
        }
        if (cur >= arg0->m110) {
            cur = arg0->m104;
        }
    }
    e = (R9328Ent *)((u8 *)arg0->mF8 + arg0->m15E * 0x10);
    e->a = arg0->m108 - 0x3C0;
    if (e->a < arg0->m104) {
        e->a = e->a + (arg0->m110 - arg0->m104);
    }
    e->b = cur - 0x3C0;
    if (e->b < arg0->m104) {
        e->b = e->b + (arg0->m110 - arg0->m104);
    }
    e->c = size;
    e->d = arg0->m128 + arg0->m114;
    arg0->m15E += 1;
    if (arg0->m15E >= arg0->m130) {
        arg0->m15E = 0;
    }
    arg0->m108 = cur;
    arg0->m128 += 1;
}

void fn_800E959C(void) {
    extern u8 *lbl_801FF8B8;
    extern u8 lbl_801CA390[];
    void OSSendMessage();
    void OSReceiveMessage();
    void fn_800EB5F4();
    void fn_800E9174();
    void fn_800E9328();
    u8 *b = lbl_801CA390;
    u8 *p = lbl_801FF8B8;
    s32 sp;
    OSSendMessage(b + 0x2310, 5, 1);
    for (;;) {
        OSReceiveMessage(b + 0x2310, &sp, 1);
        switch (sp) {
        case 4: {
            u16 t = *(u16 *)(p + 0x15A);
            *(u16 *)(p + 0x15A) = t + 1;
            fn_800EB5F4(p, 0x44, t);
            *(s32 *)(p + 0x114) = 0;
            *(u32 *)(p + 0x120) = 0;
            *(u32 *)(p + 0x124) = 0;
            *(u32 *)(p + 0x128) = 0;
        }
        case 5:
            fn_800EB5F4(p + 0x60, 0x14);
        case 6:
            break;
        default:
            continue;
        }
        fn_800EB5F4(p + 0x80, 8);
        switch (*(u16 *)(p + 0x80)) {
        case 1:
            fn_800E9174(p, *(u16 *)(p + 0x82), *(s32 *)(p + 0x84));
            break;
        case 0:
            fn_800E9328(p, *(u16 *)(p + 0x82), *(s32 *)(p + 0x84));
            break;
        }
        if (*(u32 *)(p + 0x124) == *(u32 *)(p + 0x68) && *(u32 *)(p + 0x128) == *(u32 *)(p + 0x6C)) {
            *(s32 *)(p + 0x114) += *(u32 *)(p + 0x68);
            *(u32 *)(p + 0x120) += 1;
            *(u32 *)(p + 0x124) = 0;
            *(u32 *)(p + 0x128) = 0;
            if (*(u32 *)(p + 0x120) < *(u32 *)(p + 0x18)) {
                OSSendMessage(b + 0x2310, 5, 1);
            } else {
                OSSendMessage(b + 0x2310, 4, 1);
            }
        } else {
            OSSendMessage(b + 0x2310, 6, 1);
        }
    }
}

void fn_800E9718(void) {
    extern char lbl_801CC700[];
    void OSSendMessage(char *, s32, s32);
    OSSendMessage(lbl_801CC700, 1, 0);
}

s32 fn_800E9748() {
    extern char lbl_801A8760[];
    extern char lbl_801CC6A0[];
    extern char lbl_801CC700[];
    extern u8 *lbl_801FF8B8;
    void OSCancelThread();
    void fn_800077F8(void *, s32);
    s32 OSReceiveMessage(void *, void *, s32);
    s32 sp, pad;
    if (lbl_801FF8B8 == 0) {
        return 0;
    }
    OSCancelThread();
    fn_800077F8(lbl_801A8760, *(s32 *)(lbl_801FF8B8 + 0xF0));
    while (OSReceiveMessage(lbl_801CC6A0, &sp, 0) != 0) {}
    while (OSReceiveMessage(lbl_801CC700, &sp, 0) != 0) {}
    return 1;
}

u8 *fn_800E97DC(u8 *p, u32 n) {
    extern char lbl_801A8760[];
    extern void fn_800E959C();
    extern void *fn_80007870(void *, s32);
    extern void fn_800EB5F4(void *, s32);
    extern s32 OSReceiveMessage(void *, void *, s32);
    extern s32 OSCreateThread(void *, void *, s32, void *, s32, s32, s32);
    extern void OSResumeThread(void *);
    extern void fn_80177460(void *, void *);
    extern s32 fn_80177484(void *);
    extern void fn_801774F8(void *, s32, s32);
    extern void *memset(void *, int, u32);
    u8 sp10[4];
    u32 c, a, b, total, d, size;
    s32 cur;
    u32 i;

    *(u16 *)(p + 0x15A) = 0;
    fn_800EB5F4(p, 0x44);
    fn_80177460(p + 0xA0, p + 0x34);
    switch (*(s32 *)(p + 0x40)) {
    case 0x7D1C:
    case 0:
    case 0xBBAA:
        break;
    default:
        return NULL;
    }
    *(s32 *)(p + 0x114) = 0;
    *(s32 *)(p + 0x118) = 0;
    *(s32 *)(p + 0x11C) = 0;
    *(s32 *)(p + 0x120) = 0;
    *(s32 *)(p + 0x124) = 0;
    *(s32 *)(p + 0x128) = 0;
    *(u32 *)(p + 0x12C) = n;
    *(u16 *)(p + 0x150) = *(u16 *)(p + 0xA4);
    if ((*(u16 *)(p + 0x162) & 0x50) == 0x50) {
        *(u16 *)(p + 0x152) = (*(u16 *)(p + 0xA6) * 2) & 0xFFFE;
    } else {
        *(u16 *)(p + 0x152) = *(u16 *)(p + 0xA6);
    }
    *(u16 *)(p + 0x154) = (0x280 - *(u16 *)(p + 0x150)) / 2;
    *(u16 *)(p + 0x156) = (0x1E0 - *(u16 *)(p + 0x152)) / 2;
    *(u16 *)(p + 0x162) |= 4;
    if (*(u8 *)(p + 0x3C) != 0) {
        *(u16 *)(p + 0x162) |= 8;
    }
    c = ((((s32)(*(u16 *)(p + 0x150) * *(u16 *)(p + 0x152)) / 2) * 3) + 0x1F) & ~0x1F;
    a = (n * 0x10 + 0x1F) & ~0x1F;
    b = (n * 4 + 0x1F) & ~0x1F;
    total = a + b + c * n;
    if (*(u32 *)(p + 0x28) > *(u32 *)(p + 0x30)) {
        d = (*(u32 *)(p + 0x28) + 0x1F) & ~0x1F;
    } else {
        d = (*(u32 *)(p + 0x30) + 0x1F) & ~0x1F;
    }
    size = n * (((((*(u32 *)(p + 0x24) * *(u32 *)(p + 0x40) + 0x7A120) / 1000000 + 0xEF) / 240 * 0x3C0) + 0x1F) & ~0x1F) + 0x12C0;
    *(u32 *)(p + 0x130) = size / 960;
    total += d;
    total += size;
    total += ((*(u32 *)(p + 0x130) * 0x10 + 0x1F) & ~0x1F);
    total += (fn_80177484(p + 0xA0) + 0x1F) & ~0x1F;
    *(void **)(p + 0xF0) = fn_80007870(lbl_801A8760, total);
    if (*(u32 *)(p + 0xF0) == 0) {
        return NULL;
    }
    *(u32 *)(p + 0xF4) = *(u32 *)(p + 0xF0) + a;
    cur = *(u32 *)(p + 0xF4) + b;
    for (i = 0; i < n; i++) {
        *(s32 *)(*(u8 **)(p + 0xF0) + i * 16) = cur;
        cur += c;
        *(s32 *)(*(u8 **)(p + 0xF0) + i * 16 + 4) = 0;
        *(s32 *)(*(u8 **)(p + 0xF0) + i * 16 + 8) = 0;
        *(u16 *)(*(u8 **)(p + 0xF0) + i * 16 + 0xC) = *(u16 *)(p + 0x15A);
        *(u8 **)(*(u8 **)(p + 0xF4) + i * 4) = *(u8 **)(p + 0xF0) + i * 16;
    }
    *(s32 *)(p + 0x100) = cur;
    *(u32 *)(p + 0x104) = *(u32 *)(p + 0x100) + d;
    *(u32 *)(p + 0x110) = *(u32 *)(p + 0x104) + size;
    *(u32 *)(p + 0x108) = *(u32 *)(p + 0x104);
    *(u32 *)(p + 0x10C) = *(u32 *)(p + 0x110) - 0x780;
    memset(*(void **)(p + 0x104), 0, size);
    *(u32 *)(p + 0xE8) = *(u32 *)(p + 0x104);
    *(u32 *)(p + 0xD0) = *(u32 *)(p + 0x104);
    *(u32 *)(p + 0xEC) = *(u32 *)(p + 0x110);
    *(u32 *)(p + 0xD4) = *(u32 *)(p + 0x110);
    *(u32 *)(p + 0xF8) = *(u32 *)(p + 0x110);
    *(u16 *)(p + 0x15E) = 0;
    *(u16 *)(p + 0x160) = 0;
    fn_801774F8(p + 0xA0, *(u32 *)(p + 0xF8) + ((*(u32 *)(p + 0x130) * 0x10 + 0x1F) & ~0x1F), *(u32 *)(p + 0xF8));
    while (OSReceiveMessage(lbl_801CC6A0, sp10, 0) != 0) {
    }
    while (OSReceiveMessage(lbl_801CC700, sp10, 0) != 0) {
    }
    if (OSCreateThread(lbl_801CA390, fn_800E959C, 0, lbl_801CA6A0 + 0x2000, 0x2000, 0x18, 1) == 0) {
        return NULL;
    }
    OSResumeThread(lbl_801CA390);
    return lbl_801CA390;
}

void fn_800E9CDC(void) {
    extern u8 lbl_801CA390[];
    void OSInitMessageQueue(void *, void *, int);
    u8 *b = lbl_801CA390;
    OSInitMessageQueue(b + 0x2310, b + 0x2330, 0x10);
    OSInitMessageQueue(b + 0x2370, b + 0x2390, 0x10);
}

s32 fn_800E9D28(RingBuf *arg0, u32 arg1) {
    extern u32 lbl_801FF89C;
    s32 var_r4;
    u16 temp_r6;

    if (arg0->unk162 & 8) {
        temp_r6 = arg0->unk164;
        if (!(temp_r6 & 0x3C)) {
            if (arg0->ents[arg0->unk160].unkC == 0) {
                arg0->unk164 = temp_r6 | 0x38;
                return 2;
            }
        } else if (temp_r6 & 0x20) {
            return 2;
        }
    }
    if (lbl_801FF89C != 0) {
        if ((arg0->unk10C < arg0->unk108 && arg0->unk108 - arg0->unk10C > arg1) || (arg0->unk10C > arg0->unk108 && (arg0->unk110 + (arg0->unk108 - arg0->unk104)) - arg0->unk10C > arg1)) {
            var_r4 = arg0->unk15E - arg0->unk160;
            if (var_r4 < 0) {
                var_r4 += arg0->unk130;
            }
            if (var_r4 > 2) {
                return 1;
            }
        }
        return 2;
    }
    return 0;
}

s32 fn_800E9E00(FnObj800E9E00* obj, u32 arg1) {
    u32 count = obj->unk12C;
    u32 i;
    if (!(obj->unk162 & 8) && !(obj->unk164 & 0x1E) && arg1 >= obj->unk1C) {
        obj->unk164 |= 0x1A;
    }
    if (obj->unk164 & 2) {
        obj->unk138 += obj->unk140 - obj->unk148;
        return 0;
    }
    if (obj->unk164 & 1) {
        for (i = 0; i < count; i++) {
            if ((u32)obj->unkF0[i].state == 0) {
                lbl_801FF8B4 = 0;
                return 0;
            }
        }
        obj->unk164 &= ~1;
        obj->unk138 = obj->unk140;
        lbl_801FF8B4++;
    }
    if (lbl_801FF8B4 < 3) {
        lbl_801FF8B4++;
        return 1;
    }
    if (arg1 >= obj->unk1C) {
        arg1 = 0;
    }
    if ((obj->unk164 & 8) && arg1 != 0 && arg1 <= 4) {
        obj->unk164 &= ~8;
    }
    for (i = 0; i < count; i++) {
        u32 t = obj->unkF0[i].state;
        if ((t == 1 || t == 2) && arg1 == obj->unkF0[i].pos) {
            return 2;
        }
    }
    return 3;
}

void fn_800E9F80(RingBuf *arg0, RingOut *arg1) {
    RingEnt *temp_r5;
    u32 var_r7;
    u32 temp_r6;
    u32 temp_r8;
    s32 temp_r0;
    u16 idx;

    temp_r5 = &arg0->ents[arg0->unk160];
    arg1->unk4 = temp_r5->unkC;
    var_r7 = temp_r5->unk4;
    temp_r6 = arg0->unk10C;
    temp_r8 = temp_r6 + 0x3C0;
    if (var_r7 == arg0->unk104) {
        var_r7 = arg0->unk110;
    }
    if (temp_r8 > var_r7 && (temp_r0 = temp_r8 - var_r7, temp_r0 < 0x3C0)) {
        arg1->unk8 = (temp_r0 * 2) / 3;
    } else {
        arg1->unk8 = -1;
    }
    if (temp_r6 < var_r7 && var_r7 <= temp_r8) {
        idx = arg0->unk160 + 1;
        arg0->unk160 = idx;
        if (idx >= arg0->unk130) {
            arg0->unk160 = 0;
        }
    }
}

void fn_800EA028(RingBuf *arg0, u32 arg1) {
    extern void **lbl_801FF89C;
    extern void **lbl_801FF8A0;
    extern u16 lbl_801FF8B0;
    extern u16 lbl_801FF8B2;
    void **node;
    s16 *src;
    s16 *dst;
    u32 n;
    u32 i;
    s32 v;
    node = q_pop(&lbl_801FF89C);
    n = arg0->unk110 - arg0->unk10C;
    if (n > arg1) n = arg1;
    src = (s16 *)arg0->unk10C;
    dst = (s16 *)(node + 3);
    for (i = 0; (s32)i < (s32)n; i += 4) {
        v = (*src++ * lbl_801FF8B2) >> 8;
        if (v > 0x7FFF) v = 0x7FFF; else if (v < -0x8000) v = -0x8000;
        *dst++ = v;
        v = (*src++ * lbl_801FF8B0) >> 8;
        if (v > 0x7FFF) v = 0x7FFF; else if (v < -0x8000) v = -0x8000;
        *dst++ = v;
    }
    src = (s16 *)arg0->unk104;
    for (; i < arg1; i += 4) {
        v = (*src++ * lbl_801FF8B2) >> 8;
        if (v > 0x7FFF) v = 0x7FFF; else if (v < -0x8000) v = -0x8000;
        *dst++ = v;
        v = (*src++ * lbl_801FF8B0) >> 8;
        if (v > 0x7FFF) v = 0x7FFF; else if (v < -0x8000) v = -0x8000;
        *dst++ = v;
    }
    fn_800E9F80(arg0, (RingOut *)node);
    q_push(&lbl_801FF8A0, node);
    arg0->unk10C += arg1;
    if (arg0->unk10C >= arg0->unk110) {
        arg0->unk10C = arg0->unk104 + (arg0->unk10C - arg0->unk110);
    }
}

s32 fn_800EA258(Obj800EA *o, s32 arg1, u32 arg2) {
    u32 n;
    s32 i;
    s32 t1, t0;
    Ent800EA *e;
    o->unk118 = arg2;
    n = o->unk12C;
    if (!(o->unk162 & 8)) {
        if (o->unk118 >= o->unk1C) {
            o->unk15C++;
            t0 = o->unk140; t1 = o->unk144;
            o->unk13C = t1;
            o->unk138 = t0;
            o->unk118 = 0;
        }
    } else if (o->unk118 <= 10 && (o->unk164 & 0x40)) {
        o->unk15C++;
        t0 = o->unk140; t1 = o->unk144;
        o->unk13C = t1;
        o->unk138 = t0;
        o->unk118 = 0;
        o->unk164 &= ~0x40;
    } else if (o->unk118 >= o->unk1C - 2) {
        o->unk164 |= 0x40;
    }
    for (i = 0; i < n; i++) {
        e = &o->unkF0[i];
        if (o->unk118 == e->pos) {
            switch (e->state) {
            case 1:
                o->unkFC(o, o->unkF0[i].a, arg1);
                o->unkF0[i].state = 2;
                return 1;
            case 2:
                return 2;
            }
        }
    }
    return 0;
}

void fn_800EA3D4(s16 *arg0, u32 arg1) {
    extern void **lbl_801FF8A0;
    extern void **lbl_801FF8A8;
    extern void **lbl_801FF8AC;
    extern u32 lbl_801FF8B8;
    s32 intr;
    s16 *dst;
    s32 i;
    u32 j;
    void **node;
    s16 *src;
    intr = OSDisableInterrupts();
    if (lbl_801FF8B8 != 0) {
        if (lbl_801FF8AC != NULL) {
            dst = arg0;
            for (i = 0; i < 4; i++) {
                if ((node = q_pop(&lbl_801FF8AC)) != NULL) {
                    src = (s16 *)(node + 3);
                    for (j = 0; j < arg1; j += 4) {
                        *dst++ = src[1];
                        src += 2;
                    }
                    q_push(&lbl_801FF8A8, node);
                }
            }
        } else {
            dst = arg0;
            for (i = 0; i < 4; i++) {
                if ((node = q_pop(&lbl_801FF8A0)) != NULL) {
                    src = (s16 *)(node + 3);
                    for (j = 0; j < arg1; j += 4) {
                        *dst++ = src[1];
                        src += 2;
                    }
                    q_push(&lbl_801FF8AC, node);
                }
            }
        }
    }
    OSRestoreInterrupts(intr);
}

void fn_800EA64C(s16 *arg0, u32 arg1) {
    extern void **lbl_801FF8A0;
    extern void **lbl_801FF8A8;
    extern void **lbl_801FF8AC;
    extern u32 lbl_801FF8B8;
    s32 intr;
    s16 *dst;
    s32 i;
    u32 j;
    void **node;
    s16 *src;
    intr = OSDisableInterrupts();
    if (lbl_801FF8B8 != 0) {
        if (lbl_801FF8AC != NULL) {
            dst = arg0;
            for (i = 0; i < 4; i++) {
                if ((node = q_pop(&lbl_801FF8AC)) != NULL) {
                    src = (s16 *)(node + 3);
                    for (j = 0; j < arg1; j += 4) {
                        *dst++ = *src;
                        src += 2;
                    }
                    q_push(&lbl_801FF8A8, node);
                }
            }
        } else {
            dst = arg0;
            for (i = 0; i < 4; i++) {
                if ((node = q_pop(&lbl_801FF8A0)) != NULL) {
                    src = (s16 *)(node + 3);
                    for (j = 0; j < arg1; j += 4) {
                        *dst++ = *src;
                        src += 2;
                    }
                    q_push(&lbl_801FF8AC, node);
                }
            }
        }
    }
    OSRestoreInterrupts(intr);
}

void fn_800EA8C4(void) {
    extern void *lbl_801FF8A4;
    extern void *lbl_801FF8A8;
    extern u32 lbl_801FF8B8;
    void **n;
    if (lbl_801FF8B8 != 0) {
        while ((n = q_pop(&lbl_801FF8A8)) != NULL) {
            q_push(&lbl_801FF8A4, n);
        }
    }
}

void fn_800EA968(void) {
    extern void *lbl_801FF89C;
    extern void *lbl_801FF8A4;
    extern u32 lbl_801FF8B8;
    void **n;
    if (lbl_801FF8B8 != 0) {
        n = q_pop(&lbl_801FF8A4);
        if (n != NULL) {
            q_push(&lbl_801FF89C, n);
        }
    }
}

void fn_800EAA08(void) {
    extern u8 *lbl_801FF8B8;
    extern u8 *lbl_801FF8A4;
    u8 *r = lbl_801FF8B8;
    if (r != NULL) {
        if (lbl_801FF8A4 != NULL) {
            *(s32 *)(r + 0x11C) = *(s32 *)(lbl_801FF8A4 + 4);
            if (*(s32 *)(lbl_801FF8A4 + 8) >= AIGetDMABytesLeft()) {
                *(s32 *)(r + 0x11C) = *(s32 *)(r + 0x11C) + 1;
            }
        }
        *(u64 *)(r + 0x148) = *(u64 *)(r + 0x140);
        *(s64 *)(r + 0x140) = OSGetTime();
    }
}

s32 fn_800EAA88(s32 arg0) {
    extern long long __div2i(long long, long long);
    extern u8 *lbl_801FF8B8;
    extern u32 VIGetNextField();
    s32 r;
    u32 v;
    u16 flags;
    Unk800EAA88 *p;
    s32 ret;
    ret = 0;
    p = (Unk800EAA88 *)lbl_801FF8B8;
    if (p != NULL) {
        flags = p->unk162;
        if (!(flags & 8)) {
            u32 q = p->unk24;
            v = __div2i(__div2i((p->unk140 - p->unk138) * 8, (*(u32 *)0x800000F8 >> 2) / 125000) + (q >> 1), q);
        } else {
            v = *(u32 *)((u8 *)p + 0x11C);
        }
        if (p->unk164 & 1) {
            v = 0;
        }
        switch (flags & 0x70) {
        case 0x50:
            if (!((v ^ VIGetNextField()) & 1)) {
                v += 1;
                if (v >= p->unk1C) v = p->unk1C;
            }
            break;
        case 0x70:
            if ((v ^ VIGetNextField()) & 1) {
                v += 1;
                if (v >= p->unk1C) v = p->unk1C;
            }
            break;
        }
        r = fn_800E9E00((FnObj800E9E00 *)p, v);
        if (r != 0) {
            if (p->unk162 & 8) {
                while (fn_800E9D28((RingBuf *)p, 0x3C0) == 1) {
                    fn_800EA028((RingBuf *)p, 0x3C0);
                }
            }
            if (r != 2) {
                if (r < 2) {
                    if (r < 1) goto fix;
                } else {
fix:
                    p->unk138 += p->unk140 - p->unk148;
                }
            } else {
                switch (p->unk162 & 0x70) {
                case 0x10:
                    if (VIGetNextField() == 1) ret = fn_800EA258((Obj800EA *)p, arg0, v);
                    else ret = 2;
                    break;
                case 0x30:
                    if (VIGetNextField() == 0) ret = fn_800EA258((Obj800EA *)p, arg0, v);
                    else ret = 2;
                    break;
                default:
                    ret = fn_800EA258((Obj800EA *)p, arg0, v);
                    break;
                }
            }
        }
        fn_800E9718();
    }
    return ret;
}

s32 fn_800EACF0(void) {
    extern u8 *lbl_801FF8B8;
    u16 t;
    if (lbl_801FF8B8 == NULL) {
        return 5;
    }
    t = *(u16 *)(lbl_801FF8B8 + 0x164);
    if (t & 0x10) {
        return 2;
    }
    if (t & 0x22) {
        return 1;
    }
    return 0;
}

void fn_800EAD30(void) {
    extern u8 *lbl_801FF8B8;
    u8 *p = lbl_801FF8B8;
    if (p != NULL) {
        *(u16 *)(p + 0x164) &= ~0x32;
    }
}

void fn_800EAD50(void) {
    extern u8 *lbl_801FF8B8;
    if (lbl_801FF8B8 != NULL) {
        *(u16 *)(lbl_801FF8B8 + 0x164) |= 0x22;
    }
}

void fn_800EAD6C(void) {
    extern u8 *lbl_801FF8B8;
    u8 *p = lbl_801FF8B8;
    if (p != NULL) {
        *(u16 *)(p + 0x164) &= ~4;
    }
}

s32 fn_800EAD88(void) {
    extern u8 *lbl_801FF8B8;
    u8 *p = lbl_801FF8B8;
    if (p == NULL) {
        return -1;
    }
    return *(u16 *)(p + 0x150);
}

s32 fn_800EADA4(void) {
    extern u8 *lbl_801FF8B8;
    if (lbl_801FF8B8 == NULL) {
        return -1;
    }
    return *(u16 *)(lbl_801FF8B8 + 0x152);
}

#pragma push
#pragma opt_common_subs off
void fn_800EADC0(f32 farg0, f32 farg1) {
    extern s16 lbl_801FF8B0;
    extern s16 lbl_801FF8B2;
    extern f32 lbl_80201578;
    extern f32 lbl_8020157C;
    extern f32 lbl_80201580;
    extern f32 lbl_80201584;
    f32 var_f1;
    f32 var_f2;

    var_f1 = farg0;
    var_f2 = farg1;
    if (var_f1 < lbl_80201578) {
        var_f1 = lbl_80201578;
    } else if (var_f1 > lbl_8020157C) {
        var_f1 = lbl_8020157C;
    }
    if (var_f2 < lbl_80201578) {
        var_f2 = lbl_80201578;
    } else if (var_f2 > lbl_8020157C) {
        var_f2 = lbl_8020157C;
    }
    lbl_801FF8B0 = (s16) ((lbl_80201584 * var_f1) + lbl_80201580);
    lbl_801FF8B2 = (s16) ((lbl_80201584 * var_f2) + lbl_80201580);
}
#pragma pop

s32 fn_800EAE44(void) {
    extern u8 *lbl_801FF8B8;
    extern char lbl_801A8760[];
    s32 fn_800EB6F4(s32);
    void fn_800077F8(void *, void *);
    extern s32 fn_800E9748(s32);
    if (lbl_801FF8B8 != NULL && fn_800E9748(*(s32 *)(lbl_801FF8B8 + 0x168)) != 0 && fn_800EB6F4(*(s32 *)(lbl_801FF8B8 + 0x16C)) != 0) {
        fn_800077F8(lbl_801A8760, lbl_801FF8B8);
        lbl_801FF8B8 = NULL;
        return 1;
    }
    return 0;
}

void *fn_800EAEB4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s16 arg5) {
    extern void fn_800077F8(void *, void *);
    extern void *fn_80007870(void *, s32);
    extern u32 fn_800E97DC(void *, s32);
    extern void fn_800EB6F4(u32);
    extern u32 fn_800EB77C(void *, s32, s32, s32);
    extern void fn_80177440();
    extern char lbl_801A8760[];
    extern void **lbl_801FF898;
    extern void **lbl_801FF89C;
    extern s32 lbl_801FF8A0;
    extern s32 lbl_801FF8A4;
    extern s32 lbl_801FF8A8;
    extern s32 lbl_801FF8AC;
    extern s16 lbl_801FF8B0;
    extern s16 lbl_801FF8B2;
    extern u8 *lbl_801FF8B8;
    extern f32 lbl_80201588;
    u8 *p;
    void **node;
    int i;
    volatile s32 dummy;

    fn_80177440();
    if (lbl_801FF8B8 != NULL) {
        return NULL;
    }
    lbl_801FF8B8 = fn_80007870(lbl_801A8760, 0x1FE0);
    p = lbl_801FF8B8;
    if (lbl_801FF8B8 == NULL) {
        lbl_801FF8B8 = NULL;
        return NULL;
    }
    lbl_801FF898 = (void **)(p + 0x180);
    i = 0;
    lbl_801FF89C = NULL;
    node = lbl_801FF898;
    lbl_801FF8A0 = 0;
    lbl_801FF8A4 = 0;
    lbl_801FF8A8 = 0;
    lbl_801FF8AC = 0;
    do {
        q_push(&lbl_801FF89C, node);
        i++;
        node = (void **)((u8 *)node + 0x3CC);
    } while (i < 8);
    *(s32 *)(p + 0xFC) = arg4;
    *(s16 *)(p + 0x162) = arg5;
    *(s16 *)(p + 0x164) = 0x2B;
    *(u32 *)(p + 0x16C) = fn_800EB77C(p, arg0, arg1, arg2);
    if (*(u32 *)(p + 0x16C) == 0) {
        fn_800077F8(lbl_801A8760, p);
        lbl_801FF8B8 = NULL;
        return NULL;
    }
    *(u32 *)(p + 0x168) = fn_800E97DC(p, arg3);
    if (*(u32 *)(p + 0x168) == 0) {
        fn_800EB6F4(*(u32 *)(p + 0x16C));
        fn_800077F8(lbl_801A8760, p);
        lbl_801FF8B8 = NULL;
        return NULL;
    }
    *(s16 *)(p + 0x15C) = 0;
    lbl_801FF8B0 = (s16)lbl_80201588;
    lbl_801FF8B2 = (s16)lbl_80201588;
    return p;
}

void fn_800EB07C(void) {
    M2C_UNK fn_800E9CDC();
    M2C_UNK fn_800EB8EC();
    extern s32 lbl_801FF898;
    extern s32 lbl_801FF8B8;
    lbl_801FF8B8 = 0;
    lbl_801FF898 = 0;
    fn_800EB8EC();
    fn_800E9CDC();
}

static inline u8 *fn_800EB2C0_find(u16 state) {
    extern u32 lbl_801FF8C8;
    extern u8 *lbl_801FF8D0;
    u8 *e = lbl_801FF8D0;
    u32 i;
    for (i = 0; i < lbl_801FF8C8; i++, e += 0x14) {
        if (*(u16 *)(e + 0x10) == state) return e;
    }
    return 0;
}

void fn_800EB0AC(s32 arg0) {
    extern char lbl_801CDA70[];
    void OSSendMessage(char *, s32, s32);
    if (arg0 == -1) {
        OSSendMessage(lbl_801CDA70, 4, 0);
    } else {
        OSSendMessage(lbl_801CDA70, 1, 0);
    }
}

s32 fn_800EB0FC(void *dst, s32 off, s32 size) {
    extern char lbl_801CC760[];
    extern u8 *lbl_801FF8B8;
    extern u32 lbl_801FF8C8;
    extern u8 *lbl_801FF8D0;
    void OSLockMutex(void *);
    void OSUnlockMutex(void *);
    void *memcpy(void *, const void *, u32);
    char *b = lbl_801CC760;
    u8 *base = lbl_801FF8B8;
    u8 *e;
    u32 i;
    OSLockMutex(b + 0x1370);
    e = lbl_801FF8D0;
    for (i = 0; i < lbl_801FF8C8; i++, e += 0x14) {
        if (*(u16 *)(e + 0x12) == *(u16 *)(base + 0x15A) && *(u16 *)(e + 0x10) == 2
            && *(s32 *)(e + 8) <= off && off < *(s32 *)(e + 0xC)) {
            if (off + size > *(s32 *)(e + 0xC)) {
                size = *(s32 *)(e + 0xC) - off;
            }
            memcpy(dst, (u8 *)*(s32 *)e + off - *(s32 *)(e + 8), size);
            OSUnlockMutex(b + 0x1370);
            return size;
        }
    }
    OSUnlockMutex(b + 0x1370);
    return 0;
}

s32 fn_800EB1D4(s32 arg0) {
    extern char lbl_801CC760[];
    extern u8 *lbl_801FF8B8;
    extern u32 lbl_801FF8C8;
    extern u8 *lbl_801FF8D0;
    extern s32 lbl_801FF8D8;
    void OSLockMutex(void *);
    void OSUnlockMutex(void *);
    void OSSendMessage(void *, s32, s32);
    char *b = lbl_801CC760;
    u8 *base = lbl_801FF8B8;
    u8 *e;
    u32 i;
    OSLockMutex(b + 0x1370);
    e = lbl_801FF8D0;
    for (i = 0; i < lbl_801FF8C8; i++, e += 0x14) {
        if (*(u16 *)(e + 0x12) == *(u16 *)(base + 0x15A) && *(u16 *)(e + 0x10) == 2
            && *(s32 *)(e + 8) <= lbl_801FF8D8 && lbl_801FF8D8 < *(s32 *)(e + 0xC)
            && *(s32 *)(e + 0xC) <= lbl_801FF8D8 + arg0) {
            *(u16 *)(e + 0x10) = 0;
            lbl_801FF8D8 += arg0;
            OSUnlockMutex(b + 0x1370);
            OSSendMessage(b + 0x1310, 3, 1);
            return 1;
        }
    }
    OSUnlockMutex(b + 0x1370);
    return 0;
}

void fn_800EB2C0(void) {
    extern char lbl_801CC760[];
    extern char lbl_8019E298[];
    extern char lbl_8019E2A8[];
    extern u8 *lbl_801FF8B8;
    extern s32 lbl_801FF8C0;
    extern u32 lbl_801FF8C4;
    extern u32 lbl_801FF8C8;
    extern s32 lbl_801FF8CC;
    extern u8 *lbl_801FF8D0;
    extern s32 lbl_801FF8D4;
    extern s32 lbl_801FF8DC;
    extern u8 *lbl_801FF8E0;
    extern void fn_800EB0AC();
    void OSPanic(char *, int, char *, ...);
    void OSSendMessage();
    s32 OSReceiveMessage(void *, void *, s32);
    void OSLockMutex(void *);
    void OSUnlockMutex(void *);
    void DVDReadAsyncPrio();
    char *b = lbl_801CC760;
    u8 *p = lbl_801FF8B8;
    s32 sp;
    s32 pad;
    s32 r28;
    u32 r27;
    s32 r26;
    u32 r25;
    u8 *e;
    u32 i;

    lbl_801FF8DC = *(s32 *)(lbl_801FF8E0 + 0x34);
    lbl_801FF8D4 = 0;
    *(u16 *)(p + 0x158) = 0;
    OSLockMutex(b + 0x1370);
    e = lbl_801FF8D0;
    for (i = 0; i < lbl_801FF8C8; i++) {
        *(s32 *)e = lbl_801FF8C0 + lbl_801FF8C4 * i;
        *(s32 *)(e + 4) = lbl_801FF8C4;
        *(u16 *)(e + 0x10) = 0;
        *(u16 *)(e + 0x12) = *(u16 *)(p + 0x158);
        e += 0x14;
    }
    OSUnlockMutex(b + 0x1370);
    r28 = lbl_801FF8DC;
    r27 = (lbl_801FF8DC + 0x1F) & ~0x1F;
    OSSendMessage(b + 0x1310, 0, 1);
    r26 = 0;
    for (;;) {
        OSReceiveMessage(b + 0x1310, &sp, 1);
        switch (sp) {
        case 3:
            break;
        case 5:
            r26 = 0;
            *(u16 *)(p + 0x158) = *(u16 *)(p + 0x158) + 1;
            r28 = lbl_801FF8DC;
            r27 = (lbl_801FF8DC + 0x1F) & ~0x1F;
            OSSendMessage(b + 0x1310, 0, 1);
            break;
        case 0:
            OSLockMutex(b + 0x1370);
            e = fn_800EB2C0_find(0);
            if (e != 0) {
                r25 = r27 < lbl_801FF8C4 ? r27 : lbl_801FF8C4;
                DVDReadAsyncPrio(lbl_801FF8E0, *(s32 *)e, r25, r26, fn_800EB0AC, 2);
                *(s32 *)(e + 8) = r26;
                *(u16 *)(e + 0x10) = 1;
                *(u16 *)(e + 0x12) = *(u16 *)(p + 0x158);
            } else {
                OSSendMessage(b + 0x1310, 2, 1);
            }
            OSUnlockMutex(b + 0x1370);
            break;
        case 1:
            OSLockMutex(b + 0x1370);
            e = fn_800EB2C0_find(1);
            *(s32 *)(e + 0xC) = *(s32 *)(e + 8) + r25;
            r26 += r25;
            r27 -= r25;
            r28 -= r25;
            *(u16 *)(e + 0x10) = 2;
            OSUnlockMutex(b + 0x1370);
            if (r28 <= 0) {
                OSSendMessage(b + 0x1310, 5, 1);
            } else {
                OSSendMessage(b + 0x1310, 0, 1);
            }
            break;
        case 2:
            OSReceiveMessage(b + 0x1310, &sp, 1);
            if (sp == 3) sp = 0;
            OSSendMessage(b + 0x1310, sp, 1);
            break;
        case 4:
            lbl_801FF8CC = 1;
            while (OSReceiveMessage(b + 0x1310, &sp, 1) != 0) {}
            break;
        default:
            OSPanic(lbl_8019E298, 0x195, lbl_8019E2A8);
            break;
        }
    }
}

s32 fn_800EB5AC(void) {
    s32 DVDGetCommandBlockStatus(void *);
    extern u32 lbl_801FF8CC;
    extern void *lbl_801FF8E0;
    if (lbl_801FF8E0 != NULL) {
        if (lbl_801FF8CC != 0) {
            return -1;
        }
        return DVDGetCommandBlockStatus(lbl_801FF8E0);
    }
    return -1;
}

s32 fn_800EB5F4(u8 *arg0, s32 arg1) {
    extern u8 lbl_801CC760[];
    extern u8 *lbl_801FF8B8;
    extern u32 lbl_801FF8C8;
    extern u8 *lbl_801FF8D0;
    extern s32 lbl_801FF8D4;
    extern s32 lbl_801FF8D8;
    extern s32 lbl_801FF8DC;
    void OSSendMessage(void *, s32, s32);
    void OSLockMutex(void *);
    void OSUnlockMutex(void *);
    u8 *b = lbl_801CC760;
    u8 *p = lbl_801FF8B8;
    s32 left, n, off;
    u8 *e;
    u32 i;
    if (lbl_801FF8DC < lbl_801FF8D4 + arg1) {
        lbl_801FF8D4 = 0;
        OSLockMutex(b + 0x1370);
        e = lbl_801FF8D0;
        for (i = 0; i < lbl_801FF8C8; i++) {
            u16 a = *(u16 *)(e + 0x12);
            u16 c = *(u16 *)(p + 0x15A);
            if (a != c && (u16)(a - c) > 0x8000) {
                *(u16 *)(e + 0x10) = 0;
            }
            e += 0x14;
        }
        OSUnlockMutex(b + 0x1370);
        OSSendMessage(b + 0x1310, 3, 1);
    }
    left = arg1;
    off = lbl_801FF8D4;
    while (1) {
        n = fn_800EB0FC(arg0, off, left);
        if (n == 0) continue;
        left -= n;
        off += n;
        arg0 += n;
        if (left <= 0) break;
    }
    off = lbl_801FF8D4;
    lbl_801FF8D8 = off;
    lbl_801FF8D4 = off + arg1;
    fn_800EB1D4(arg1);
    return arg1;
}

s32 fn_800EB6F4(void) {
    extern char lbl_801A8760[];
    extern char lbl_801CDA70[];
    extern u32 lbl_801FF8B8;
    extern s32 lbl_801FF8C0;
    extern s32 lbl_801FF8D0;
    extern s32 lbl_801FF8E0;
    void OSCancelThread();
    void DVDClose(s32);
    void fn_800077F8(void *, s32);
    s32 OSReceiveMessage(void *, void *, s32);
    s32 sp, pad;
    if (lbl_801FF8B8 == 0) {
        return 0;
    }
    OSCancelThread();
    DVDClose(lbl_801FF8E0);
    fn_800077F8(lbl_801A8760, lbl_801FF8C0);
    lbl_801FF8D0 = 0;
    lbl_801FF8C0 = 0;
    lbl_801FF8E0 = 0;
    while (OSReceiveMessage(lbl_801CDA70, &sp, 0) != 0) {}
    return 1;
}

void *fn_800EB77C(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern void fn_800077F8(void *, u32);
    extern void *fn_80007870(void *, s32);
    extern void strcpy(void *, s32);
    extern s32 OSReceiveMessage(void *, void *, s32);
    extern s32 OSCreateThread(void *, void *, s32, void *, s32, s32, s32);
    extern void OSResumeThread(void *);
    extern s32 DVDOpen(s32, s32);
    extern void fn_800EB2C0(void);
    extern char lbl_801A8760[];
    extern char lbl_801CC760[];
    extern u32 lbl_801FF8C0;
    extern s32 lbl_801FF8C4;
    extern s32 lbl_801FF8C8;
    extern s32 lbl_801FF8CC;
    extern s32 lbl_801FF8D0;
    extern s32 lbl_801FF8E0;
    char sp18[8];
    char *base = lbl_801CC760;
    s32 temp_r26;
    s32 temp_r27;

    if (lbl_801FF8C0 != 0) {
        return 0;
    }
    lbl_801FF8C4 = arg2;
    lbl_801FF8C8 = arg3;
    temp_r27 = ((arg2 * arg3) + 0x1F) & ~0x1F;
    temp_r26 = ((arg3 * 0x14) + 0x1F) & ~0x1F;
    lbl_801FF8C0 = (u32)fn_80007870(lbl_801A8760, temp_r27 + temp_r26 + 0x40);
    if (lbl_801FF8C0 == 0) {
        return 0;
    }
    lbl_801FF8D0 = lbl_801FF8C0 + temp_r27;
    lbl_801FF8E0 = lbl_801FF8D0 + temp_r26;
    strcpy(base + 0x1388, arg1);
    if (DVDOpen(arg1, lbl_801FF8E0) == 0) {
        fn_800077F8(lbl_801A8760, lbl_801FF8C0);
        lbl_801FF8E0 = 0;
        lbl_801FF8D0 = 0;
        lbl_801FF8C0 = 0;
        return 0;
    }
    while (OSReceiveMessage(base + 0x1310, sp18, 0) != 0) {
    }
    *(s16 *)((char *)arg0 + 0x158) = 0;
    lbl_801FF8CC = 0;
    if (OSCreateThread(base, fn_800EB2C0, arg1, base + 0x1310, 0x1000, 8, 1) == 0) {
        fn_800077F8(lbl_801A8760, lbl_801FF8C0);
        lbl_801FF8E0 = 0;
        lbl_801FF8D0 = 0;
        lbl_801FF8C0 = 0;
        return 0;
    }
    OSResumeThread(base);
    return base;
}

void fn_800EB8EC(void) {
    void OSInitMessageQueue(void *, void *, s32);
    void OSInitMutex(void *);
    extern char lbl_801CC760[];
    extern s32 lbl_801FF8C0;
    extern s32 lbl_801FF8D0;
    extern s32 lbl_801FF8E0;
    lbl_801FF8C0 = 0;
    lbl_801FF8D0 = 0;
    lbl_801FF8E0 = 0;
    OSInitMessageQueue(lbl_801CC760 + 0x1310, lbl_801CC760 + 0x1330, 0x10);
    OSInitMutex(lbl_801CC760 + 0x1370);
}

extern void DCStoreRange(void *, s32);
void fn_800EB940(char *arg0, u8 *arg1, u8 *arg2) {
    u16 w = *(u16 *)(arg0 + 0x150);
    u16 h = *(u16 *)(arg0 + 0x152);
    s32 hw = (s32)w / 2;
    u8 *y0 = arg1;
    u8 *y1 = arg1 + w;
    u8 *u = arg1 + w * h;
    u8 *v = u + hw * ((s32)h / 2);
    u32 *dst = (u32 *)(arg2 + (*(u16 *)(arg0 + 0x156) * 0x500 + *(u16 *)(arg0 + 0x154) * 2));
    s32 y, x, k;
    for (y = 0; y < h; y += 2) {
        for (x = 0; x < w; x += 8) {
            for (k = 0; k < 4; k++) {
                u32 c = ((u32)u[k] << 16) | v[k];
                dst[k] = ((u32)y0[2 * k] << 24) | ((u32)y0[2 * k + 1] << 8) | c;
                dst[k + 0x140] = ((u32)y1[2 * k] << 24) | ((u32)y1[2 * k + 1] << 8) | c;
            }
            u += 4;
            v += 4;
            y0 += 8;
            y1 += 8;
            dst += 4;
        }
        y0 = y1;
        y1 += w;
        dst += 0x280 - hw;
    }
    DCStoreRange(arg2, 0x96000);
}

void fn_800EBB0C(char *arg0, u32 *arg1, u32 *arg2) {
    s32 w = *(u16 *)(arg0 + 0x150);
    s32 h = *(u16 *)(arg0 + 0x152);
    s32 q;
    u32 *o;
    s32 x, y;
    s32 hw, wh, n;
    u32 *u0, *u1, *u2, *u3, *v0, *v1, *v2, *v3;

    q = w / 4;
    u0 = arg1;
    u1 = u0 + q;
    u2 = u1 + q;
    u3 = u2 + q;
    y = h;
    o = arg2;
    while (y > 0) {
        x = w;
        while (x > 0) {
            o[0] = u0[0];
            o[1] = u0[1];
            o[2] = u1[0];
            o[3] = u1[1];
            o[4] = u2[0];
            o[5] = u2[1];
            o[6] = u3[0];
            o[7] = u3[1];
            u0 += 2;
            u1 += 2;
            u2 += 2;
            u3 += 2;
            o += 8;
            x -= 8;
        }
        u0 = u3;
        u1 = u0 + q;
        u2 = u1 + q;
        u3 = u2 + q;
        y -= 4;
    }
    q = w / 8;
    hw = w / 2;
    y = h / 2;
    n = hw * y;
    wh = w * h;
    u0 = (u32 *)((char *)arg1 + wh);
    v0 = u0 + (n / 4);
    u1 = u0 + q;
    v1 = v0 + q;
    u2 = u1 + q;
    v2 = v1 + q;
    u3 = u2 + q;
    v3 = v2 + q;
    o = (u32 *)((char *)arg2 + wh);
    while (y > 0) {
        x = hw;
        while (x > 0) {
            o[0] = (u0[0] & 0xFF000000) | ((v0[0] & 0xFF000000) >> 8) | ((u0[0] & 0xFF0000) >> 8) | ((v0[0] & 0xFF0000) >> 16);
            o[1] = ((u0[0] & 0xFF00) << 16) | ((v0[0] & 0xFF00) << 8) | ((u0[0] & 0xFF) << 8) | (v0[0] & 0xFF);
            o[2] = (u1[0] & 0xFF000000) | ((v1[0] & 0xFF000000) >> 8) | ((u1[0] & 0xFF0000) >> 8) | ((v1[0] & 0xFF0000) >> 16);
            o[3] = ((u1[0] & 0xFF00) << 16) | ((v1[0] & 0xFF00) << 8) | ((u1[0] & 0xFF) << 8) | (v1[0] & 0xFF);
            o[4] = (u2[0] & 0xFF000000) | ((v2[0] & 0xFF000000) >> 8) | ((u2[0] & 0xFF0000) >> 8) | ((v2[0] & 0xFF0000) >> 16);
            o[5] = ((u2[0] & 0xFF00) << 16) | ((v2[0] & 0xFF00) << 8) | ((u2[0] & 0xFF) << 8) | (v2[0] & 0xFF);
            o[6] = (u3[0] & 0xFF000000) | ((v3[0] & 0xFF000000) >> 8) | ((u3[0] & 0xFF0000) >> 8) | ((v3[0] & 0xFF0000) >> 16);
            o[7] = ((u3[0] & 0xFF00) << 16) | ((v3[0] & 0xFF00) << 8) | ((u3[0] & 0xFF) << 8) | (v3[0] & 0xFF);
            u0++; v0++; u1++; v1++; u2++; v2++; u3++; v3++;
            o += 8;
            x -= 4;
        }
        u0 = u3;
        v0 = v3;
        u1 = u0 + q;
        v1 = v0 + q;
        u2 = u1 + q;
        v2 = v1 + q;
        u3 = u2 + q;
        v3 = v2 + q;
        y -= 4;
    }
    DCStoreRange(arg2, wh + n * 2);
}
