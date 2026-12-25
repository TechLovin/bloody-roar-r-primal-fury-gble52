/* 0x80077A1C-0x80078A50. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_8000709C.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000EBC4.h"
#include "auto/text_80010120.h"
#include "auto/text_80013C70.h"
#include "auto/text_80013F24.h"
#include "auto/text_80017E34.h"
#include "auto/text_8002A980.h"
#include "auto/text_8003B800.h"
#include "auto/text_80042844.h"
#include "auto/text_80046AE8.h"
#include "auto/text_8006BEF8.h"
#include "auto/text_800C5380.h"
#include "auto/text_800CA500.h"
#include "game/eft_main.h"
#include "game/saho_par.h"
#include "sysdolphin/baselib/cobj.h"
#include "sysdolphin/baselib/generator.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/gobjgxlink.h"
#include "sysdolphin/baselib/gobjobject.h"
#include "sysdolphin/baselib/gobjplink.h"
#include "sysdolphin/baselib/particle.h"
#include "string.h"

static inline void cp8003F018(u32 n, void *src, void *dst) {
    memcpy(dst, src, n);
}


#define memcpy(d, s, n) cp8003F018(n, s, d)

#undef memcpy

/* GUESS: what the pose opcode gets; its owner is not known */
typedef struct ModelOwner77A1C {
    u8 pad0[0x78];
    Model *model;
} ModelOwner77A1C;

static inline MtxPtr modelGetRootMtx(Model *model) {
    return model->joints->jobj->mtx;
}

static inline void *dobjGetMaterial(HSD_DObj *dobj) {
    return dobj->mobj->mat;
}

static inline void mtxGetColumn(f32 (*mtx)[4], int col, Vec *v) {
    v->x = mtx[0][col];
    v->y = mtx[1][col];
    v->z = mtx[2][col];
}

static inline void mtxSetColumn(f32 (*mtx)[4], int col, Vec *v) {
    mtx[0][col] = v->x;
    mtx[1][col] = v->y;
    mtx[2][col] = v->z;
}

