/* 0x80157B58-0x80157B9C. File name as in Melee's sysdolphin, whose compiled functions are identical (docs/library_functions.tsv). */
#include "common.h"
#include "sysdolphin/baselib/class.h"
#include "sysdolphin/baselib/object.h"

void ObjInfoInit(void);

HSD_ObjInfo hsdObj = { ObjInfoInit };

void ObjInfoInit(void) {
    hsdInitClassInfo(&hsdObj, &hsdClass, "sysdolphin_base_library", "hsd_obj", sizeof(HSD_ObjInfo), sizeof(HSD_Obj));
}
