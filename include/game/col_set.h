#ifndef GAME_COL_SET_H
#define GAME_COL_SET_H

#include "common.h"
#include "game/model.h"
#include "game/player.h"
#include "game/chr.h"

ColSet *colSetCreate(s32 count, ColList *cols);
ColSet *colSetCreateIn(s32 count, ColList *cols);
void colSetFree(ColSet *set, ColList *cols);
void colSetEnable(ColSet *set, s32 mode);
void colSetBindJoints(ColSet *set, Model *model);
void colSetChangeFlags(ColSet *set, s32 mode, s32 mask);
void colSetLink(ColSet *set, ColList *list);
void colSetUnlink(ColSet *set, ColList *list);
void colSetDraw(ColSet *set, s32 rgba);
void colListDraw(s32 kinds, s32 skip, s32 color, ColList *list);
f32 colFindDeepest(ColList *list);
f32 colSumPush(ColList *list);
f32 colProjectPoint(Vec *point, ColList *list);
f32 colFindNearest(Vec *point, ColList *list);
f32 colFindGround(Vec *point, ColList *list, f32 maxY);
ColSet *colTestShape(ColSet *set, s32 index, s32 kinds, s32 skip, ColList *list);
ColSet *colTestShapeList(ColShape *shape, s32 kinds, s32 skip, ColList *list);

#endif
