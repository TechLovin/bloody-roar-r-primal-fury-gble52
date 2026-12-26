#ifndef SYSDOLPHIN_BASELIB_CLASS_H
#define SYSDOLPHIN_BASELIB_CLASS_H

#include "common.h"

/*
 * Every library object starts with a pointer to its class. A class is a table of methods that starts with
 * HSD_ClassInfo and may add its own; hsdInitClassInfo copies the parent's methods into it.
 */
typedef struct HSD_ClassInfo HSD_ClassInfo;

typedef struct HSD_Class {
    /* 0x00 */ HSD_ClassInfo *class_info;
} HSD_Class;

typedef struct HSD_ClassInfoHead {
    /* 0x00 */ void (*info_init)(void);
    /* 0x04 */ u32 flags;
    /* 0x08 */ char *library_name;
    /* 0x0C */ char *class_name;
    /* 0x10 */ s16 obj_size;
    /* 0x12 */ s16 info_size;
    /* 0x14 */ HSD_ClassInfo *parent;
    /* 0x18 */ HSD_ClassInfo *next;
    /* 0x1C */ HSD_ClassInfo *child;
    /* 0x20 */ u32 nb_exist;
    /* 0x24 */ u32 nb_peak;
} HSD_ClassInfoHead;

struct HSD_ClassInfo {
    /* 0x00 */ HSD_ClassInfoHead head;
    /* 0x28 */ void *(*alloc)(HSD_ClassInfo *info);
    /* 0x2C */ s32 (*init)(void *self);
    /* 0x30 */ void (*release)(void *self);
    /* 0x34 */ void (*destroy)(void *self);
    /* 0x38 */ void (*amnesia)(HSD_ClassInfo *info);
};

extern HSD_ClassInfo hsdClass;

#define HSD_CLASS_INFO(info) ((HSD_ClassInfo *) (info))
#define HSD_PARENT_INFO(info) (HSD_CLASS_INFO(info)->head.parent)

void hsdInitClassInfo(void *class_info, void *parent_info, char *library_name, char *class_name, int info_size, int obj_size);
char *GetMemoryEntry(s32 idx);
void *hsdAllocMemPiece(int size);
void hsdFreeMemPiece(void *mem, int size);
s32 _hsdClassInit(void *self);
void _hsdClassRelease(void *self);
void _hsdClassDestroy(void *self);
void _hsdClassInfoInit(void);
void *hsdNew(void *class_info);
HSD_ClassInfo *hsdSearchClassInfo(char *class_name);
void hsdDumpClassStat(HSD_ClassInfo *info, s32 recursive, s32 level);

static inline void hsdDelete(void *o) {
    if (o != NULL) {
        ((HSD_Class *) o)->class_info->release(o);
        ((HSD_Class *) o)->class_info->destroy(o);
    }
}

#endif
