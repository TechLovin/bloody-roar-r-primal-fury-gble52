/* 0x801636FC-0x80163B40. File name from function sizes that match Melee's sysdolphin. GUESS */
#include "common.h"

typedef struct P8 { u8 *a; u8 *b; s32 c, d, e, f, g; u16 h; u16 pad; s32 i, j, k; s32 t0, t1; } P8;
typedef struct L163Node { struct L163Node *next; u8 cnt; u8 pad[3]; u32 *vals; } L163Node;
typedef struct L163Pair { u32 a, b; } L163Pair;
typedef struct L163Cfg { u8 a; u8 b; u8 c; u8 d; L163Node *list; } L163Cfg;
extern s32 fn_80157BD0(s32);
typedef struct Nd161 Nd161;
typedef struct Ty161 Ty161;

struct Ty161 { u8 pad0[2]; u8 idx; u8 pad3[9]; Ty161 *parent; u8 pad10[8]; Nd161 *head; };
typedef struct Fl161 { u8 a:1; u8 b:1; u8 c:1; u8 rest:5; } Fl161;

struct Nd161 { Nd161 *next0; Nd161 *next; Nd161 *prev; u8 lvl; u8 pad2[3]; Ty161 *type; };
typedef struct N163 { u16 id; u8 idx; u8 pad; struct N163 *next0; struct N163 *next; struct N163 *prev; } N163;
extern void *lbl_801FFFD4;
extern u8 *lbl_801FFFE4;
typedef struct LNode { struct LNode *next; u8 val; } LNode;
void fn_801543A0(void *, int, int);
void fn_801543A0(void *arg0, int arg1, int arg2);
s32 fn_80157BD0(s32 arg0);
extern Fl161 lbl_801FC338[];
extern u8 lbl_801FC30C[];
extern Nd161 *lbl_801FFFF8;
extern N163 **lbl_801FFFEC;
extern s32 lbl_801FF3D0;
extern void *lbl_801FFFD4;
void fn_801636FC(void *arg0) {
    s32 var_r0;
    u16 temp_r4;
    void *temp_r4_2;
    void *temp_r4_3;

    if (arg0 != NULL) {
        temp_r4 = M2C_FIELD(arg0, u16 *, 4);
        var_r0 = temp_r4 == 0xFFFF;
        switch (var_r0) {
        case 0:
            M2C_FIELD(arg0, u16 *, 4) = (u16) (temp_r4 - 1);
            var_r0 = temp_r4 == 0;
            break;
        default:
            break;
        }
        if ((var_r0 != 0) && (arg0 != NULL)) {
            temp_r4_2 = M2C_FIELD(arg0, void **, 0);
            M2C_FIELD(temp_r4_2, M2C_UNK (**)(void *, void *), 0x30)(arg0, temp_r4_2);
            temp_r4_3 = M2C_FIELD(arg0, void **, 0);
            M2C_FIELD(temp_r4_3, M2C_UNK (**)(void *, void *), 0x34)(arg0, temp_r4_3);
        }
    }
}

void fn_8016379C(void *arg0) {
    s32 var_r0;
    u16 temp_r4;
    void *temp_r4_2;
    void *temp_r4_3;

    if (arg0 != NULL) {
        temp_r4 = M2C_FIELD(arg0, u16 *, 4);
        var_r0 = temp_r4 == 0xFFFF;
        switch (var_r0) {
        case 0:
            M2C_FIELD(arg0, u16 *, 4) = (u16) (temp_r4 - 1);
            var_r0 = temp_r4 == 0;
            break;
        default:
            break;
        }
        if ((var_r0 != 0) && (arg0 != NULL)) {
            temp_r4_2 = M2C_FIELD(arg0, void **, 0);
            M2C_FIELD(temp_r4_2, M2C_UNK (**)(void *, void *), 0x30)(arg0, temp_r4_2);
            temp_r4_3 = M2C_FIELD(arg0, void **, 0);
            M2C_FIELD(temp_r4_3, M2C_UNK (**)(void *, void *), 0x34)(arg0, temp_r4_3);
        }
    }
}

