/* 0x800813F0-0x800876F8. Original file name unknown; boundaries from constant pools. */
#include "common.h"

typedef struct B87130_E { u32 f0; u32 f4; u8 p8[3]; u8 fB; u8 pC[8]; s32 f14; u8 p18[2]; s16 f1A; } B87130_E;
typedef struct B87130_O {
    s32 f0; s32 f4; u8 p8[0x18]; s32 f20; u8 p24[0x14]; struct B87130_O *f38; struct B87130_E *f3C;
    u8 p40[0xDC]; u32 f11C; u32 f120; u32 f124; u32 f128; u32 f12C; u32 f130; u32 f134;
    u8 p138[0xC]; s16 f144; s16 f146; u8 p148[0x54]; s32 f19C; u8 p1A0[4]; f32 f1A4; f32 f1A8; u8 p1AC[0x6C];
    s32 f218; s32 f21C; u8 p220[0x10]; s32 f230; u8 p234[0xC]; s32 f240; u8 p244[0xC]; s32 f250; u8 p254[0xC]; s32 f260;
    u8 p264[4]; s32 f268; s32 f26C; s32 f270; s32 f274; u8 p278[4]; s32 f27C; u8 p280[0x18]; s32 f298; u8 p29C[4]; s32 f2A0;
    u8 p2A4[8]; s32 f2AC; s32 f2B0; u8 p2B4[0xBA]; u16 f36E;
} B87130_O;
typedef struct B87130_A { u8 p0[0x10]; struct { u8 p[0x38]; B87130_O *o; u8 p3C[0x20]; u32 f5C; u8 p60[0xB8]; u32 f118; } *f10; B87130_E *f14; } B87130_A;
/* Script thread: f54 is the last condition result, f5C its return stack. */
typedef struct SeqTask { u8 p0[8]; s32 f8; u8 pC[0x40]; s32 f4C; s32 f50; s32 f54; s32 f58; u32 **f5C; } SeqTask;
/* One branch of a random or level choice: weight in bits 8-15, target offset. */
typedef struct SeqBranch { u32 weight; u32 ofs; } SeqBranch;
typedef struct SeqBuf { u32 f0; void *f4; s32 f8; } SeqBuf;
typedef struct GSt664 { u8 pad0[0x1C]; s32 f1C; } GSt664;
typedef struct GSt { s32 pad0[4]; s32 f10; u8 pad14[0x40]; s32 f54; u8 pad58[0x60C]; GSt664 *f664; } GSt;
extern GSt lbl_801AAFF8;
/* Debug menu state, set up by fn_800B16DC and drawn by its callback. */
typedef struct DbgMenu {
    u8 p0[8]; s16 x; s16 y; s32 fC; u32 page; u32 flags; s32 value; s32 col; s32 row; u8 p24[0x60];
    f32 *f84; u8 p88[0xC]; u8 *bytes; s16 *shorts; void *params; f32 *floats; void (*draw)(int);
} DbgMenu;
typedef struct S836 { u32 f0; u32 f4; s16 f8; u8 fA; u8 padB[9]; u32 f14; s16 f18; s16 f1A; s16 f1C; s16 f1E; s16 f20; s16 f22; u16 f24; u8 pad26[0xA]; f32 *f30; s16 *f34; u8 *f38; u8 *f3c; u8 *f40; u8 *f44; u8 *f48; u8 *f4c; u8 *f50; u8 *f54; u8 *f58; SeqBuf f5C; } S836;
typedef struct LcgObj { s32 pad0[4]; s32 seed; } LcgObj;
extern s16 lbl_801AA1F8[];
extern u32 lbl_801A8C34[];
extern u32 lbl_801FF5F8;
void fn_8000885C(s32 arg0, s32 arg1, s32 arg2);
void fn_800088F4(u8 a, u8 b, u8 c, u8 d);
void fn_80008910(f32 a, f32 b);
s32 fn_80008924(const char *fmt, ...);
s32 fn_80086AC4();
s32 fn_80022EF0(LcgObj *arg0);
s32 fn_8003625C(void *arg0);
void fn_80036294(u8 *arg0, s32 arg1);

s32 fn_80022F1C(LcgObj *arg0, s32 arg1, s32 arg2);
void *fn_800836A8(S836 *a, s32 mode);
void fn_8008399C(B87130_A *ctx, SeqTask *task);
/* start and end of a waiting time, one pair per CPU level */
typedef struct WaitRange { u16 min; u16 max; } WaitRange;
/* tables of the CPU opponent, reached from the file's first .data object */
typedef struct CpuTables { u8 p0[0x3C4]; u16 airKeys[8]; u16 wakeKeys[8]; s32 actFlags[25]; } CpuTables;
void fn_800835BC(void *a, char *p);
void fn_8008363C(void *unused, void **p);
void fn_80087130(B87130_A *arg0, s32 arg1, s32 arg2);
extern u32 *fn_8006CC18(void *, void *, s32 **, u32 *);
extern f32 fn_80041CD8(char *arg0, char *arg1);
extern void fn_800077F8(void *, void *);
extern void fn_800B2EB4(SeqBuf *s);
extern void fn_800B2EE0(SeqBuf *s, s32 size, u32 flags, s32 alloc);
extern void fn_800B2F68(SeqBuf *s, s32 arg1);
extern s32 fn_800B2F78(SeqBuf *s, u16 val);
extern s32 fn_800B313C(SeqBuf *s);
extern s32 fn_800B321C(SeqBuf *s, s32 arg1);
extern u32 fn_800B327C(SeqBuf *s);
extern char lbl_801A8760[];

/* Script words: opcode in bits 16-23, two byte operands below. */
#define SEQ_OP(w) ((u8)((w) >> 16))
#define SEQ_ARG(w) ((u8)((w) >> 8))
#define SEQ_ADDR(ofs) seqGetAddr(ctx, ofs)
#define SEQ_JUMP(ofs) if ((ofs) != 0) { p = SEQ_ADDR(ofs); } else { p = NULL; }
#define SEQ_PUSH(v) seqPush(task, v)


/* Saves a return address on the script stack. */
static inline void seqPush(SeqTask *task, void *ret) {
    task->f5C -= 1;
    *task->f5C = ret;
}

/* Return address on top of the script stack. */
static inline u32 *seqTop(SeqTask *task) {
    return *task->f5C;
}

/* Goes back to the return address on top of the script stack. */
#define SEQ_RETURN() p = seqTop(task); task->f5C += 1

/* Address of script data at an offset. */
static inline u32 *seqGetAddr(B87130_A *ctx, u32 ofs) {
    return (u32 *)(ctx->f10->f5C + ofs);
}

/* First byte operand of a script word. */
#define seqGetArg(word) (((word) >> 8) & 0xFF)

/* Extra weight of one random branch, growing with the CPU level. */
#define SEQ_BONUS(bonus, w)                         \
    switch ((u8)(w)) {                              \
    default:                                        \
        bonus = 0;                                  \
        break;                                      \
    case 4:                                         \
        bonus = lbl_801AAFF8.f664->f1C >> 6;        \
        break;                                      \
    case 8:                                         \
        bonus = lbl_801AAFF8.f664->f1C >> 5;        \
        break;                                      \
    case 0x10:                                      \
        bonus = lbl_801AAFF8.f664->f1C >> 4;        \
        break;                                      \
    }

/* Keys the character's own input flags stand for. */
static inline s32 cpuGetInputBits(B87130_O *p) {
    s32 bits = 0;
    if (p->f130 & 0x400000) {
        bits = 0x200;
        if (p->f130 & 1) bits |= 1;
        if (p->f130 & 2) bits |= 2;
        if (p->f130 & 4) bits |= 4;
        if (p->f130 & 8) bits |= 8;
    }
    return bits;
}

