/* 0x8002E124-0x8002FD08. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80007778.h"
#include "auto/text_800086DC.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000A300.h"
#include "auto/text_8000C85C.h"
#include "auto/text_8000DDBC.h"
#include "auto/text_80017E34.h"
#include "auto/text_80022F58.h"
#include "auto/text_8002E124.h"
#include "auto/text_8003A81C.h"
#include "auto/text_8003DD68.h"
#include "auto/text_8004A0F4.h"
#include "auto/text_8006BEF8.h"
#include "auto/text_80089318.h"
#include "auto/text_8008DFB4.h"
#include "game/d_put.h"
#include "stdio.h"

static Player *nameEntryCur;

void *nameEntryCreate(Player *player, s32 arg1) {
    s32 t;
    ScrTask *p;

    aramFileSetCacheFlags(0x2000);
    t = packOpen("fpack/game0002.fpk", 0);
    texIdSet(txgLoad((s32)"game/0140.txg", 0x800), 0x6D);
    packClose(t);
    aramFileSetCacheFlags(0);
    p = scrCreate((s32)"game/entry00", 5, 0);
    if (p != NULL) {
        p->script.threads[1].regs[0] = arg1;
    }
    nameEntryCur = player;
    return p;
}

s32 nameEntryInitSprites(NameEntry *entry, s32 kind);

s32 nameEntryInit(NameEntry *entry, s32 kind) {
    entry->flags = 0;
    entry->state = 0;
    entry->unkD4 = 0;
    entry->start = 0x1D;
    entry->firstSlot = 0;
    entry->wait = 0;
    entry->moveWait = 0;
    entry->position = 0;
    entry->name[0] = 0x20;
    entry->name[1] = 0x20;
    entry->name[2] = 0x20;
    entry->name[3] = 0;
    entry->winStreak = nameEntryCur->winStreak;
    entry->wins = nameEntryCur->wins;
    entry->totalTime = nameEntryCur->totalTime;
    entry->rank = rankingFind(nameEntryCur, kind);
    nameEntryInitSprites(entry, kind);
    return 0;
}

/* the picture of a character of nameChars */
typedef struct NameGlyph {
    /* 0x0 */ u8 texId;
    /* 0x1 */ u8 tex;
    /* 0x2 */ u8 image;
    /* 0x3 */ u8 palette;
} NameGlyph;

/* name entry wheel: characters, their texture cells, and the depth and scale of the 0x17 visible slots */
const char nameChars[0x30] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789.,\xA5!?-/ ";
const NameGlyph nameGlyphs[0x2D] = {
    { 'g', 0, 0x0A, 0 }, { 'g', 0, 0x0B, 0 }, { 'g', 0, 0x0C, 0 }, { 'g', 0, 0x0D, 0 }, { 'g', 0, 0x0E, 0 },
    { 'g', 0, 0x0F, 0 }, { 'g', 0, 0x10, 0 }, { 'g', 0, 0x11, 0 }, { 'g', 0, 0x12, 0 }, { 'g', 0, 0x13, 0 },
    { 'g', 0, 0x14, 0 }, { 'g', 0, 0x15, 0 }, { 'g', 0, 0x16, 0 }, { 'g', 0, 0x17, 0 }, { 'g', 0, 0x18, 0 },
    { 'g', 0, 0x19, 0 }, { 'g', 0, 0x1A, 0 }, { 'g', 0, 0x1B, 0 }, { 'g', 0, 0x1C, 0 }, { 'g', 0, 0x1D, 0 },
    { 'g', 0, 0x1E, 0 }, { 'g', 0, 0x1F, 0 }, { 'g', 0, 0x20, 0 }, { 'g', 0, 0x21, 0 }, { 'g', 0, 0x22, 0 },
    { 'g', 0, 0x23, 0 }, { 'g', 0, 0x00, 0 }, { 'g', 0, 0x01, 0 }, { 'g', 0, 0x02, 0 }, { 'g', 0, 0x03, 0 },
    { 'g', 0, 0x04, 0 }, { 'g', 0, 0x05, 0 }, { 'g', 0, 0x06, 0 }, { 'g', 0, 0x07, 0 }, { 'g', 0, 0x08, 0 },
    { 'g', 0, 0x09, 0 }, { 'g', 3, 0x00, 0 }, { 'g', 3, 0x01, 0 }, { 'g', 3, 0x02, 0 }, { 'g', 0, 0x24, 0 },
    { 'g', 0, 0x25, 0 }, { 'g', 0, 0x26, 0 }, { 'g', 3, 0x04, 0 }, { 'g', 0, 0xFF, 0 }, { 'm', 1, 0x00, 0 },
};
const s32 nameSlotZ[0x17] = {
    0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 0,
};
const f32 nameSlotScale[0x17] = {
    0.3f, 0.3f, 0.4f, 0.4f, 0.5f, 0.5f, 0.6f, 0.6f, 0.7f, 0.7f, 0.8f, 0.8f,
    0.9f, 0.9f, 1.0f, 1.0f, 1.5f, 1.0f, 1.0f, 0.9f, 0.9f, 0.8f, 0.8f,
};
/* letters of the special name */
const s32 nameSpecial[3] = { 7, 20, 3 };

