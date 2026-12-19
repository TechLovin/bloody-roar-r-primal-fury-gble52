// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct N { struct N *next; int pad[1]; u16 pad2; u16 key; int val; } N;
extern N *lbl_801FFCB8;
extern N *lbl_801FFCBC;
void fn_8011FC94(int);

void fn_8011FE64(u16 arg0) {
    N *p;
    for (p = lbl_801FFCBC; p != 0; p = p->next) {
        if (p->key == arg0) fn_8011FC94(p->val);
    }
    for (p = lbl_801FFCB8; p != 0; p = p->next) {
        if (p->key == arg0) fn_8011FC94(p->val);
    }
}
