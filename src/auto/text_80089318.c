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
            *((u8 *)d + 0xE8) = arg0[4];
            *((u8 *)d + 0xE9) = arg0[5];
            *((u8 *)d + 0xEA) = arg0[6];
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
            if (!(*(u32 *)((u8 *)dbgOptions + 4) & 4)) {
                return 0;
            }
        } else if (obj->flags & 0x20) {
            if (!(*(u32 *)((u8 *)dbgOptions + 4) & 0x10)) {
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

static inline void send_800897FC(Obj2d *arg0) {
    gameWork.fight->msg = 0xE;
    gameWork.fight->msgArg = arg0->number;
    setVec4_800897FC(gameWork.fight->unk48, arg0->values[0], arg0->values[1], arg0->values[2], arg0->values[3]);
    taskSendAll(0x100);
}

/* Where the current jump command leads: its operand is an offset into the script data. */
static inline s32 *jumpTarget_800897FC(Obj2d *arg0) {
    return (s32 *)(SCR_MAIN(arg0->script)->script.code + arg0->cmd[1]);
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

typedef struct TexCoord800897FC {
    f32 u;
    f32 v;
} TexCoord800897FC;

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

void obj2dUpdate(Obj2d *arg0) {
    s32 done = 0;

    if (!(arg0->flags & 0x8000)) {
        if (arg0->wait == 0) {
            while (done == 0) {
                switch (arg0->cmd[0]) {
                case 1:
                    arg0->wait = arg0->cmd[1];
                    arg0->cmd += 2;
                    done = 1;
                    break;
                case 8:
                    arg0->z = arg0->cmd[1];
                    arg0->cmd += 2;
                    break;
                case 2:
                    arg0->posTime = arg0->cmd[1];
                    arg0->destX = arg0->cmd[2];
                    arg0->destY = arg0->cmd[3];
                    if (arg0->posTime == 0) {
                        arg0->x = arg0->destX;
                        arg0->y = arg0->destY;
                    } else {
                        arg0->animFlags |= 2;
                    }
                    arg0->cmd += 4;
                    break;
                case 0x2000000:
                    arg0->posTime = arg0->cmd[1];
                    arg0->destX = arg0->cmd[2];
                    arg0->destY = arg0->cmd[3];
                    if (arg0->posTime == 0) {
                        arg0->x = arg0->destX;
                        arg0->y = arg0->destY;
                    } else {
                        arg0->animFlags |= 0x2000000;
                    }
                    arg0->cmd += 4;
                    break;
                case 0x1000:
                    arg0->posTime = arg0->cmd[1];
                    arg0->destPos3d[0] = ((f32 *)arg0->cmd)[2];
                    arg0->destPos3d[1] = ((f32 *)arg0->cmd)[3];
                    arg0->destPos3d[2] = ((f32 *)arg0->cmd)[4];
                    if (arg0->posTime == 0) {
                        arg0->pos3d[0] = arg0->destPos3d[0];
                        arg0->pos3d[1] = arg0->destPos3d[1];
                        arg0->pos3d[2] = arg0->destPos3d[2];
                    } else {
                        arg0->animFlags |= 0x1000;
                    }
                    arg0->cmd += 5;
                    break;
                case 0x4000:
                    arg0->posTime = arg0->cmd[1];
                    arg0->destValues[0] = ((f32 *)arg0->cmd)[2];
                    arg0->destValues[1] = ((f32 *)arg0->cmd)[3];
                    arg0->destValues[2] = ((f32 *)arg0->cmd)[4];
                    arg0->destValues[3] = ((f32 *)arg0->cmd)[5];
                    if (arg0->posTime == 0) {
                        setVec4_800897FC(arg0->values, arg0->destValues[0], arg0->destValues[1], arg0->destValues[2], arg0->destValues[3]);
                        send_800897FC(arg0);
                    } else {
                        arg0->animFlags |= 0x4000;
                    }
                    arg0->cmd += 6;
                    break;
                case 4:
                    arg0->colorTime = arg0->cmd[1];
                    arg0->destColor = arg0->cmd[2];
                    if (arg0->colorTime == 0) {
                        arg0->color = arg0->destColor;
                    } else {
                        arg0->animFlags |= 4;
                    }
                    arg0->cmd += 3;
                    break;
                case 0x8000:
                    arg0->colorTime = arg0->cmd[1];
                    arg0->destColor = (arg0->color & ~0xFF) + (arg0->cmd[2] & 0xFF);
                    if (arg0->colorTime == 0) {
                        arg0->color = arg0->destColor;
                    } else {
                        arg0->animFlags |= 4;
                    }
                    arg0->cmd += 3;
                    break;
                case 0x400000:
                    arg0->rotXTime = arg0->cmd[1];
                    arg0->destRotX = ((f32 *)arg0->cmd)[2];
                    if (arg0->rotXTime == 0) {
                        arg0->rotX = arg0->destRotX;
                    } else {
                        arg0->animFlags |= 0x400000;
                    }
                    arg0->cmd += 3;
                    break;
                case 0x800000:
                    arg0->rotYTime = arg0->cmd[1];
                    arg0->destRotY = ((f32 *)arg0->cmd)[2];
                    if (arg0->rotYTime == 0) {
                        arg0->rotY = arg0->destRotY;
                    } else {
                        arg0->animFlags |= 0x800000;
                    }
                    arg0->cmd += 3;
                    break;
                case 0x1000000:
                    arg0->rotZTime = arg0->cmd[1];
                    arg0->destRotZ = ((f32 *)arg0->cmd)[2];
                    if (arg0->rotZTime == 0) {
                        arg0->rotZ = arg0->destRotZ;
                    } else {
                        arg0->animFlags |= 0x1000000;
                    }
                    arg0->cmd += 3;
                    break;
                case 0x10:
                    arg0->scaleTime = arg0->cmd[1];
                    arg0->destScale = ((f32 *)arg0->cmd)[2];
                    if (arg0->scaleTime == 0) {
                        arg0->scale = arg0->destScale;
                    } else {
                        arg0->animFlags |= 0x10;
                    }
                    arg0->cmd += 3;
                    break;
                case 0x20:
                    arg0->sizeTime = arg0->cmd[1];
                    arg0->destW = arg0->cmd[2];
                    arg0->destH = arg0->cmd[3];
                    arg0->destDepth = arg0->cmd[4];
                    if (arg0->sizeTime == 0) {
                        arg0->w = arg0->destW;
                        arg0->h = arg0->destH;
                        arg0->depth = arg0->destDepth;
                    } else {
                        arg0->animFlags |= 0x20;
                    }
                    arg0->cmd += 5;
                    break;
                case 0x2000:
                    arg0->sizeTime = arg0->cmd[1];
                    arg0->destSize3d[0] = ((f32 *)arg0->cmd)[2];
                    arg0->destSize3d[1] = ((f32 *)arg0->cmd)[3];
                    if (arg0->sizeTime == 0) {
                        arg0->size3d[0] = arg0->destSize3d[0];
                        arg0->size3d[1] = arg0->destSize3d[1];
                    } else {
                        arg0->animFlags |= 0x2000;
                    }
                    arg0->cmd += 4;
                    break;
                case 0x40:
                    arg0->uvTime = arg0->cmd[1];
                    arg0->destUv[0] = ((f32 *)arg0->cmd)[2];
                    arg0->destUv[1] = ((f32 *)arg0->cmd)[3];
                    arg0->destUv[2] = ((f32 *)arg0->cmd)[4];
                    arg0->destUv[3] = ((f32 *)arg0->cmd)[5];
                    arg0->destUv[4] = ((f32 *)arg0->cmd)[6];
                    arg0->destUv[5] = ((f32 *)arg0->cmd)[7];
                    arg0->destUv[6] = ((f32 *)arg0->cmd)[8];
                    arg0->destUv[7] = ((f32 *)arg0->cmd)[9];
                    if (arg0->uvTime == 0) {
                        arg0->uv[0] = arg0->destUv[0];
                        arg0->uv[1] = arg0->destUv[1];
                        arg0->uv[2] = arg0->destUv[2];
                        arg0->uv[3] = arg0->destUv[3];
                        arg0->uv[4] = arg0->destUv[4];
                        arg0->uv[5] = arg0->destUv[5];
                        arg0->uv[6] = arg0->destUv[6];
                        arg0->uv[7] = arg0->destUv[7];
                    } else {
                        arg0->animFlags |= 0x40;
                    }
                    arg0->drawFlags |= 0x1000;
                    arg0->cmd += 10;
                    break;
                case 0x80:
                    arg0->cmd++;
                    arg0->text = (char *) arg0->cmd;
                    while (1) {
                        if (!(*arg0->cmd & 0xFF) || !(*arg0->cmd & 0xFF00) || !(*arg0->cmd & 0xFF0000) || !(*arg0->cmd & 0xFF000000)) {
                            break;
                        }
                        arg0->cmd++;
                    }
                    arg0->cmd++;
                    break;
                case 0x100:
                    if (--arg0->loopCount <= 0) {
                        arg0->cmd += 2;
                    } else {
                        arg0->cmd = jumpTarget_800897FC(arg0);
                    }
                    break;
                case 0x200:
                    arg0->layer = arg0->cmd[1];
                    arg0->cmd += 2;
                    break;
                case 0x400:
                    arg0->tex = arg0->cmd[1];
                    arg0->image = arg0->cmd[2];
                    arg0->palette = arg0->cmd[3];
                    arg0->cmd += 4;
                    break;
                case 0x800:
                    arg0->texFlags = arg0->cmd[1];
                    arg0->cmd += 2;
                    break;
                case 0x10000:
                    arg0->flags |= arg0->cmd[1];
                    arg0->cmd += 2;
                    break;
                case 0x20000:
                    arg0->flags &= ~(u32) arg0->cmd[1];
                    arg0->cmd += 2;
                    break;
                case 0x40000:
                    arg0->drawFlags |= arg0->cmd[1];
                    arg0->cmd += 2;
                    break;
                case 0x80000:
                    arg0->drawFlags &= ~arg0->cmd[1];
                    arg0->cmd += 2;
                    break;
                case 0x100000:
                    arg0->loopCount = arg0->cmd[1];
                    arg0->cmd += 2;
                    break;
                case 0x200000:
                    arg0->cmd = jumpTarget_800897FC(arg0);
                    break;
                case 0x4000000:
                    sndRequest(0x300, arg0->cmd[1], 0x7F00, arg0->cmd[2]);
                    arg0->cmd += 3;
                    break;
                case 0x40000000:
                    arg0->flags |= 0x8000;
                    arg0->cmd++;
                    done = 1;
                    break;
                case 0x80000000:
                    arg0->state = 0xF0;
                    done = 1;
                    break;
                default:
                    done = 1;
                    break;
                }
            }
        } else {
            arg0->wait--;
        }
    }

    if (arg0->animFlags == 0) {
        return;
    }
    if (arg0->animDelay != 0) {
        arg0->animDelay--;
        return;
    }
    if (arg0->animFlags & 2) {
        s32 i;
        s32 *v = &arg0->x;
        for (i = 0; i < 2; i++) {
            s32 *cur = v;
            s32 *dst = v + 1;
            STEP_800897FC(cur, dst, arg0->posTime);
            v += 2;
        }
        arg0->posTime--;
        if (arg0->posTime <= 0) {
            arg0->x = arg0->destX;
            arg0->y = arg0->destY;
            arg0->animFlags &= ~2;
        }
    }
    if (arg0->animFlags & 0x2000000) {
        s32 i;
        s32 *v = &arg0->x;
        for (i = 0; i < 2; i++) {
            s32 *cur = v;
            s32 *dst = v + 1;
            stepHalf_800897FC(cur, dst, arg0->posTime);
            v += 2;
        }
        arg0->posTime--;
        if (arg0->posTime <= 0) {
            arg0->x = arg0->destX;
            arg0->y = arg0->destY;
            arg0->animFlags &= ~0x2000000;
        }
    }
    if (arg0->animFlags & 0x1000) {
        s32 i;
        f32 *v = arg0->pos3d;
        for (i = 0; i < 3; i++) {
            f32 *cur = v;
            f32 *dst = v + 3;
            cur += i;
            dst += i;
            STEP_TO(f32, cur, dst, arg0->posTime);
        }
        arg0->posTime--;
        if (arg0->posTime <= 0) {
            arg0->pos3d[0] = arg0->destPos3d[0];
            arg0->pos3d[1] = arg0->destPos3d[1];
            arg0->pos3d[2] = arg0->destPos3d[2];
            arg0->animFlags &= ~0x1000;
        }
    }
    if (arg0->animFlags & 0x4000) {
        f32 *v = arg0->values;
        f32 *cur;
        f32 *dst;
        s32 i;
        for (i = 0; i < 4; i++) {
            cur = v;
            dst = v + 4;
            cur += i;
            dst += i;
            STEP_TO(f32, cur, dst, arg0->posTime);
        }
        arg0->posTime--;
        if (arg0->posTime <= 0) {
            setVec4_800897FC(arg0->values, arg0->destValues[0], arg0->destValues[1], arg0->destValues[2], arg0->destValues[3]);
            arg0->animFlags &= ~0x4000;
        }
        send_800897FC(arg0);
    }
    if (arg0->animFlags & 4) {
        s32 i;
        u8 *cur = (u8 *)&arg0->color;
        u8 *dst = (u8 *)&arg0->destColor;
        for (i = 0; i < 4; i++) {
            STEP_800897FC(&cur[i], &dst[i], arg0->colorTime);
        }
        arg0->colorTime--;
        if (arg0->colorTime <= 0) {
            arg0->color = arg0->destColor;
            arg0->animFlags &= ~4;
        }
    }
    if (arg0->animFlags & 0x400000) {
        f32 *cur = &arg0->rotX;
        f32 *dst = &arg0->destRotX;
        STEP_800897FC(cur, dst, arg0->rotXTime);
        arg0->rotXTime--;
        if (arg0->rotXTime <= 0) {
            arg0->rotX = arg0->destRotX;
            arg0->animFlags &= ~0x400000;
        }
    }
    if (arg0->animFlags & 0x800000) {
        f32 *cur = &arg0->rotY;
        f32 *dst = &arg0->destRotY;
        STEP_800897FC(cur, dst, arg0->rotYTime);
        arg0->rotYTime--;
        if (arg0->rotYTime <= 0) {
            arg0->rotY = arg0->destRotY;
            arg0->animFlags &= ~0x800000;
        }
    }
    if (arg0->animFlags & 0x1000000) {
        f32 *cur = &arg0->rotZ;
        f32 *dst = &arg0->destRotZ;
        STEP_800897FC(cur, dst, arg0->rotZTime);
        arg0->rotZTime--;
        if (arg0->rotZTime <= 0) {
            arg0->rotZ = arg0->destRotZ;
            arg0->animFlags &= ~0x1000000;
        }
    }
    if (arg0->animFlags & 0x10) {
        f32 *cur = &arg0->scale;
        f32 *dst = &arg0->destScale;
        STEP_800897FC(cur, dst, arg0->scaleTime);
        arg0->scaleTime--;
        if (arg0->scaleTime <= 0) {
            arg0->scale = arg0->destScale;
            arg0->animFlags &= ~0x10;
        }
    }
    if (arg0->animFlags & 0x20) {
        s32 i;
        s32 *v = &arg0->w;
        for (i = 0; i < 3; i++) {
            s32 *cur = v;
            s32 *dst = v + 1;
            STEP_800897FC(cur, dst, arg0->sizeTime);
            v += 2;
        }
        arg0->sizeTime--;
        if (arg0->sizeTime <= 0) {
            arg0->w = arg0->destW;
            arg0->h = arg0->destH;
            arg0->depth = arg0->destDepth;
            arg0->animFlags &= ~0x20;
        }
    }
    if (arg0->animFlags & 0x2000) {
        s32 i;
        f32 *v = arg0->size3d;
        for (i = 0; i < 2; i++) {
            f32 *cur = v;
            f32 *dst = v + 2;
            cur += i;
            dst += i;
            STEP_TO(f32, cur, dst, arg0->sizeTime);
        }
        arg0->sizeTime--;
        if (arg0->sizeTime <= 0) {
            arg0->size3d[0] = arg0->destSize3d[0];
            arg0->size3d[1] = arg0->destSize3d[1];
            arg0->animFlags &= ~0x2000;
        }
    }
    if (arg0->animFlags & 0x40) {
        s32 i;
        TexCoord800897FC *cur = (TexCoord800897FC *)arg0->uv;
        TexCoord800897FC *dst = (TexCoord800897FC *)arg0->destUv;
        for (i = 0; i < 4; i++) {
            STEP_800897FC(&cur->u, &dst->u, arg0->uvTime);
            STEP_800897FC(&cur->v, &dst->v, arg0->uvTime);
            cur++;
            dst++;
        }
        arg0->uvTime--;
        if (arg0->uvTime <= 0) {
            arg0->uv[0] = arg0->destUv[0];
            arg0->uv[1] = arg0->destUv[1];
            arg0->uv[2] = arg0->destUv[2];
            arg0->uv[3] = arg0->destUv[3];
            arg0->uv[4] = arg0->destUv[4];
            arg0->uv[5] = arg0->destUv[5];
            arg0->uv[6] = arg0->destUv[6];
            arg0->uv[7] = arg0->destUv[7];
            arg0->animFlags &= ~0x40;
        }
    }
}

void obj2dDraw(void *p) {
    Obj2d *arg0 = p;
    extern void spriteCurSetRot(f32, s32);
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
        primAddSprite(arg0->primFlags, arg0->pos3d, arg0->size3d, arg0->color, arg0->primTex, arg0->primImage, arg0->uv, arg0->drawFlags, arg0->rotZ);
        break;
    }
}