/* letter n places after start on the wheel of 0x2D letters */
#define WHEEL_LETTER(start, n) ((start) + (n) > 0x2C ? (start) + (n) - 0x2D : (start) + (n))

s32 nameEntryScroll(NameEntry *entry, s32 unused1) {
    Obj2d *o;
    s32 idx;
    s32 i;

    if (entry->flags & 1) {
        entry->firstSlot--;
        entry->start--;
        if (entry->firstSlot < 0) {
            entry->firstSlot = 0x16;
        }
        if (entry->start < 0) {
            entry->start = 0x2C;
        }
        if (entry->start == 0x1C) {
            entry->flags &= ~1;
            entry->flags |= 4;
        }
        for (i = 0; i < 0x17; i++) {
            idx = entry->firstSlot + i;
            if (idx > 0x16) {
                idx -= 0x17;
            }
            o = entry->wheel[idx];
            o->destX = (o->w * i - o->w) << 16;
            o->destY = 0x018C0000;
            o->destColor = nameSlotZ[i];
            o->destScale = nameSlotScale[i];
            o->scaleTime = 3;
            o->colorTime = 3;
            o->posTime = 3;
            o->animFlags |= 0x16;
            if (i == 0) {
                idx = entry->start;
                o->texId = nameGlyphs[idx].texId;
                o->tex = nameGlyphs[idx].tex;
                o->image = nameGlyphs[idx].image;
                o->palette = nameGlyphs[idx].palette;
                if (o->image == 0xFF) {
                    o->flags |= 0x10000;
                } else {
                    o->flags &= ~0x10000;
                }
            }
        }
        entry->wait = 3;
        sysWork.msgArgs[0] = 4;
        taskSendAll(0x10000);
    } else if (entry->flags & 2) {
        entry->firstSlot++;
        entry->start++;
        if (entry->firstSlot > 0x16) {
            entry->firstSlot = 0;
        }
        if (entry->start > 0x2C) {
            entry->start = 0;
        }
        if (entry->start == 0x1C) {
            entry->flags &= ~2;
            entry->flags |= 4;
        }
        for (i = 0; i < 0x17; i++) {
            idx = entry->firstSlot + i;
            if (idx > 0x16) {
                idx -= 0x17;
            }
            o = entry->wheel[idx];
            o->destX = (o->w * i - o->w) << 16;
            o->destY = 0x018C0000;
            o->destColor = nameSlotZ[i];
            o->destScale = nameSlotScale[i];
            o->scaleTime = 3;
            o->colorTime = 3;
            o->posTime = 3;
            o->animFlags |= 0x16;
            if (i == 0x16) {
                idx = WHEEL_LETTER(entry->start, 0x16);
                o->texId = nameGlyphs[idx].texId;
                o->tex = nameGlyphs[idx].tex;
                o->image = nameGlyphs[idx].image;
                o->palette = nameGlyphs[idx].palette;
                if (o->image == 0xFF) {
                    o->flags |= 0x10000;
                } else {
                    o->flags &= ~0x10000;
                }
            }
        }
        entry->wait = 3;
        sysWork.msgArgs[0] = 5;
        taskSendAll(0x10000);
    }
    return 0;
}

