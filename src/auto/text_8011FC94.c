// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct HNode { struct HNode *next; u8 pad4[5]; u8 idx; u8 padA[2]; u32 key; } HNode;
typedef struct LNode { struct LNode *next; u32 pad4; s32 id; } LNode;
typedef struct HEnt { struct HEnt *next; struct HEnt *prev; u8 state; u8 pad9[0xE64 - 9]; LNode *lists[2]; LNode *list2; u8 padE70[0xEDC - 0xE70]; u32 flagsEDC; } HEnt;
extern HNode *lbl_801FFCB8;
extern HNode *lbl_801FFCBC;
extern HEnt *lbl_801FFCB4;
extern char lbl_801D3DD8[];
extern void fn_8012DB94(s32);
extern void fn_8011E9C0(HEnt *);
