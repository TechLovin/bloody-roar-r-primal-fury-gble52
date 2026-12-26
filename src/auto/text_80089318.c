/* 0x80089318-0x8008B190. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80007778.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000A300.h"
#include "auto/text_8000C85C.h"
#include "auto/text_8000DDBC.h"
#include "auto/text_80017E34.h"
#include "auto/text_80022F58.h"
#include "auto/text_80089318.h"
#include "auto/text_8008DFB4.h"
#include "game/d_put.h"
#include "game/mc_main.h"
#include "string.h"

static inline void cp8003F018(u32 n, void *src, void *dst) {
    memcpy(dst, src, n);
}

#define memcpy(d, s, n) cp8003F018(n, s, d)

Obj2d *obj2dCreate(s32 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    Obj2d *d;
    f32 *sf = (f32 *)arg0;
    if (arg3 == 0) {
        d = (Obj2d *) taskCreate(0x14, obj2dTask, sizeof(Obj2d));
    } else {
        d = (Obj2d *) taskCreateFirst(0x14, obj2dTask, sizeof(Obj2d));
    }
    if (d != NULL) {
        memset(d, 0, sizeof(Obj2d));
        d->script = (Script *) arg1;
        d->flags = arg0[0] | arg0[1];
        d->handle = (s32 *) arg2;
        switch (d->flags & 0x7F) {
        case 1:
        case 4:
            d->x = arg0[2];
            d->y = arg0[3];
            d->w = (u8)arg0[4];
            d->h = (u8)arg0[5];
            d->depth = (u8)arg0[6];
            d->color = arg0[7];
            d->drawFlags = arg0[8];
            d->text = (char *) (arg0 + 9);
            break;
        case 2:
        case 8:
            d->x = arg0[2];
            d->y = arg0[3];
            d->w = (u8)arg0[4];
            d->h = (u8)arg0[5];
            d->depth = (u8)arg0[6];
            d->color = arg0[7];
            d->drawFlags = arg0[8];
            d->number = arg0[9];
            d->digits = arg0[10];
            break;
        case 0x10:
        case 0x20:
            d->texId = arg0[2];
            d->layer = arg0[3];
            d->tex = arg0[4];
            d->image = arg0[5];
            d->palette = arg0[6];
            d->x = arg0[7];
            d->y = arg0[8];
            d->w = (s16)arg0[9];
            d->h = (s16)arg0[10];
            d->color = arg0[11];
            d->scale = sf[12];
            d->rotX = sf[13];
            d->rotY = sf[14];
            d->rotZ = sf[15];
            d->drawFlags = arg0[16];
            if (d->drawFlags & 0x1000) {
                memcpy(d->uv, arg0 + 0x11, 0x20);
            }
            break;
        case 0x40:
            d->primFlags = arg0[2];
            d->pos3d[0] = sf[3];
            d->pos3d[1] = sf[4];
            d->pos3d[2] = sf[5];
            d->size3d[0] = sf[6];
            d->size3d[1] = sf[7];
            d->color = arg0[8];
            d->primTex = arg0[9];
            d->primImage = arg0[10];
            d->rotZ = sf[11];
            d->drawFlags = (u16)arg0[12];
            if (d->primFlags & 0x10) {
                memcpy(d->uv, arg0 + 0xD, 0x20);
            }
            break;
        case 0x80:
            d->number = arg0[2];
            d->values[0] = sf[3];
            d->values[1] = sf[4];
            d->values[2] = sf[5];
            d->values[3] = sf[6];
            break;
        }
        return d;
    }
    return NULL;
}

/* Debug report, compiled out in the release build: only the arguments are evaluated. */
#define STATE_REPORT (void)

