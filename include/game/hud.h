#ifndef GAME_HUD_H
#define GAME_HUD_H

#include "common.h"
#include "game/chr.h"
#include "game/obj2d.h"

typedef struct HudGauge {
    /* 0x00 */ Obj2d *a;
    /* 0x04 */ Obj2d *b;
    /* 0x08 */ Obj2d *c;
    /* 0x0C */ s32 damage; /* the bar was last drawn for */
} HudGauge;

/* Beast gauge: the bar, its two icons and the animations they switch between. */
typedef struct HudBeast {
    /* 0x00 */ Obj2d *bar;
    /* 0x04 */ Obj2d *b;
    /* 0x08 */ Obj2d *c;
    /* 0x0C */ s32 *unkC;
    /* 0x10 */ s32 *cmdHalf;
    /* 0x14 */ s32 *cmdFull;
    /* 0x18 */ s32 *cmdBeast;
    /* 0x1C */ s32 *cmdHalf2; /* for c */
    /* 0x20 */ s32 *cmdFull2;
    /* 0x24 */ s32 *cmdBeast2;
    /* 0x28 */ s32 *cmdEmpty;
    /* 0x2C */ s32 *unk2C;
    /* 0x30 */ s32 *unk30;
    /* 0x34 */ s32 *cmdBarEmpty; /* for bar */
    /* 0x38 */ s32 *cmdBarHalf;
    /* 0x3C */ s32 *cmdBarFull;
    /* 0x40 */ s32 *cmdBarBeast;
} HudBeast; /* size 0x44 */

/* Combo counter. */
typedef struct HudCombo {
    /* 0x00 */ Obj2d *label;
    /* 0x04 */ Obj2d *unitsDigit;
    /* 0x08 */ Obj2d *tensDigit;
    /* 0x0C */ s32 *cmdHide;
    /* 0x10 */ s32 *cmdUnits;
    /* 0x14 */ s32 *cmdTens;
    /* 0x18 */ s32 *cmdLabel;
    /* 0x1C */ s32 *unk1C;
    /* 0x20 */ s32 tens;
    /* 0x24 */ s32 maxHits;
    /* 0x28 */ s32 hits;
    /* 0x2C */ s32 damage; /* of the last hit */
    /* 0x30 */ s32 unk30;
    /* 0x34 */ s32 comboDamage;
    /* 0x38 */ s32 maxComboDamage;
    /* 0x3C */ s32 totalDamage;
    /* 0x40 */ s32 showTime;
} HudCombo; /* size 0x44 */

/* What training mode shows of a player's last buttons and attacks, newest at the end. */
typedef struct HudLog {
    /* 0x00 */ s32 player;
    /* 0x04 */ s32 keyCount;
    /* 0x08 */ s32 keyIdleTime;
    /* 0x0C */ u32 held;
    /* 0x10 */ u32 keys[0x19]; /* 0x80000000 first, 0x40000000 last of those pressed together */
    /* 0x74 */ s32 attackCount;
    /* 0x78 */ s32 attackIdleTime;
    /* 0x7C */ u32 attacks[0x19]; /* 1, 2, 4: the heights it can be blocked at (GUESS), 8 */
} HudLog; /* size 0xE0 */

typedef struct Hud {
    /* 0x000 */ s32 state;
    /* 0x004 */ u32 flags; /* 0x20, 0x800: combo counters shown */
    /* 0x008 */ Chr *chrs[2];
    /* 0x010 */ HudGauge gauges[2];
    /* 0x030 */ HudBeast beasts[2];
    /* 0x0B8 */ HudCombo combos[2];
    /* 0x140 */ HudLog log;
} Hud; /* size 0x220 */

void *hudCreate(s32 kind, s32 first);
s32 hudTask(Hud *hud, u32 msg);
void hudUpdateLife(Hud *hud);
void hudUpdateBeast(Hud *hud);
void hudUpdateCombo(Hud *hud);
void keyLogUpdate(Hud *hud);
void keyLogPush(HudLog *log, s32 keys);
void keyLogDraw(HudLog *log);
void attackLogUpdate(Hud *hud);
void attackLogPush(HudLog *log, s32 heights);
void attackLogDraw(HudLog *log);
void trainingInfoDraw(Hud *hud);

#endif
