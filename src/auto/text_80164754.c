/* 0x80164754-0x80164C90. File name from function sizes that match Melee's sysdolphin. GUESS */
#include "common.h"
#include "auto/text_80163B40.h"
#include "auto/text_80164754.h"
#include "sysdolphin/baselib/list.h"
#include "sysdolphin/baselib/memory.h"


static GXColor perfGraphBackColor = { 64, 64, 64, 0 };
static HSD_SList *perfGraphs;

void perfGraphAddSorted(PerfGraphFunc func, s32 order) {
    HSD_SList *prev = NULL;
    HSD_SList *n = perfGraphs;
    PerfGraph *p;
    while (n != NULL) {
        PerfGraph *d = n->data;
        if (func == d->func) {
            return;
        }
        if (d->order <= order) {
            prev = n;
        }
        n = n->next;
    }
    p = HSD_MemAlloc(sizeof(PerfGraph));
    p->func = func;
    p->order = order;
    if (prev != NULL) {
        HSD_SListAllocAndAppend(prev, p);
    } else {
        perfGraphs = HSD_SListAllocAndPrepend(perfGraphs, p);
    }
}

void perfGraphAdd(PerfGraphFunc func) {
    perfGraphAddSorted(func, 0x80);
}

void perfGraphRemove(PerfGraphFunc func) {
    HSD_SList *n = perfGraphs;
    HSD_SList *prev = NULL;
    while (n != NULL) {
        PerfGraph *d = n->data;
        if (func == d->func) {
            HSD_Free(d);
            if (prev != NULL) {
                prev->next = HSD_SListRemove(n);
            } else {
                perfGraphs = HSD_SListRemove(n);
            }
            return;
        }
        prev = n;
        n = n->next;
    }
}

static inline s32 TotalCount801648A8(StatNode *t) {
    s32 sum = 0;
    s32 i;
    s32 cnt;

    for (i = 0; (cnt = t->u.bar[i].cnt) > 0; i++) {
        sum += cnt;
    }
    return sum;
}

static inline s32 TextLength801648A8(void *t) {
    s8 *b = t;
    s32 n;
    s32 i;
    s32 len;

    if (b + 8 == NULL) {
        return 0;
    }
    n = 0;
    len = strlen(b + 8);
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

void perfGraphDraw(void) {
    GXColor white = {255, 255, 255, 255};
    f32 step;
    f32 y;
    s32 col = 0x3C;
    s32 first = 1;
    HSD_SList *l;
    y = 1.0f;
    step = y;
    for (l = perfGraphs; l != NULL; l = l->next) {
        StatNode *t = ((PerfGraph *) l->data)->func(l->data);
        for (; t != NULL; t = t->next) {
            if (first != 0) {
                if (perfGraphBackColor.a != 0) {
                    perfGraphSetup(6, 10.0f, 10.0f);
                    DrawRectangle(perfGraphBackColor, -10.0f, 5.0f, 620.0f, 10.0f);
                }
                first = 0;
            }
            switch (t->type) {
            case 0: {
                s32 n = TextLength801648A8(t);
                if (col + n > 0x3C) {
                    y -= step;
                    col = 0;
                    if (perfGraphBackColor.a != 0) {
                        DrawRectangle(perfGraphBackColor, -10.0f, 10.0f * y - 5.0f, 620.0f, 10.0f);
                    }
                }
                perfGraphSetup(6, 10.0f, 10.0f);
                perfGraphDrawString((s8 *)t->u.text, white, col * 10, 10.0f * y);
                col = n + col;
                col += 2;
                break;
            }
            case 2: {
                f32 f;
                if (col != 0) {
                    y -= 0.5;
                    if (perfGraphBackColor.a != 0) {
                        DrawRectangle(perfGraphBackColor, -10.0f, 10.0f * y - 5.0f, 620.0f, 5.0f);
                    }
                }
                perfGraphSetup(0x18, 10.0f, 10.0f);
                f = 10.0f * y + 2.0f;
                perfGraphDrawBar(t->u.key, 0.0f, f, 600.0f, f);
                col = 0x3C;
                break;
            }
            case 1: {
                s32 sum = TotalCount801648A8(t);
                if (sum > 0) {
                    f32 yy, x, x0;
                    s32 i;
                    s32 cnt;
                    if (col != 0) {
                        y -= 0.5;
                        if (perfGraphBackColor.a != 0) {
                            DrawRectangle(perfGraphBackColor, -10.0f, 10.0f * y - 5.0f, 620.0f, 5.0f);
                        }
                    }
                    perfGraphSetup(0xC, 10.0f, 10.0f);
                    yy = 10.0f * y + 2.0f;
                    x = 0.0f;
                    for (i = 0; (cnt = t->u.bar[i].cnt) > 0; i++) {
                        f32 scale = 600.0f / sum;
                        x0 = x;
                        x += scale * cnt;
                        perfGraphDrawScale(t->u.bar[i].col, x0, yy, x, yy, t->u.bar[i].cnt);
                    }
                    col = 0x3C;
                }
                break;
            }
            }
        }
    }
}