s32 obj2dTask(s32 *arg0, u32 arg1) {
    Obj2d *obj = (Obj2d *)arg0;
    if (arg1 != 0) {
        if (arg1 & 1) {
            obj->state = 0xF0;
            return 1;
        }
        if (arg1 & 0x40000000) {
            obj->state = 0xF8;
            return 1;
        }
        if (arg1 & 0x80000000) {
            obj->state = 1;
            return 1;
        }
        return 0;
    }
    switch (obj->state) {
    case 0xF2:
    case 0xF3:
    case 0xF4:
    case 0xF5:
    case 0xF6:
    case 0xF7:
        /* GUESS: needs a statement that compiles to nothing, probably a debug report:
           without it this case's own branch to the exit goes. The argument is unknown. */
        STATE_REPORT(obj->state);
        break;
    case 0:
        obj->state = 1;
        break;
    case 1:
        if (obj->cmd == NULL) {
            return 0;
        }
        if (pauseState.active == 0 || (obj->flags & 0x100)) {
            obj2dUpdate((Obj2d *) arg0);
        }
        if (obj->flags & 0x10) {
            if (!(dbgOptions.flags & DBG_GAUGE)) {
                return 0;
            }
        } else if (obj->flags & 0x20) {
            if (!(dbgOptions.flags & DBG_MOJI)) {
                return 0;
            }
        }
        if (obj->flags & 0x10000) {
            return 0;
        }
        if (obj->w == 0 || obj->h == 0) {
            if (0.0f == obj->size3d[0] || 0.0f == obj->size3d[1]) {
                return 0;
            }
        }
        obj2dDraw(arg0);
        break;
    case 0xF0:
        obj->state = 0xF1;
    case 0xF1:
        *obj->handle = 0;
        obj->state = -1;
        taskDelete(arg0);
        break;
    }
    return 0;
}

static inline void setVec4_800897FC(f32 *v, f32 x, f32 y, f32 z, f32 w) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = w;
}

static inline void send_800897FC(Obj2d *obj) {
    gameWork.fight->msg = 0xE;
    gameWork.fight->msgArg = obj->number;
    setVec4_800897FC(gameWork.fight->unk48, obj->values[0], obj->values[1], obj->values[2], obj->values[3]);
    taskSendAll(0x100);
}

/* Where the current jump command leads: its operand is an offset into the script data. */
static inline s32 *jumpTarget_800897FC(Obj2d *obj) {
    return (s32 *)(SCR_MAIN(obj->script)->script.code + obj->cmd[1]);
}

/* Half the remaining frames. */
static inline s32 halfFrames_800897FC(s32 frames) {
    s32 n = frames / 2;
    if (n < 0) {
        return 1;
    }
    return n;
}

/* Same step as STEP_800897FC in half the frames, without passing *dst. */
static inline void stepHalf_800897FC(s32 *cur, s32 *dst, s32 frames) {
    s32 n = halfFrames_800897FC(frames);
    if (*cur > *dst) {
        *cur -= (*cur - *dst) / n;
        if (*cur < *dst) {
            *cur = *dst;
        }
    } else if (*cur < *dst) {
        *cur += (*dst - *cur) / n;
        if (*cur > *dst) {
            *cur = *dst;
        }
    }
}

typedef struct TexCoord {
    /* 0x0 */ f32 u;
    /* 0x4 */ f32 v;
} TexCoord;

/* Move *cur towards *dst so that it arrives in n frames. */
#define STEP_800897FC(cur, dst, n) \
    if (*(cur) > *(dst)) { \
        *(cur) -= (*(cur) - *(dst)) / (n); \
    } else if (*(cur) < *(dst)) { \
        *(cur) += (*(dst) - *(cur)) / (n); \
    }

#define STEP_TO(type, a, b, n) \
    { \
        type *c = (a); \
        type *d = (b); \
        if (*c > *d) { \
            *c -= (*c - *d) / (n); \
        } else if (*c < *d) { \
            *c += (*d - *c) / (n); \
        } \
    }

