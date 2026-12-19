// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct N8011ECBC {
    struct N8011ECBC *next;
    struct N8011ECBC *prev;
    s32 arg;
} N8011ECBC;
typedef struct {
    char pad[0xE64];
    N8011ECBC *head[2];
    N8011ECBC *tail;
} P8011ECBC;

extern P8011ECBC *lbl_801FFCA0;
extern void fn_80124308(s32);
void fn_8011ECBC(void) {
    N8011ECBC *n, *next, *t;
    u32 i;
    for (i = 0; i < 2; i++) {
        for (n = lbl_801FFCA0->head[i]; n != 0; n = next) {
            next = n->next;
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
        }
    }
}
