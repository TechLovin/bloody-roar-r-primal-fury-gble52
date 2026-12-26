/* 0x80153EAC-0x80154480. File name from an assert. */
#include "common.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/initialize.h"
#include "sysdolphin/baselib/memory.h"
#include "sysdolphin/baselib/objalloc.h"

typedef struct ObjHeap {
    /* 0x00 */ u32 top;
    /* 0x04 */ u32 curr;
    /* 0x08 */ u32 size;
    /* 0x0C */ u32 remain;
} ObjHeap;
static ObjHeap objHeap = { 0, 0, -1, -1 };

static HSD_ObjAllocData *objAllocList;

void HSD_ObjSetHeap(s32 size, s32 top) {
    objHeap.top = objHeap.curr = top;
    objHeap.size = objHeap.remain = size;
}

void objHeapGetInfo(s32 *size, s32 *top) {
    if (size != NULL) {
        *size = objHeap.size;
    }
    if (top != NULL) {
        *top = objHeap.top;
    }
}

s32 objAllocGetTotal(void) {
    s32 sum = 0;
    HSD_ObjAllocData *data = objAllocList;
    while (data != NULL) {
        sum += data->size * (data->used + data->free);
        data = data->next;
    }
    return sum;
}

s32 objHeapGetFree(void) {
    if (objHeap.top != 0) {
        return objHeap.remain;
    }
    return OSCheckHeap(HSD_GetHeap());
}

s32 objAllocGetUsed(void) {
    s32 sum = 0;
    HSD_ObjAllocData *data = objAllocList;
    while (data != NULL) {
        sum += data->size * data->used;
        data = data->next;
    }
    return sum;
}

s32 objAllocGetFree(void) {
    s32 sum = 0;
    HSD_ObjAllocData *data = objAllocList;
    while (data != NULL) {
        sum += data->size * data->free;
        data = data->next;
    }
    return sum;
}

u32 HSD_ObjAllocAddFree(HSD_ObjAllocData *data, u32 count) {
    u32 bytes;
    char *blk;
    s32 i;
    HSD_ObjAllocLink *link;
    u32 end, avail;
    if (data == NULL) {
        __assert("objalloc.c", 0xED, "data");
    }
    bytes = data->size * count;
    if (objHeap.top != 0) {
        end = objHeap.top + objHeap.size;
        blk = (char *)((objHeap.curr + data->align) & ~data->align);
        if ((u32)blk > end) {
            return 0;
        }
        avail = end - (u32)blk;
        if (avail < bytes) {
            bytes = avail - (avail % data->size);
        }
        count = bytes / data->size;
        if (count == 0) {
            return 0;
        }
        objHeap.curr = (u32)blk + bytes;
        objHeap.remain = end - objHeap.curr;
    } else {
        blk = (char *)HSD_MemAlloc(bytes);
        if (blk == NULL) {
            return 0;
        }
        objHeap.remain -= bytes;
    }
    for (i = 0; i < count - 1; i++) {
        link = (HSD_ObjAllocLink *) (blk + data->size * i);
        link->next = (HSD_ObjAllocLink *) (blk + data->size * (i + 1));
    }
    link = (HSD_ObjAllocLink *) (blk + data->size * i);
    link->next = data->freehead;
    data->freehead = (HSD_ObjAllocLink *) blk;
    data->free += count;
    return count;
}

void *HSD_ObjAlloc(HSD_ObjAllocData *data) {
    ObjHeap *heap = &objHeap;
    HSD_ObjAllocLink *obj;
    u32 remain;
    if (data->num_limit_flag && data->used >= data->num_limit) {
        return NULL;
    }
    if (data->heap_limit_flag) {
        if (data->heap_limit_num == -1) {
            if (heap->top != 0) {
                remain = heap->remain;
            } else {
                remain = OSCheckHeap(HSD_GetHeap());
            }
            if (remain <= data->heap_limit_size) {
                data->heap_limit_num = data->used + data->free;
            }
        } else {
            if (heap->top != 0) {
                remain = heap->remain;
            } else {
                remain = OSCheckHeap(HSD_GetHeap());
            }
            if (remain > data->heap_limit_size) {
                data->heap_limit_num = -1;
            }
        }
        if (data->used >= data->heap_limit_num) {
            return NULL;
        }
    }
    if (data->free == 0) {
        HSD_ObjAllocAddFree(data, 1);
        if (data->free == 0) {
            return NULL;
        }
    }
    obj = data->freehead;
    data->freehead = obj->next;
    data->used++;
    data->free--;
    if (data->used > data->peak) {
        data->peak = data->used;
    }
    return obj;
}

void HSD_ObjFree(HSD_ObjAllocData *data, void *obj) {
    HSD_ObjAllocLink *link = obj;

    link->next = data->freehead;
    data->freehead = link;
    data->free++;
    data->used--;
}

void HSD_ObjAllocInit(HSD_ObjAllocData *data, u32 size, u32 align) {
    if (data == NULL) {
        __assert("objalloc.c", 0x184, "data");
    }
    if (data != NULL) {
        HSD_ObjAllocData **p = &objAllocList;
        HSD_ObjAllocData *n;
        while ((n = *p) != NULL) {
            if (n == data) {
                *p = n->next;
            } else {
                p = &n->next;
            }
        }
    } else {
        objAllocList = NULL;
    }
    memset(data, 0, sizeof(HSD_ObjAllocData));
    data->num_limit = -1;
    data->heap_limit_size = 0;
    data->heap_limit_num = -1;
    data->align = align - 1;
    data->size = (size + data->align) & ~data->align;
    data->next = objAllocList;
    objAllocList = data;
}
