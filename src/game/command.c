/* 0x800225B0-0x80022DCC. GUESS: file name from the content, the original is unknown; boundaries from constant pools. */
#include "common.h"
#include "game/dbg_text.h"
#include "game/pad_input.h"
#include "game/dbg_menu.h"
#include "game/model.h"
#include "game/motion.h"
#include "game/col_set.h"
#include "game/chr_action.h"
#include "game/command.h"
#include "game/game.h"
#include "game/edit.h"
#include "game/hit_effect.h"
#include "game/hit.h"
#include "game/dbg_game_menu.h"
#include "game/player_input.h"
#include "game/chr.h"
#include "game/replay_ranking.h"
#include "game/stage.h"
#include "game/main.h"
#include "game/script.h"
#include "game/sound.h"
#include "sysdolphin/baselib/random.h"
#include "string.h"

void cmdClearStates(ComboState *p) {
    int i, j;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 16; j++) {
            p[j].pos = 0;
            p[j].count = 0;
            p[j].input = 0;
        }
        p += 16;
    }
}

void cmdClear(Chr *base) {
    int i, j;
    base->comboCount = 0;
    base->comboStep = 0;
    base->bufferedStep = -1;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 16; j++) {
            (&base->comboStates[i * 16])[j].pos = 0;
            (&base->comboStates[i * 16])[j].count = 0;
            (&base->comboStates[i * 16])[j].input = 0;
        }
    }
}

void cmdSetScript(Chr *chr, s32 script) {
    chr->cmdScript = (u32 *) script;
}

void cmdUpdate(Chr *chr, int unused1) {
    u16 *p;
    s32 cur;
    s32 i;
    u16 mask;
    ComboState *st;
    s16 best;
    s16 value;
    u32 *script;
    s32 clear;
    Chr *obj = chr;
    Script *vm;
    s32 n;
    s32 k;
    u16 v;
    s16 input;

    st = obj->comboStates;
    best = -1;
    value = 0;
    script = obj->cmdScript;
    clear = 0;
    if (script != NULL && !(obj->moveSetFlags & 0x40000)) {
        if (!(obj->stateFlags & 0x40) && obj->bufferedStep < 0) {
            obj->comboPower = 0;
            obj->comboStep = 0;
            obj->comboCount = 0;
        }
        obj->effectFlags &= ~0x03000000;
        input = obj->attack;
        if (obj->bufferedStep >= 0) {
            obj->effectFlags |= 0x01000000;
            input = obj->history[obj->bufferedStep];
        }
        cur = input;
        for (i = 0; i < 64; i++) {
            if (*script == 0) {
                break;
            }
            vm = &obj->script->script;
            if (*script == 0) {
                p = NULL;
            } else {
                p = (u16 *)(SCR_MAIN(vm)->script.code + *script);
            }
        again:
            switch (p[st->pos]) {
            case 0:
                st->pos = 0;
                clear = 1;
                break;
            case 1:
                if (obj->actionFlags & 0x80000000) {
                    v = p[st->pos + 1];
                    if (v & 0x4000) {
                        n = (v & 0xFFF) + 1;
                        k = 1;
                    } else {
                        k = 0;
                        n = 1;
                    }
                    for (; k < n; k++) {
                        v = p[st->pos + 1 + k];
                        if ((!(v & 0x1000) || (obj->comboStep == obj->comboCount && !(obj->stateFlags & 0x40))) &&
                            cur == (v & 0xFFF)) {
                            st->input = v;
                            st->limit = -1;
                            st->value = 0;
                            st->pos += n + 1;
                            st->count = 0;
                            goto next;
                        }
                    }
                }
                st->pos = 0;
                break;
            case 2:
                if (obj->actionFlags & 0x80000000) {
                    if ((st->input & 0xFFF) != cur) {
                        st->pos = 0;
                        break;
                    }
                    if (st->input & 0x1000) {
                        if (obj->comboStep != obj->comboCount) {
                            st->pos = 0;
                            break;
                        }
                        if (obj->stateFlags & 0x40) {
                            st->pos = 0;
                            break;
                        }
                    }
                } else {
                    st->pos = 0;
                    break;
                }
                if (st->limit >= 0 && obj->bufferedStep < 0 && st->limit < obj->attackAfter) {
                    break;
                }
                obj->effectFlags |= 0x02000000;
                switch (p[st->pos + 2]) {
                case 0:
                case 1:
                    mask = obj->padHeld;
                    break;
                case 2:
                    mask = obj->padPressed;
                    break;
                case 3:
                    mask = obj->padRecent;
                    break;
                case 4:
                    mask = obj->padHolding;
                    break;
                case 5:
                    mask = obj->padRepeat;
                    break;
                case 6:
                    mask = (obj->padHeld & 0xF) | (obj->padPressed & 0x270);
                    break;
                case 7:
                    mask = (obj->padHeld & 0xF) | (obj->padPressed & 0x270);
                    if (mask & 0x200) {
                        break;
                    }
                    goto next;
                case 8:
                    mask = (obj->padHeld & 0xF) | (obj->padRecent & 0x270);
                    break;
                case 9:
                    mask = (obj->padHeld & 0x4F) | (obj->padPressed & 0x230);
                    break;
                }
                if (!(obj->form & 0xF0) && gaugeIsReady(obj, 0) == 0) {
                    mask &= ~0x40;
                }
                if ((mask & p[st->pos + 3]) != p[st->pos + 4]) {
                    break;
                }
                st->count++;
                if (st->count < p[st->pos + 1]) {
                    break;
                }
                st->pos += 5;
                st->count = 0;
                goto again;
            case 3:
                v = p[st->pos + 1];
                clear = 0;
                if ((s16)v & 0x2000) {
                    for (k = 0; k < obj->comboCount; k++) {
                        if (((s16)v & 0xFFF) == obj->history[k]) {
                            st->pos = 0;
                            goto next;
                        }
                    }
                }
                value = st->value;
                best = v & 0xFFF;
                st->input = best;
                st->limit = -1;
                st->value = 0;
                st->pos += 2;
                st->count = 0;
                if (p[st->pos] == 0) {
                    continue;
                }
                break;
            case 4:
                st->limit = p[st->pos + 1] << 8;
                st->value = p[st->pos + 2] << 8;
                st->pos += 3;
                st->count = 0;
                break;
            }
        next:
            script++;
            st++;
        }
        if (clear) {
            st = obj->comboStates;
            for (i = 0; i < 64; i++, st++) {
                st->pos = 0;
            }
        }
        if (best >= 0) {
            if (!(obj->stateFlags & 0x40) && obj->bufferedStep < 0) {
                obj->comboPower = obj->attackPower;
            }
            obj->history[obj->comboCount] = best;
            obj->values[obj->comboCount] = value;
            obj->bufferedStep = obj->comboCount;
            obj->comboCount = (obj->comboCount + 1) % 16;
        }
    }
}

void cmdDebugPrint(Chr *chr, s32 unused) {
    s32 i;
    dbgPrintf("COMBO(%02d,%02d)POWER(%3d)\n", chr->comboStep + 1, chr->comboCount + 1, chr->comboPower);
    dbgPrintf("SENKOU(%2d)", chr->bufferedStep);
    if (chr->stateFlags & 0x40) {
        dbgPrintf("(");
        for (i = 0; i < chr->comboCount; i++) {
            dbgPrintf(" %02X", chr->history[i]);
        }
        dbgPrintf(" )");
    }
    dbgPrintf("\n");
}
