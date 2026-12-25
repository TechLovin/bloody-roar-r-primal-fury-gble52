/* 0x80157B58-0x80157B9C. File name as in Melee's sysdolphin, whose compiled functions are identical (docs/library_functions.tsv). */
#include "common.h"
#include "sysdolphin/baselib/class.h"
#include "sysdolphin/baselib/object.h"

void ObjInfoInit(void) {
    extern char lbl_801A71EC[];
    extern char lbl_801FF308[4];
    hsdInitClassInfo(&hsdObj, &hsdClass, lbl_801A71EC, lbl_801FF308, sizeof(HSD_ObjInfo), sizeof(HSD_Obj));
}