s32 nameEntryMoveLetters(NameEntry *entry, s32 back);
s32 nameEntryPutLetter(NameEntry *entry, s32 arg1) {
    s32 t = entry->start;
    s32 w = t + 0x10;
    s32 v;
    if (w > 0x2C) {
        v = t - 0x1D;
    } else {
        v = w;
    }
    if (v == 0x2C) {
        nameEntryFinish(entry);
        gameSaveRanking(nameEntryCur, entry->name);
        return 1;
    }
    if (entry->position == 3) {
        if (v < 0x16) {
            entry->flags |= 1;
        } else {
            entry->flags |= 2;
        }
        return 0;
    }
    return 0;
}


s32 nameEntryInput(NameEntry *entry, s32 arg1) {
    PadInput *pad;
    s32 idx;
    s32 res = 0;
    u32 flags = entry->flags;
    u32 in;

    idx = nameEntryCur->index;
    if (flags & 3) {
        nameEntryScroll(entry, arg1);
        return 0;
    }
    if (!(flags & 4)) {
        if (entry->moveWait == 0) {
            pad = padStates;
            pad += idx;
            in = pad->repeat;
            if (in & 0x40001) {
                sndRequest(0x300, 0, 0x7F00, 0);
                entry->firstSlot = entry->firstSlot - 1;
                entry->start = entry->start - 1;
                if (entry->firstSlot < 0) {
                    entry->firstSlot = 0x16;
                }
                if (entry->start < 0) {
                    entry->start = 0x2C;
                }
                nameEntryMoveLetters(entry, 1);
            } else if (in & 0x80002) {
                sndRequest(0x300, 0, 0x7F00, 0);
                entry->firstSlot = entry->firstSlot + 1;
                entry->start = entry->start + 1;
                if (entry->firstSlot > 0x16) {
                    entry->firstSlot = 0;
                }
                if (entry->start > 0x2C) {
                    entry->start = 0;
                }
                nameEntryMoveLetters(entry, 0);
            }
        } else {
            entry->moveWait = entry->moveWait - 1;
        }
    }
    pad = padStates;
    pad += idx;
    in = pad->pressed;
    if (in & 0x100) {
        if (entry->position < 4) {
            sndRequest(0x300, 1, 0x7F00, 0);
            entry->position = entry->position + 1;
            if (nameEntryPutLetter(entry, arg1) != 0) {
                res = 1;
            } else {
                nameEntryShowLetter(entry, 1);
                res = 0;
            }
        }
    } else if (in & 0x200) {
        if (entry->position > 0) {
            sndRequest(0x300, 3, 0x7F00, 0);
            entry->position = entry->position - 1;
            nameEntryShowLetter(entry, 0);
        }
        if (entry->flags & 4) {
            entry->flags &= ~4;
        }
    }
    return res;
}

s32 nameEntryUpdate(NameEntry *entry, s32 arg1) {
    s32 r = 1;
    if (entry->wait != 0) {
        entry->wait = entry->wait - 1;
        return 1;
    }
    switch (entry->state) {
    case 0:
        if (nameEntryInput(entry, arg1) != 0) {
            entry->state = entry->state + 1;
        }
        break;
    case 1:
        nameEntryClose(entry);
        entry->state = entry->state + 1;
        break;
    case 2:
        r = 0;
        break;
    }
    return r;
}

s32 nameEntryDrawHelp(void) {
    s32 pad[2];
    textPutPos(0x60, 0x1AE);
    textPutSizeDepth(0x10, 0x10, 0);
    textPutColor(-0x7F01);
    textPutStringPtr((u32)"ENTER:");
    textPutPos(0xC8, 0x1AE);
    textPutSizeDepth(0x10, 0x10, 0);
    textPutColor(0x40FF40FF);
    textPutStringPtr((u32)"A");
    textPutPos(0xE0, 0x1B2);
    textPutSizeDepth(0xC, 0xC, 0);
    textPutColor(0x40FF40FF);
    textPutStringPtr((u32)"BUTTON");
    textPutPos(0x148, 0x1AE);
    textPutSizeDepth(0x10, 0x10, 0);
    textPutColor(-0x7F01);
    textPutStringPtr((u32)"CANCEL:");
    textPutPos(0x1C0, 0x1AE);
    textPutSizeDepth(0x10, 0x10, 0);
    textPutColor(0xFF4040FF);
    textPutStringPtr((u32)"B");
    textPutPos(0x1D8, 0x1B2);
    textPutSizeDepth(0xC, 0xC, 0);
    textPutColor(0xFF4040FF);
    textPutStringPtr((u32)"BUTTON");
    return 0;
}

