// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct Ent801280C8 {
    u16 id;
    u16 count;
    u8 *data;
} Ent801280C8;

typedef struct Grp801280C8 {
    u8 pad[0xA200];
    Ent801280C8 ents[128];
} Grp801280C8;

extern Grp801280C8 lbl_801E3F30;
extern u16 lbl_801FFD12;
void fn_80137D80(void);
void fn_80137D48(void);