/* Runs one word of a CPU opponent's script; returns the next one, or NULL to wait for the next frame. */
u32 *fn_800813F0(B87130_A *ctx, SeqTask *task, u32 *p) {
    extern u32 fn_800B3384();
    extern s32 fn_8003625C();
    u32 op = *p;
    S836 *e = (S836 *)ctx->f14;
    B87130_O *me = ctx->f10->o;
    B87130_O *you = me->f38;
    SeqBuf *buf = &e->f5C;
    s32 *val;
    s32 *arg;
    u32 bits;
    int n;

    switch (SEQ_OP(op)) {
    /* branches: on the last result, at random, by level */
    case 0x00: {
        u32 *old = p;
        if (task->f54 == 0) {
            SEQ_JUMP(p[1]);
        } else {
            SEQ_JUMP(p[2]);
        }
        if (p == NULL) {
            p = old + 3;
        }
        break;
    }
    case 0x01: {
        u32 *old = p;
        if (task->f54 > 0) {
            SEQ_JUMP(p[1]);
        } else if (task->f54 < 0) {
            SEQ_JUMP(p[3]);
        } else {
            SEQ_JUMP(p[2]);
        }
        if (p == NULL) {
            p = old + 4;
        }
        break;
    }
    case 0x02: {
        int i;
        int sum;
        int r;
        n = seqGetArg(op);
        p++;
        for (i = 0, sum = 0; i < n; i++) {
            sum += SEQ_ARG(p[i * 2]) * 10;
        }
        r = fn_80022F1C((LcgObj *)e, 0, sum);
        for (i = 0; (r -= SEQ_ARG(p[i * 2]) * 10) >= 0; i++) {
        }
        if (p[i * 2 + 1] != 0) {
            p = SEQ_ADDR(p[i * 2 + 1]);
        } else {
            p += n * 2;
        }
        break;
    }
    case 0x03: {
        int n = SEQ_ARG(op);
        int i;
        p++;
        for (i = 0; i < n; i++) {
            if (lbl_801AAFF8.f664->f1C <= SEQ_ARG(p[i * 2])) {
                if (p[i * 2 + 1] != 0) {
                    p = SEQ_ADDR(p[i * 2 + 1]);
                } else {
                    p += n * 2;
                }
                break;
            }
        }
        if (i == n) {
            p += n * 2;
        }
        break;
    }
    case 0x04: {
        int r;
        int sum;
        u32 w;
        int i;
        int bonus;
        n = seqGetArg(op);
        p++;
        for (i = 0, sum = 0; i < n; i++) {
            w = p[i * 2];
            SEQ_BONUS(bonus, w);
            sum += (bonus + SEQ_ARG(w)) * 10;
        }
        r = fn_80022F1C((LcgObj *)e, 0, sum);
        i = 0;
        do {
            w = p[i * 2];
            SEQ_BONUS(bonus, w);
            i++;
        } while ((r -= (bonus + SEQ_ARG(w)) * 10) >= 0);
        i--;
        if (p[i * 2 + 1] != 0) {
            p = SEQ_ADDR(p[i * 2 + 1]);
        } else {
            p += n * 2;
        }
        break;
    }

    /* the same as calls: the next word goes on the return stack */
    case 0x08:
        if (task->f54 == 0) {
            SEQ_PUSH(p + 3);
            SEQ_JUMP(p[1]);
        } else {
            SEQ_PUSH(p + 3);
            SEQ_JUMP(p[2]);
        }
        if (p == NULL) {
            SEQ_RETURN();
        }
        break;
    case 0x09:
        if (task->f54 > 0) {
            SEQ_PUSH(p + 4);
            SEQ_JUMP(p[1]);
        } else if (task->f54 < 0) {
            SEQ_PUSH(p + 4);
            SEQ_JUMP(p[3]);
        } else {
            SEQ_PUSH(p + 4);
            SEQ_JUMP(p[2]);
        }
        if (p == NULL) {
            SEQ_RETURN();
        }
        break;
    /* call one branch: at random, by level */
    case 0x0A: {
        int i;
        int sum;
        int r;
        n = seqGetArg(op);
        p++;
        for (i = 0, sum = 0; i < n; i++) {
            sum += SEQ_ARG(p[i * 2]) * 10;
        }
        r = fn_80022F1C((LcgObj *)e, 0, sum);
        for (i = 0; (r -= SEQ_ARG(p[i * 2]) * 10) >= 0; i++) {
        }
        SEQ_PUSH(p + n * 2);
        if (p[i * 2 + 1] != 0) {
            p = SEQ_ADDR(p[i * 2 + 1]);
        } else {
            SEQ_RETURN();
        }
        break;
    }
    case 0x0B: {
        int n = SEQ_ARG(op);
        int i;
        p++;
        SEQ_PUSH(&((SeqBranch *)p)[n]);
        for (i = 0; i < n; i++) {
            if (lbl_801AAFF8.f664->f1C <= SEQ_ARG(p[i * 2])) {
                if (p[i * 2 + 1] != 0) {
                    p = SEQ_ADDR(p[i * 2 + 1]);
                } else {
                    SEQ_RETURN();
                }
                break;
            }
        }
        if (i == n) {
            SEQ_RETURN();
        }
        break;
    }
    /* call one branch at random, weighted by level */
    case 0x0C: {
        int r;
        int sum;
        u32 w;
        int i;
        int bonus;
        n = seqGetArg(op);
        p++;
        for (i = 0, sum = 0; i < n; i++) {
            w = p[i * 2];
            SEQ_BONUS(bonus, w);
            sum += (bonus + SEQ_ARG(w)) * 10;
        }
        r = fn_80022F1C((LcgObj *)e, 0, sum);
        i = 0;
        do {
            w = p[i * 2];
            SEQ_BONUS(bonus, w);
            i++;
        } while ((r -= (bonus + SEQ_ARG(w)) * 10) >= 0);
        i--;
        SEQ_PUSH(p + n * 2);
        if (p[i * 2 + 1] != 0) {
            p = SEQ_ADDR(p[i * 2 + 1]);
        } else {
            SEQ_RETURN();
        }
        break;
    }

    /* hold keys for a time, then change them */
    case 0x20:
        if (e->f18 == 0) {
            e->f18 = (s16)p[1] + 1;
        }
        if (--e->f18 <= 0) {
            e->f18 = 0;
            p += 2;
        } else {
            e->f14 |= (s16)(p[1] >> 16);
            p = NULL;
        }
        break;
    case 0x21:
        if (e->f18 == 0) {
            e->f18 = (s16)p[1] + 1;
            e->f0 &= ~2;
        }
        if (me->f124 & 0x02000000) {
            e->fA++;
        }
        if (me->f120 & 0x10000000) {
            bits = e->f14 | (s16)(p[1] >> 16);
            if (me->f120 & 0x10) {
                bits |= 8;
            }
            e->f14 = bits;
            p = NULL;
        } else if (--e->f18 <= 0) {
            e->f0 &= ~2;
            e->f18 = 0;
            p += 2;
        } else {
            bits = e->f14 | (s16)(p[1] >> 16);
            if (!(e->f0 & 2) && !(me->f124 & 0x400) && !(you->f124 & 0x400) && !(you->f12C & 0x20000)
                && (you->f120 & 0x80000000) && me->f1A4 < 40.0 && you->f270 <= you->f218 && you->f270 >= 0) {
                int r = fn_80022EF0((LcgObj *)e) & 0xFF;
                if ((s32)fn_800836A8(e, 1) > r) {
                    e->f0 |= 2;
                }
            }
            if (e->f0 & 2) {
                if (you->f26C != 0) {
                    bits &= ~0x71;
                    if (you->f12C & 0x80) {
                        bits &= ~8;
                    } else if (you->f12C & 0x40) {
                        bits |= 8;
                    }
                } else {
                    e->f0 &= ~2;
                }
            }
            e->f14 = bits;
            p = NULL;
        }
        break;
    case 0x22:
        if (e->f18 == 0) {
            int lack = 0x100 - lbl_801AAFF8.f664->f1C;
            int r = fn_80022EF0((LcgObj *)e) & 0xFF;
            r += fn_80022EF0((LcgObj *)e) & 0xFF;
            r += fn_80022EF0((LcgObj *)e) & 0xFF;
            e->f18 = lack * r / 0x2000 + 1;
        }
        if (--e->f18 <= 0) {
            e->f18 = 0;
            p += 2;
        } else {
            e->f14 |= (s16)(p[1] >> 16);
            p = NULL;
        }
        break;
    case 0x23:
        e->f14 = (u16)op;
        p++;
        break;
    case 0x24:
        e->f14 &= ~(u16)op;
        p++;
        break;
    case 0x25:
        e->f14 |= (u16)op;
        p++;
        break;
    case 0x26:
        e->f14 &= (u16)op;
        p++;
        break;
    case 0x27:
        if ((me->f120 & 0x8000) || (me->f1A4 > 40.0 && !(you->f12C & 0x02000000))) {
            p++;
            break;
        }
        if (!(you->f120 & 0x80000000)) {
            p++;
            break;
        }
        if (you->f26C == 0 && you->f274 >= 0) {
            p++;
            break;
        }
        p = NULL;
        if (me->f124 & 0x40000000) {
            if (you->f270 <= you->f218 * 2 && me->f1A4 < 35.0
                && (you->f270 > 0 || (you->f274 < 0 && !(you->f268 & (you->f218 * 4)))) && you->f27C != 0) {
                e->f14 |= 0x200;
            }
        } else if (you->f270 <= you->f218 * 2 && you->f27C != 0) {
            e->f14 = 0x200;
        }
        break;

    /* wait: a fixed time, at random, by level, by distance */
    case 0x30:
        if (e->f18 == 0) {
            e->f18 = (u16)op + 1;
        }
        if (--e->f18 <= 0) {
            e->f18 = 0;
            p++;
        } else {
            p = NULL;
        }
        break;
    case 0x31:
        if (e->f18 == 0) {
            e->f18 = ((fn_80022EF0((LcgObj *)e) & 0xFF) * SEQ_ARG(op) >> 8) + 1;
        }
        if (--e->f18 <= 0) {
            e->f18 = 0;
            p++;
        } else {
            p = NULL;
        }
        break;
    case 0x32:
        if (e->f18 == 0) {
            int lack = 0x100 - lbl_801AAFF8.f664->f1C;
            int r = fn_80022EF0((LcgObj *)e) & 0xFF;
            r += fn_80022EF0((LcgObj *)e) & 0xFF;
            r += fn_80022EF0((LcgObj *)e) & 0xFF;
            e->f18 = lack * r / 0x2000 + 1;
        }
        if (--e->f18 <= 0) {
            e->f18 = 0;
            p++;
        } else {
            p = NULL;
        }
        break;
    case 0x33: {
        f32 dist;
        p = fn_8006CC18(ctx, task, &arg, p);
        dist = 0.1 * *(f32 *)arg;
        if ((you->f120 & 0x800) && dist + me->f1A8 > 0.0001f) {
            p = NULL;
        }
        break;
    }
    case 0x34: {
        f32 dist;
        p = fn_8006CC18(ctx, task, &arg, p);
        dist = 0.1 * *(f32 *)arg;
        if ((you->f120 & 0x800) && -me->f1A8 - dist > 0.0001f) {
            p = NULL;
        }
        break;
    }
    case 0x35:
        if (e->f18 == 0) {
            e->f18 = (s16)((((lbl_801AAFF8.f664->f1C >> 4) * (fn_80022EF0((LcgObj *)e) & 0xF)) >> 4) * SEQ_ARG(op) >> 4);
        }
        if (--e->f18 <= 0) {
            e->f18 = 0;
            p++;
        } else {
            p = NULL;
        }
        break;

    /* wait while the condition holds: own state, then the opponent's */
    case 0x40:
        p++;
        if ((me->f120 & 0x80000000) && (me->f270 != 0 || me->f26C == 0)) {
            p = NULL;
        }
        break;
    case 0x41:
        p++;
        if ((me->f120 & 0x80000000) && me->f274 <= 0) {
            p = NULL;
        }
        break;
    case 0x42:
        p++;
        if (me->f120 & 0x80000000) {
            p = NULL;
        }
        break;
    case 0x43:
        p++;
        if ((me->f120 & 0x80000000) && (me->f134 & 0x01000000)) {
            p = NULL;
        }
        break;
    case 0x44:
        p++;
        if ((me->f120 & 0x80000000) && !(me->f134 & 0x4000)) {
            p = NULL;
        }
        break;
    case 0x45: {
        s32 id;
        p++;
        id = *p & 0xFFFF;
        if ((me->f120 & 0x80000000) && me->f230 != id) {
            p = NULL;
        }
        break;
    }
    case 0x46:
        p++;
        if ((me->f120 & 0x800) && !(me->f124 & 0x100)) {
            p = NULL;
        }
        break;
    case 0x47:
        p++;
        if (me->f120 & 0x8000) {
            p = NULL;
        }
        break;
    case 0x48:
        p++;
        if (me->f120 & 0x400000) {
            p = NULL;
        }
        break;
    case 0x49:
        p++;
        if (!(me->f124 & 0x4000)) {
            p = NULL;
        }
        break;
    case 0x50:
        p++;
        if ((you->f120 & 0x80000000) && (you->f270 != 0 || you->f26C == 0)) {
            p = NULL;
        }
        break;
    case 0x51:
        p++;
        if ((you->f120 & 0x80000000) && you->f274 <= 0) {
            p = NULL;
        }
        break;
    case 0x52:
        p++;
        if (you->f120 & 0x80000000) {
            p = NULL;
        }
        break;
    case 0x53:
        p++;
        if ((you->f120 & 0x80000000) && (you->f134 & 0x01000000)) {
            p = NULL;
        }
        break;
    case 0x54:
        p++;
        if ((you->f120 & 0x80000000) && !(you->f134 & 0x4000)) {
            p = NULL;
        }
        break;
    case 0x55: {
        s32 id;
        p++;
        id = *p & 0xFFFF;
        if ((you->f120 & 0x80000000) && you->f230 != id) {
            p = NULL;
        }
        break;
    }
    case 0x56:
        p++;
        if ((you->f120 & 0x800) && !(you->f124 & 0x100)) {
            p = NULL;
        }
        break;
    case 0x57:
        p++;
        if (you->f120 & 0x8000) {
            p = NULL;
        }
        break;
    case 0x58:
        p++;
        if (you->f120 & 0x400000) {
            p = NULL;
        }
        break;
    case 0x59:
        p++;
        if (!(you->f124 & 0x4000)) {
            p = NULL;
        }
        break;

    /* test own state */
    case 0x80:
        task->f54 = me->f120 & 0x8000;
        p++;
        break;
    case 0x81:
        if (!(me->f120 & 0x400000)) {
            task->f54 = me->f120 & 0x10000000;
        } else {
            task->f54 = 0;
        }
        p++;
        break;
    case 0x82:
        task->f54 = me->f120 & 0x800;
        p++;
        break;
    case 0x83:
        task->f54 = !(me->f120 & 0x800);
        p++;
        break;
    case 0x84:
        task->f54 = me->f120 & 0x80000000;
        p++;
        break;
    case 0x85:
        task->f54 = (me->f120 & 0x80000000) && me->f270 != 0;
        p++;
        break;
    case 0x86:
        task->f54 = (me->f120 & 0x80000000) && me->f270 == 0 && me->f26C != 0;
        p++;
        break;
    case 0x87:
        task->f54 = (me->f120 & 0x80000000) && me->f274 > 0;
        p++;
        break;
    case 0x88:
        task->f54 = me->f20;
        p++;
        break;
    case 0x89:
        task->f54 = (me->f120 & 0x80000000) && (me->f134 & 0x01000000);
        p++;
        break;
    case 0x8A:
        task->f54 = (me->f120 & 0x80000000) && (me->f134 & 0x02000000);
        p++;
        break;
    case 0x8B:
        task->f54 = me->f120 & 1;
        p++;
        break;
    case 0x8C:
        task->f54 = me->f120 & 0x10;
        p++;
        break;
    case 0x8D:
        task->f54 = me->f120 & 0x20;
        p++;
        break;
    case 0x8E:
        task->f54 = !(me->f120 & 0x80000000) || me->f274 > 0;
        p++;
        break;
    case 0x8F:
        task->f54 = fn_8003625C(me, 0);
        p++;
        break;
    case 0x90:
        task->f54 = (me->f120 & 0x80000000) && me->f270 > 0 && !(me->f124 & 0x40080)
            && (me->f12C & 0x40000000) && (me->f12C & 0x2000);
        p++;
        break;
    case 0x91:
        task->f54 = me->f120 & 0x30000;
        p++;
        break;
    case 0x92:
        task->f54 = me->f124 & 0x400000;
        p++;
        break;
    case 0x93:
        task->f54 = me->f124 & 0x100000;
        p++;
        break;
    case 0x94:
        task->f54 = me->f124 & 0x40000;
        p++;
        break;
    case 0x95:
        task->f54 = (me->f120 & 0x80000000) && (me->f134 & 0x4000);
        p++;
        break;
    case 0x96:
        task->f54 = me->f124 & 0x100;
        p++;
        break;
    case 0x97:
        task->f54 = me->f124 & 0x400;
        p++;
        break;
    case 0x98:
        if ((me->f120 & 0x02000000) && (me->f130 & 0x80000) && (me->f120 & 0x8000) && me->f2A0 <= 0) {
            task->f54 = 1;
        } else {
            task->f54 = 0;
        }
        p++;
        break;
    case 0x99:
        task->f54 = (me->f120 & 0x80000000) && (me->f120 & 0x80000);
        p++;
        break;
    case 0x9A:
        task->f54 = me->f120 & 0x400000;
        p++;
        break;
    case 0x9B:
        task->f54 = me->f0 & 0x4000;
        p++;
        break;
    case 0x9C:
        task->f54 = me->f124 & 0x4000;
        p++;
        break;

    /* test the opponent's state */
    case 0xA0:
        task->f54 = you->f120 & 0x8000;
        p++;
        break;
    case 0xA1:
        if (!(you->f120 & 0x400000)) {
            task->f54 = you->f120 & 0x10000000;
        } else {
            task->f54 = 0;
        }
        p++;
        break;
    case 0xA2:
        task->f54 = you->f120 & 0x800;
        p++;
        break;
    case 0xA3:
        task->f54 = !(you->f120 & 0x800);
        p++;
        break;
    case 0xA4:
        task->f54 = you->f120 & 0x80000000;
        p++;
        break;
    case 0xA5:
        task->f54 = (you->f120 & 0x80000000) && you->f270 != 0;
        p++;
        break;
    case 0xA6:
        task->f54 = (you->f120 & 0x80000000) && you->f270 == 0 && you->f26C != 0;
        p++;
        break;
    case 0xA7:
        task->f54 = (you->f120 & 0x80000000) && you->f274 > 0;
        p++;
        break;
    case 0xA8:
        task->f54 = you->f20;
        p++;
        break;
    case 0xA9:
        task->f54 = (you->f120 & 0x80000000) && (you->f134 & 0x01000000);
        p++;
        break;
    case 0xAA:
        task->f54 = (you->f120 & 0x80000000) && (you->f134 & 0x02000000);
        p++;
        break;
    case 0xAB:
        task->f54 = you->f120 & 1;
        p++;
        break;
    case 0xAC:
        task->f54 = you->f120 & 0x10;
        p++;
        break;
    case 0xAD:
        task->f54 = you->f120 & 0x20;
        p++;
        break;
    case 0xAE:
        task->f54 = !(you->f120 & 0x80000000) || you->f274 > 0;
        p++;
        break;
    case 0xAF:
        task->f54 = fn_8003625C(you, 0);
        p++;
        break;
    case 0xB0:
        task->f54 = (you->f120 & 0x80000000) && you->f270 > 0 && !(you->f124 & 0x40080)
            && (you->f12C & 0x40000000) && (you->f12C & 0x2000);
        p++;
        break;
    case 0xB1:
        task->f54 = you->f120 & 0x30000;
        p++;
        break;
    case 0xB2:
        task->f54 = you->f124 & 0x400000;
        p++;
        break;
    case 0xB3:
        task->f54 = you->f124 & 0x100000;
        p++;
        break;
    case 0xB4:
        task->f54 = you->f124 & 0x40000;
        p++;
        break;
    case 0xB5:
        task->f54 = (you->f120 & 0x80000000) && (you->f134 & 0x4000);
        p++;
        break;
    case 0xB6:
        task->f54 = you->f124 & 0x100;
        p++;
        break;
    case 0xB7:
        task->f54 = you->f124 & 0x400;
        p++;
        break;
    case 0xB8:
        if ((you->f120 & 0x02000000) && (you->f130 & 0x80000) && (you->f120 & 0x8000) && you->f2A0 <= 0) {
            task->f54 = 1;
        } else {
            task->f54 = 0;
        }
        p++;
        break;
    case 0xB9:
        task->f54 = (you->f120 & 0x80000000) && (you->f120 & 0x80000);
        p++;
        break;
    case 0xBA:
        task->f54 = you->f120 & 0x400000;
        p++;
        break;
    case 0xBB:
        task->f54 = you->f0 & 0x4000;
        p++;
        break;
    case 0xBC:
        task->f54 = you->f124 & 0x4000;
        p++;
        break;

    /* compare: 1 above, -1 below, 0 equal */
    case 0xC0: {
        f32 dist;
        p = fn_8006CC18(ctx, task, &arg, p);
        dist = 0.1 * *(f32 *)arg;
        if (me->f1A4 - dist > 0.0001f) {
            task->f54 = 1;
        } else if (dist - me->f1A4 > 0.0001f) {
            task->f54 = -1;
        } else {
            task->f54 = 0;
        }
        break;
    }
    case 0xC1:
        if (e->f0 & 0x10) {
            if (!(e->f0 & 8)) {
                e->f0 |= 8;
                task->f54 = 1;
            } else {
                e->f0 &= ~8;
                task->f54 = -1;
            }
            e->f0 &= ~0x10;
        } else {
            task->f54 = 0;
        }
        p++;
        break;
    case 0xC2:
        e->f0 |= 0x10;
        e->f8 = 0;
        p++;
        break;
    case 0xC3:
        task->f54 = seqGetArg(op) - lbl_801AAFF8.f664->f1C;
        p++;
        break;
    case 0xC4: {
        f32 dist;
        p = fn_8006CC18(ctx, task, &arg, p);
        dist = 0.1 * *(f32 *)arg;
        if (-me->f1A8 - dist > 0.0001f) {
            task->f54 = 1;
        } else if (dist + me->f1A8 > 0.0001f) {
            task->f54 = -1;
        } else {
            task->f54 = 0;
        }
        break;
    }
    case 0xC5: {
        f32 dist;
        f32 d;
        p = fn_8006CC18(ctx, task, &arg, p);
        dist = 0.1 * *(f32 *)arg;
        d = fn_80041CD8((char *)me, (char *)you);
        if (d - dist > 0.0001f) {
            task->f54 = 1;
        } else if (dist - d > 0.0001f) {
            task->f54 = -1;
        } else {
            task->f54 = 0;
        }
        break;
    }
    case 0xC6:
        if (__abs(me->f19C) < (s32)(182.04445f * (*p & 0xFFFF))) {
            task->f54 = -1;
        } else if (__abs(me->f19C) > (s32)(182.04445f * (*p & 0xFFFF))) {
            task->f54 = 1;
        } else {
            task->f54 = 0;
        }
        p++;
        break;
    case 0xD0: {
        int n = (u16)op;
        task->f54 = me->f144 + me->f146 - n;
        p++;
        break;
    }
    case 0xD1: {
        int n = (u16)op;
        task->f54 = (s32)(100.0f * me->f260 / 15359.0f) - n;
        p++;
        break;
    }
    case 0xD2: {
        int n = (u16)op;
        task->f54 = (me->f120 & 0x80000000) && me->f230 == n;
        p++;
        break;
    }
    case 0xD3: {
        int n = (u16)op;
        task->f54 = 100 - (s32)(100.0f * me->f240 / me->f250) - n;
        p++;
        break;
    }
    case 0xD8: {
        int n = (u16)op;
        task->f54 = you->f144 + you->f146 - n;
        p++;
        break;
    }
    case 0xD9: {
        int n = (u16)op;
        task->f54 = (s32)(100.0f * you->f260 / 15359.0f) - n;
        p++;
        break;
    }
    case 0xDA: {
        int n = (u16)op;
        task->f54 = (you->f120 & 0x80000000) && you->f230 == n;
        p++;
        break;
    }
    case 0xDB: {
        int n = (u16)op;
        task->f54 = 100 - (s32)(100.0f * you->f240 / you->f250) - n;
        p++;
        break;
    }

    /* sub-scripts, input buffer and the opponent's keys */
    case 0xE0:
        fn_8008399C(ctx, task);
        p++;
        break;
    case 0xE1:
        fn_8008363C(ctx, (void **)e);
        p++;
        break;
    case 0xE2:
        fn_800835BC(ctx, (char *)e);
        fn_800B2EB4(buf);
        p++;
        break;
    case 0xE3:
        p++;
        break;
    case 0xE4:
        p = fn_8006CC18(ctx, task, &val, p);
        break;
    case 0xE5: {
        s32 bits = fn_800B327C(buf) & 0xFFFF;
        if (*p & 0xFF) {
            if (bits != 0xFFFF) {
                e->f14 |= bits;
                task->f54 = 0;
            } else {
                task->f54 = 1;
            }
            p++;
        } else if (bits != 0xFFFF) {
            e->f14 |= bits;
            p = NULL;
        } else {
            p++;
        }
        break;
    }
    case 0xE6:
        p++;
        break;
    case 0xE7:
        p++;
        break;
    case 0xE8: {
        int mode = seqGetArg(op);
        p = fn_8006CC18(ctx, task, &val, p);
        if (mode == 2) {
            if (buf->f4 != NULL) {
                fn_800077F8(lbl_801A8760, buf->f4);
                buf->f4 = NULL;
                buf->f8 = 0;
            }
        } else {
            fn_800B2EE0(buf, *val, 0, mode);
        }
        break;
    }
    case 0xE9:
        if ((u8)op == 2) {
            fn_800B2F68(buf, 0xEFFFFFFF);
        } else if ((u8)op != 0) {
            fn_800B313C(buf);
        } else if (SEQ_ARG(op) != 0) {
            task->f54 = fn_800B2F78(buf, you->f36E);
        } else {
            task->f54 = fn_800B2F78(buf, me->f36E);
        }
        p++;
        break;
    case 0xEA:
        task->f54 = task->f4C = fn_800B321C(buf, (u8)op);
        p++;
        break;
    case 0xEB: {
        s32 v;
        p = fn_8006CC18(ctx, task, &val, p);
        v = *val;
        if (v & 1) {
            v = (v & ~1) | 2;
        } else if (v & 2) {
            v = (v & ~2) | 1;
        }
        task->f54 = task->f4C = v;
        break;
    }
    case 0xEC: {
        B87130_E *other = you->f3C;
        if (other != NULL) {
            if (SEQ_ARG(op) != 0) {
                e->f14 = fn_800B3384(me, me, e->f14);
            } else {
                e->f14 = fn_800B3384(you, me, other->f14);
            }
            if (*p & 0xFF) {
                other->f0 |= 0x40000;
            }
        }
        p++;
        break;
    }
    case 0xF0:
        switch ((u8)op) {
        case 1:
            fn_80087130(ctx, (s32)task, 1);
            break;
        case 0:
            fn_80087130(ctx, (s32)task, 0);
            break;
        default:
            fn_8008399C(ctx, task);
            break;
        }
        p++;
        break;
    }
    return p;
}