s32 fn_8002EA94(s32 unused0, s32 unused1) {
    return 0;
}

/* result screen texts: game mode, headline per mode, rank */
static char *resultModeNames[4] = { "ARCADE", "VERSUS", "SURVIVAL", "TIME ATTACK" };
static char *resultHeadlines[4] = { "TIME TO FINISH", "TOTAL WIN ", "STAGES CLEARED", "TIME TO FINISH" };
static char *resultRankNames[10] = {
    " 1st", " 2nd", " 3rd", " 4th", " 5th", " 6th", " 7th", " 8th", " 9th", "10th",
};


/* splits a frame count (60 per second) into minutes, seconds and hundredths */
static inline void frames_to_time(s32 frames, s32 *min, s32 *sec, s32 *centi) {
    *centi = frames % 60;
    *centi = *centi * 100 / 60;
    frames /= 60;
    *sec = frames % 60;
    frames /= 60;
    *min = frames;
}

#pragma push
#pragma auto_inline off
char *nameEntryFormatResult(NameEntry *entry, s32 arg1) {
    static char buf[16];
    s32 min, sec, centi;
    switch (arg1) {
    case 3:
    case 0:
        frames_to_time(entry->totalTime, &min, &sec, &centi);
        sprintf(buf, "%02d'%02d\"%02d", min, sec, centi);
        break;
    case 1:
        sprintf(buf, "%d WIN", entry->winStreak);
        break;
    case 2:
        if (entry->wins > 1) {
            sprintf(buf, "%2d STAGES", entry->wins);
        } else {
            sprintf(buf, "%2d STAGE", entry->wins);
        }
        break;
    }
    return buf;
}
#pragma pop

int nameEntrySetSizes(NameEntry *entry, int idx) {
    Obj2d* e;
    int n;
    int m;
    n = (strlen(resultModeNames[idx]) / 2) << 5;
    e = entry->frames[0][0];
    e->w = n;
    e->h = 0x20;
    e->x = ((e->w / 2) + 0x20) << 16;
    e->y = 0xFFE00000;
    e->destX = e->x;
    e->destY = 0x300000;
    e->posTime = 0x32;
    e->animFlags |= 0x02000000;
    e->animDelay = 0x32;
    e = entry->frames[0][1];
    e->w = -n;
    e->h = 0x20;
    m = e->w;
    e->x = (((-m / 2) - m) + 0x20) << 16;
    e->y = 0xFFE00000;
    e->destX = e->x;
    e->destY = 0x300000;
    e->posTime = 0x32;
    e->animFlags |= 0x02000000;
    e->animDelay = 0x32;
    e = entry->frames[1][0];
    e->w = 0x48;
    e->h = 0x20;
    e->x = ((e->w / 2) + 0x20) << 16;
    e->y = 0xFFE00000;
    e->destX = e->x;
    e->destY = 0x600000;
    e->posTime = 0x32;
    e->animFlags |= 0x02000000;
    e->animDelay = 0x32;
    e = entry->frames[1][1];
    e->w = -0x48;
    e->h = 0x20;
    m = e->w;
    e->x = (((-m / 2) - m) + 0x20) << 16;
    e->y = 0xFFE00000;
    e->destX = e->x;
    e->destY = 0x600000;
    e->posTime = 0x32;
    e->animFlags |= 0x02000000;
    e->animDelay = 0x32;
    n = (strlen(resultHeadlines[idx]) / 2) * 0xC;
    e = entry->frames[2][0];
    e->w = n;
    e->h = 0x20;
    e->x = ((e->w / 2) + 0x20) << 16;
    e->y = 0xFFE00000;
    e->destX = e->x;
    e->destY = 0xB00000;
    e->posTime = 0x32;
    e->animFlags |= 0x02000000;
    e->animDelay = 0x32;
    e = entry->frames[2][1];
    e->w = -n;
    e->h = 0x20;
    m = e->w;
    e->x = (((-m / 2) - m) + 0x20) << 16;
    e->y = 0xFFE00000;
    e->destX = e->x;
    e->destY = 0xB00000;
    e->posTime = 0x32;
    e->animFlags |= 0x02000000;
    e->animDelay = 0x32;
    return 0;
}

