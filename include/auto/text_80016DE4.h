#ifndef AUTO_TEXT_80016DE4_H
#define AUTO_TEXT_80016DE4_H

#include "common.h"

typedef struct G16 {
    struct G16 *self;
    struct G16 *owner;
    struct G16 *next;
    s32 unkC;
    f32 f10, f14, f18, f1C;
    s32 unk20;
    s32 pad24;
    s32 unk28;
    s32 unk2C;
    s32 flags;
    s32 count;
    s32 pad38;
    u8 *ents;
} G16;
typedef struct O16 {
    s32 pad[2];
    G16 *head;
    s32 pad2[2];
    s32 cnt;
} O16;
typedef struct L16 { s32 pad0; G16 *head; s32 pad8[3]; s32 cnt; } L16;
typedef struct Sub17 { u32 flags; u8 pad[0xC]; f32 dir[3]; f32 depth; u8 pad2[0x20]; } Sub17;
typedef struct Node17 { u8 pad[0xC]; struct Node17 *next; u8 pad2[0x24]; s32 count; u8 pad3[4]; Sub17 *items; } Node17;
typedef struct LstHead { s32 pad0; s32 pad4; struct LstNode *list; struct LstEnt *res; s32 cnt; } LstHead;
typedef struct LstNode { struct LstEnt *ent; s32 pad4; struct LstNode *next; } LstNode;
typedef struct LstEnt { s32 pad0[3]; struct LstEnt *chain; s32 pad10[8]; s32 flags; } LstEnt;
typedef struct F7NodeA { s32 unk0; struct F7NodeA *prev; struct F7NodeA *next; s32 unkC; f32 f10, f14, f18, f1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 flags; } F7NodeA;
typedef struct F7ListA { s32 unk0; s32 unk4; F7NodeA *tail; s32 unkC; s32 unk10; s32 count; } F7ListA;
typedef struct F7Ent { u32 flags; void *ptr; s32 id; s32 mtx2; char pad[0x30]; } F7Ent;
typedef struct F7Set { char pad[0x34]; s32 count; char *tbl; F7Ent *ents; } F7Set;
typedef struct F7Rec { char pad[0xA8]; char *p; char pad2[0xB4 - 0xAC]; } F7Rec;
typedef struct F7Src { char pad[0x38]; F7Rec *recs; } F7Src;

G16 *colSetCreate(s32 arg0, O16 *arg1);
G16 *colSetCreateIn(s32 arg0, L16 *arg1);
void colSetFree(G16 *arg0, O16 *arg1);
void colSetEnable(F7Set *set, s32 mode);
void colSetBindJoints(F7Set *a, F7Src *b);
void colSetChangeFlags(F7Set *a, s32 mode, s32 mask);
void colSetLink(F7NodeA *a, F7ListA *b);
void colSetUnlink(G16 *a, O16 *b);
void colSetDraw(LstEnt *p0, s32 arg1);
void colListDraw(s32 arg0, s32 arg1, s32 arg2, LstHead *arg3);
f32 colFindDeepest(LstHead *arg0, void *arg1);
f32 colSumPush(LstHead *arg0);
f32 colProjectPoint(s32 arg0, Node17 *arg1);
f32 colFindNearest(s32 arg0, Node17 *arg1);
f32 colFindGround(char *arg0, Node17 *arg1, f32 lim);
void *colTestShape(char *arg0, s32 arg1, s32 arg2, s32 arg3, LstHead *arg4);
void *colTestShapeList(s32 *arg0, s32 arg1, s32 arg2, LstHead *arg3);

#endif
