#ifndef SYSDOLPHIN_BASELIB_GOBJGXLINK_H
#define SYSDOLPHIN_BASELIB_GOBJGXLINK_H

#include "common.h"
#include "sysdolphin/baselib/gobj.h"

void GObj_GXReorder(HSD_GObj *gobj, HSD_GObj *prev);
void GObj_SetupGXLink(HSD_GObj *gobj, GObj_RenderFunc render_cb, u8 gx_link, u8 priority);
void gobjSetupGXLinkFirst(HSD_GObj *gobj, GObj_RenderFunc render_cb, u8 gx_link, u8 priority);
void gobjSetupGXLinkAfter(HSD_GObj *gobj, GObj_RenderFunc render_cb, HSD_GObj *ref);
void gobjSetupGXLinkBefore(HSD_GObj *gobj, GObj_RenderFunc render_cb, HSD_GObj *ref);
void GObj_SetupGXLinkMax(HSD_GObj *gobj, GObj_RenderFunc render_cb, u8 priority);
void GObj_SetupGXLinkMaxSorted(HSD_GObj *gobj, GObj_RenderFunc render_cb, u8 priority);
void gobjSetupGXLinkMaxAfter(HSD_GObj *gobj, GObj_RenderFunc render_cb, HSD_GObj *ref);
void gobjSetupGXLinkMaxBefore(HSD_GObj *gobj, GObj_RenderFunc render_cb, HSD_GObj *ref);
void gobjRemoveGXLink(HSD_GObj *gobj);
void gobjMoveGXLink(HSD_GObj *gobj, u8 gx_link, u8 priority);
void gobjMoveGXLinkFirst(HSD_GObj *gobj, u8 gx_link, u8 priority);
void gobjMoveGXLinkAfter(HSD_GObj *gobj, HSD_GObj *ref);
void gobjMoveGXLinkBefore(HSD_GObj *gobj, HSD_GObj *ref);
void gobjMoveGXLinkMax(HSD_GObj *gobj, u8 priority);
void gobjMoveGXLinkMaxFirst(HSD_GObj *gobj, u8 priority);
void gobjMoveGXLinkMaxAfter(HSD_GObj *gobj, HSD_GObj *ref);
void gobjMoveGXLinkMaxBefore(HSD_GObj *gobj, HSD_GObj *ref);

#endif