/* wraps a position on the wheel of 0x2D letters */
static inline s32 wrapLetter(s32 idx) {
    if (idx > 0x2C) {
        idx -= 0x2D;
    }
    return idx;
}

/* letter shown in a slot of the wheel, which holds 0x2D letters */
static inline s32 getSlotLetter(NameEntry *ctx, s32 slot) {
    return wrapLetter(ctx->start + slot);
}

/* centres a text on x, half of x further right */
static inline void setTextPosX(Obj2d *e, s32 x) {
    x += x / 2;
    x += e->w;
    e->x = (x + 0x20) << 16;
}

#pragma push
#pragma auto_inline off
s32 nameEntryInitSprites(NameEntry *entry, s32 arg1) {
    Obj2d *e;
    s32 w;
    s32 idx;
    int k;

    e = entry->mode;
    e->text = resultModeNames[arg1];
    e = entry->rankText;
    e->text = resultRankNames[entry->rank];
    e = entry->headline;
    e->text = resultHeadlines[arg1];
    e = entry->result;
    e->text = nameEntryFormatResult(entry, arg1);
    {
        Obj2d *o;
        int i;
        for (i = 0; i < 0x17; i++) {
            idx = getSlotLetter(entry, i);
            o = entry->wheel[i];
            o->x = (o->w * i - o->w) << 16;
            o->color = 0;
            o->destColor = nameSlotZ[i];
            o->scale = 1.0f;
            o->destScale = nameSlotScale[i];
            o->texId = nameGlyphs[idx].texId;
            o->tex = nameGlyphs[idx].tex;
            o->image = nameGlyphs[idx].image;
            o->palette = nameGlyphs[idx].palette;
            o->scaleTime = 0x32;
            o->colorTime = 0x32;
            o->animFlags |= 0x14;
            o->animDelay = 0x32;
            if (o->image == 0xFF) {
                o->flags |= 0x10000;
            } else {
                o->flags &= ~0x10000;
            }
        }
    }
    e = entry->letters[0];
    e->x = (e->w + 0x20) << 16;
    e = entry->letters[1];
    setTextPosX(e, e->w);
    e = entry->letters[2];
    setTextPosX(e, e->w * 2);
    for (k = 0; k < 3; k++) {
        if (k == entry->position) {
            w = -1;
        } else {
            w = -0xE0;
        }
        e = entry->cursors[k];
        setTextPosX(e, e->w * k);
        e->destColor = w;
        e->colorTime = 0x32;
        e->animFlags |= 4;
        e->animDelay = 0x32;
    }
    nameEntrySetSizes(entry, arg1);
    entry->wait = 0x64;
    sysWork.msgArgs[0] = 0;
    taskSendAll(0x10000);
    return 0;
}
#pragma pop
s32 nameEntryMoveLetters(NameEntry *entry, s32 arg1) {
    const s32 *var_r6 = nameSlotZ;
    const f32 *var_r7 = nameSlotScale;
    Obj2d *e;
    s32 i;
    s32 idx;
    s32 d8;
    Obj2d *a;

    for (i = 0; i < 0x17; i++) {
        s32 v;
        idx = entry->firstSlot + i;
        if (idx > 0x16) {
            idx -= 0x17;
        }
        e = entry->wheel[idx];
        v = e->w;
        e->destX = (v * i - v) << 16;
        e->destY = 0x018C0000;
        e->destColor = *var_r6;
        e->destScale = *var_r7;
        e->scaleTime = 6;
        e->colorTime = 6;
        e->posTime = 6;
        e->animFlags |= 0x16;
        if (i == 0x16 && arg1 == 0) {
            d8 = entry->start;
            idx = d8 + 0x16;
            if (idx > 0x2C) {
                idx = d8 - 0x17;
            }
            e->texId = nameGlyphs[idx].texId;
            e->tex = nameGlyphs[idx].tex;
            e->image = nameGlyphs[idx].image;
            e->palette = nameGlyphs[idx].palette;
            if (e->image == 0xFF) {
                e->flags |= 0x10000;
            } else {
                e->flags &= 0xFFFEFFFF;
            }
        } else if (i == 0 && arg1 == 1) {
            idx = entry->start;
            e->texId = nameGlyphs[idx].texId;
            e->tex = nameGlyphs[idx].tex;
            e->image = nameGlyphs[idx].image;
            e->palette = nameGlyphs[idx].palette;
            if (e->image == 0xFF) {
                e->flags |= 0x10000;
            } else {
                e->flags &= 0xFFFEFFFF;
            }
        }
        var_r6++;
        var_r7++;
    }
    if (arg1 != 0) {
        a = entry->arrows[0];
        a->destW = a->w;
        a->w = 0x40;
        a->sizeTime = 6;
        a->animFlags |= 0x20;
    } else {
        a = entry->arrows[1];
        a->destW = a->w;
        a->w = -0x40;
        a->sizeTime = 6;
        a->animFlags |= 0x20;
    }
    entry->moveWait = 6;
    sysWork.msgArgs[0] = 1;
    taskSendAll(0x10000);
    return 0;
}

