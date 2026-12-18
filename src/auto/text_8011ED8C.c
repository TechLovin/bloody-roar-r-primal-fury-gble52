/* Functions from 0x8011ED8C to 0x8011EEF4, found by decomp-toolkit. */
#include "common.h"
typedef struct N { struct N *next; struct N *prev; u32 u8_; u32 id; } N;
typedef struct H { char pad[0xE6C]; N *head; } H;
extern H *lbl_801FFCA0;
extern N *lbl_801FFCA4;
extern u32 lbl_801FFCB0;
extern N *lbl_801FFCB8;
extern N *lbl_801FFCBC;
extern char lbl_801D51D8[];
