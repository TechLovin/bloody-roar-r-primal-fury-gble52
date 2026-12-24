/* 0x80164754-0x80164C90. File name from function sizes that match Melee's sysdolphin. GUESS */
#include "common.h"

extern s32 HSD_MemAlloc(s32);
typedef struct { u8 r, g, b, a; } Col801643D8;
typedef struct { f32 t; u8 c[4]; } Key801643D8;
typedef struct ListNode80164 {
    struct ListNode80164 *next;
    u32 *data;
} ListNode80164;
extern ListNode80164 *lbl_80200010;
extern ListNode80164 *HSD_SListAllocAndPrepend(ListNode80164 *, void *);
extern void fn_80164754(u32 arg0, s32 arg1);
typedef struct Pair801648A8 { s32 cnt; s32 val; } Pair801648A8;
typedef struct Txt801648A8 {
    struct Txt801648A8 *next;
    s32 type;
    Pair801648A8 p[1];
} Txt801648A8;
typedef struct Obj801648A8 { void **vt; } Obj801648A8;
typedef struct Lst801648A8 { struct Lst801648A8 *next; Obj801648A8 *obj; } Lst801648A8;
extern u8 lbl_801FF3E8[4];
typedef struct ObjF801648A8 { struct Txt801648A8 *(*f)(void *); } ObjF801648A8;
void HSD_Free(void *);
void HSD_Free(void *);
int HSD_SListAllocAndAppend(void *arg0, int arg1);

ListNode80164 *HSD_SListAllocAndPrepend(ListNode80164 *arg0, void *arg1);
s32 HSD_SListRemove(s32 *arg0);
void HSD_Free(void *arg0);
s32 HSD_MemAlloc(s32 arg0);
void DrawRectangle(u8 *arg0, f32 x, f32 y, f32 w, f32 h);
void fn_80163FC4(u8 arg0, f32 farg0, f32 farg1);
s32 fn_80164088(s8 *str, u8 *col, f32 x, f32 y);
void fn_801643D8(Key801643D8 *p, f32 x0, f32 y0, f32 x1, f32 y1);
void fn_801644E8(u8 *arg0, f32 x0, f32 y0, f32 x1, f32 y1, f32 n);
void fn_80164754(u32 arg0, s32 arg1) {
    ListNode80164 *prev = NULL;
    ListNode80164 *n = lbl_80200010;
    u32 *p;
    while (n != NULL) {
        u32 *d = n->data;
        if (arg0 == d[0]) {
            return;
        }
        if ((s32)d[1] <= arg1) {
            prev = n;
        }
        n = n->next;
    }
    p = (u32 *)HSD_MemAlloc(8);
    p[0] = arg0;
    p[1] = arg1;
    if (prev != NULL) {
        HSD_SListAllocAndAppend(prev, (int)p);
    } else {
        lbl_80200010 = HSD_SListAllocAndPrepend(lbl_80200010, p);
    }
}

extern ListNode80164 *lbl_80200010;
extern void fn_80164754(u32 arg0, s32 arg1);
void fn_801647FC(u32 arg0) {
    fn_80164754(arg0, 0x80);
}

void fn_80164820(u32 arg0) {
    ListNode80164 *n = lbl_80200010;
    ListNode80164 *prev = NULL;
    while (n != NULL) {
        u32 *d = n->data;
        if (arg0 == d[0]) {
            HSD_Free(d);
            if (prev != NULL) {
                prev->next = (ListNode80164 *)HSD_SListRemove((s32 *)n);
            } else {
                lbl_80200010 = (ListNode80164 *)HSD_SListRemove((s32 *)n);
            }
            return;
        }
        prev = n;
        n = n->next;
    }
}