s32 nameEntryShowLetter(NameEntry *entry, s32 arg1) {
    Obj2d *e;
    s32 w;
    s32 idx;
    s32 v;
    int i;

    if (arg1 != 0) {
        for (i = 0; i < 3; i++) {
            if (i == entry->position) {
                w = -1;
            } else {
                w = -0xE0;
            }
            e = entry->cursors[i];
            e->destColor = w;
            e->colorTime = 0x12;
            e->animFlags |= 4;
        }
        v = entry->start + 0x10;
        if (v > 0x2C) {
            idx = entry->start - 0x1D;
        } else {
            idx = v;
        }
        e = entry->letters[entry->position - 1];
        e->texId = nameGlyphs[idx].texId;
        e->tex = nameGlyphs[idx].tex;
        e->image = nameGlyphs[idx].image;
        e->palette = nameGlyphs[idx].palette;
        e->color = -0x100;
        e->destColor = -1;
        e->scale = 2.5f;
        e->destScale = 1.2f;
        e->scaleTime = 0x12;
        e->colorTime = 0x12;
        e->animFlags |= 0x14;
        if (e->image == 0xFF) {
            e->flags |= 0x10000;
        } else {
            e->flags &= ~0x10000;
        }
        entry->name[entry->position - 1] = nameChars[idx];
        entry->wait = 6;
        sysWork.msgArgs[0] = 2;
        taskSendAll(0x10000);
    } else {
        for (i = 0; i < 3; i++) {
            if (i == entry->position) {
                w = -1;
            } else {
                w = -0xE0;
            }
            e = entry->cursors[i];
            e->destColor = w;
            e->colorTime = 0x12;
            e->animFlags |= 4;
        }
        e = entry->letters[entry->position];
        e->destColor = -0x100;
        e->colorTime = 0x12;
        e->animFlags |= 4;
        entry->name[entry->position] = 0x20;
        entry->wait = 6;
        sysWork.msgArgs[0] = 3;
        taskSendAll(0x10000);
    }
    return 0;
}

s32 nameEntryFinish(NameEntry *entry) {
    s32 pad[2];
    Obj2d *t;
    t = entry->cursors[0]; t->destColor = -0xE0; t->colorTime = 0x12; t->animFlags |= 4;
    t = entry->cursors[1]; t->destColor = -0xE0; t->colorTime = 0x12; t->animFlags |= 4;
    t = entry->cursors[2]; t->destColor = -0xE0; t->colorTime = 0x12; t->animFlags |= 4;
    if (fn_8003E2E0(entry->name) != 0) {
        const s32 *ip = nameSpecial;
        int i;
        for (i = 0; i < 3; i++) {
            Obj2d *t2 = entry->letters[i];
            t2->texId = nameGlyphs[*ip].texId;
            t2->tex = nameGlyphs[*ip].tex;
            t2->image = nameGlyphs[*ip].image;
            t2->palette = nameGlyphs[*ip++].palette;
            t2->color = -0x80;
            t2->destColor = -1;
            t2->scale = 2.5f;
            t2->destScale = 1.2f;
            t2->scaleTime = 0x12;
            t2->colorTime = 0x12;
            t2->animFlags |= 0x14;
            t2->flags &= 0xFFFEFFFF;
        }
    }
    entry->wait = 0x12;
    sysWork.msgArgs[0] = 6;
    taskSendAll(0x10000);
    return 0;
}

