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