void fn_800835BC(void *a, char *p) {
    s32 v = *(s32 *)(*(char **)((char *)a + 0x10) + 0x38);
    *(s32 *)(p + 0) = 0x1020;
    *(s32 *)(p + 4) = 0;
    *(s16 *)(p + 8) = 0;
    *(s8 *)(p + 0xA) = 0;
    *(s32 *)(p + 0xC) = v;
    *(s16 *)(p + 0x18) = 0;
    *(s16 *)(p + 0x1A) = 0;
    *(s16 *)(p + 0x1C) = 0;
    *(s16 *)(p + 0x1E) = 0;
    *(s16 *)(p + 0x20) = 0;
    *(s16 *)(p + 0x22) = 0;
    *(s16 *)(p + 0x24) = 0;
    *(s16 *)(p + 0x26) = 0;
    *(s16 *)(p + 0x28) = 0;
    *(s16 *)(p + 0x2A) = 0;
    *(s32 *)(p + 0x2C) = 0;
    *(s32 *)(p + 0x30) = 0;
    *(s32 *)(p + 0x34) = 0;
    *(s32 *)(p + 0x38) = 0;
    *(s32 *)(p + 0x3C) = 0;
    *(s32 *)(p + 0x40) = 0;
    *(s32 *)(p + 0x44) = 0;
    *(s32 *)(p + 0x48) = 0;
    *(s32 *)(p + 0x4C) = 0;
    *(s32 *)(p + 0x50) = 0;
    *(s32 *)(p + 0x54) = 0;
    *(s32 *)(p + 0x58) = 0;
}

