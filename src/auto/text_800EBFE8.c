// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

void __destroy_global_chain(void) {
    extern struct DC { struct DC *next; void (*destructor)(void *, short); void *object; } *__global_destructor_chain;
    struct DC *gdc;
    while ((gdc = __global_destructor_chain) != 0) {
        __global_destructor_chain = gdc->next;
        gdc->destructor(gdc->object, -1);
    }
}
