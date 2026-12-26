/* 0x800225B0-0x80022DCC. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_800086DC.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000A300.h"
#include "auto/text_80010120.h"
#include "auto/text_80013F24.h"
#include "auto/text_80016DE4.h"
#include "auto/text_8001BE98.h"
#include "auto/text_800225B0.h"
#include "auto/text_80022F58.h"
#include "auto/text_80026218.h"
#include "auto/text_8002A980.h"
#include "auto/text_800315DC.h"
#include "auto/text_80036D40.h"
#include "auto/text_8003A81C.h"
#include "auto/text_8003CC08.h"
#include "auto/text_8003DD68.h"
#include "auto/text_80046AE8.h"
#include "auto/text_8005A7A4.h"
#include "auto/text_8006BEF8.h"
#include "auto/text_8008DFB4.h"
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
    Chr *p;
    int i, j;
    base->comboCount = 0;
    base->comboStep = 0;
    base->bufferedStep = -1;
    p = base;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 16; j++) {
            ((s16 *) p)[0x284 + j * 5 + 0] = 0;
            ((s16 *) p)[0x284 + j * 5 + 1] = 0;
            ((s16 *) p)[0x284 + j * 5 + 2] = 0;
        }
        (s16 *) p += 0x50;
    }
}

void cmdSetScript(Chr *arg0, s32 arg1) {
    arg0->cmdScript = (u32 *) arg1;
}

void cmdUpdate(Chr *arg0, int arg1) {
    u16 *p;
    s32 cur;
    s32 i;
    u16 mask;
    ComboState *st;
    s16 best;
    s16 value;
    u32 *script;
    s32 clear;
    Chr *obj = arg0;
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
                obj->comboPower = (s16)obj->attackPower;
            }
            obj->history[obj->comboCount] = best;
            obj->values[obj->comboCount] = value;
            obj->bufferedStep = obj->comboCount;
            obj->comboCount = (obj->comboCount + 1) % 16;
        }
    }
}

void cmdDebugPrint(Chr *arg0, s32 unused) {
    s32 i;
    dbgPrintf("COMBO(%02d,%02d)POWER(%3d)\n", arg0->comboStep + 1, arg0->comboCount + 1, arg0->comboPower);
    dbgPrintf("SENKOU(%2d)", arg0->bufferedStep);
    if (arg0->stateFlags & 0x40) {
        dbgPrintf("(");
        for (i = 0; i < arg0->comboCount; i++) {
            dbgPrintf(" %02X", arg0->history[i]);
        }
        dbgPrintf(" )");
    }
    dbgPrintf("\n");
}