extern char jumptable_80186C28[];
void fn_8008363C(void *unused, void **p) {
    char *t = jumptable_80186C28;
    p[0xB] = t + 0x528;
    p[0xC] = t + 0x448;
    p[0xD] = t + 0x458;
    p[0xE] = t + 0x498;
    p[0xF] = t + 0x4A8;
    p[0x10] = t + 0x4B8;
    p[0x11] = t + 0x4C8;
    p[0x12] = t + 0x4D8;
    p[0x13] = t + 0x4E8;
    p[0x14] = t + 0x4F8;
    p[0x15] = t + 0x508;
    p[0x16] = t + 0x518;
}

void *fn_800836A8(S836 *a, s32 mode) {
    switch (mode) {
    case 1:
        if (a->f24 & 1) { if (a->f0 & 0x2000) return (void *)0xFF; return 0; }
        return (void *)a->f38[*(s32 *)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 0x1c) >> 4];
    case 2:
        if (a->f24 & 2) { if (a->f0 & 0x2000) return (void *)0xFF; return 0; }
        return (void *)a->f3c[*(s32 *)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 0x1c) >> 4];
    case 4:
        if (a->f24 & 4) { if (a->f0 & 0x2000) return (void *)0xFF; return 0; }
        return (void *)a->f40[*(s32 *)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 0x1c) >> 4];
    case 8:
        if (a->f24 & 8) { if (a->f0 & 0x2000) return (void *)0xFF; return 0; }
        return (void *)a->f44[*(s32 *)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 0x1c) >> 4];
    case 0x10:
        if (a->f24 & 0x10) { if (a->f0 & 0x2000) return (void *)0xFF; return 0; }
        return (void *)a->f48[*(s32 *)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 0x1c) >> 4];
    case 0x20:
        if (a->f24 & 0x20) { if (a->f0 & 0x2000) return (void *)0xFF; return 0; }
        return (void *)a->f4c[*(s32 *)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 0x1c) >> 4];
    case 0x40:
        if (a->f24 & 0x40) { if (a->f0 & 0x2000) return (void *)0xFF; return 0; }
        return (void *)a->f50[*(s32 *)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 0x1c) >> 4];
    case 0x80:
        if (a->f24 & 0x80) { if (a->f0 & 0x2000) return (void *)0xFF; return 0; }
        return (void *)a->f54[*(s32 *)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 0x1c) >> 4];
    case 0x100:
        if (a->f24 & 0x100) { if (a->f0 & 0x2000) return (void *)0xFF; return 0; }
        return (void *)a->f58[*(s32 *)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 0x1c) >> 4];
    }
    return a;
}

