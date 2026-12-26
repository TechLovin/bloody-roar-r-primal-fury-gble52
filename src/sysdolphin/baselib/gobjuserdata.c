/* 0x80163294-0x80163388. File name from an assert. */
#include "common.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/gobjuserdata.h"


void GObj_InitUserData(HSD_GObj *gobj, u8 kind, void (*remove_func)(void *data), void *user_data) {
    if (gobj->user_data_kind != 0xFF) {
        __assert("gobjuserdata.c", 0x28, "gobj->user_data_kind == HSD_GOBJ_USER_DATA_NONE");
    }
    gobj->user_data_kind = kind;
    gobj->user_data = user_data;
    gobj->user_data_remove_func = remove_func;
}

void GObj_RemoveUserData(HSD_GObj *gobj) {
    if (gobj->user_data_kind != 0xFF) {
        if (gobj->user_data_remove_func == NULL) {
            __assert("gobjuserdata.c", 0x63, "gobj->user_data_remove_func");
        }
        gobj->user_data_remove_func(gobj->user_data);
        gobj->user_data_kind = 0xFF;
        gobj->user_data = NULL;
    }
}
