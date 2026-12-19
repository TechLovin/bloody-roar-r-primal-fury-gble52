/* Functions from 0x80133A88 to 0x80133CB4, found by decomp-toolkit. */
#include "common.h"

typedef struct Node80133A88 {
    struct Node80133A88 *next;
    f32 time;
    void *obj;
} Node80133A88;

typedef struct {
    u32 key;
    u32 unk4;
    Node80133A88 *head;
} Key80133A88;

typedef struct {
    char pad0[0x50];
    Key80133A88 keys[0x29];
    char pad1[0x550 - 0x50 - 0x29 * 0xC];
    Node80133A88 nodes[1];
} Tbl80133A88;

typedef struct {
    char pad[0x40];
    u32 id;
} Obj80133A88;

extern Tbl80133A88 lbl_801F0228;
extern u8 lbl_801FFDEA;
extern u8 lbl_801FFDEC;
