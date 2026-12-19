// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct Node801339 {
    struct Node801339 *next;
    u8 pad4[0xC];
    u32 flags;
    u8 pad14[0x30];
    u16 id;
} Node801339;
typedef struct Ent801339 {
    u16 id;
    u8 pad[8];
} Ent801339;

extern Node801339 *lbl_801FFDD4;
extern u8 lbl_801FFCC0;
void fn_80133968(void *);
void fn_80137D48(void);
void fn_80137D80(void);
void fn_801339D8(Ent801339 *arg0, u32 arg1) {
    Node801339 *n = lbl_801FFDD4;
    while (n != NULL) {
        Node801339 *next = n->next;
        u32 i;
        Ent801339 *e = arg0;
        for (i = 0; i < arg1; i++, e++) {
            if (n->id == e->id) {
                if (lbl_801FFCC0 != 0) {
                    fn_80137D80();
                    if (n->flags & 0x10000) {
                        fn_80133968(n);
                    }
                    fn_80137D48();
                }
                break;
            }
        }
        n = next;
    }
}