void obj2dUpdate(Obj2d *obj) {
    s32 done = 0;

    if (!(obj->flags & 0x8000)) {
        if (obj->wait == 0) {
            while (done == 0) {
                switch (obj->cmd[0]) {
                case 1:
                    obj->wait = obj->cmd[1];
                    obj->cmd += 2;
                    done = 1;
                    break;
                case 8:
                    obj->z = obj->cmd[1];
                    obj->cmd += 2;
                    break;
                case 2:
                    obj->posTime = obj->cmd[1];
                    obj->destX = obj->cmd[2];
                    obj->destY = obj->cmd[3];
                    if (obj->posTime == 0) {
                        obj->x = obj->destX;
                        obj->y = obj->destY;
                    } else {
                        obj->animFlags |= 2;
                    }
                    obj->cmd += 4;
                    break;
                case 0x2000000:
                    obj->posTime = obj->cmd[1];
                    obj->destX = obj->cmd[2];
                    obj->destY = obj->cmd[3];
                    if (obj->posTime == 0) {
                        obj->x = obj->destX;
                        obj->y = obj->destY;
                    } else {
                        obj->animFlags |= 0x2000000;
                    }
                    obj->cmd += 4;
                    break;
                case 0x1000:
                    obj->posTime = obj->cmd[1];
                    obj->destPos3d[0] = ((f32 *)obj->cmd)[2];
                    obj->destPos3d[1] = ((f32 *)obj->cmd)[3];
                    obj->destPos3d[2] = ((f32 *)obj->cmd)[4];
                    if (obj->posTime == 0) {
                        obj->pos3d[0] = obj->destPos3d[0];
                        obj->pos3d[1] = obj->destPos3d[1];
                        obj->pos3d[2] = obj->destPos3d[2];
                    } else {
                        obj->animFlags |= 0x1000;
                    }
                    obj->cmd += 5;
                    break;
                case 0x4000:
                    obj->posTime = obj->cmd[1];
                    obj->destValues[0] = ((f32 *)obj->cmd)[2];
                    obj->destValues[1] = ((f32 *)obj->cmd)[3];
                    obj->destValues[2] = ((f32 *)obj->cmd)[4];
                    obj->destValues[3] = ((f32 *)obj->cmd)[5];
                    if (obj->posTime == 0) {
                        setVec4_800897FC(obj->values, obj->destValues[0], obj->destValues[1], obj->destValues[2], obj->destValues[3]);
                        send_800897FC(obj);
                    } else {
                        obj->animFlags |= 0x4000;
                    }
                    obj->cmd += 6;
                    break;
                case 4:
                    obj->colorTime = obj->cmd[1];
                    obj->destColor = obj->cmd[2];
                    if (obj->colorTime == 0) {
                        obj->color = obj->destColor;
                    } else {
                        obj->animFlags |= 4;
                    }
                    obj->cmd += 3;
                    break;
                case 0x8000:
                    obj->colorTime = obj->cmd[1];
                    obj->destColor = (obj->color & ~0xFF) + (obj->cmd[2] & 0xFF);
                    if (obj->colorTime == 0) {
                        obj->color = obj->destColor;
                    } else {
                        obj->animFlags |= 4;
                    }
                    obj->cmd += 3;
                    break;
                case 0x400000:
                    obj->rotXTime = obj->cmd[1];
                    obj->destRotX = ((f32 *)obj->cmd)[2];
                    if (obj->rotXTime == 0) {
                        obj->rotX = obj->destRotX;
                    } else {
                        obj->animFlags |= 0x400000;
                    }
                    obj->cmd += 3;
                    break;
                case 0x800000:
                    obj->rotYTime = obj->cmd[1];
                    obj->destRotY = ((f32 *)obj->cmd)[2];
                    if (obj->rotYTime == 0) {
                        obj->rotY = obj->destRotY;
                    } else {
                        obj->animFlags |= 0x800000;
                    }
                    obj->cmd += 3;
                    break;
                case 0x1000000:
                    obj->rotZTime = obj->cmd[1];
                    obj->destRotZ = ((f32 *)obj->cmd)[2];
                    if (obj->rotZTime == 0) {
                        obj->rotZ = obj->destRotZ;
                    } else {
                        obj->animFlags |= 0x1000000;
                    }
                    obj->cmd += 3;
                    break;
                case 0x10:
                    obj->scaleTime = obj->cmd[1];
                    obj->destScale = ((f32 *)obj->cmd)[2];
                    if (obj->scaleTime == 0) {
                        obj->scale = obj->destScale;
                    } else {
                        obj->animFlags |= 0x10;
                    }
                    obj->cmd += 3;
                    break;
                case 0x20:
                    obj->sizeTime = obj->cmd[1];
                    obj->destW = obj->cmd[2];
                    obj->destH = obj->cmd[3];
                    obj->destDepth = obj->cmd[4];
                    if (obj->sizeTime == 0) {
                        obj->w = obj->destW;
                        obj->h = obj->destH;
                        obj->depth = obj->destDepth;
                    } else {
                        obj->animFlags |= 0x20;
                    }
                    obj->cmd += 5;
                    break;
                case 0x2000:
                    obj->sizeTime = obj->cmd[1];
                    obj->destSize3d[0] = ((f32 *)obj->cmd)[2];
                    obj->destSize3d[1] = ((f32 *)obj->cmd)[3];
                    if (obj->sizeTime == 0) {
                        obj->size3d[0] = obj->destSize3d[0];
                        obj->size3d[1] = obj->destSize3d[1];
                    } else {
                        obj->animFlags |= 0x2000;
                    }
                    obj->cmd += 4;
                    break;
                case 0x40:
                    obj->uvTime = obj->cmd[1];
                    obj->destUv[0] = ((f32 *)obj->cmd)[2];
                    obj->destUv[1] = ((f32 *)obj->cmd)[3];
                    obj->destUv[2] = ((f32 *)obj->cmd)[4];
                    obj->destUv[3] = ((f32 *)obj->cmd)[5];
                    obj->destUv[4] = ((f32 *)obj->cmd)[6];
                    obj->destUv[5] = ((f32 *)obj->cmd)[7];
                    obj->destUv[6] = ((f32 *)obj->cmd)[8];
                    obj->destUv[7] = ((f32 *)obj->cmd)[9];
                    if (obj->uvTime == 0) {
                        obj->uv[0] = obj->destUv[0];
                        obj->uv[1] = obj->destUv[1];
                        obj->uv[2] = obj->destUv[2];
                        obj->uv[3] = obj->destUv[3];
                        obj->uv[4] = obj->destUv[4];
                        obj->uv[5] = obj->destUv[5];
                        obj->uv[6] = obj->destUv[6];
                        obj->uv[7] = obj->destUv[7];
                    } else {
                        obj->animFlags |= 0x40;
                    }
                    obj->drawFlags |= 0x1000;
                    obj->cmd += 10;
                    break;
                case 0x80:
                    obj->cmd++;
                    obj->text = (char *) obj->cmd;
                    while (1) {
                        if (!(*obj->cmd & 0xFF) || !(*obj->cmd & 0xFF00) || !(*obj->cmd & 0xFF0000) || !(*obj->cmd & 0xFF000000)) {
                            break;
                        }
                        obj->cmd++;
                    }
                    obj->cmd++;
                    break;
                case 0x100:
                    if (--obj->loopCount <= 0) {
                        obj->cmd += 2;
                    } else {
                        obj->cmd = jumpTarget_800897FC(obj);
                    }
                    break;
                case 0x200:
                    obj->layer = obj->cmd[1];
                    obj->cmd += 2;
                    break;
                case 0x400:
                    obj->tex = obj->cmd[1];
                    obj->image = obj->cmd[2];
                    obj->palette = obj->cmd[3];
                    obj->cmd += 4;
                    break;
                case 0x800:
                    obj->texFlags = obj->cmd[1];
                    obj->cmd += 2;
                    break;
                case 0x10000:
                    obj->flags |= obj->cmd[1];
                    obj->cmd += 2;
                    break;
                case 0x20000:
                    obj->flags &= ~(u32) obj->cmd[1];
                    obj->cmd += 2;
                    break;
                case 0x40000:
                    obj->drawFlags |= obj->cmd[1];
                    obj->cmd += 2;
                    break;
                case 0x80000:
                    obj->drawFlags &= ~obj->cmd[1];
                    obj->cmd += 2;
                    break;
                case 0x100000:
                    obj->loopCount = obj->cmd[1];
                    obj->cmd += 2;
                    break;
                case 0x200000:
                    obj->cmd = jumpTarget_800897FC(obj);
                    break;
                case 0x4000000:
                    sndRequest(0x300, obj->cmd[1], 0x7F00, obj->cmd[2]);
                    obj->cmd += 3;
                    break;
                case 0x40000000:
                    obj->flags |= 0x8000;
                    obj->cmd++;
                    done = 1;
                    break;
                case 0x80000000:
                    obj->state = 0xF0;
                    done = 1;
                    break;
                default:
                    done = 1;
                    break;
                }
            }
        } else {
            obj->wait--;
        }
    }

    if (obj->animFlags == 0) {
        return;
    }
    if (obj->animDelay != 0) {
        obj->animDelay--;
        return;
    }
    if (obj->animFlags & 2) {
        s32 i;
        s32 *v = &obj->x;
        for (i = 0; i < 2; i++) {
            s32 *cur = v;
            s32 *dst = v + 1;
            STEP_800897FC(cur, dst, obj->posTime);
            v += 2;
        }
        obj->posTime--;
        if (obj->posTime <= 0) {
            obj->x = obj->destX;
            obj->y = obj->destY;
            obj->animFlags &= ~2;
        }
    }
    if (obj->animFlags & 0x2000000) {
        s32 i;
        s32 *v = &obj->x;
        for (i = 0; i < 2; i++) {
            s32 *cur = v;
            s32 *dst = v + 1;
            stepHalf_800897FC(cur, dst, obj->posTime);
            v += 2;
        }
        obj->posTime--;
        if (obj->posTime <= 0) {
            obj->x = obj->destX;
            obj->y = obj->destY;
            obj->animFlags &= ~0x2000000;
        }
    }
    if (obj->animFlags & 0x1000) {
        s32 i;
        f32 *v = obj->pos3d;
        for (i = 0; i < 3; i++) {
            f32 *cur = v;
            f32 *dst = v + 3;
            cur += i;
            dst += i;
            STEP_TO(f32, cur, dst, obj->posTime);
        }
        obj->posTime--;
        if (obj->posTime <= 0) {
            obj->pos3d[0] = obj->destPos3d[0];
            obj->pos3d[1] = obj->destPos3d[1];
            obj->pos3d[2] = obj->destPos3d[2];
            obj->animFlags &= ~0x1000;
        }
    }
    if (obj->animFlags & 0x4000) {
        f32 *v = obj->values;
        f32 *cur;
        f32 *dst;
        s32 i;
        for (i = 0; i < 4; i++) {
            cur = v;
            dst = v + 4;
            cur += i;
            dst += i;
            STEP_TO(f32, cur, dst, obj->posTime);
        }
        obj->posTime--;
        if (obj->posTime <= 0) {
            setVec4_800897FC(obj->values, obj->destValues[0], obj->destValues[1], obj->destValues[2], obj->destValues[3]);
            obj->animFlags &= ~0x4000;
        }
        send_800897FC(obj);
    }
    if (obj->animFlags & 4) {
        s32 i;
        u8 *cur = (u8 *)&obj->color;
        u8 *dst = (u8 *)&obj->destColor;
        for (i = 0; i < 4; i++) {
            STEP_800897FC(&cur[i], &dst[i], obj->colorTime);
        }
        obj->colorTime--;
        if (obj->colorTime <= 0) {
            obj->color = obj->destColor;
            obj->animFlags &= ~4;
        }
    }
    if (obj->animFlags & 0x400000) {
        f32 *cur = &obj->rotX;
        f32 *dst = &obj->destRotX;
        STEP_800897FC(cur, dst, obj->rotXTime);
        obj->rotXTime--;
        if (obj->rotXTime <= 0) {
            obj->rotX = obj->destRotX;
            obj->animFlags &= ~0x400000;
        }
    }
    if (obj->animFlags & 0x800000) {
        f32 *cur = &obj->rotY;
        f32 *dst = &obj->destRotY;
        STEP_800897FC(cur, dst, obj->rotYTime);
        obj->rotYTime--;
        if (obj->rotYTime <= 0) {
            obj->rotY = obj->destRotY;
            obj->animFlags &= ~0x800000;
        }
    }
    if (obj->animFlags & 0x1000000) {
        f32 *cur = &obj->rotZ;
        f32 *dst = &obj->destRotZ;
        STEP_800897FC(cur, dst, obj->rotZTime);
        obj->rotZTime--;
        if (obj->rotZTime <= 0) {
            obj->rotZ = obj->destRotZ;
            obj->animFlags &= ~0x1000000;
        }
    }
    if (obj->animFlags & 0x10) {
        f32 *cur = &obj->scale;
        f32 *dst = &obj->destScale;
        STEP_800897FC(cur, dst, obj->scaleTime);
        obj->scaleTime--;
        if (obj->scaleTime <= 0) {
            obj->scale = obj->destScale;
            obj->animFlags &= ~0x10;
        }
    }
    if (obj->animFlags & 0x20) {
        s32 i;
        s32 *v = &obj->w;
        for (i = 0; i < 3; i++) {
            s32 *cur = v;
            s32 *dst = v + 1;
            STEP_800897FC(cur, dst, obj->sizeTime);
            v += 2;
        }
        obj->sizeTime--;
        if (obj->sizeTime <= 0) {
            obj->w = obj->destW;
            obj->h = obj->destH;
            obj->depth = obj->destDepth;
            obj->animFlags &= ~0x20;
        }
    }
    if (obj->animFlags & 0x2000) {
        s32 i;
        f32 *v = obj->size3d;
        for (i = 0; i < 2; i++) {
            f32 *cur = v;
            f32 *dst = v + 2;
            cur += i;
            dst += i;
            STEP_TO(f32, cur, dst, obj->sizeTime);
        }
        obj->sizeTime--;
        if (obj->sizeTime <= 0) {
            obj->size3d[0] = obj->destSize3d[0];
            obj->size3d[1] = obj->destSize3d[1];
            obj->animFlags &= ~0x2000;
        }
    }
    if (obj->animFlags & 0x40) {
        s32 i;
        TexCoord *cur = (TexCoord *)obj->uv;
        TexCoord *dst = (TexCoord *)obj->destUv;
        for (i = 0; i < 4; i++) {
            STEP_800897FC(&cur->u, &dst->u, obj->uvTime);
            STEP_800897FC(&cur->v, &dst->v, obj->uvTime);
            cur++;
            dst++;
        }
        obj->uvTime--;
        if (obj->uvTime <= 0) {
            obj->uv[0] = obj->destUv[0];
            obj->uv[1] = obj->destUv[1];
            obj->uv[2] = obj->destUv[2];
            obj->uv[3] = obj->destUv[3];
            obj->uv[4] = obj->destUv[4];
            obj->uv[5] = obj->destUv[5];
            obj->uv[6] = obj->destUv[6];
            obj->uv[7] = obj->destUv[7];
            obj->animFlags &= ~0x40;
        }
    }
}

