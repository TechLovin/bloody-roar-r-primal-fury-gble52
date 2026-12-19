// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct N8011EB90 {
    struct N8011EB90 *next;
    struct N8011EB90 *prev;
    s32 arg;
    s32 limit;
    u8 idx;
} N8011EB90;
typedef struct {
    s32 v[2];
    char pad[0x38 - 8];
} T8011EB90_unused;
typedef struct {
    struct { s32 v; s32 w; } e[2];
    char pad[0x38 - 16];
} T8011EB90;
typedef struct {
    char pad0[0xE64];
    N8011EB90 *head[2];
    N8011EB90 *tail;
    char pad1[0x150C - 0xE70];
    T8011EB90 tbl[4];
} P8011EB90;

extern P8011EB90 *lbl_801FFCA0;
extern void fn_80124308(s32);

s32 fn_8011EB90(void) {
    N8011EB90 *n, *t;
    u32 i;
    s32 r;
    for (i = 0; i < 2; i++) {
        n = lbl_801FFCA0->head[i];
        if (n != 0) {
            do {
                if (n->limit > ((struct { s32 v; s32 w; } *)&lbl_801FFCA0->tbl[n->idx])[i].v) {
                    break;
                }
                fn_80124308(n->arg);
                t = n->next;
                lbl_801FFCA0->head[i] = t;
                if (t != 0) {
                    lbl_801FFCA0->head[i]->prev = 0;
                }
                t = lbl_801FFCA0->tail;
                n->next = t;
                if (t != 0) {
                    lbl_801FFCA0->tail->prev = n;
                }
                lbl_801FFCA0->tail = n;
                n = lbl_801FFCA0->head[i];
            } while (n != 0);
        }
    }
    r = 1;
    if (lbl_801FFCA0->head[0] == 0 && lbl_801FFCA0->head[1] == 0) {
        r = 0;
    }
    return r;
}