void fn_8008399C(B87130_A *ctx, SeqTask *task) {
    B87130_O *me = ctx->f10->o;
    B87130_O *you = me->f38;
    S836 *e = (S836 *)ctx->f14;
    CpuTables *tbl = (CpuTables *)jumptable_80186C28;
    s32 *acts;
    s32 keys;
    u32 flags;
    int hit;
    int r;
    int i;

    if (lbl_801AA1F8[0] != 0) {
        return;
    }
    if (me->f128 & 0x80018000) {
        e->f1A = 0;
        e->f0 &= ~0x80;
        if (e->f0 & 8) {
            e->f0 |= 0x10;
        }
        e->f8 = 0;
        e->f14 = 0;
        return;
    }
    keys = 0;
    switch (e->f8) {
    case 0:
        {
            WaitRange *wait = (WaitRange *)e->f34;
            int level = lbl_801AAFF8.f664->f1C >> 4;
            int min = wait[level].min;
            i = min + (wait[level].max - min + 1) * (u8)fn_80022EF0((LcgObj *)e) / 256;
            e->f1C = i;
        }
        e->f1E = e->f1C >> 1;
        e->f0 &= ~0x102;
        e->f0 |= 1;
        e->f20 = -1;
        e->f8 = 1;
    case 1:
        flags = me->f120;
        if (flags & 0xC0000000) {
            break;
        }
        if ((flags & 0x10000000) && !(flags & 0x400000)) {
            if ((you->f120 & 0x80000000) && you->f270 <= you->f218 * 5 && you->f270 >= 0) {
                r = (u8)fn_80022EF0((LcgObj *)e);
                if ((s32)fn_800836A8(e, 1) > r) {
                    goto guard;
                }
            }
            if (me->f120 & 0x10) {
                keys = 8;
            }
            break;
        }
        if (flags & 0x8000) {
            e->fA = 0;
            hit = 0;
            e->f0 &= ~0x40;
            if (!(you->f120 & 0x20000000) && me->f2B0 > 0) {
                if (!(e->f0 & 0x80)) {
                    hit = 1;
                } else if (you->f21C == 0x186) {
                    r = (u8)fn_80022EF0((LcgObj *)e);
                    if ((s32)fn_800836A8(e, 0x80) / 2 > r) {
                        hit = 1;
                    }
                } else {
                    r = (u8)fn_80022EF0((LcgObj *)e);
                    if ((s32)fn_800836A8(e, 0x80) > r) {
                        hit = 1;
                    }
                }
            }
            if ((flags & 0x100000) && (me->f134 & 0x10)) {
                r = (u8)fn_80022EF0((LcgObj *)e);
                if ((s32)fn_800836A8(e, 0x80) > r) {
                    keys = 0x30;
                    break;
                }
            }
            if (hit && !(e->f0 & 0x8000)) {
                e->f0 |= 0x80;
                if ((e->f0 & 0x30000) == 0x30000) {
                    e->f0 &= ~0x30000;
                } else {
                    e->f0 |= 0x30000;
                    keys = cpuGetInputBits(me);
                    break;
                }
            }
            e->f20 = 0;
            goto act;
        }
        if (e->f0 & 0x8000) {
            e->f0 &= ~0x8000;
        }
        if ((flags & 0x800) && (me->f124 & 0x40000)) {
            if ((you->f120 & 0x80000000) && you->f274 <= 0) {
                r = (u8)fn_80022EF0((LcgObj *)e);
                if ((s32)fn_800836A8(e, 2) > r) {
                    goto guard;
                }
            }
            if (me->f11C & 1) {
                keys = 0x80;
            } else {
                keys = 0x82;
            }
            if (me->f1A8 < 17.0 && me->f1A8 > 0.5 && me->f1A4 < 20.0) {
                r = (u8)fn_80022EF0((LcgObj *)e);
                if ((s32)fn_800836A8(e, 0x100) > r) {
                    if (me->f20 != 0) {
                        keys = tbl->wakeKeys[fn_80022EF0((LcgObj *)e) & 7];
                    } else {
                        keys = tbl->wakeKeys[fn_80022EF0((LcgObj *)e) & 3];
                    }
                    if ((me->f124 & 0x400000) && (keys & 1)) {
                        keys &= ~1;
                        keys |= 2;
                    }
                }
            }
            break;
        }
        if (me->f124 & 0x02000000) {
            e->fA++;
        }
        i = __abs(me->f19C);
        if (i > 0x6000) {
            e->f20 = 1;
            goto act;
        }
        if (i > 0x2000) {
            e->f20 = 2;
            goto act;
        }
        if (e->f1C == 0 || --e->f1C <= 0) {
            e->f20 = 3;
            goto act;
        }
        if ((you->f120 & 0x80000000) && ((you->f12C & 0x02000000) || me->f1A4 < 40.0)) {
            if (!(you->f12C & 2) && you->f274 <= 0) {
                r = (u8)fn_80022EF0((LcgObj *)e);
                if ((s32)fn_800836A8(e, 1) <= r) {
                    goto no_action;
                }
                r = (u8)fn_80022EF0((LcgObj *)e);
                if ((s32)fn_800836A8(e, 2) > r && (!(you->f124 & 0x400) || (you->f120 & 0x80000))) {
                    goto guard;
                }
                e->f20 = 4;
                goto act;
            }
            e->f20 = 5;
            goto act;
        }
        acts = tbl->actFlags;
        {
            s32 mask;
            int n;
            for (n = 6; n < 25; n++) {
                mask = acts[n];
                if (mask == (s32)(mask & you->f120)) {
                    e->f20 = n;
                    goto found;
                }
            }
        }
        if (me->f120 & 0x10) {
            keys = 8;
        }
        e->f20 = -1;
        break;

    no_action:
        e->f8 = 2;
    case 2:
        if ((you->f120 & 0x8000) || you->f26C == 0) {
            e->f8 = 0;
            break;
        }
        if (me->f124 & 0x40000) {
            e->f0 &= ~1;
            break;
        }
        e->f0 &= ~1;
        if (me->f1A4 < 40.0 && (you->f12C & 0x80) && !(you->f124 & 0x40000)) {
            if (me->f120 & 0x10) {
                keys = 8;
            } else if (you->f270 < you->f218 * 14 && you->f270 > you->f218 * 5) {
                r = (u8)fn_80022EF0((LcgObj *)e);
                if (r < 0x10) {
                    keys = 8;
                }
            }
        }
        break;

    guard:
        e->f8 = 3;
        e->f0 &= ~0x400;
        e->f1C = 0;
    case 3:
        if (me->f124 & 0x02000000) {
            e->fA++;
            if (e->f0 & 0x400) {
                keys = 8;
            } else {
                keys = 0;
            }
            e->f1C = 0;
        } else if (me->f124 & 0x40000000) {
            if ((me->f120 & 0x400000) && you->f270 <= you->f218 * 2 && me->f1A4 < 35.0
                && (you->f270 > 0 || (you->f274 < 0 && !(you->f268 & (you->f218 * 4))))) {
                if (me->f124 & 0x80) {
                    r = (u8)fn_80022EF0((LcgObj *)e);
                    if ((s32)fn_800836A8(e, 0x20) > r && you->f27C != 0) {
                        keys = 0x200;
                    }
                } else {
                    r = (u8)fn_80022EF0((LcgObj *)e);
                    if ((s32)fn_800836A8(e, 0x10) > r && you->f27C != 0) {
                        keys = 0x200;
                    }
                }
            }
            if ((you->f12C & 0x20000) && me->f1A4 < 40.0) {
                r = (u8)fn_80022EF0((LcgObj *)e);
                if ((s32)fn_800836A8(e, 4) > r && you->f270 <= you->f218 * 2) {
                    if (me->f11C & 1) {
                        keys |= 0x80;
                    } else {
                        keys |= 0x82;
                    }
                }
            }
            if (keys == 0 && (e->f0 & 0x400)) {
                keys = 8;
            }
        } else {
            if (you->f270 <= you->f218 * 2 && me->f1A4 < 35.0) {
                if (me->f124 & 0x80) {
                    r = (u8)fn_80022EF0((LcgObj *)e);
                    if ((s32)fn_800836A8(e, 0x20) > r && you->f27C != 0) {
                        keys = 0x200;
                    }
                } else if (!(e->f0 & 0x400) || (you->f12C & 0xC0)) {
                    r = (u8)fn_80022EF0((LcgObj *)e);
                    if ((s32)fn_800836A8(e, 0x10) > r && you->f27C != 0) {
                        keys = 0x200;
                    }
                }
            }
            if (e->f0 & 0x400) {
                keys |= 8;
            } else if (me->f1A4 < 40.0 && !(you->f12C & 0x80) && !(me->f120 & 0x10)) {
                if (you->f12C & 0x40) {
                    if (you->f270 < you->f218 * 10) {
                        e->f0 |= 0x400;
                        keys = 0x208;
                    }
                } else if (you->f270 > you->f218 * 5) {
                    if (lbl_801AAFF8.f664->f1C / 12 > (u8)fn_80022EF0((LcgObj *)e)) {
                        e->f0 |= 0x400;
                        keys = 0x208;
                    }
                }
            }
            if (e->f0 & 0x100) {
            guard_throw:
                if (you->f270 <= you->f218 * 2) {
                    if (me->f11C & 1) {
                        keys |= 0x80;
                    } else {
                        keys |= 0x82;
                    }
                }
            } else if ((you->f12C & 0x20000) && you->f270 >= 0) {
                r = (u8)fn_80022EF0((LcgObj *)e);
                if ((s32)fn_800836A8(e, 4) > r && ((you->f12C & 0x02000000) || me->f1A4 < 40.0)) {
                    e->f0 |= 0x100;
                    goto guard_throw;
                }
            }
        }
        if (e->f0 & 0x20) {
            if (e->f0 & 0x40) {
                r = (u8)fn_80022EF0((LcgObj *)e);
                if ((e->fA - 5) * 3 > r) {
                    goto no_action;
                }
            } else if (e->fA > 5) {
                e->f0 |= 0x40;
            }
        }
        if ((me->f120 & 0x8000) || (me->f124 & 0x400) || (me->f1A4 > 40.0 && !(you->f12C & 0x02000000))
            || (you->f12C & 2)) {
            e->f8 = 0;
            break;
        }
        if ((you->f124 & 0x400) && !(you->f120 & 0x80000000) && !(you->f120 & 0x80000)) {
            e->f8 = 0;
            break;
        }
        if (!(you->f120 & 0x80000000)) {
            e->f8 = 0;
            break;
        }
        if (e->f0 & 0x1000) {
            if (you->f26C == 0 && you->f274 >= 0) {
                e->f8 = 0;
            }
        } else if (you->f26C == 0 && (!(keys & 8) || you->f274 >= 0)) {
            e->f8 = 0;
        }
        break;

    found:
        if (e->f1C > e->f1E) {
            if (me->f120 & 0x10) {
                keys = 8;
            }
            e->f20 = -1;
            e->f8 = 1;
            break;
        }
    act:
        if (e->f20 == -1) {
            e->f8 = 0;
        }
        for (i = 0; i < 3; i++) {
            if (e->f30[i] > me->f1A4) {
                break;
            }
        }
        e->f22 = i;
        {
            int lack = 0x100 - lbl_801AAFF8.f664->f1C;
            int sum = fn_80022EF0((LcgObj *)e) & 0xFF;
            sum += fn_80022EF0((LcgObj *)e) & 0xFF;
            e->f1C = lack * sum / 0x2000;
        }
        e->f0 &= ~0x102;
        e->f8 = 4;
    case 4:
        if (!(you->f12C & 2) && (you->f120 & 0x80000000) && !(me->f124 & 0x400) && you->f274 <= 0) {
            e->f0 |= 1;
            if (e->f0 & 2) {
                if (!(me->f120 & 0x10) && !(you->f12C & 0x80) && (you->f12C & 0x40)) {
                    keys = 0x208;
                }
                if (e->f0 & 0x100) {
                act_throw:
                    if (me->f11C & 1) {
                        keys |= 0x80;
                    } else {
                        keys |= 0x82;
                    }
                } else if ((you->f12C & 0x20000) && you->f270 >= 0) {
                    r = (u8)fn_80022EF0((LcgObj *)e);
                    if ((s32)fn_800836A8(e, 4) > r) {
                        e->f0 |= 0x100;
                        goto act_throw;
                    }
                }
            } else {
                r = (u8)fn_80022EF0((LcgObj *)e);
                if ((s32)fn_800836A8(e, 1) > r) {
                    if (me->f1A4 < e->f30[1]) {
                        e->f0 |= 2;
                    }
                } else {
                    e->f0 &= ~1;
                }
            }
            if (me->f120 & 0x10) {
                keys |= 8;
            }
        }
        if (me->f124 & 0x02000000) {
            e->fA++;
        }
        if (me->f120 & 0x8000) {
            if (me->f120 & 0x30000) {
                goto down;
            }
            if ((me->f120 & 0x100000) && (you->f120 & 0x40000000)) {
                e->f8 = 0;
                break;
            }
            if (me->f2AC > 0) {
                e->f8 = 7;
                e->f1C = 0;
                break;
            }
        }
        if ((me->f124 & 0x20000000) && !(me->f120 & 0x8000)) {
            e->f8 = 0;
            break;
        }
        if (e->f1C != 0) {
            e->f1C--;
            break;
        }
        if (e->f0 & 0x200) {
            e->f8 = 0;
            break;
        }
        task->f8 = e->f22 + e->f20 * 4;
        e->f0 &= ~0x10A;
        e->f0 |= 0x10;
        e->f8 = 5;
        break;

    case 5:
        if (ctx->f10->f118 == 0) {
            e->f8 = 0;
        }
        if ((you->f120 & 0x80000000) && !(me->f124 & 0x400) && !(you->f124 & 0x400) && you->f274 <= 0) {
            r = (u8)fn_80022EF0((LcgObj *)e);
            if ((s32)fn_800836A8(e, 1) > r && e->f20 == 3 && !(me->f120 & 0x10000000) && me->f1A4 < e->f30[1]) {
                r = (u8)fn_80022EF0((LcgObj *)e);
                if ((s32)fn_800836A8(e, 2) > r) {
                    e->f0 |= 0x10;
                    goto guard;
                }
            }
        }
        if (me->f124 & 0x02000000) {
            e->fA++;
        }
        if (me->f120 & 0x8000) {
            if (me->f120 & 0x30000) {
                e->f0 |= 0x10;
                goto down;
            }
            if ((me->f120 & 0x100000) && (you->f120 & 0x40000000)) {
                e->f0 |= 0x10;
                e->f8 = 0;
                break;
            }
            if (me->f2AC > 0) {
                e->f0 |= 0x10;
                e->f8 = 7;
                e->f1C = 0;
                break;
            }
        }
        if ((me->f124 & 0x20000000) && !(me->f120 & 0x8000)) {
            e->f0 |= 0x10;
            e->f8 = 0;
        }
        break;

    down:
        e->fA = 0;
        e->f0 &= ~0x40;
        e->f8 = 6;
        r = (u8)fn_80022EF0((LcgObj *)e);
        if (r < 0x20) {
            e->f0 |= 4;
        } else {
            e->f0 &= ~4;
        }
    case 6:
        if ((me->f120 & 0x02000000) && (me->f130 & 0x80000)) {
            e->f8 = 8;
            e->f1C = 0;
            break;
        }
        if (!(me->f120 & 0x30000)) {
            if (me->f1A4 < 40.0) {
                r = (u8)fn_80022EF0((LcgObj *)e);
                if (r < 0xC0) {
                    e->f20 = 4;
                    goto act;
                }
            }
            e->f8 = 0;
            break;
        }
        if (me->f120 & 0x40000) {
            break;
        }
        if (me->f298 < 0) {
            break;
        }
        if (me->f298 == 0) {
            r = (u8)fn_80022EF0((LcgObj *)e);
            if (r < 0x20) {
                keys = 1;
            } else if (r < 0x40) {
                keys = 2;
            } else if (r < 0x60) {
                keys = 4;
            } else if (r < 0x80) {
                keys = 8;
            }
        } else {
            r = (u8)fn_80022EF0((LcgObj *)e);
            if ((e->f0 & 4) && me->f1A4 < 40.0) {
                if ((lbl_801AAFF8.f664->f1C + 0x80) / 2 > r) {
                    keys = 0x20;
                }
            } else if ((lbl_801AAFF8.f664->f1C + 0x20) / 2 > r) {
                if (r & 1) {
                    keys = 2;
                } else {
                    keys = 8;
                }
            }
        }
        break;

    case 7:
        if (me->f2AC == 0 || !(me->f120 & 0x8000)) {
            e->f8 = 0;
            keys = 0x280;
            break;
        }
        switch (e->f1C) {
        case 0:
            r = (u8)fn_80022EF0((LcgObj *)e);
            if ((s32)fn_800836A8(e, 0x40) < r) {
                break;
            }
        case 1:
            if (e->f0 & 0x4000) {
                keys = 0x82;
            } else {
                keys = 0x88;
            }
            e->f0 ^= 0x4000;
            break;
        default:
            r = (u8)fn_80022EF0((LcgObj *)e);
            if (r < 0x40) {
                e->f1C = 1;
            } else {
                e->f1C = 0;
            }
            break;
        }
        break;

    case 8:
        if (!(me->f120 & 0x02000000)) {
            e->f8 = 0;
            break;
        }
        if ((me->f120 & 0x8000) && me->f2A0 <= 0) {
            r = (u8)fn_80022EF0((LcgObj *)e);
            if ((s32)fn_800836A8(e, 8) > r
                && (!(you->f120 & 0x80000000) || you->f270 > you->f218 * 5 || you->f274 > you->f218 * 32)) {
                keys = tbl->airKeys[fn_80022EF0((LcgObj *)e) & 7];
                e->f8 = 0;
            }
        }
        break;
    }
    if ((!(e->f0 & 0x80) && e->f1A > 90) || lbl_801AAFF8.f664->f1C < 0xC0) {
        e->f0 |= 0x80;
    }
    if (e->f0 & 1) {
        keys |= 0x400;
    }
    if (e->f4 & 1) {
        keys &= ~0x480;
    } else if (e->f4 & 2) {
        keys &= ~0x80;
    }
    e->f14 = keys;
    e->f1A++;
}