s32 nameEntryClose(NameEntry *entry) {
    entry->wait = 0x32;
    sysWork.msgArgs[0] = 7;
    taskSendAll(0x10000);
    return 0;
}

s32 roundInit(FightWork *a, s32 b) {
    s32 *st = &gameWork.mode;
    s32 *p68c;
    s32 m;
    s32 s0, s1;
    if (*st == 2 || *st == 9 || (u32)(*st - 5) <= 2) {
        cpuUpdateLevel(0, a->round);
    }
    p68c = &gameWork.cheatsOn;
    if (*p68c != 0 && (optionData.cheats & 0x200)) {
        gameWork.cpuLevel = 0xFF;
    }
    m = a->flags & 0x400000;
    a->flags = 0;
    if (b == 0 || m != 0) {
        a->flags |= 0x400000;
    }
    if (*st == 7) {
        a->flags |= 0x80000;
    } else {
        s0 = (gameWork.players[0].state == 2);
        s1 = (gameWork.players[1].state == 2);
        if (gameWork.players[0].state == 2) {
            a->flags |= 0x20;
        }
        if (s1) {
            a->flags |= 0x40;
        }
        if (s0 && !s1) {
            a->flags |= 0x10000;
        }
        if (!s0 && s1) {
            a->flags |= 0x20000;
        }
        if (s0 && s1) {
            a->flags |= 0x40000;
        }
        if (!s0 && !s1) {
            a->flags |= 0x80000;
        }
    }
    if (a->round + 1 >= gameWork.winsNeeded * 2 - 1) {
        a->flags |= 0x100000;
    }
    if (a->round < 0) {
        a->flags |= 0x200000;
    }
    if (s0) {
        fn_8003B7E0(&gameWork.players[0], 0);
    }
    if (s1) {
        fn_8003B7E0(&gameWork.players[1], 0);
    }
    switch (gameWork.roundTime) {
    case 0: a->timeLeft = 0x4B0; break;
    case 1: a->timeLeft = 0x960; break;
    case 2: a->timeLeft = 0xE10; break;
    case 3: a->timeLeft = 0x1518; break;
    case 4: a->timeLeft = -1; break;
    case 5: a->timeLeft = 0x3C; break;
    case 6: a->timeLeft = -1; break;
    }
    if (*st == 5) {
        a->timeLeft = 0xE10;
    }
    if (*p68c != 0 && (optionData.cheats & 0x2000)) {
        a->timeLeft = -1;
    }
    if (*st != 4) {
        a->difficulty = gameWork.cpuLevel;
    }
    a->walls = gameWork.walls;
    if (*st == 6) {
        a->timeLeft = 0xE10;
    }
    return 0;
}

void fightInit(FightWork *arg0, s32 arg1) {
    arg0->mode = 0;
    arg0->step = 0;
    arg0->result = 0;
    arg0->stageNo = gameWork.fightNo;
    arg0->round = 0;
    arg0->setup = 0;
    if (gameWork.mode == 8 || gameWork.mode == 9) {
        arg0->round = gameWork.round;
        if (arg0->round < 0) {
            arg0->setup = 3;
        }
    }
    roundInit(arg0, arg1);
    arg0->stage = NULL;
    arg0->camera = NULL;
    arg0->blood = gameWork.blood;
    fightLightCreate(arg0, arg1);
}

void fightCreate(s32 unused0) {
    *(u32 *)&gameWork |= 0x80;
    taskRun(scrCreate((s32) "game/game00", 3, 0));
}

void fightSend(s32 arg0) {
    sysWork.msgArgs[0] = arg0;
    taskSendAll(0x4000);
}

void fightPrint(FightWork *arg0, s32 unused) {
    dbgPrintf("flag%x mode%d step%d result%x time%d(%d:%02d)\n", arg0->flags, arg0->mode, arg0->step, arg0->result, arg0->timeLeft, arg0->timeLeft / 60, (arg0->timeLeft % 60) * 100 / 60);
    dbgPrintf("stage%d round%d diffic%x wall%x\nsetup%d blood%x stg_p%x cam_p%x\n", arg0->stageNo, arg0->round, arg0->difficulty, arg0->walls, arg0->setup, arg0->blood, arg0->stage, arg0->camera);
}
