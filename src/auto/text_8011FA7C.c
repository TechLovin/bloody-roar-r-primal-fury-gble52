/* Functions from 0x8011FA7C to 0x8011FAE0, found by decomp-toolkit. */
#include "common.h"
typedef struct Node {
    struct Node *next;
    struct Node *prev;
    char state;
} Node;