void fn_80084D50(B87130_A *arg0, s32 arg1, s32 arg2) {
    char *text = jumptable_80186C28;
    B87130_O *o = arg0->f10->o;
    S836 *e = (S836 *)arg0->f14;
    s32 i;
    s32 cur;

    if (((lbl_801FF5F8 & 0x10) && o->f4 == 0) || ((lbl_801FF5F8 & 0x1000) && o->f4 != 0)) {
        fn_80086AC4(arg0, arg1);
        lbl_801FF5F8 &= ~0x1010;
    } else {
        if (o->f4 == 0 && (lbl_801A8C34[9] & 0x800) && (lbl_801A8C34[10] & 0x200)) {
            if (lbl_801FF5F8 & 2) {
                lbl_801FF5F8 ^= 1;
            }
            lbl_801FF5F8 ^= 2;
        }
        if (o->f4 != 0 && (lbl_801A8C34[9] & 0x800) && (lbl_801A8C34[10] & 0x400)) {
            if (lbl_801FF5F8 & 0x200) {
                lbl_801FF5F8 ^= 0x100;
            }
            lbl_801FF5F8 ^= 0x200;
        }
    }
    if (((lbl_801FF5F8 & 1) && o->f4 == 0) || ((lbl_801FF5F8 & 0x100) && o->f4 != 0)) {
        fn_8000885C(o->f4 * 0x140 + 8, 0xF0, 0);
        fn_80008910(9.0f, 12.0f);
        fn_800088F4(0xFF, 0xFF, 0, 0xFF);
        fn_80008924("RANGE :");
        fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
        fn_80008924(text + 0x5CC, e->f30[0], e->f30[1], e->f30[2]);

        cur = lbl_801AAFF8.f664->f1C >> 4;
        fn_80008924(text + 0x5E0);
        for (i = 0; i < 0x10; i++) {
            if (e->f24 & 1) {
                if (e->f0 & 0x2000) {
                    fn_800088F4(0xFF, 0, 0, 0xFF);
                } else {
                    fn_800088F4(0, 0xFF, 0, 0xFF);
                }
            } else if (cur == i) {
                fn_800088F4(0xFF, 0xFF, 0, 0xFF);
            } else {
                fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
            }
            if (i != 0 && i % 8 == 0) {
                fn_80008924(text + 0x5EC);
            }
            fn_80008924("%2x:", e->f38[i]);
        }
        fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
        fn_80008924("\n");

        fn_80008924(text + 0x5F8);
        for (i = 0; i < 0x10; i++) {
            if (e->f24 & 2) {
                if (e->f0 & 0x2000) {
                    fn_800088F4(0xFF, 0, 0, 0xFF);
                } else {
                    fn_800088F4(0, 0xFF, 0, 0xFF);
                }
            } else if (cur == i) {
                fn_800088F4(0xFF, 0xFF, 0, 0xFF);
            } else {
                fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
            }
            if (i != 0 && i % 8 == 0) {
                fn_80008924(text + 0x5EC);
            }
            fn_80008924("%2x:", e->f3c[i]);
        }
        fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
        fn_80008924("\n");

        fn_80008924(text + 0x604);
        for (i = 0; i < 0x10; i++) {
            if (e->f24 & 4) {
                if (e->f0 & 0x2000) {
                    fn_800088F4(0xFF, 0, 0, 0xFF);
                } else {
                    fn_800088F4(0, 0xFF, 0, 0xFF);
                }
            } else if (cur == i) {
                fn_800088F4(0xFF, 0xFF, 0, 0xFF);
            } else {
                fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
            }
            if (i != 0 && i % 8 == 0) {
                fn_80008924(text + 0x5EC);
            }
            fn_80008924("%2x:", e->f40[i]);
        }
        fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
        fn_80008924("\n");

        switch (e->f8) {
        case 0:
            fn_80008924("WAIT_I\n");
            break;
        case 1:
            fn_80008924(" WAIT :");
            fn_800088F4(0xFF, 0xFF, 0, 0xFF);
            fn_80008924("%d", e->f1C);
            fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
            fn_80008924("(%d)\n", e->f1E);
            break;
        case 2:
            fn_80008924("NOACTI\n");
            break;
        case 3:
            fn_80008924("GUARD:");
            if (e->f0 & 0x20) {
                fn_80008924("FG:");
            }
            if (e->f0 & 0x40) {
                fn_800088F4(0xFF, 0, 0, 0xFF);
            } else {
                fn_800088F4(0xFF, 0xFF, 0, 0xFF);
            }
            fn_80008924("%d", e->fA);
            fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
            fn_80008924(text + 0x610);
            cur = lbl_801AAFF8.f664->f1C >> 4;
            for (i = 0; i < 0x10; i++) {
                if ((!(o->f124 & 0x80) && (e->f24 & 0x10)) || ((o->f124 & 0x80) && (e->f24 & 0x20))) {
                    if (e->f0 & 0x2000) {
                        fn_800088F4(0xFF, 0, 0, 0xFF);
                    } else {
                        fn_800088F4(0, 0xFF, 0, 0xFF);
                    }
                } else if (cur == i) {
                    fn_800088F4(0xFF, 0xFF, 0, 0xFF);
                } else {
                    fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                }
                if (i != 0 && i % 8 == 0) {
                    fn_80008924(text + 0x5EC);
                }
                if (o->f124 & 0x80) {
                    fn_80008924("%2x:", e->f4c[i]);
                } else {
                    fn_80008924("%2x:", e->f48[i]);
                }
            }
            fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
            fn_80008924("\n");
            break;
        case 4:
            fn_80008924(text + 0x61C);
            fn_800088F4(0xFF, 0xFF, 0, 0xFF);
            fn_80008924("%d:", e->f1C);
            goto print_action;
        case 5:
            fn_80008924(" ACTI :");
            fn_800088F4(0xFF, 0xFF, 0, 0xFF);
        print_action:
            switch (e->f20) {
            case 0: fn_80008924("MY_DMG"); break;
            case 1: fn_80008924("E_BACK"); break;
            case 2: fn_80008924("E_YOKO"); break;
            case 3: fn_80008924("ACTIVE"); break;
            case 4: fn_80008924("ATTACK"); break;
            case 5: fn_80008924("FREEZE"); break;
            case 6: fn_80008924(" DASH "); break;
            case 7: fn_80008924("QFORWD"); break;
            case 8: fn_80008924("Q_BACK"); break;
            case 9: fn_80008924(" FSIT "); break;
            case 10: fn_80008924(" BSIT "); break;
            case 11: fn_80008924("F_JUMP"); break;
            case 12: fn_80008924("B_JUMP"); break;
            case 13: fn_80008924("FLOAT "); break;
            case 14: fn_80008924(" JUMP "); break;
            case 15: fn_80008924("FORWAR"); break;
            case 16: fn_80008924(" BACK "); break;
            case 17: fn_80008924("GUARD "); break;
            case 18: fn_80008924("GETUP "); break;
            case 19: fn_80008924("U_DOWN"); break;
            case 20: fn_80008924("O_DOWN"); break;
            case 21: fn_80008924("UKEMI "); break;
            case 22: fn_80008924("DAMEGE"); break;
            case 23: fn_80008924(" FUSE "); break;
            case 24: fn_80008924(" TURN "); break;
            }
            fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
            switch (e->f22) {
            case 0: fn_80008924(":SHOR\n"); break;
            case 1: fn_80008924(":MIDL\n"); break;
            case 2: fn_80008924(":LONG\n"); break;
            case 3: fn_80008924(":OVER\n"); break;
            }
            break;
        case 6:
            fn_80008924(" DOWN \n");
            break;
        case 7:
            fn_80008924(" YORO :");
            fn_800088F4(0xFF, 0xFF, 0, 0xFF);
            fn_80008924("%d\n", o->f2AC);
            fn_80008924(text + 0x628);
            for (i = 0; i < 0x10; i++) {
                if (e->f24 & 0x40) {
                    if (e->f0 & 0x2000) {
                        fn_800088F4(0xFF, 0, 0, 0xFF);
                    } else {
                        fn_800088F4(0, 0xFF, 0, 0xFF);
                    }
                } else if (cur == i) {
                    fn_800088F4(0xFF, 0xFF, 0, 0xFF);
                } else {
                    fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                }
                if (i != 0 && i % 8 == 0) {
                    fn_80008924(text + 0x5EC);
                }
                fn_80008924("%2x:", e->f50[i]);
            }
            fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
            fn_80008924("\n");
            break;
        case 8:
            fn_80008924("FLOAT \n");
            fn_800088F4(0xFF, 0xFF, 0, 0xFF);
            fn_80008924(text + 0x634);
            for (i = 0; i < 0x10; i++) {
                if (e->f24 & 8) {
                    if (e->f0 & 0x2000) {
                        fn_800088F4(0xFF, 0, 0, 0xFF);
                    } else {
                        fn_800088F4(0, 0xFF, 0, 0xFF);
                    }
                } else if (cur == i) {
                    fn_800088F4(0xFF, 0xFF, 0, 0xFF);
                } else {
                    fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                }
                if (i != 0 && i % 8 == 0) {
                    fn_80008924(text + 0x5EC);
                }
                fn_80008924("%2x:", e->f44[i]);
            }
            fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
            fn_80008924("\n");
            break;
        }
        fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
        if (((lbl_801FF5F8 & 2) && o->f4 == 0) || ((lbl_801FF5F8 & 0x200) && o->f4 != 0)) {
            e->f14 &= ~0x480;
            fn_80008924(text + 0x640);
        }
        fn_80008910(12.0f, 12.0f);
        fn_8000885C(0, 0, 1);
    }
    if (lbl_801AA1F8[0] != 0) {
        if (o->f4 != 0 && !(lbl_801FF5F8 & 0x10) && (lbl_801A8C34[9] & 0x100) && (lbl_801A8C34[10] & 0x400)) {
            lbl_801FF5F8 ^= 0x1000;
        }
        if (o->f4 == 0 && !(lbl_801FF5F8 & 0x1000) && (lbl_801A8C34[9] & 0x100) && (lbl_801A8C34[10] & 0x200)) {
            lbl_801FF5F8 ^= 0x10;
        }
    }
}

typedef struct DbgWork { u8 p0[0x34]; u32 frame; } DbgWork;
extern DbgWork lbl_801A8D78;
/* on for half of the time, to blink the entry under the cursor */
#define DBG_BLINK (lbl_801A8D78.frame & 8)

/* names of the flags that are set, separated by | */
#define DBG_FLAG_SEPARATOR(n)                   \
    if (n != 0) {                               \
        fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);    \
        fn_80008924("|");                       \
    }