void obj2dDraw(void *p) {
    Obj2d *arg0 = p;
    switch (arg0->flags & 0x7F) {
    case 1:
        textPutPos(arg0->x >> 16, arg0->y >> 16);
        textPutSizeDepth(arg0->w, arg0->h, arg0->depth);
        textPutColor(arg0->color);
        textPutFlagsOr(arg0->drawFlags);
        textPutStringPtr(arg0->text);
        textPutFlagsAnd(~arg0->drawFlags);
        break;
    case 2:
        textPutPos(arg0->x >> 16, arg0->y >> 16);
        textPutSizeDepth(arg0->w, arg0->h, arg0->depth);
        textPutColor(arg0->color);
        textPutFlagsOr(arg0->drawFlags);
        textPutNumber(arg0->number, arg0->digits);
        textPutFlagsAnd(~arg0->drawFlags);
        break;
    case 0x80:
        break;
    case 0x10:
    case 0x20:
        if (arg0->flags & 0x20000) {
            spriteBeginCentered(arg0->texId, arg0->layer);
        } else {
            spriteBegin(arg0->texId, arg0->layer);
        }
        spriteCurSetTex(arg0->tex, arg0->image, arg0->palette);
        spriteCurSetTexFlags(arg0->texFlags);
        spriteCurSetPos(arg0->x / 65536, arg0->y / 65536);
        spriteCurSetSize(arg0->w, arg0->h);
        spriteCurSetZ(arg0->z);
        spriteCurSetColor(arg0->color);
        spriteCurSetScale(arg0->scale);
        spriteCurSetRot(arg0->rotX, 0x200);
        spriteCurSetRot(arg0->rotY, 0x400);
        spriteCurSetRot(arg0->rotZ, 0x800);
        spriteCurSetUV(arg0->uv);
        spriteCurFlagsOr(arg0->drawFlags);
        spriteCurClear();
        break;
    case 0x40:
        primAddSprite(arg0->primFlags, arg0->pos3d, arg0->size3d, arg0->color, arg0->primTex, arg0->primImage, arg0->uv, arg0->rotZ, arg0->drawFlags);
        break;
    }
}
