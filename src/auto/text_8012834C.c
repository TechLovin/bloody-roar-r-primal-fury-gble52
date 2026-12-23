// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct { u16 count; u16 start; } IdxEnt;
typedef struct { s32 val; u16 key; u16 cnt; } CacheEnt;
typedef struct {
    u8 pad[0x5A00];
    IdxEnt idx[512];
    CacheEnt ent[0x800];
} Cache;
extern Cache lbl_801E3F30;
extern u16 lbl_801FFD10;
void fn_80137D80();
void fn_80137D48();

void fn_80137D80(void);
void fn_80137D48(void);
s32 fn_8012834C(u16 key, s32 val) {
    Cache *c = &lbl_801E3F30;
    IdxEnt *ix;
    u16 n;
    s32 s;
    s32 pos;
    s32 i;
    s32 j;
    IdxEnt *ip;
    CacheEnt *e;

    fn_80137D80();
    ix = &c->idx[(key >> 6) & 0x3FF];
    n = ix->count;
    if (n == 0) {
        s = lbl_801FFD10;
        ix->start = s;
        pos = s;
    } else {
        s = ix->start;
        e = c->ent;
        i = 0;
        while (i < n && e[s + i].key < key) {
            i++;
        }
        if (i < n) {
            pos = s + i;
            if (key == e[pos].key) {
                e[pos].cnt++;
                fn_80137D48();
                return 0;
            }
        } else {
            pos = s + i;
        }
    }
    if (lbl_801FFD10 < 0x800) {
        ip = c->idx;
        for (i = 0; i < 512; i++) {
            if (ip[i].start > s) {
                ip[i].start++;
            }
        }
        e = c->ent;
        for (j = lbl_801FFD10 - 1; j >= pos; j--) {
            e[j + 1] = e[j];
        }
        e[pos].key = key;
        e[pos].val = val;
        e[pos].cnt = 1;
        c->idx[(key >> 6) & 0x3FF].count++;
        lbl_801FFD10++;
        fn_80137D48();
        return 1;
    }
    fn_80137D48();
    return 0;
}
