/* musyx/runtime/hw_memory.c: 0x80137DF8-0x80137E4C. MusyX, the sound library; file and function names from the public MusyX source (AxioDL/musyx), whose compiled code matches (docs/library_functions.tsv). */
#include "common.h"

void salMalloc(void) {
    extern M2C_UNK (*lbl_801FFDF4)();
    lbl_801FFDF4();
}

void salFree(int a) {
    extern struct { int a; void (*f)(int); } lbl_801FFDF4;
    lbl_801FFDF4.f(a);
}