void fn_8016383C(s32 arg0) {
    s8 fn_80163884(s32, char *);
    extern char lbl_801A7DC0[];
    extern s8 lbl_80200008;
    extern s8 lbl_80200009;
    extern s8 lbl_8020000A;
    extern s8 lbl_8020000B;
    s8 v;

    v = fn_80163884(arg0, lbl_801A7DC0);
    lbl_8020000B = v;
    lbl_8020000A = ++v;
    lbl_80200009 = v++;
    lbl_80200008 = v;
}

s32 fn_80163884(char *arg0, LNode *arg1) {
    LNode **p = (LNode **)(arg0 + 4);
    s32 sum = 0;
    while (*p != NULL) {
        sum += (*p)->val;
        p = (LNode **)*p;
    }
    *p = arg1;
    (*p)->next = NULL;
    return sum;
}

void fn_801638BC(void *arg0) {
    typedef struct { s32 a; s32 b; } P8;
    *(P8 *)arg0 = *(P8 *)&lbl_801FF3D0;
}

#pragma push
#pragma dont_inline on
void fn_801638D0(L163Cfg *cfg) {
    extern L163Pair lbl_801FFFC8;
    extern u32 *lbl_801FFFD0;
    extern s32 lbl_801FFFD8, lbl_801FFFDC, lbl_801FFFFC;
    extern s32 *lbl_801FFFE0, *lbl_801FFFE8, *lbl_80200000, *lbl_80200004;
    extern u8 lbl_801FC2E0[], lbl_801FC30C[];
    s32 i, j, n, k;
    L163Node *p;
    fn_8016383C((s32)cfg);
    lbl_801FFFC8 = *(L163Pair *)cfg;
    lbl_801FFFEC = (N163 **)fn_80157BD0((cfg->a + 1) * 4);
    lbl_801FFFE8 = (s32 *)fn_80157BD0((cfg->a + 1) * 4);
    for (i = 0; i < cfg->a + 1; i++) {
        lbl_801FFFE8[i] = 0;
        lbl_801FFFEC[i] = 0;
    }
    lbl_801FFFE4 = (u8 *)fn_80157BD0((cfg->b + 2) * 4);
    lbl_801FFFE0 = (s32 *)fn_80157BD0((cfg->b + 2) * 4);
    for (i = 0; i < cfg->b + 2; i++) {
        lbl_801FFFE0[i] = 0;
        ((s32 *)lbl_801FFFE4)[i] = 0;
    }
    lbl_80200000 = (s32 *)fn_80157BD0((cfg->c + 1) * 4);
    for (i = 0; i < cfg->c + 1; i++) {
        lbl_80200000[i] = 0;
    }
    lbl_80200004 = (s32 *)fn_80157BD0((cfg->a + 1) * ((cfg->c + 1) * 4));
    for (i = 0; i < (cfg->c + 1) * (cfg->a + 1); i++) {
        lbl_80200004[i] = 0;
    }
    fn_801543A0(lbl_801FC2E0, 0x38, 4);
    fn_801543A0(lbl_801FC30C, 0x18, 4);
    n = 0;
    for (p = cfg->list; p != NULL; p = p->next) {
        n += p->cnt;
    }
    if (n != 0) {
        lbl_801FFFD0 = (u32 *)fn_80157BD0(n * 4);
        k = 0;
        for (p = cfg->list; p != NULL; p = p->next) {
            for (j = 0; j < p->cnt; j++) {
                lbl_801FFFD0[k] = p->vals[j];
                k++;
            }
        }
    } else {
        lbl_801FFFD0 = 0;
    }
    lbl_801FFFFC = 0;
    lbl_801FFFDC = 0;
    lbl_801FFFF8 = 0;
    *(s32 *)lbl_801FC338 = 0;
    lbl_801FFFD8 = 0;
    lbl_801FFFD4 = 0;
}
#pragma pop
