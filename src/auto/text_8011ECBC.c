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