#define DBG_FLAG_NAME(name)                     \
    fn_800088F4(0xFF, 0xFF, 0, 0xFF);           \
    fn_80008924(name)

void fn_80085A34(DbgMenu *m)
{
    char *text = jumptable_80186C28;
    s32 i;
    s32 n;

    fn_8000885C(m->x, m->y, 0);
    fn_80008910(9.0f, 12.0f);
    fn_80008924(text + 0x6D4);
    if (m->flags & 1) {
        switch (m->page) {
        case 0: {
            s32 i;

            fn_80008924("RANGE\n");
            for (i = 0; i < 3; i++) {
                if (m->flags & 2) {
                    if (m->col == i && DBG_BLINK) {
                        fn_800088F4(0xFF, 0, 0, 0xFF);
                    } else {
                        fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                    }
                    fn_80008924("%f:", m->floats[i]);
                } else {
                    if (m->col == i && DBG_BLINK) {
                        fn_800088F4(0xFF, 0xFF, 0, 0xFF);
                    } else {
                        fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                    }
                    fn_80008924("%f:", m->floats[i]);
                }
            }
            fn_80008924("\n");
            break;
        }
        case 1: {
            s32 j;
            s32 i;

            fn_80008924("WAIT\n");
            for (i = 0; i < 0x10; i++) {
                for (j = 0; j < 2; j++) {
                    if (m->flags & 2) {
                        if (m->col == j && m->row == i) {
                            if (DBG_BLINK) {
                                fn_800088F4(0xFF, 0, 0, 0xFF);
                            } else {
                                fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                            }
                        } else if (lbl_801AAFF8.f664->f1C >> 4 == i) {
                            fn_800088F4(0xFF, 0xFF, 0, 0xFF);
                        } else {
                            fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                        }
                        fn_80008924("%d:", m->shorts[i * 2 + j]);
                    } else {
                        if (m->col == j && m->row == i) {
                            if (DBG_BLINK) {
                                fn_800088F4(0xFF, 0xFF, 0, 0xFF);
                            } else {
                                fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                            }
                        } else if (lbl_801AAFF8.f664->f1C >> 4 == i) {
                            fn_800088F4(0xFF, 0xFF, 0, 0xFF);
                        } else {
                            fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                        }
                        fn_80008924("%d:", m->shorts[i * 2 + j]);
                    }
                }
                fn_80008924("\n");
            }
            break;
        }
        case 2:
            fn_80008924(text + 0x6E8);
            goto print_bytes;
        case 3:
            fn_80008924("GUARD\n");
            goto print_bytes;
        case 4:
            fn_80008924("HGUARD\n");
            goto print_bytes;
        case 5:
            fn_80008924("UKEMI\n");
            goto print_bytes;
        case 6:
            fn_80008924("ESCAPE\n");
            goto print_bytes;
        case 7:
            fn_80008924(text + 0x6F4);
            goto print_bytes;
        case 8:
            fn_80008924("LEVER\n");
            goto print_bytes;
        case 9:
            fn_80008924("THROW\n");
            goto print_bytes;
        case 10:
            fn_80008924(text + 0x700);
        print_bytes:
            for (i = 0; i < 0x10; i++) {
                if (i != 0 && i % 8 == 0) {
                    fn_80008924("\n");
                }
                if (m->flags & 2) {
                    if (m->col == i) {
                        if (DBG_BLINK) {
                            fn_800088F4(0xFF, 0, 0, 0xFF);
                        } else {
                            fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                        }
                    } else if (lbl_801AAFF8.f664->f1C >> 4 == i) {
                        fn_800088F4(0xFF, 0xFF, 0, 0xFF);
                    } else {
                        fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                    }
                    fn_80008924("%2x:", m->bytes[i]);
                } else {
                    if (m->col == i) {
                        if (DBG_BLINK) {
                            fn_800088F4(0xFF, 0xFF, 0, 0xFF);
                        } else {
                            fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                        }
                    } else if (lbl_801AAFF8.f664->f1C >> 4 == i) {
                        fn_800088F4(0xFF, 0xFF, 0, 0xFF);
                    } else {
                        fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                    }
                    fn_80008924("%2x:", m->bytes[i]);
                }
            }
            fn_80008924("\n");
            break;
        case 11: {
            s32 i;
            s32 n;
            u32 flags;

            fn_80008924("FLAG : ");
            n = 0;
            flags = *(u32 *)m->params;
            if (flags & 0x200) {
                DBG_FLAG_NAME("NOREACT");
                n++;
            }
            if (flags & 0x20) {
                DBG_FLAG_SEPARATOR(n);
                DBG_FLAG_NAME("FGGUARD");
                n++;
            }
            if (flags & 0x800) {
                DBG_FLAG_SEPARATOR(n);
                DBG_FLAG_NAME("LOWACT");
                n++;
            }
            if (flags & 0x1000) {
                DBG_FLAG_SEPARATOR(n);
                DBG_FLAG_NAME("MATK_GD");
                n++;
            }
            if (flags & 0x2000) {
                DBG_FLAG_SEPARATOR(n);
                if (n != 0 && n % 4 == 0) {
                    fn_80008924(text + 0x70C);
                }
                DBG_FLAG_NAME("TBLMAX");
            }
            fn_80008924("\n\n");
            for (i = 0; i < 5; i++) {
                if (m->value == i && DBG_BLINK) {
                    fn_800088F4(0xFF, 0xFF, 0, 0xFF);
                } else {
                    fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                }
                switch (i) {
                case 0: fn_80008924(text + 0x718); break;
                case 1: fn_80008924(text + 0x724); break;
                case 2: fn_80008924("LOWACT "); break;
                case 3: fn_80008924(text + 0x730); break;
                case 4: fn_80008924("TBLMAX "); break;
                }
            }
            break;
        }
        case 12: {
            s16 flags;

            fn_80008924(text + 0x73C);
            n = 0;
            flags = *m->shorts;
            if (flags & 1) {
                DBG_FLAG_NAME("REACT");
                n++;
            }
            if (flags & 2) {
                DBG_FLAG_SEPARATOR(n);
                DBG_FLAG_NAME("GUARD");
                n++;
            }
            if (flags & 4) {
                DBG_FLAG_SEPARATOR(n);
                DBG_FLAG_NAME("HGUAR");
                n++;
            }
            if (flags & 8) {
                DBG_FLAG_SEPARATOR(n);
                DBG_FLAG_NAME("UKEMI");
                n++;
            }
            if (flags & 0x10) {
                DBG_FLAG_SEPARATOR(n);
                if (n != 0 && n % 4 == 0) {
                    fn_80008924(text + 0x748);
                }
                DBG_FLAG_NAME("ESCAP");
                n++;
            }
            if (flags & 0x20) {
                DBG_FLAG_SEPARATOR(n);
                if (n != 0 && n % 4 == 0) {
                    fn_80008924(text + 0x748);
                }
                DBG_FLAG_NAME("FESCA");
                n++;
            }
            if (flags & 0x40) {
                DBG_FLAG_SEPARATOR(n);
                if (n != 0 && n % 4 == 0) {
                    fn_80008924(text + 0x748);
                }
                DBG_FLAG_NAME("LEVER");
                n++;
            }
            if (flags & 0x80) {
                DBG_FLAG_SEPARATOR(n);
                if (n != 0 && n % 4 == 0) {
                    fn_80008924(text + 0x748);
                }
                DBG_FLAG_NAME("THROW");
                n++;
            }
            if (flags & 0x100) {
                DBG_FLAG_SEPARATOR(n);
                if (n != 0 && n % 4 == 0) {
                    fn_80008924(text + 0x748);
                }
                DBG_FLAG_NAME("UKATK");
            }
            fn_80008924("\n\n");
            for (i = 0; i < 9; i++) {
                if (m->value == i && DBG_BLINK) {
                    fn_800088F4(0xFF, 0xFF, 0, 0xFF);
                } else {
                    fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                }
                switch (i) {
                case 0: fn_80008924("REACT "); break;
                case 1: fn_80008924("GUARD "); break;
                case 2: fn_80008924("HGUAR "); break;
                case 3: fn_80008924("UKEMI "); break;
                case 4: fn_80008924("ESCAP "); break;
                case 5: fn_80008924("FESCA "); break;
                case 6: fn_80008924("LEVER "); break;
                case 7: fn_80008924("THROW "); break;
                case 8: fn_80008924("UKATK "); break;
                }
                if (i != 0 && i % 5 == 0) {
                    fn_80008924("\n");
                }
            }
            break;
        }
        case 13:
            fn_80008924(text + 0x758);
            if (DBG_BLINK) {
                fn_800088F4(0xFF, 0, 0, 0xFF);
            } else {
                fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
            }
            fn_80008924("%2x\n", (u8)m->value);
            break;
        case 14:
            fn_80008924("FILE : ");
            if (m->flags & 2) {
                if (m->col != 0) {
                    if (DBG_BLINK) {
                        fn_800088F4(0xFF, 0, 0, 0xFF);
                    } else {
                        fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                    }
                    fn_80008924("YES\n");
                    fn_80008924(text + 0x764);
                } else {
                    if (DBG_BLINK) {
                        fn_800088F4(0xFF, 0, 0, 0xFF);
                    } else {
                        fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                    }
                    fn_80008924("NO\n");
                }
            } else {
                if (m->col != 0) {
                    if (DBG_BLINK) {
                        fn_800088F4(0xFF, 0xFF, 0, 0xFF);
                    } else {
                        fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                    }
                    fn_80008924("YES\n");
                } else {
                    if (DBG_BLINK) {
                        fn_800088F4(0xFF, 0xFF, 0, 0xFF);
                    } else {
                        fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                    }
                    fn_80008924("NO\n");
                }
            }
            break;
        }
    } else {
        for (i = 0; i < 0x10; i++) {
            if ((s32)m->page == i && DBG_BLINK) {
                fn_800088F4(0xFF, 0xFF, 0, 0xFF);
            } else {
                fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
            }
            switch (i) {
            case 0: fn_80008924("RANGE\n"); break;
            case 1: fn_80008924("WAIT\n"); break;
            case 2: fn_80008924(text + 0x6E8); break;
            case 3: fn_80008924("GUARD\n"); break;
            case 4: fn_80008924("HGUARD\n"); break;
            case 5: fn_80008924("UKEMI\n"); break;
            case 6: fn_80008924("ESCAPE\n"); break;
            case 7: fn_80008924(text + 0x6F4); break;
            case 8: fn_80008924("LEVER\n"); break;
            case 9: fn_80008924("THROW\n"); break;
            case 10: fn_80008924(text + 0x700); break;
            case 11: fn_80008924("FLAG\n"); break;
            case 12: fn_80008924(text + 0x770); break;
            case 13: fn_80008924("DIFFIC\n"); break;
            case 14: fn_80008924("FILE\n"); break;
            case 15: fn_80008924("EXIT\n"); break;
            }
        }
    }
    fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
    fn_80008910(12.0f, 12.0f);
    fn_8000885C(0, 0, 1);
}

extern void fn_800B16DC(void *, void (*)(), s32, s32);
extern s32 fn_800B178C(void *, s32, s32);
extern s32 fn_800B1810(void *, s32, s32);
extern s32 fn_800B1894(void *, s32, s32);
extern s32 fn_800B199C(void *, u32, u32);
extern s32 fn_800B19CC(void *, u32, u32);
extern s32 fn_800B19FC(void *, u32, u32);
extern s32 fn_800B1A2C(void *);

