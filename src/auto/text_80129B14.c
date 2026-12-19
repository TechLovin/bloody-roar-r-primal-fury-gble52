// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#define RD32(p, o) ((p)[o] | ((p)[(o) + 1] << 8) | ((p)[(o) + 2] << 16) | ((p)[(o) + 3] << 24))
#define RD16(p, o) ((u16)((p)[o] | ((p)[(o) + 1] << 8)))