static inline s32 TextLength801648A8(void *t) {
    s8 *b = t;
    s32 n = 0;
    s32 i;
    s32 len;

    if (b + 8 == NULL) {
        return 0;
    }
    len = strlen((char *)b + 8);
    for (i = n; i < len; i++) {
        if (b[i + 8] != '\\') {
            n++;
        } else {
            switch (b[++i + 8]) {
            case 'c':
            case 'C':
                i += 6;
                break;
            }
        }
    }
    return n;
}

void fn_801648A8(void) {
    Col801643D8 sp28 = {255, 255, 255, 255};
    Col801643D8 sp24;
    Col801643D8 sp1C, sp18, sp14, sp10, spC, sp8;
    Col801643D8 *q1C = &sp1C, *q18 = &sp18, *q14 = &sp14, *q10 = &sp10, *qC = &spC, *q8 = &sp8;
    f32 y;
    f32 step;
    s32 col = 0x3C;
    s32 first = 1;
    Lst801648A8 *l;
    y = 1.0f;
    step = y;
    for (l = (Lst801648A8 *)lbl_80200010; l != NULL; l = l->next) {
        Txt801648A8 *t = ((ObjF801648A8 *)l->obj)->f(l->obj);
        for (; t != NULL; t = t->next) {
            if (first != 0) {
                if (lbl_801FF3E8[3] != 0) {
                    fn_80163FC4(6, 10.0f, 10.0f);
                    sp1C = *(Col801643D8 *)lbl_801FF3E8;
                    DrawRectangle((u8 *)q1C, -10.0f, 5.0f, 620.0f, 10.0f);
                }
                first = 0;
            }
            switch (t->type) {
            case 0: {
                s32 n = TextLength801648A8(t);
                if (col + n > 0x3C) {
                    y -= step;
                    col = 0;
                    if (lbl_801FF3E8[3] != 0) {
                        sp18 = *(Col801643D8 *)lbl_801FF3E8;
                        DrawRectangle((u8 *)q18, -10.0f, 10.0f * y - 5.0f, 620.0f, 10.0f);
                    }
                }
                fn_80163FC4(6, 10.0f, 10.0f);
                sp14 = sp28;
                fn_80164088((s8 *)t->p, (u8 *)q14, (f32)(col * 10), 10.0f * y);
                col = n + col + 2;
                break;
            }
            case 2: {
                f32 f;
                if (col != 0) {
                    y = y - 0.5;
                    if (lbl_801FF3E8[3] != 0) {
                        sp10 = *(Col801643D8 *)lbl_801FF3E8;
                        DrawRectangle((u8 *)q10, -10.0f, 10.0f * y - 5.0f, 620.0f, 5.0f);
                    }
                }
                fn_80163FC4(0x18, 10.0f, 10.0f);
                f = 10.0f * y + 2.0f;
                fn_801643D8((void *)t->p, 0.0f, f, 600.0f, f);
                col = 0x3C;
                break;
            }
            case 1: {
                s32 sum = 0;
                s32 i;
                for (i = 0; t->p[i].cnt > 0; i++) {
                    sum += t->p[i].cnt;
                }
                if (sum > 0) {
                    f32 yy, x;
                    if (col != 0) {
                        y = y - 0.5;
                        if (lbl_801FF3E8[3] != 0) {
                            spC = *(Col801643D8 *)lbl_801FF3E8;
                            DrawRectangle((u8 *)qC, -10.0f, 10.0f * y - 5.0f, 620.0f, 5.0f);
                        }
                    }
                    fn_80163FC4(0xC, 10.0f, 10.0f);
                    yy = 10.0f * y + 2.0f;
                    x = 0.0f;
                    for (i = 0; t->p[i].cnt > 0; i++) {
                        f32 x0 = x;
                        sp8 = *(Col801643D8 *)&t->p[i].val;
                        x += (600.0f / (f32)sum) * (f32)t->p[i].cnt;
                        fn_801644E8((u8 *)q8, x0, yy, x, yy, (f32)t->p[i].cnt);
                    }
                    col = 0x3C;
                }
                break;
            }
            }
        }
    }
}