static inline void vecScale(Vec *v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void vecAdd(Vec *v, Vec *a) {
    v->x += a->x;
    v->y += a->y;
    v->z += a->z;
}

static inline void vecSet(Vec *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

u32 *scrOpMtxJoint(Script *script, ScrThread *thread, u32 *c) {
    s32 *p54;
    s32 *p50;

    switch ((*c >> 16) & 0xFF) {
    case 0:
        c = scrGetTwoOperands(script, thread, &p54, &p50, c);
        mtxSetColumn((f32 (*)[4])p54, *c++, (Vec *)p50);
        break;
    case 1:
        c = scrGetTwoOperands(script, thread, &p54, &p50, c);
        mtxGetColumn((f32 (*)[4])p54, *c++, (Vec *)p50);
        break;
    case 2:
        c = scrGetTwoOperands(script, thread, &p54, &p50, c);
        mtxFromYDir((f32 *)p54, (f32 *)p50);
        break;
    case 3: {
        HSD_DObj *dobj;
        u32 i;
        c = scrGetOperand(script, thread, &p54, c);
        dobj = ((ModelJoint *)*p54)[c[0]].dobj;
        for (i = 0; i < c[1] && dobj != NULL; i++) {
            dobj = dobj->next;
        }
        if (dobj->mobj->mat != NULL) {
            thread->cond = thread->result = (s32) dobjGetMaterial(dobj);
        } else {
            thread->cond = thread->result = 0;
        }
        c += 2;
        break;
    }
    case 4: {
        Vec *v;
        Vec pos;
        Motion *motion;
        f32 (*mtx)[4];
        c = scrGetTwoOperands(script, thread, &p54, &p50, c);
        motion = (Motion *)*p54;
        v = &pos;
        thread->cond = thread->result = (s32) modelGetMappedJointMtx(motion, motion->model, *p50);
        mtx = (MtxPtr)thread->result;
        v->x = mtx[0][3];
        v->y = mtx[1][3];
        v->z = mtx[2][3];
        mtx = (f32 (*)[4]) modelGetMappedJointMtx(motion, motion->model, 6);
        v->x = mtx[0][3];
        v->y = mtx[1][3];
        v->z = mtx[2][3];
        mtx = (f32 (*)[4]) modelGetMappedJointMtx(motion, motion->model, 3);
        v->x = mtx[0][3];
        v->y = mtx[1][3];
        v->z = mtx[2][3];
        mtx = (f32 (*)[4]) modelGetMappedJointMtx(motion, motion->model, 0);
        v->x = mtx[0][3];
        v->y = mtx[1][3];
        v->z = mtx[2][3];
        mtx = (f32 (*)[4]) modelGetMappedJointMtx(motion, motion->model, 0x11);
        v->x = mtx[0][3];
        v->y = mtx[1][3];
        v->z = mtx[2][3];
        break;
    }
    case 5: {
        s32 *p3C;
        Vec *v;
        Vec dir;
        Vec base;
        Vec *w;
        f32 (*mtx)[4];
        Model *model;
        Model *src;
        f32 s;
        c = scrGetTwoOperands(script, thread, &p54, &p50, c);
        c = scrGetOperand(script, thread, &p3C, c);
        model = (Model *)*p50;
        src = (Model *)*p54;
        s = -*(f32 *)p3C;
        v = &dir;
        w = &base;
        mtx = modelGetRootMtx(model);
        v->x = mtx[0][1];
        v->y = mtx[1][1];
        v->z = mtx[2][1];
        vecScale(&dir, s);
        mtx = modelGetRootMtx(src);
        w->x = mtx[0][3];
        w->y = mtx[1][3];
        w->z = mtx[2][3];
        vecAdd(&dir, &base);
        modelSetPos(model, &dir.x);
        modelUpdate(model);
        break;
    }
    case 6: {
        Model *model;
        c = scrGetOperand(script, thread, &p54, c);
        model = ((ModelOwner77A1C *)*p54)->model;
        if (c[0] & 0x40) {
            vecSet(&model->joints[c[1]].translate, 0.0f, 0.0f, 0.0f);
        }
        if (c[0] & 0x80) {
            vecSet(&model->joints[c[1]].scale, 1.0f, 1.0f, 1.0f);
        }
        if (c[0] & 0x100) {
            vecSet(&model->joints[c[1]].rotate, 0.0f, 0.0f, 0.0f);
        }
        c += 2;
        break;
    }
    }
    return c;
}

extern u32 *(*fxStartFuncs[])(Script *, s32, u32 *);

static inline u32 *scriptPtr(Script *vm, u32 offset) {
    return (u32 *)(SCR_MAIN(vm)->script.code + offset);
}


typedef struct ModelSet77E88 {
    u8 pad0[0x10];
    u32 *tables[9];
    u8 *parts34[8];
    s32 count;
} ModelSet77E88;

u32 *scrOpEffect(Script *script, ScrThread *thread, u32 *c) {
    extern u32 *fxStart(void *, s32, s32, s32, s32, u32 *);
    extern void chrTrailClaw(Chr *, s32, s32, s32, s32, s32);
    extern s32 scrVar0;
    extern s32 scrVar1;
    extern s32 scrVar2;
    s32 *p58;
    s32 *p54;
    s32 r;

    switch ((*c >> 16) & 0xFF) {
    case 0: {
        u16 group;
        u16 index;
        c = scrGetTwoOperands(script, thread, &p58, &p54, c);
        group = c[0] >> 16;
        index = c[0];
        c = fxStart(script, group, index, *p58, *p54, c + 1);
        break;
    }
    case 1: {
        u16 index;
        c = scrGetOperand(script, thread, &p58, c);
        sysWork.msgPtrs[2] = (void *) *p58;
        index = c[0];
        c = fxStartFuncs[index](script, 0, c + 1);
        break;
    }
    case 2: {
        u16 index;
        c = scrGetTwoOperands(script, thread, &p58, &p54, c);
        sysWork.msgPtrs[2] = (void *) *p58;
        sysWork.msgPtrs[3] = (void *) *p54;
        index = c[0];
        c = fxStartFuncs[index](script, 0, c + 1);
        break;
    }
    case 3: {
        u16 index;
        c = scrGetTwoOperands(script, thread, &p58, &p54, c);
        sysWork.msgPtrs[2] = (void *) *p58;
        sysWork.msgPtrs[3] = (void *) *p54;
        c = scrGetOperand(script, thread, &p58, c);
        sysWork.msgPtrs[4] = (void *) *p58;
        index = c[0];
        c = fxStartFuncs[index](script, 0, c + 1);
        break;
    }
    case 6: {
        Chr *obj;
        s32 kind;
        s32 x;
        s32 y;
        s32 z;
        c = scrGetOperand(script, thread, &p58, c);
        obj = (Chr *) *p58;
        if (!(*(s32 *)((u8 *)dbgOptions + 4) & 8)) {
            return c += 5;
        }
        x = c[2];
        y = c[3];
        z = c[4];
        if (x < 0) {
            x = obj->attackDelay / obj->rate - 4;
        } else {
            x = (x << 8) / obj->rate;
        }
        if (y < 0) {
            y = obj->attackEnd / obj->rate;
        } else {
            y = (y << 8) / obj->rate;
        }
        if (z < 0) {
            z = 4;
        } else {
            z = (z << 8) / obj->rate;
        }
        kind = c[0];
        switch (kind) {
        case 6:
            chrTrailColored(obj, c[1], x, y, z, 0);
            break;
        case 1:
            chrTrailPlain(obj, c[1], x, y, z, 0);
            break;
        case 2:
        case 3:
            chrTrailClaw(obj, c[1], x, y, z, 0);
            break;
        case 4:
            chrTrailBolt(obj, c[1], x, y, z, 0);
            break;
        case 7:
            chrTrailParticle(obj, c[1], x, y, z, 0);
            break;
        case 5:
            chrTrailGlow(obj, c[1], x, y, z, 0);
            break;
        }
        c += 5;
        break;
    }
    case 8:
        fxInit();
        c++;
        break;
    case 9:
        fxExit();
        c++;
        break;
    case 10:
        c = scrGetTwoOperands(script, thread, &p58, &p54, c);
        modelCreate(c, *p58, *p54 | 1);
        thread->sp += 1;
        break;
    case 11: {
        Model *o;
        s32 n;
        u8 link;
        c = scrGetTwoOperands(script, thread, &p58, &p54, c);
        if (*p54 < 0) {
            n = 1;
        } else {
            n = *p54;
        }
        while (1) {
            if (modelGetChild((Model *) *p58, n) == NULL) {
                break;
            }
            o = modelGetChild((Model *) *p58, n);
            o->flags |= c[0];
            o->flags &= ~c[1];
            o->gobj = GObj_Create(0x8000, 0x1E, 0);
            link = gobjKindJObj;
            gobjSetObj(o->gobj, link, o->jobj);
            modelSetGObjData(o->gobj, o);
            if (*p54 > 0) {
                break;
            }
            n++;
        }
        c += 2;
        break;
    }
    case 12: {
        Model *o;
        s32 n;
        u8 link;
        c = scrGetTwoOperands(script, thread, &p58, &p54, c);
        if (*p54 < 0) {
            n = 1;
        } else {
            n = *p54;
        }
        while (1) {
            o = modelGetChild((Model *) *p58, n);
            if (o == NULL) {
                break;
            }
            o->flags |= c[0];
            o->flags &= ~c[1];
            o->gobj = GObj_Create(0x8000, 0x1E, 0);
            link = gobjKindJObj;
            gobjSetObj(o->gobj, link, o->jobj);
            modelSetGObjData(o->gobj, o);
            modelAddAnim(o, c[2], c[3]);
            if (*p54 > 0) {
                break;
            }
            n++;
        }
        c += 4;
        break;
    }
    case 13:
        fxPoolInit();
        c++;
        break;
    case 14:
        fxPoolFree();
        c++;
        break;
    case 15:
        c = scrGetOperand(script, thread, &p58, c);
        r = (s32) (fxCreateModels(*p58, scriptPtr(script, c[0]), c[1], c[2], c[3]));
        thread->result = r;
        thread->cond = r;
        c += 4;
        break;
    case 16: {
        ModelSet77E88 *set;
        s32 i;
        c = scrGetOperand(script, thread, &p58, c);
        set = (ModelSet77E88 *)*p58;
        for (i = 0; i < set->count; i++) {
            GObj_SetupGXLink((HSD_GObj *) (*(s32 *)(*(u8 **)(set->parts34[i] + 4) + 0x2C)), modelGXProc, c[0], c[1]);
        }
        c += 2;
        break;
    }
    case 17: {
        Chr *obj;
        c = scrGetOperand(script, thread, &p58, c);
        if (sysWork.msg > 1000) {
            return scriptPtr(script, c[0]);
        }
        if ((u32) sysWork.msgTarget != *p58) {
            return scriptPtr(script, c[0]);
        }
        obj = sysWork.msgPtrs[0];
        if (obj != NULL && (obj->moveSetFlags & 2)) {
            return scriptPtr(script, c[0]);
        }
        c++;
        break;
    }
    case 18: {
        s32 table;
        s32 entry;
        c = scrGetTwoOperands(script, thread, &p58, &p54, c);
        table = c[0];
        entry = c[1];
        (*(ModelSet77E88 **)p58)->tables[table][entry] = *p54;
        c += 2;
        break;
    }
    case 19:
        r = (s32) (fxCreate(scriptPtr(script, c[1]), c[2], c[3], c[4]));
        thread->result = r;
        thread->cond = r;
        c += 5;
        break;
    case 20:
        c = scrGetTwoOperands(script, thread, &p58, &p54, c);
        thread->cond = fxSetModel((void *)*p58, *p54, c[0]);
        c++;
        break;
    case 21:
        c = scrGetOperand(script, thread, &p58, c);
        r = txgLoad((s32)c, *p58);
        thread->result = r;
        thread->cond = r;
        while (1) {
            u32 v = *c;
            if ((v & 0xFF000000) && (v & 0xFF0000) && (v & 0xFF00) && (v & 0xFF)) {
                c++;
            } else {
                break;
            }
        }
        c++;
        break;
    case 22: {
        s32 slot;
        c = scrGetTwoOperands(script, thread, &p58, &p54, c);
        slot = *p54;
        switch (slot) {
        case 0:
            scrVar0 = *p58;
            break;
        case 1:
            scrVar1 = *p58;
            break;
        case 2:
            scrVar2 = *p58;
            break;
        }
        break;
    }
    case 23: {
        s32 slot;
        c = scrGetTwoOperands(script, thread, &p58, &p54, c);
        slot = *p54;
        switch (slot) {
        case 0:
            *p58 = scrVar0;
            break;
        case 1:
            *p58 = scrVar1;
            break;
        case 2:
            *p58 = scrVar2;
            break;
        }
        break;
    }
    case 24: {
        s32 part;
        c = scrGetTwoOperands(script, thread, &p58, &p54, c);
        part = c[0];
        *(s32 *)((*(ModelSet77E88 **)p58)->parts34[part] + 4) = *p54;
        c++;
        break;
    }
    case 25: {
        Chr *obj;
        s32 time;
        c = scrGetOperand(script, thread, &p58, c);
        obj = (Chr *) *(u8 **)p58;
        if (obj != NULL) {
            sysWork.msgTarget = obj->playerId + 1;
        } else {
            sysWork.msgTarget = 0;
        }
        sysWork.msg = c[0];
        time = c[1];
        if (time <= 0) {
            taskSendAll(0x800);
        } else {
            taskSendAllMax(0x800, time);
        }
        c += 2;
        break;
    }
    case 26: {
        s32 kind;
        c = scrGetOperand(script, thread, &p58, c);
        kind = c[0];
        switch (kind) {
        case 0:
            fightCamShake(*p58, -1);
            fn_800470B0(*p58, -1);
            break;
        case 1:
        case 2:
            break;
        }
        c++;
        break;
    }
    case 27:
        break;
    }
    return c;
}

u32 *scrOpParticle(Script *script, ScrThread *thread, u32 *arg2) {
    s32 *sp18;
    void **sp14;
    s32 r;
    u8 *t;
    void *o;
    s32 *q;
    switch ((*arg2 >> 16) & 0xFF) {
    case 0:
        arg2 = scrGetOperand(script, thread, &sp18, arg2);
        t = assetLoad((s32) arg2, *sp18 | 4);
        if (t == 0) {
            r = 0;
        } else {
            r = *(s32 *)(t + 0x34);
        }
        thread->result = r;
        thread->cond = r;
        while (1) {
            u32 v = *arg2;
            if ((v & 0xFF000000) && (v & 0xFF0000) && (v & 0xFF00) && (v & 0xFF)) {
                arg2++;
            } else {
                break;
            }
        }
        arg2++;
        break;
    case 1:
        arg2 = scrGetTwoOperands(script, thread, &sp18, (s32 **) &sp14, arg2);
        q = (s32 *)*sp14;
        psInitDataBank(*sp18, (s32) q[0], q[1], q[2], 0);
        break;
    case 2:
        arg2 = scrGetOperand(script, thread, &sp18, arg2);
        q = (s32 *)*sp18;
        o = (void *)q[0];
        psInitDataBank(*(u16 *)((u8 *)o + 2), (s32) o, q[1], q[2], 0);
        break;
    case 3:
        psKillAllParticles();
        psKillAllGenerators();
        arg2++;
        break;
    case 4:
        if (arg2[1] != 0) {
            o = (void *) heapAlloc((Blk **) mainHeap, sizeof(HSD_CObj));
            memcpy(o, HSD_CObjGetCurrent(), sizeof(HSD_CObj));
            memset(o, 0, sizeof(HSD_Obj));
            ((HSD_CObj *) o)->aobj = NULL;
            psSetCamera(o);
        } else {
            psSetCamera(0);
        }
        arg2 += 2;
        break;
    }
    return arg2;
}
