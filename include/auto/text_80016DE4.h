#ifndef AUTO_TEXT_80016DE4_H
#define AUTO_TEXT_80016DE4_H

#include "common.h"
#include "auto/text_80010120.h"
#include "auto/text_8003B800.h"
#include "auto/text_8003CC08.h"

ColSet *colSetCreate(s32 count, ColList *list);
ColSet *colSetCreateIn(s32 count, ColList *list);
void colSetFree(ColSet *set, ColList *list);
void colSetEnable(ColSet *set, s32 mode);
void colSetBindJoints(ColSet *set, Model *model);
void colSetChangeFlags(ColSet *set, s32 mode, s32 mask);
void colSetLink(ColSet *set, ColList *list);
void colSetUnlink(ColSet *set, ColList *list);
void colSetDraw(ColSet *set, s32 color);
void colListDraw(s32 kinds, s32 skip, s32 color, ColList *list);
f32 colFindDeepest(ColList *list, Chr *unused1);
f32 colSumPush(ColList *list);
f32 colProjectPoint(f32 *point, ColList *list);
f32 colFindNearest(f32 *point, ColList *list);
f32 colFindGround(f32 *point, ColList *list, f32 maxY);
ColSet *colTestShape(ColSet *set, s32 index, s32 kinds, s32 skip, ColList *list);
ColSet *colTestShapeList(ColShape *shape, s32 kinds, s32 skip, ColList *list);

#endif
