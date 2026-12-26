#ifndef SYSDOLPHIN_BASELIB_OBJECT_H
#define SYSDOLPHIN_BASELIB_OBJECT_H

#include "common.h"
#include "sysdolphin/baselib/class.h"
#include "sysdolphin/baselib/debug.h"

/* A class instance with reference counts. */
typedef struct HSD_Obj {
    /* 0x00 */ HSD_Class parent;
    /* 0x04 */ u16 ref_count;
    /* 0x06 */ u16 ref_count_individual;
} HSD_Obj;

typedef struct HSD_ObjInfo {
    /* 0x00 */ HSD_ClassInfo parent;
} HSD_ObjInfo;

extern HSD_ObjInfo hsdObj;

#define HSD_OBJ(o) ((HSD_Obj *) (o))
#define HSD_OBJ_NOREF ((u16) -1)

/* Drops a reference; true when it was the last one, or when there was none. */
static inline BOOL ref_DEC(void *o) {
    BOOL ret;
    if ((ret = (HSD_OBJ(o)->ref_count == HSD_OBJ_NOREF))) {
        return ret;
    }
    return HSD_OBJ(o)->ref_count-- == 0;
}

static inline BOOL iref_DEC(void *o) {
    BOOL ret;
    if ((ret = (HSD_OBJ(o)->ref_count_individual == 0))) {
        return ret;
    }
    HSD_OBJ(o)->ref_count_individual--;
    return HSD_OBJ(o)->ref_count_individual == 0;
}

static inline void ref_INC(void *o) {
    if (o != NULL) {
        HSD_OBJ(o)->ref_count++;
        HSD_ASSERT("object.h", 0x5D, HSD_OBJ(o)->ref_count != HSD_OBJ_NOREF);
    }
}

static inline void iref_INC(void *o) {
    HSD_OBJ(o)->ref_count_individual++;
    HSD_ASSERT("object.h", 0x9E, HSD_OBJ(o)->ref_count_individual != 0);
}

#endif