/* One frame of the debug menu: page selection, or editing the open page. */
static inline void DbgMenu_update(DbgMenu *m, S836 *e) {
    if (!(m->flags & 1)) {
        fn_800B1A2C(m);
        if (fn_800B178C(&m->page, 1, 0x10) != 0) {
            m->row = 0;
            m->col = 0;
            m->flags &= ~2;
        }
        if (fn_800B199C(&m->flags, 0x100, 1) != 0) {
            m->value = 0;
        }
        if (fn_800B19CC(&m->flags, 0x200, 1) != 0) {
            m->page = -1;
        }
    } else {
        switch (m->page) {
        case 0:
            m->floats = e->f30;
            fn_800B19FC(&m->flags, 0x100, 2);
            if (m->flags & 2) {
                m->value = m->floats[m->col];
                fn_800B1810(&m->value, 1, 0);
                m->floats[m->col] = m->value;
                fn_800B19CC(&m->flags, 0x200, 2);
            } else {
                fn_800B1894(&m->col, 1, 3);
                fn_800B19CC(&m->flags, 0x200, 1);
            }
            break;
        case 1:
            m->shorts = e->f34;
            fn_800B19FC(&m->flags, 0x100, 2);
            if (m->flags & 2) {
                m->value = ((s16 (*)[2])m->shorts)[m->row][m->col];
                fn_800B1810(&m->value, 1, 0);
                ((s16 (*)[2])m->shorts)[m->row][m->col] = m->value;
                fn_800B19CC(&m->flags, 0x200, 2);
            } else {
                fn_800B178C(&m->row, 1, 0x10);
                fn_800B1894(&m->col, 1, 2);
                fn_800B19CC(&m->flags, 0x200, 1);
            }
            break;
        case 2:
            m->bytes = e->f38;
            goto edit_bytes;
        case 3:
            m->bytes = e->f3c;
            goto edit_bytes;
        case 4:
            m->bytes = e->f40;
            goto edit_bytes;
        case 5:
            m->bytes = e->f44;
            goto edit_bytes;
        case 6:
            m->bytes = e->f48;
            goto edit_bytes;
        case 7:
            m->bytes = e->f4c;
            goto edit_bytes;
        case 8:
            m->bytes = e->f50;
            goto edit_bytes;
        case 9:
            m->bytes = e->f54;
            goto edit_bytes;
        case 10:
            m->bytes = e->f58;
        edit_bytes:
            fn_800B19FC(&m->flags, 0x100, 2);
            if (m->flags & 2) {
                m->value = m->bytes[m->col];
                fn_800B1894(&m->value, 1, 0x100);
                m->bytes[m->col] = m->value;
                fn_800B19CC(&m->flags, 0x200, 2);
            } else {
                if (lbl_801A8C34[8] & 8) {
                    if (m->col >= 8) {
                        m->col -= 8;
                    }
                } else if (lbl_801A8C34[8] & 4) {
                    if (m->col <= 7) {
                        m->col += 8;
                    }
                }
                fn_800B1894(&m->col, 1, 0x10);
                fn_800B19CC(&m->flags, 0x200, 1);
            }
            break;
        case 11:
            m->params = e;
            if (fn_800B199C(&m->flags, 0x100, 2) != 0) {
                switch (m->value) {
                case 0: e->f0 ^= 0x200; break;
                case 1: e->f0 ^= 0x20; break;
                case 2: e->f0 ^= 0x800; break;
                case 3: e->f0 ^= 0x1000; break;
                case 4: e->f0 ^= 0x2000; break;
                }
                m->flags &= ~2;
            }
            fn_800B1894(&m->value, 1, 5);
            fn_800B19CC(&m->flags, 0x200, 1);
            break;
        case 12:
            m->shorts = (s16 *)&e->f24;
            if (fn_800B199C(&m->flags, 0x100, 2) != 0) {
                switch (m->value) {
                case 0: e->f24 ^= 1; break;
                case 1: e->f24 ^= 2; break;
                case 2: e->f24 ^= 4; break;
                case 3: e->f24 ^= 8; break;
                case 4: e->f24 ^= 0x10; break;
                case 5: e->f24 ^= 0x20; break;
                case 6: e->f24 ^= 0x40; break;
                case 7: e->f24 ^= 0x80; break;
                case 8: e->f24 ^= 0x100; break;
                }
                m->flags &= ~2;
            }
            fn_800B1894(&m->value, 1, 9);
            fn_800B19CC(&m->flags, 0x200, 1);
            break;
        case 13:
            m->value = lbl_801AAFF8.f664->f1C;
            fn_800B1894(&m->value, 1, 0x100);
            lbl_801AAFF8.f664->f1C = m->value;
            fn_800B19CC(&m->flags, 0x300, 1);
            break;
        case 14:
            if (m->flags & 2) {
                if (m->col == 0) {
                    m->flags &= ~1;
                }
                m->flags &= ~2;
            } else {
                fn_800B1894(&m->col, 1, 2);
                fn_800B19FC(&m->flags, 0x100, 2);
                fn_800B19CC(&m->flags, 0x200, 1);
            }
            break;
        default:
            m->page = -1;
            break;
        }
        fn_800B1A2C(m);
    }
}

s32 fn_80086AC4(B87130_A *arg0) {
    extern void fn_800072EC(void);
    extern u8 fn_80007108(void);
    extern void fn_80009DF8(void);
    DbgMenu menu;
    DbgMenu *m = &menu;
    B87130_O *o = arg0->f10->o;
    S836 *e = (S836 *)arg0->f14;
    s32 side = o->f4;
    s32 x = side * 0x140 + 8;

    fn_800B16DC(m, fn_80085A34, x, 0x3C);
    m->f84 = e->f30;
    while (1) {
        DbgMenu_update(m, e);
        fn_800072EC();
        if (m->page == -1) {
            return 1;
        }
        fn_80007108();
        fn_80009DF8();
    }
}

void fn_80087130(B87130_A *arg0, s32 arg1, s32 arg2) {
    extern u32 fn_800B3384();
    extern s32 fn_8003625C();
    extern u16 lbl_80186FFC[];
    extern f64 lbl_80200D38;
    extern f64 lbl_80200D50;
    B87130_O *p = arg0->f10->o;
    B87130_O *c = p->f38;
    B87130_E *e = arg0->f14;
    s32 var;
    s32 cnt;
    s32 cond;
    if (lbl_801AA1F8[0] == 0) {
        if (arg2 != 0) {
            var = e->f14;
        } else {
            var = 0;
        }
        if (!(p->f120 & 0xC0000000)) {
            if ((c->f36E & 0x1A00) == 0x1A00) {
                var |= fn_800B3384(c, p, c->f3C->f14) & 3;
            }
            if (p->f120 & 0x8000) {
                if (!(p->f120 & 0x08000000) && (p->f120 & 0x30000) && (e->f4 & 0x40)) {
                    if (e->f1A & 1) {
                        var = 0x20;
                    }
                    e->f4 |= 0x20000000;
                    goto end;
                } else if ((e->f4 & 4) && p->f2AC > 0) {
                    if (e->f0 & 0x4000) {
                        var = 0x82;
                    } else {
                        var = 0x88;
                    }
                    e->f0 ^= 0x4000;
                    e->f4 |= 0x20000000;
                    goto end;
                } else if (e->f4 & 0x3800) {
                    cnt = (e->f4 >> 11) & 7;
                    if (!(c->f120 & 0x20000000) && p->f2B0 == 0x800) {
                        e->fB++;
                        if (cnt == 5) {
                            cond = ((fn_80022EF0((LcgObj *)e) & 0xFF) < 0x40) ? 1 : 0;
                        } else {
                            cond = (cnt <= e->fB) ? 1 : 0;
                        }
                        if (cond != 0) {
                            e->fB = 0;
                            var = cpuGetInputBits(p);
                            e->f4 |= 0x20000000;
                            goto end;
                        }
                    }
                    if (p->f120 & 0x100000) {
                        if (p->f134 & 0x10) {
                            if (!(e->f4 & 0x40000000)) {
                                e->fB++;
                                e->f4 |= 0x40000000;
                                if (cnt == 5) {
                                    cond = ((fn_80022EF0((LcgObj *)e) & 0xFF) < 0x80) ? 1 : 0;
                                } else {
                                    cond = (cnt <= e->fB) ? 1 : 0;
                                }
                                if (cond != 0) {
                                    e->fB = 0;
                                    var = 0x30;
                                    e->f4 |= 0x20000000;
                                    goto end;
                                }
                            }
                        } else if (e->f4 & 0x40000000) {
                            e->f4 &= 0xBFFFFFFF;
                        }
                    }
                } else if (e->fB != 0) {
                    e->fB = 0;
                }
            }
            if ((c->f120 & 0x80000000) && (c->f12C & 0x20000) && c->f270 <= c->f218 * 2 && c->f274 <= 0) {
                if (p->f11C & 1) {
                    var |= 0x80;
                } else {
                    var |= 0x82;
                }
            }
        }
        if (e->f4 & 0xC000) {
            switch (e->f4 & 0xC000) {
            case 0x4000:
                if (c->f20 == 0) fn_80036294((u8 *)c, 0x1E0);
                break;
            case 0x8000:
                if (p->f20 == 0) fn_80036294((u8 *)p, 0x1E0);
                break;
            case 0xC000:
                if (p->f20 == 0) fn_80036294((u8 *)p, 0x1E0);
                if (c->f20 == 0) fn_80036294((u8 *)c, 0x1E0);
                break;
            }
        }
        if (e->f4 & 8) {
            if (e->f4 & 0x10000) {
                if (p->f20 / 16 != 3 && (e->f1A & 1)) {
                    var |= 0x2000;
                }
            } else if (p->f20 == 0 && fn_8003625C(p, 0) != 0 && (e->f1A & 1)) {
                var |= 0x40;
            }
        }
        if (e->f4 & 0x10) {
            if (e->f4 & 0x20) {
                if (!(p->f130 & 0x20000000)) {
                    p->f130 |= 0x20000000;
                }
            } else {
                if (p->f130 & 0x20000000) {
                    p->f130 &= 0xDFFFFFFF;
                }
                if (!(p->f130 & 0x10000000)) {
                    p->f130 |= 0x10000000;
                }
            }
        } else if (p->f130 & 0x30000000) {
            p->f130 &= 0xCFFFFFFF;
        }
        if (e->f4 & 0x380) {
            s32 lvl = (e->f4 >> 7) & 7;
            if ((p->f124 & 0x40000) && c->f144 >= lvl) {
                if ((p->f120 & 0x02000000) && (p->f120 & 0x8000) && p->f2A0 <= 0) {
                    e->f4 |= 0x80000000;
                    var |= 0x30;
                }
            }
            if ((e->f4 & ((1 << 31) | (1 << 10))) == ((1 << 31) | (1 << 10))) {
                if (p->f1A8 > lbl_80200D38) {
                    if (p->f1A8 < lbl_80200D50 && (p->f124 & 0x4000)) {
                        if (p->f20 != 0) {
                            var = lbl_80186FFC[fn_80022EF0((LcgObj *)e) & 7];
                        } else {
                            var = lbl_80186FFC[fn_80022EF0((LcgObj *)e) & 3];
                        }
                    }
                } else {
                    e->f4 &= 0x7FFFFFFF;
                }
            }
        }
        var |= 0x400;
        if (e->f4 & 1) {
            var &= ~0x480;
        } else if ((e->f4 & 2) && !(var & 0x200)) {
            var &= ~0x80;
        }
end:
        e->f14 = var;
        e->f1A++;
    }
}
