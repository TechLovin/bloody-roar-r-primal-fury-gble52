/* 0x8007C6D4-0x800813F0. Original file name unknown; boundaries from constant pools. */
#include "common.h"

typedef struct ArE { u32 flags; s16 f4; s16 pad6; s16 f8; s16 fA; u8 padC[0xA]; s16 f16; s16 f18; u8 pad1A[6]; s16 f20; u8 pad22[2]; f32 f24, f28, f2C; u32 pad30; } ArE;
typedef struct ArT { u8 pad[0x3C]; f32 *p3C; } ArT;
typedef struct ArO { u32 flags; u8 pad4[0x3C]; s32 count; ArE *ents; u8 pad48[4]; ArT *t4C; } ArO;
extern f32 PSVECDistance(f32 *, f32 *);
typedef struct { char pad[0xA8]; char *obj; char pad2[8]; } Fn48764Ent;
typedef struct { char pad[0x38]; Fn48764Ent *ents; } Fn48764Ctx;
extern u32 *scrGetOperand(void *, void *, s32 **, u32 *);
typedef struct GSt { s32 pad0[4]; s32 mode; u8 pad14[0x40]; s32 playerMax; } GSt;
extern GSt gameWork;
void vecFromAnglesScaled(f32 *out, s32 x, s32 y, f32 scale);
void editSetCamRot(void *arg0, void *arg1, f32 *arg2);
void editSetTarRot(u8 *arg0, s32 arg1, f32 *arg2);
void editMoveCam(u8 *arg0, void *arg1, u32 *arg2);
void editMoveTar(u8 *arg0, void *arg1, u32 *arg2);
extern s32 fn_8003FFA8(s32);
s32 fn_8003FFA8(s32 arg0);
extern void replayStart(s32, s32);
extern s32 replayState(s32);
void replayInit(s32 *arg0, s32 arg1);
void replayFree();
s32 fn_8003E648(s32 arg0);
s32 replayAlloc(void);
void replayPrepare(s32 arg0);
void replayRecord(s32 arg0);
void replayPause(s32 arg0);
void replayStop(s32 arg0);
void replayStart(s32 arg0, s32 arg1);
void replayRestart(s32 arg0, s32 arg1);
void fn_8003FF2C(s32 arg0);
void replayEnd(void);
s32 replayState(s32 arg0);
s32 fn_8003FFA8(s32 arg0);
extern f32 PSVECDistance(f32 *, f32 *);
void fightCamInit(s32 *p);
void fn_80042910(void);
void fightCamFindTargets(s32 arg0);
void fightCamSetMode(void *arg0, s32 arg1);
void fightCamRun(s32 *p, s32 arg1);
void fightCamApplyAll(char *p, char *q);
extern s32 camGetCObj();
void fightCamPrint(u8 *arg0);
void fightCamGetTargetMtx(void *out, char *a, s32 ia, s32 ib, s32 flag);
s32 camGetCObj();
void stageInit(s32 *p);
void stageFree(u32 *p);
void stageSetWalls(u8 *obj, s32 mode);
void stageDamageWalls(ArO *o, s32 a, s32 mode);
void stageUpdateWalls(u8 *o, s32 arg1);
void fn_80047FB8(s32 *p, s32 arg1);
void fn_80048058(void);
s32 stageCheckBehindFlag(Fn48764Ctx *arg0, s32 arg1);
s32 stageCheckBehind(Fn48764Ctx *arg0, s32 arg1);
s32 stageCheckAngleFlag(Fn48764Ctx *arg0, s32 arg1, s32 arg2);
s32 stageCheckAngle(Fn48764Ctx *arg0, s32 arg1, s32 arg2);
s32 stageCheckDir(Fn48764Ctx *arg0, s32 arg1, s32 arg2, s32 arg3);
void stageCheckValues(void *arg0);
u32 *scrGetOperand(void *arg0, void *arg1, s32 **arg2, u32 *arg3);
u32 *scrGetTwoOperands(void *arg0, void *arg1, s32 **arg2, s32 **arg3, u32 *arg4);
extern u32 *scrGetOperand(void *, void *, s32 **, u32 *);
extern u32 *scrGetTwoOperands(void *, void *, s32 **, s32 **, u32 *);

typedef struct ScrJoint {
    u8 pad0[0x44];
    f32 mtx[3][4];
} ScrJoint;

typedef struct ScrModelNode {
    u8 pad0[0xB8];
    f32 offset[3];
    u8 padC4[0x220 - 0xC4];
    f32 prevOffset[3];
    u8 pad22C[0x2C4 - 0x22C];
    ScrJoint *joint;
} ScrModelNode;

typedef struct ScrModel {
    u8 pad0[0x38];
    ScrModelNode *node;
} ScrModel;

typedef struct ScrAnimModel {
    u8 pad0[0xA4];
    f32 scale;
    u8 padA8[0xC0 - 0xA8];
    f32 offset[3];
    u8 padCC[0x200 - 0xCC];
    f32 prevOffset[3];
} ScrAnimModel;

typedef struct ScrAnim {
    u32 flags;
    ScrAnimModel *model;
    s32 unk8;
    f32 time;
    s32 unk10;
    f32 endTime;
    f32 prevTime;
    s32 unk1C;
    s32 id;
} ScrAnim;

typedef struct ScrEffect {
    u8 pad0[0x3C];
    u32 *flags;
} ScrEffect;

typedef struct ScrObj {
    u8 pad0[0x18];
    struct ScrObj *unk18;
    u8 pad1C[0x28 - 0x1C];
    s32 unk28;
    u8 pad2C[0x5C - 0x2C];
    s32 unk5C;
} ScrObj;

typedef struct ScrChr {
    u32 flags;
    s32 player;
    u8 pad8[0x10 - 0x8];
    s32 control;
    u8 pad14[0x20 - 0x14];
    s32 stance;
    u8 pad24[0x30 - 0x24];
    ScrObj *script;
    u8 pad34[0x38 - 0x34];
    struct ScrChr *enemy;
    u8 pad3C[0x108 - 0x3C];
    ScrModel *model;
    ScrAnim *anim;
    u8 pad110[0x11C - 0x110];
    u32 chrFlags;
    u32 actionFlags;
    u32 stateFlags;
    u32 moveSetFlags;
    u32 attackFlags;
    u32 damageFlags;
    u32 effectFlags;
    u32 flags138;
    u8 pad13C[0x150 - 0x13C];
    ScrEffect *effect;
    f32 groundY;
    f32 prevPos[3];
    u8 pad164[0x168 - 0x164];
    f32 dir[3];
    u8 pad174[0x17C - 0x174];
    f32 pos[3];
    u8 pad188[0x18C - 0x188];
    s32 angle;
    s32 modelAngle;
    s32 centerAngle;
    f32 centerDist;
    s32 angleDiff;
    u8 pad1A0[0x1A4 - 0x1A0];
    f32 enemyDist;
    u8 pad1A8[0x1AC - 0x1A8];
    u32 moveFlags;
    s32 moveDir;
    f32 moveSpeed;
    f32 moveAccel;
    f32 speedY;
    f32 accelY;
    s32 jumpDir;
    f32 jumpSpeed;
    u8 pad1CC[0x1D0 - 0x1CC];
    s32 damageDir;
    f32 damageSpeed;
    f32 damageBrake;
    s32 turnDir;
    u8 pad1E0[0x1E8 - 0x1E0];
    s32 turnTime;
    u8 pad1EC[0x218 - 0x1EC];
    s32 rate;
    s32 action;
    u8 pad220[0x240 - 0x220];
    s32 damage;
    u8 pad244[0x250 - 0x244];
    s32 maxLife;
    s32 pendingDamage;
    s32 addedDamage;
    s32 lastDamage;
    u8 pad260[0x264 - 0x260];
    s32 pendingBeast;
    u8 pad268[0x26C - 0x268];
    s32 attackEnd;
    s32 attackDelay;
    s32 attackAfter;
    u8 pad278[0x27C - 0x278];
    s32 attackPower;
    u8 pad280[0x294 - 0x280];
    s32 guardTime;
    s32 downTime;
    s32 damageTime;
    s32 ukemiTime;
    s32 unk2A4;
    s32 getTime;
    s32 leverTime;
    s32 throwTime;
    u8 pad2B4[0x790 - 0x2B4];
    s16 comboPower[0x22];
    s16 comboCount;
    u8 pad7D6[0x7F4 - 0x7D6];
    s32 unk7F4;
    s32 unk7F8;
    s32 unk7FC;
    s32 unk800;
    s32 voice;
    s32 voiceTime;
    s32 damageVoice;
    s32 attackVoice;
    s32 attackVoiceTime;
    u32 formFlags;
    s32 weight;
    u8 pad820[0x824 - 0x820];
    s32 attackScale;
    s32 damageScale;
} ScrChr;

typedef struct ScrData {
    u8 pad0[0x8];
    u32 unk8;
    u8 padC[0x38 - 0xC];
    ScrChr *chr;
    u8 pad3C[0x5C - 0x3C];
    u8 *base;
} ScrData;

typedef struct ScrOwner {
    u8 pad0[0x10];
    ScrData *data;
} ScrOwner;

typedef struct ScrThread {
    u8 pad0[0x4C];
    s32 result;
    s32 unk50;
    s32 cond;
} ScrThread;

/* Script operands: 8.8 position, 1.15 speed, 1.7 ratio. */
#define SCR_HI(w) ((s16)((w) >> 16))
#define SCR_LO(w) ((s16)(w))
#define SCR_POS(v) (0.1 * (100.0f * ((f32)(v) / 256.0f)))
#define SCR_SPEED(v) (0.1 * (100.0f * ((f32)(v) / 32768.0f)))
#define TO_FIXED(v) ((s32)(10.0 * (1.0 / 0.1f) * (v)))

typedef struct SysWork {
    u8 pad0[0x60];
    s32 msgArg0;
    s32 msgArg1;
    s32 msgArg2;
} SysWork;

extern SysWork sysWork;

/* Colors of an effect: the first point, then the rest of the trail. */
u32 scrDiscColors[18];
extern u32 lbl_801FF5E8;
extern f32 scrDiscSize[2];

/* Height operand: 1 stands for the default, others are half a position. */
static inline f32 scrGetHeight(s16 val) {
    if (val == 1) {
        return -30.0f;
    }
    return 0.5 * SCR_POS(val);
}

/* Offset of an effect that only has a height operand. */
static inline void scrSetHeightPos(f32 *pos, s16 val) {
    f32 height = scrGetHeight(val);
    pos[0] = 0.0f;
    pos[1] = 0.0f;
    pos[2] = 0.0f;
    pos[3] = height;
}

/* Signed 8-bit argument of a script command word. */
static inline s8 scrGetSignedArg(u32 cmd) {
    return cmd >> 8;
}

/* Stores a command's result and the condition the next branch tests. */
static inline void scrSetResult(ScrThread *thread, s32 val) {
    thread->result = val;
    thread->cond = val;
}

/* Draws one frame of the full-screen fade; the sign of the operand picks the style. */
static inline void scrDrawFade(s32 **arg, s32 n) {
    extern void spriteBeginCentered(s16, s32);
    extern void spriteCurFlagsOr(s32);
    extern void spriteCurSetTexFlags(s8);
    extern void spriteCurSetPos(s16, s16);
    extern void spriteCurSetSize(s16, s16);
    extern void spriteCurSetRGB(u8, u8, u8);
    extern void spriteCurSetAlpha(u8);
    extern void spriteCurSetScale(f32);
    extern void spriteCurClear(void);
    s32 alpha;
    s32 color;
    f32 scale;
    f32 t;

    spriteBeginCentered(0, 2);
    if (n < 0x100) {
        t = n / 256.0f;
        if (**arg < 0) {
            scale = 1.0f + 0.05f * t;
            color = 0xF0;
            alpha = 64.0f + 128.0f * t;
        } else {
            spriteCurFlagsOr(0x26);
            scale = 1.0f + 0.15f * t;
            color = 0xF0;
            alpha = 64.0f + 128.0f * t;
        }
    } else {
        t = 1.0f - (n - 0x100) / 256.0f;
        if (**arg < 0) {
            scale = 1.0f + 0.05f * t;
            color = 0xF0;
            alpha = 192.0f * t;
        } else {
            spriteCurFlagsOr(0x26);
            scale = 1.0f + 0.15f * t;
            color = 0xF0;
            alpha = 192.0f * t;
        }
    }
    spriteCurSetPos(0x140, 0xF0);
    spriteCurSetSize(0x280, 0x1E0);
    spriteCurSetTexFlags(0x10);
    spriteCurSetScale(scale);
    spriteCurSetAlpha(alpha);
    spriteCurSetRGB(color, color, color);
    spriteCurClear();
}

u32 *scrOpAttack(ScrOwner *owner, ScrThread *thread, u32 *p) {
    extern u32 *scrGetOperand(void *, void *, void *, u32 *);
    extern u32 *scrGetTwoOperands(void *, void *, void *, void *, u32 *);
    extern s32 chrStartAction(void *, s32);
    extern void cmdClear(void *);
    extern void chrClearSpAtk(void *);
    extern void chrClearThrow(void *);
    extern void chrClearJpAtk(void *);
    extern void editAtkTouch(void *, void *, u32 *);
    extern void editAtkPow(void *, void *, u32 *);
    extern void editAtkTime(void *, void *, u32 *);
    extern void editReversal(void *, void *, u32 *);
    extern void editAtkTouchOfs(void *, void *, u32 *);
    extern s32 hitAddShape(void *, s32, s32, f32 *);
    extern s32 hitAddShape2(void *, s32, s32, f32 *, s32, f32);
    extern s32 hitHasJoint(void *, s32);
    extern void gaugeAdd(void *, s32);
    extern void chrMakeTrail(void *, s32, s32);
    extern void chrSetAttackPower(void *, s32, s32, s32);
    extern void chrSetAttackAngle(void *, s32, s32);
    extern void chrSetAttackTime(void *, s32, s32, s32);
    extern void chrClearTrail(void *);
    extern void chrSetForm(void *, s32);
    extern void chrEndBeast(void *, s32, s32);
    extern void chrRequestForm(void *, s32);
    extern void chrSyncMotionToEnemy(void *, s32);
    extern void chrSetReversalDelay(void *, s32);
    extern void chrSetReversalTime(void *, s32);
    extern void fxSendClear(void *);
    extern void chrSetRate(void *, s32);
    extern s32 taskSendAll(s32);
    extern void primAddDisc(f32 *, u32 *, f32 *, u8, u32, s32, u16, f32, f32);
    u32 cmd = *p;
    ScrChr **obj;
    s32 *arg;
    s32 op;

    switch ((u8)(cmd >> 16)) {
    case 0:
        p = scrGetTwoOperands(owner, thread, &obj, &arg, p);
        scrSetResult(thread, chrStartAction(*obj, *arg));
        break;
    case 1:
        p = scrGetOperand(owner, thread, &obj, p);
        cmdClear(*obj);
        break;
    case 2:
        p = scrGetOperand(owner, thread, &obj, p);
        chrClearSpAtk(*obj);
        break;
    case 3:
        p = scrGetOperand(owner, thread, &obj, p);
        chrClearThrow(*obj);
        chrClearJpAtk(*obj);
        break;
    case 4: {
        f32 pos[4];
        u32 *q;
        editAtkTouch(owner, thread, p);
        op = (s8)(*p >> 8);
        q = scrGetOperand(owner, thread, &obj, p);
        scrSetHeightPos(pos, SCR_LO(q[0]));
        chrMakeTrail(*obj, hitAddShape(*obj, op, SCR_HI(q[0]), pos), q[1]);
        p = q + 2;
        break;
    }
    case 5: {
        u32 *q;
        editAtkPow(owner, thread, p);
        op = (s8)(*p >> 8);
        q = scrGetOperand(owner, thread, &obj, p);
        chrSetAttackPower(*obj, op, SCR_HI(q[0]), SCR_LO(q[0]));
        p = q + 1;
        break;
    }
    case 6: {
        u32 *q = scrGetOperand(owner, thread, &obj, p);
        chrSetAttackAngle(*obj, SCR_HI(q[0]), -SCR_LO(q[0]));
        p = q + 1;
        break;
    }
    case 7: {
        u32 *q;
        editAtkTime(owner, thread, p);
        op = (s8)(*p >> 8);
        q = scrGetOperand(owner, thread, &obj, p);
        chrSetAttackTime(*obj, op, SCR_HI(q[0]), SCR_LO(q[0]));
        chrClearTrail(*obj);
        p = q + 1;
        break;
    }
    case 8:
        op = (s8)(cmd >> 8);
        p = scrGetOperand(owner, thread, &obj, p);
        if ((*obj)->stance / 16 != 3 || (op & 0xF0)) {
            chrSetForm(*obj, op);
        }
        break;
    case 9:
        op = (s8)(cmd >> 8);
        p = scrGetOperand(owner, thread, &obj, p);
        chrEndBeast(*obj, op, 1);
        break;
    case 10:
        op = (s8)(cmd >> 8);
        p = scrGetOperand(owner, thread, &obj, p);
        chrRequestForm(*obj, op);
        break;
    case 11:
        op = (s8)(cmd >> 8);
        p = scrGetOperand(owner, thread, &obj, p);
        chrSyncMotionToEnemy(*obj, op);
        break;
    case 12: {
        u32 *q;
        editReversal(owner, thread, p);
        q = scrGetOperand(owner, thread, &obj, p);
        chrSetReversalDelay(*obj, SCR_HI(q[0]));
        chrSetReversalTime(*obj, SCR_LO(q[0]));
        p = q + 1;
        break;
    }
    case 13:
        op = scrGetSignedArg(cmd);
        p = scrGetOperand(owner, thread, &obj, p);
        chrSetReversalDelay(*obj, op);
        break;
    case 14:
        op = scrGetSignedArg(cmd);
        p = scrGetOperand(owner, thread, &obj, p);
        chrSetReversalTime(*obj, op);
        break;
    case 15: {
        ScrChr *chr;
        p = scrGetOperand(owner, thread, &obj, p);
        chr = *obj;
        owner->data->unk8 |= 0x10;
        chr->script->unk18->unk5C = chr->enemy->script->unk28;
        break;
    }
    case 16:
        p = scrGetOperand(owner, thread, &obj, p);
        fxSendClear(*obj);
        break;
    case 17: {
        f32 pos[4];
        u32 *q;
        s32 id;
        editAtkTouchOfs(owner, thread, p);
        op = (s8)(*p >> 8);
        q = scrGetOperand(owner, thread, &obj, p);
        id = SCR_HI(q[0]);
        pos[0] = SCR_POS(SCR_LO(q[0]));
        pos[1] = SCR_POS(SCR_HI(q[1]));
        pos[2] = SCR_POS(SCR_LO(q[1]));
        pos[3] = scrGetHeight(SCR_HI(q[2]));
        chrMakeTrail(*obj, hitAddShape(*obj, op, id, pos), q[3]);
        p = q + 4;
        break;
    }
    case 18:
        p = scrGetTwoOperands(owner, thread, &obj, &arg, p);
        chrSetRate(*obj, *arg);
        break;
    case 19: {
        f32 pos[4];
        u32 *q;
        op = scrGetSignedArg(cmd);
        q = scrGetOperand(owner, thread, &obj, p);
        scrSetHeightPos(pos, SCR_LO(q[0]));
        chrMakeTrail(*obj, hitAddShape2(*obj, op, SCR_HI(q[0]), pos, SCR_HI(q[2]), *(f32 *)&q[3]), q[1]);
        p = q + 4;
        break;
    }
    case 20:
        p = scrGetOperand(owner, thread, &obj, p);
        lbl_801FF5E8 = (u32)*obj;
        break;
    case 21: {
        int i;
        p = scrGetTwoOperands(owner, thread, &obj, &arg, p);
        scrDiscColors[0] = (u32)*obj;
        for (i = 0; i < 17; i++) {
            scrDiscColors[i + 1] = *arg;
        }
        break;
    }
    case 22: {
        f32 *x;
        f32 *y;
        p = scrGetTwoOperands(owner, thread, &x, &y, p);
        scrDiscSize[0] = *x;
        scrDiscSize[1] = *y;
        break;
    }
    case 23: {
        u32 *colors = scrDiscColors;
        ScrChr *chr;
        ScrJoint *joint;
        u32 *q;
        u32 flags;
        f32(*mtx)[4];
        f32 pos[3];
        q = scrGetOperand(owner, thread, &obj, p);
        chr = *obj;
        flags = lbl_801FF5E8 | (u16)(q[0] >> 16);
        joint = (ScrJoint *)((Fn48764Ctx *)chr->model)->ents[SCR_LO(q[0])].obj;
        mtx = joint->mtx;
        pos[0] = mtx[0][3];
        pos[1] = mtx[1][3];
        pos[2] = mtx[2][3];
        switch (flags & 0xF) {
        case 0:
            op = 0x616;
            break;
        case 1:
            op = 0x636;
            break;
        case 2:
            op = 0x626;
            break;
        }
        switch (flags & 0xF0) {
        case 0:
            break;
        case 0x10:
            op |= 1;
            break;
        }
        switch (flags & 0xF00) {
        case 0:
            primAddDisc(pos, colors, NULL, 16, 0, 0, op, 0.1 * *(f32 *)&q[1], 0.0f);
            break;
        case 0x100:
            primAddDisc(pos, colors, scrDiscSize, 16, 0x10000000, 0, op | 0x400, 0.1 * *(f32 *)&q[1], 0.0f);
            break;
        }
        p = q + 2;
        break;
    }
    case 24: {
        ScrChr *chr;
        p = scrGetTwoOperands(owner, thread, &obj, &arg, p);
        chr = *obj;
        scrSetResult(thread, 0);
        if (*arg < 0) {
            if (chr->flags & 4) {
                chr->flags &= ~0xC00;
                chr->flags |= 0x400;
                scrSetResult(thread, 1);
            }
        } else {
            if (!(chr->flags & 4)) {
                chr->flags &= ~0xC00;
                chr->flags |= 0x800;
                scrSetResult(thread, 1);
            }
        }
        break;
    }
    case 25: {
        ScrChr *chr;
        s32 n;
        p = scrGetTwoOperands(owner, thread, &obj, &arg, p);
        chr = *obj;
        n = __abs(*arg);
        if (n >= 0x200) {
            chr->flags &= ~0xC00;
            scrSetResult(thread, 1);
        } else {
            scrDrawFade(&arg, n);
            scrSetResult(thread, 0);
        }
        break;
    }
    case 26: {
        ScrChr *chr;
        p = scrGetTwoOperands(owner, thread, &obj, &arg, p);
        chr = *obj;
        chr->control = *arg;
        sysWork.msgArg0 = 0;
        sysWork.msgArg1 = chr->control;
        sysWork.msgArg2 = 0;
        taskSendAll(0x8000);
        break;
    }
    case 27: {
        u32 *q = scrGetOperand(owner, thread, &obj, p);
        gaugeAdd(*obj, SCR_HI(q[0]));
        p = q + 1;
        break;
    }
    case 28:
        op = scrGetSignedArg(cmd);
        p = scrGetOperand(owner, thread, &obj, p);
        scrSetResult(thread, hitHasJoint(*obj, op));
        break;
    }
    return p;
}

u32 *scrOpFightCam(void *a0, char *a1, u32 *p) {
    extern u32 *scrGetOperand(void *, void *, s32 **, u32 *);
    extern u32 *scrGetTwoOperands(void *, void *, s32 **, s32 **, u32 *);
    extern s32 fightCamInit();
    extern void fn_80042910();
    extern void fightCamFindTargets();
    extern void fightCamSetMode();
    extern void fightCamRun();
    extern void fightCamApplyAll();
    extern void fightCamPrint();
    extern void vecFromAnglesScaled(f32 *, s32, s32, f32);
    extern void PSMTXMultVec(void *, void *, void *);
    extern void fightCamGetTargetMtx(void *, s32, s32, s32, s32);
    extern void editSetCamRot(void *, void *, u32 *);
    extern void editSetTarRot(void *, void *, u32 *);
    extern void editMoveCam(void *, void *, u32 *);
    extern void editMoveTar(void *, void *, u32 *);
    extern s32 camGetCObj();
    s32 *a;
    s32 *b;
    f32 v1[4];
    f32 v2[5];
    f32 pad[3];
    f32 *w1 = v1;
    f32 *w2 = v2;
    s32 r;
    char *e;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        r = fightCamInit(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 1:
        p = scrGetOperand(a0, a1, &a, p);
        fn_80042910(*a);
        break;
    case 2:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        fightCamSetMode(*a, *b);
        break;
    case 3:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        fightCamFindTargets(*a, *b);
        break;
    case 4:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        fightCamRun(*a, *b);
        break;
    case 5:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        fightCamApplyAll(*a, *b);
        break;
    case 6:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        fightCamPrint(*a, *b);
        break;
    case 7:
        p = scrGetOperand(a0, a1, &a, p);
        e = (char *)*a;
        vecFromAnglesScaled((f32 *)(e + 0x158), (s32)(182.04445f * *(f32 *)(e + 0x114)), (s32)(182.04445f * *(f32 *)(e + 0x110)), *(f32 *)(e + 0x118));
        if (*(s32 *)(e + 0x50) & 8) {
            PSMTXMultVec(e + 0x164, e + 0x158, e + 0x158);
        } else {
            *(f32 *)(e + 0x158) = *(f32 *)(e + 0x170) + *(f32 *)(e + 0x158);
            *(f32 *)(e + 0x15c) = *(f32 *)(e + 0x180) + *(f32 *)(e + 0x15c);
            *(f32 *)(e + 0x160) = *(f32 *)(e + 0x190) + *(f32 *)(e + 0x160);
        }
        break;
    case 8:
        p = scrGetOperand(a0, a1, &a, p);
        e = (char *)*a;
        vecFromAnglesScaled((f32 *)(e + 0x158), (s32)(182.04445f * *(f32 *)(e + 0x120)), (s32)(182.04445f * *(f32 *)(e + 0x11c)), *(f32 *)(e + 0x124));
        if (*(s32 *)(e + 0x50) & 0x80) {
            PSMTXMultVec(e + 0x164, e + 0x158, e + 0x158);
        } else {
            *(f32 *)(e + 0x158) = *(f32 *)(e + 0x170) + *(f32 *)(e + 0x158);
            *(f32 *)(e + 0x15c) = *(f32 *)(e + 0x180) + *(f32 *)(e + 0x15c);
            *(f32 *)(e + 0x160) = *(f32 *)(e + 0x190) + *(f32 *)(e + 0x160);
        }
        break;
    case 9:
        e = *(char **)(a1 + 0x5C);
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        {
            f32 x = *b;
            f32 y = *(s32 *)e;
            f32 z = *(f32 *)(e + 4);
            w1[0] = x;
            w1[1] = y;
            w1[2] = z;
        }
        *(s32 *)(a1 + 0x5C) += 8;
        break;
    case 10:
        e = *(char **)(a1 + 0x5C);
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        {
            f32 x = *b;
            f32 y = *(s32 *)e;
            f32 z = *(f32 *)(e + 4);
            w2[0] = x;
            w2[1] = y;
            w2[2] = z;
        }
        *(s32 *)(a1 + 0x5C) += 8;
        break;
    case 11: {
        u32 *q = scrGetTwoOperands(a0, a1, &a, &b, p);
        e = (char *)*a;
        *(s32 *)(e + 0x24) = *b;
        *(s32 *)(e + 0x1C) = (s16)(*q >> 16);
        *(s32 *)(e + 0x20) = (s16)*q;
        if (*(s32 *)(e + 0x50) & 0x100) {
            fightCamGetTargetMtx(e + 0x164, *(s32 *)(e + 0x24), *(s32 *)(e + 0x1C), *(s32 *)(e + 0x20), 1);
        } else {
            fightCamGetTargetMtx(e + 0x164, *(s32 *)(e + 0x24), *(s32 *)(e + 0x1C), *(s32 *)(e + 0x20), 0);
        }
        p = q + 1;
        break;
    }
    case 12: {
        f32 *d;
        editSetCamRot(a0, a1, p);
        d = (f32 *)scrGetOperand(a0, a1, &a, p);
        p = (u32 *)(d + 3);
        e = (char *)*a;
        *(f32 *)(e + 0x110) = -d[0];
        *(f32 *)(e + 0x114) = -d[1];
        *(f32 *)(e + 0x118) = 0.1 * d[2];
        break;
    }
    case 13: {
        f32 *d;
        editSetTarRot(a0, a1, p);
        d = (f32 *)scrGetOperand(a0, a1, &a, p);
        p = (u32 *)(d + 3);
        e = (char *)*a;
        *(f32 *)(e + 0x11C) = -d[0];
        *(f32 *)(e + 0x120) = -d[1];
        *(f32 *)(e + 0x124) = 0.1 * d[2];
        break;
    }
    case 14: {
        u32 *q;
        editMoveCam(a0, a1, p);
        q = scrGetOperand(a0, a1, &a, p);
        p = q + 2;
        e = (char *)*a;
        *(s32 *)(e + 0x5C) = (s16)(q[0] >> 16);
        *(s32 *)(e + 0x64) = (s16)q[0];
        *(s32 *)(e + 0x6C) = (s16)(q[1] >> 16);
        *(s32 *)(e + 0x74) = (s16)q[1];
        break;
    }
    case 15: {
        u32 *q;
        editMoveTar(a0, a1, p);
        q = scrGetOperand(a0, a1, &a, p);
        p = q + 2;
        e = (char *)*a;
        *(s32 *)(e + 0x60) = (s16)(q[0] >> 16);
        *(s32 *)(e + 0x68) = (s16)q[0];
        *(s32 *)(e + 0x70) = (s16)(q[1] >> 16);
        *(s32 *)(e + 0x78) = (s16)q[1];
        break;
    }
    case 16: {
        u32 *q = scrGetOperand(a0, a1, &a, p);
        e = (char *)*a;
        if (*(u32 *)(e + 0x50) & *q) {
            p = 0;
        } else {
            p = q + 1;
        }
        break;
    }
    case 17: {
        f32 *d;
        editSetCamRot(a0, a1, p);
        d = (f32 *)scrGetOperand(a0, a1, &a, p);
        p = (u32 *)(d + 3);
        e = (char *)*a;
        *(f32 *)(e + 0x128) = -d[0];
        *(f32 *)(e + 0x12C) = -d[1];
        *(f32 *)(e + 0x130) = 0.1 * d[2];
        break;
    }
    case 18: {
        f32 *d;
        editSetTarRot(a0, a1, p);
        d = (f32 *)scrGetOperand(a0, a1, &a, p);
        p = (u32 *)(d + 3);
        e = (char *)*a;
        *(f32 *)(e + 0x134) = -d[0];
        *(f32 *)(e + 0x138) = -d[1];
        *(f32 *)(e + 0x13C) = 0.1 * d[2];
        break;
    }
    case 19:
        p = scrGetOperand(a0, a1, &a, p);
        r = camGetCObj(*a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    }
    return p;
}

u32 *scrOpStage(void *a0, u8 *a1, u32 *p) {
    typedef struct E7D_El { u8 p0[0xA8]; f32 *x; u8 p1[8]; } E7D_El;
    typedef struct E7D_Ob { u8 p0[0x38]; E7D_El *e; } E7D_Ob;
    extern u32 *scrGetOperand(void *, void *, s32 **, u32 *);
    extern u32 *scrGetTwoOperands(void *, void *, s32 **, s32 **, u32 *);
    extern void stageInit(s32, s32);
    extern void stageFree(s32);
    extern void stageUpdateWalls(s32, s32);
    extern void stageCheckValues(s32, s32);
    extern void fn_80048058(s32, s32);
    extern void stageDamageWalls(s32, s32, s32);
    extern void stageSetWalls(s32, s32);
    extern s32 fn_80047FB8(s32, s32);
    extern s32 stageCheckBehindFlag(s32, s32);
    extern s32 stageCheckBehind(s32, s32);
    extern s32 stageCheckAngleFlag(s32, s32, s32);
    extern s32 stageCheckAngle(s32, s32, s32);
    extern s32 stageCheckDir(s32, s32, s32, s32);
    s32 *a;
    s32 *b;
    f32 pad3;
    f32 v[3];
    f32 w[3];
    f32 pad[8];
    s32 r;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        stageInit(*a, *b);
        break;
    case 1:
        p = scrGetOperand(a0, a1, &a, p);
        stageFree(*a);
        break;
    case 2:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        stageUpdateWalls(*a, *b);
        break;
    case 3:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        stageCheckValues(*a, *b);
        break;
    case 4: {
        u32 n = (u8)(*p >> 8);
        p = scrGetOperand(a0, a1, &a, p);
        fn_80048058(*a, n);
        break;
    }
    case 5: {
        s32 *q;
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        q = *(s32 **)(a1 + 0x5C);
        stageDamageWalls(*a, *b, *q);
        *(s32 *)(a1 + 0x5C) += 4;
        break;
    }
    case 6:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        stageSetWalls(*a, *b);
        break;
    case 7:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *(s32 *)(a1 + 0x5C) += 4;
        break;
    case 8:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        r = fn_80047FB8(*a, *b);
        break;
    case 9:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        r = stageCheckBehindFlag(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 10:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        r = stageCheckBehind(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 11:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        r = stageCheckAngleFlag(*a, *b, (s16)(*p >> 16));
        *(s32 *)(a1 + 0x4C) = r;
        p++;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 12:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        r = stageCheckAngle(*a, *b, (s16)(*p >> 16));
        *(s32 *)(a1 + 0x4C) = r;
        p++;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 13:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        r = stageCheckDir(*a, *b, (s16)(*p >> 16), (s16)*p);
        *(s32 *)(a1 + 0x4C) = r;
        p++;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 14: {
        f32 best;
        f32 d;
        u8 *n;
        u8 *bestObj;
        u8 *c;
        E7D_Ob *o;
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        n = *(u8 **)(*(u8 **)((u8 *)&gameWork + 0x664) + 0x30);
        o = (E7D_Ob *)*a;
        w[0] = o->e[*b].x[0x50 / 4];
        w[1] = o->e[*b].x[0x60 / 4];
        w[2] = o->e[*b].x[0x70 / 4];
        best = 1000.0f;
        bestObj = 0;
        c = *(u8 **)((u8 *)&gameWork + 0x668);
        if (c != 0) {
            d = PSVECDistance(w, (f32 *)(c + 0x17C));
            if (best > d) {
                best = d;
                bestObj = c;
            }
        }
        c = *(u8 **)((u8 *)&gameWork + 0x66C);
        if (c != 0) {
            d = PSVECDistance(w, (f32 *)(c + 0x17C));
            if (best > d) {
                best = d;
                bestObj = c;
            }
        }
        if (n != 0) {
            v[0] = *(f32 *)(n + 0xB0);
            v[1] = 0.0f;
            v[2] = *(f32 *)(n + 0xB8);
            d = PSVECDistance(w, v);
            d += 30.0;
            if (best > d) {
                best = d;
                bestObj = 0;
            }
        }
        *(f32 *)(a1 + 0x4C) = best;
        *(u8 **)(a1 + 0x54) = bestObj;
        break;
    }
    }
    return p;
}

extern f32 *sinTable;
extern u8 btlHitWork[];
s32 moveDirToAngle(void *arg0, s32 arg1);
s32 moveAngleToDir(void *arg0, s32 arg1);
f32 motKeyToTime(void *, s32);
s32 motTimeToKey(void *, f32);
void modelSetAngle(void *, s32);
void editBra(void *arg0, void *arg1, u32 *arg2);
void editSe(void *arg0, void *arg1, u32 *arg2);
void editZan(void *arg0, void *arg1, u32 *arg2);
f32 stageGetGroundY(s32 unused);
s32 sndRequest(s32, s32, s32, s32);
u32 HSD_Rand(void);

#define PLAY_VOICE(chr, id, delay) \
    if (((id) & 0xF00) == 0x200) { \
        sndRequest(0x300, (id) + ((chr)->player << 8), 0x7F00, delay); \
    } else { \
        sndRequest(0x300, id, 0x7F00, delay); \
    }

#define SCR_RESULT(x) \
    r = (x) ? 1 : 0; \
    thread->result = r; \
    thread->cond = r;

/* Set, clear, mask, add, toggle and test for one flags word. */
#define SCR_FLAG_OPS(n, field) \
    case (n): \
        t->field = mask; \
        SCR_RESULT(t->field); \
        break; \
    case (n) + 1: \
        t->field &= ~mask; \
        SCR_RESULT(t->field); \
        break; \
    case (n) + 2: \
        t->field &= mask; \
        SCR_RESULT(t->field); \
        break; \
    case (n) + 3: \
        t->field |= mask; \
        SCR_RESULT(t->field); \
        break; \
    case (n) + 4: \
        t->field ^= mask; \
        SCR_RESULT(t->field); \
        break; \
    case (n) + 5: \
        SCR_RESULT(t->field & mask); \
        break;

static inline f32 tbl_sin(int angle) {
    return sinTable[((angle + 2) >> 2) & 0x3FFF];
}

static inline f32 tbl_cos(int angle) {
    return sinTable[(((angle + 2) >> 2) + 0x1000) & 0x3FFF];
}

static inline void scrVecCopy(f32 *dst, f32 *src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

static inline void scrVecAdd(f32 *dst, f32 *a, f32 *b) {
    dst[0] = a[0] + b[0];
    dst[1] = a[1] + b[1];
    dst[2] = a[2] + b[2];
}

/* 8-bit argument of a script command word. */
static inline s32 scrGetArg(u32 cmd) {
    return (cmd >> 8) & 0xFF;
}

/* Low 8-bit argument of a script command word. */
static inline s32 scrGetArg2(u32 cmd) {
    return cmd & 0xFF;
}

/* A random number to compare with a chance out of 256. */
static inline s32 scrRandByte(void) {
    return (HSD_Rand() >> 8) & 0xFF;
}

static inline s32 scrTurnAngle(ScrChr *chr, s32 angle) {
    return moveDirToAngle(chr, angle);
}

/* Turn to an angle: over mode frames, or (mode 0) towards the enemy. */
static inline void scrCmdTurn(ScrChr *chr, s32 mode, s32 dir, s32 val) {
    int angle = val * 16;
    int speed;

    chr->moveFlags &= ~4;
    if (mode == 0) {
        speed = scrTurnAngle(chr, chr->angleDiff);
        if (dir == 0) {
            if (__abs(speed) >= angle) {
                speed = 0;
            } else {
                speed = angle / (chr->rate * 0xB60 / 256);
            }
        } else {
            if (__abs(speed) <= angle) {
                speed = 0;
            } else {
                speed = angle / (chr->rate * 0xB60 / 256);
            }
        }
    } else {
        speed = mode & 0x7F;
        if (mode & 0x80) {
            chr->moveFlags |= 4;
        }
    }
    chr->turnDir = angle;
    chr->turnTime = speed << 8;
    if (dir == 0) {
        chr->stateFlags &= ~0x08000000;
    } else {
        chr->stateFlags |= 0x08000000;
    }
    if (speed != 0) {
        chr->stateFlags |= 0x20000;
    } else {
        chr->stateFlags &= ~0x20000;
    }
}

/* An angle relative to the direction of the enemy. */
static inline s32 scrEnemyAngle(ScrChr *chr, s32 angle) {
    return chr->modelAngle + chr->centerAngle + angle;
}

/* Whether a command works on the enemy. */
static inline s8 scrIsEnemy(u32 cmd) {
    return cmd;
}

/* Address of script data at an offset. */
static inline u32 *scrGetData(ScrOwner *owner, u32 offset) {
    return (u32 *)(owner->data->base + offset);
}

static inline f32 scrAbs(f32 x) {
    return __fabsf(x);
}

/* Seconds to the nearest frame. */
static inline s32 scrSecToFrame(f32 time) {
    return (60.0f * time > 0.0f) ? (s32)(60.0f * time + 0.5f) : (s32)(60.0f * time - 0.5f);
}

/* The frame the animation is on. */
static inline s32 scrCurFrame(ScrChr *chr) {
    s32 cur = scrSecToFrame(chr->anim->time);
    s32 frame = cur - 1;
    if (cur - 1 < 0) {
        frame = 0;
    }
    return frame;
}

static inline s32 scrAnimFrame(ScrChr *chr) {
    return motTimeToKey(chr->anim, chr->anim->time);
}

/* The time of the frame after the one the animation is on. */
static inline f32 scrNextTime(ScrChr *chr) {
    return motKeyToTime(chr->anim, scrAnimFrame(chr) + 1);
}

/* Turn the model so that the character faces angle. */
static inline void scrSetModelAngle(ScrChr *chr, s32 angle) {
    modelSetAngle(chr->model, angle - (chr->modelAngle - chr->angle));
}

static inline s32 scrIsWaiting(ScrChr *t) {
    return (t->actionFlags & 0x80000000) && t->attackDelay == 0;
}

u32 *scrOpAction(ScrOwner *owner, ScrThread *thread, u32 *p) {
    extern u32 *scrGetTwoOperands(void *, void *, void *, void *, u32 *);
    extern f32 *stageGetCenterMtx(s32);
    extern void modelSetPos(void *, f32 *);
    extern void modelGetPos(void *, f32 *);
    extern s32 modelGetAngle(void *);
    extern void modelSetAngle(void *, s32);
    extern void modelRotate(void *, s32);
    extern s32 vecGetYaw(void *);
    extern s32 motBindTracks(void *);
    extern void lifeRecover(void *, s32);
    extern s32 gaugeExists(void *);
    extern s32 gaugeIsReady(void *, s32);
    extern void chrEndBeast(void *, s32, s32);
    extern f32 motKeyToTime(void *, s32);
    extern void motBeginBlend(void *, s32);
    extern s32 motTimeToKey(void *, f32);
    extern void chrSetMotionRate(void *, s32, f32, f32);
    extern void chrSetMotionRateAdd(void *, s32, f32, f32);
    extern void fn_8001C1B8(void *, s32, s32);
    extern s32 fn_8001C210(void *);
    extern void stageShake(s32);
    extern s32 fn_8001D07C(void *);
    extern s32 fn_8001D0BC(void *);
    extern s32 chrMapVoice(void *, s32);
    extern void fightCamShake(s32, s32);
    extern void fn_800470B0(s32, s32);
    extern void *colTestShape(void *, s32, s32, s32, void *);
    extern s32 taskSendAll(s32);
    u32 cmd = *p;
    ScrChr *chr = owner->data->chr;
    ScrChr *enemy = chr->enemy;
    s32 *arg;
    s32 target;

    switch ((u8)(cmd >> 16)) {
    case 0: {
        f32 *dst;
        p = scrGetTwoOperands(owner, thread, &dst, &arg, p);
        *dst = SCR_POS(*arg);
        break;
    }
    case 1: {
        f32 *dst;
        p = scrGetTwoOperands(owner, thread, &dst, &arg, p);
        *dst = SCR_SPEED(*arg);
        break;
    }
    case 2: {
        f32 *dst;
        p = scrGetTwoOperands(owner, thread, &dst, &arg, p);
        *dst = *arg / 128.0f;
        break;
    }
    case 3: {
        f32 *dst;
        p = scrGetTwoOperands(owner, thread, &dst, &arg, p);
        *dst += SCR_POS(*arg);
        break;
    }
    case 4: {
        f32 *dst;
        p = scrGetTwoOperands(owner, thread, &dst, &arg, p);
        *dst += SCR_SPEED(*arg);
        break;
    }
    case 5: {
        f32 *dst;
        p = scrGetTwoOperands(owner, thread, &dst, &arg, p);
        *dst = *dst * *arg / 128.0f;
        break;
    }
    case 6: {
        s32 mode = scrGetArg(cmd);
        s32 val = SCR_HI(p[1]);
        s32 dir = (u8)cmd;
        p += 2;
        scrCmdTurn(chr, mode, dir, val);
        break;
    }
    case 7: {
        s32 skip = 0;
        editBra(owner, thread, p);
        switch (scrGetArg(*p)) {
        case 0:
            if (!(chr->stance & 0xF0)) skip = (u8)*p;
            break;
        case 1:
            if (chr->stance & 0xF0) skip = (u8)*p;
            break;
        case 2:
            if (!(chr->enemy->stance & 0xF0)) skip = (u8)*p;
            break;
        case 3:
            if (chr->enemy->stance & 0xF0) skip = (u8)*p;
            break;
        case 4:
            skip = (u8)*p;
            break;
        case 5:
            if (thread->cond == 0) skip = (u8)*p;
            break;
        case 6:
            if (thread->cond != 0) skip = (u8)*p;
            break;
        case 7:
            if (!(chr->stance & 0xF)) skip = (u8)*p;
            break;
        case 8:
            if (chr->stance & 0xF) skip = (u8)*p;
            break;
        case 9:
            if (!(chr->enemy->stance & 0xF)) skip = (u8)*p;
            break;
        case 10:
            if (chr->enemy->stance & 0xF) skip = (u8)*p;
            break;
        case 11:
            if (chr->stance / 16 == 3) skip = (u8)*p;
            break;
        case 12:
            if (chr->enemy->stance / 16 == 3) skip = (u8)*p;
            break;
        case 13:
            if (chr->stance / 16 != 3) skip = (u8)*p;
            break;
        case 14:
            if (chr->enemy->stance / 16 != 3) skip = (u8)*p;
            break;
        case 15:
            if (chr->stance / 16 == 3) skip = (u8)*p;
            break;
        case 16:
            if (chr->enemy->stance / 16 == 3) skip = (u8)*p;
            break;
        case 17:
            if (chr->stance / 16 != 3) skip = (u8)*p;
            break;
        case 18:
            if (chr->enemy->stance / 16 != 3) skip = (u8)*p;
            break;
        case 19:
            if (chr->stance / 16 == 3 || !(chr->stance & 0xF)) skip = (u8)*p;
            break;
        case 20:
            if (chr->enemy->stance / 16 == 3 || !(chr->enemy->stance & 0xF)) skip = (u8)*p;
            break;
        case 21:
            if ((chr->stance & 0xF0) && chr->stance / 16 != 3) skip = (u8)*p;
            break;
        case 22:
            if ((chr->enemy->stance & 0xF0) && chr->enemy->stance / 16 != 3) skip = (u8)*p;
            break;
        }
        p = (u32 *)((u8 *)p + skip);
        p++;
        break;
    }
    case 8:
        p++;
        switch (scrGetArg(cmd)) {
        case 0:
            if (chr->stateFlags & 0x80) p = NULL;
            break;
        case 1:
            if (chr->enemy->stateFlags & 0x80) p = NULL;
            break;
        case 2:
            if (!(chr->stateFlags & 0x28) && !(chr->anim->flags & 2)) p = NULL;
            break;
        case 3:
            if (!(chr->groundY - chr->model->node->joint->mtx[1][3] <= 9.0 + chr->groundY)) p = NULL;
            break;
        case 4:
            if (chr->leverTime != 0 && !(chr->anim->flags & 2)) p = NULL;
            break;
        case 5:
            if (!(chr->stateFlags & 0x28) && chr->attackAfter <= 0) p = NULL;
            break;
        }
        break;
    case 9: {
        f32 pos[4];
        f32 x, y;
        pos[0] = 0.0f;
        pos[1] = 0.0f;
        pos[2] = 0.0f;
        x = SCR_POS(SCR_HI(p[1]));
        y = SCR_POS(SCR_LO(p[1]));
        switch (scrGetArg(cmd)) {
        case 0:
            pos[0] = x + stageGetCenterMtx(0)[3];
            pos[1] = stageGetGroundY(0);
            pos[2] = y + stageGetCenterMtx(0)[11];
            modelSetPos(chr->model, pos);
            break;
        case 1:
            pos[0] = x;
            pos[2] = y;
            scrVecAdd(pos, chr->pos, pos);
            modelSetPos(chr->model, pos);
            break;
        case 2:
            pos[0] = x;
            pos[2] = y;
            scrVecAdd(pos, chr->enemy->pos, pos);
            modelSetPos(enemy->model, pos);
            break;
        case 3:
            y *= chr->anim->model->scale;
            pos[0] = chr->model->node->joint->mtx[0][3];
            pos[1] = y + chr->model->node->joint->mtx[1][3];
            pos[2] = chr->model->node->joint->mtx[2][3];
            chr->model->node->offset[0] = 0.0f;
            chr->model->node->offset[1] = 0.0f;
            chr->model->node->offset[2] = 10.0 + y;
            chr->model->node->prevOffset[0] = 0.0f;
            chr->model->node->prevOffset[1] = 0.0f;
            chr->model->node->prevOffset[2] = 0.0f;
            chr->anim->model->offset[0] = 0.0f;
            chr->anim->model->offset[1] = 0.0f;
            chr->anim->model->offset[2] = 10.0 + y;
            chr->anim->model->prevOffset[0] = 0.0f;
            chr->anim->model->prevOffset[1] = 0.0f;
            chr->anim->model->prevOffset[2] = 0.0f;
            modelSetPos(chr->model, pos);
            break;
        case 4:
            scrVecCopy(pos, chr->pos);
            if (0.0001f + (chr->pos[1] - chr->groundY) < -x) {
                pos[1] = chr->groundY - x;
                modelSetPos(chr->model, pos);
            }
            break;
        case 5:
            if (chr->pos[1] - chr->groundY > 2.5) break;
            scrVecCopy(pos, chr->pos);
            pos[1] = chr->groundY - x;
            modelSetPos(chr->model, pos);
            break;
        case 6:
            scrVecCopy(pos, chr->prevPos);
            pos[1] -= x;
            modelSetPos(chr->model, pos);
            break;
        case 7:
            scrVecCopy(pos, chr->pos);
            pos[0] = chr->model->node->joint->mtx[0][3];
            pos[2] = chr->model->node->joint->mtx[2][3];
            modelSetPos(chr->model, pos);
            break;
        case 8:
            pos[0] = y * tbl_cos(-(chr->modelAngle + SCR_HI(p[1]) * 16));
            pos[2] = y * -tbl_sin(-(chr->modelAngle + SCR_HI(p[1]) * 16));
            scrVecAdd(pos, chr->pos, pos);
            modelSetPos(chr->model, pos);
            break;
        case 9:
            scrVecCopy(pos, chr->pos);
            pos[1] = chr->groundY - x;
            modelSetPos(chr->model, pos);
            break;
        case 10:
            pos[0] = y * -tbl_sin(scrEnemyAngle(chr, SCR_HI(p[1]) * 16));
            pos[2] = y * tbl_cos(scrEnemyAngle(chr, SCR_HI(p[1]) * 16));
            scrVecAdd(pos, chr->pos, pos);
            modelSetPos(chr->model, pos);
            break;
        }
        modelGetPos(chr->model, chr->pos);
        p += 2;
        break;
    }
    case 10: {
        s32 angle;
        f32 pos[4];
        chr->modelAngle = modelGetAngle(chr->model);
        chr->angle = moveAngleToDir(chr, chr->modelAngle);
        angle = SCR_HI(p[1]) * 16;
        switch (scrGetArg(cmd)) {
        case 0:
            scrSetModelAngle(chr, angle);
            break;
        case 1:
            target = chr->angle + angle;
            scrSetModelAngle(chr, target);
            break;
        case 2:
            scrSetModelAngle(chr, chr->enemy->modelAngle - angle);
            break;
        case 3:
            scrSetModelAngle(chr, chr->modelAngle + chr->angleDiff - angle);
            break;
        case 4:
            scrSetModelAngle(chr, chr->damageDir + 0x8000 - angle);
            break;
        case 5:
            scrSetModelAngle(chr, chr->modelAngle + chr->centerAngle - angle);
            break;
        case 6:
            scrSetModelAngle(chr, -0x4000 + vecGetYaw(chr->dir) + angle);
            break;
        case 7:
            if (!(chr->stateFlags & 0x100000)) {
                s32 angleDiff = chr->angleDiff;
                s32 modelAngle = chr->modelAngle;
                if (angleDiff < -angle) {
                    target = modelAngle - angle;
                } else if (angleDiff > angle) {
                    target = modelAngle + angle;
                } else {
                    target = modelAngle + angleDiff;
                }
                scrSetModelAngle(chr, target);
            }
            break;
        case 9:
            pos[0] = chr->model->node->joint->mtx[0][3];
            pos[1] = chr->pos[1];
            pos[2] = chr->model->node->joint->mtx[2][3];
            modelSetPos(chr->model, pos);
            modelGetPos(chr->model, chr->pos);
            scrSetModelAngle(chr, chr->damageDir + 0x8000 - angle);
            break;
        case 10:
            target = chr->angle - angle;
            scrSetModelAngle(chr, target);
            break;
        case 11:
            modelRotate(chr->model, angle);
            break;
        }
        chr->modelAngle = modelGetAngle(chr->model);
        chr->angle = moveAngleToDir(chr, chr->modelAngle);
        p += 2;
        break;
    }
    case 11:
        p++;
        switch (scrGetSignedArg(cmd)) {
        case -3:
            chr->anim->flags &= ~0x204;
            chr->anim->flags |= chr->enemy->anim->flags & 0x204;
            motBindTracks(chr->anim);
            break;
        }
        break;
    case 12: {
        s32 op = scrGetSignedArg(cmd);
        s32 val = SCR_HI(p[1]);
        switch (op) {
        case 0:
            if (chr->downTime >= 0) {
                chr->downTime = val << 8;
            }
            break;
        case 1:
            chr->getTime = val << 8;
            break;
        case 2:
            chr->leverTime = val << 8;
            break;
        case 3:
            chr->ukemiTime = val << 8;
            break;
        case 4:
            chr->throwTime = val << 8;
            break;
        }
        p += 2;
        break;
    }
    case 13: {
        s32 val;
        s32 op = scrGetSignedArg(cmd);
        val = SCR_HI(p[1]);
        switch (op) {
        case 0:
            chr->ukemiTime += 0x200;
            if (chr->damage + chr->pendingDamage <= chr->maxLife) {
                s32 add;
                if (chr->pendingDamage != 0) {
                    chr->lastDamage = chr->pendingDamage;
                }
                add = __abs(chr->lastDamage) * 3 / 10;
                if (chr->downTime >= 0) {
                    chr->downTime += add << 8;
                }
                chr->pendingDamage += add;
                if (chr->damage + chr->pendingDamage > chr->maxLife) {
                    chr->pendingDamage = chr->maxLife - chr->damage;
                }
            }
            break;
        case 1:
            if (chr->damage + chr->pendingDamage <= chr->maxLife) {
                s32 add;
                if (chr->pendingDamage != 0) {
                    chr->lastDamage = chr->pendingDamage;
                }
                add = __abs(chr->lastDamage) / 10;
                if (chr->downTime >= 0) {
                    chr->downTime += add << 8;
                }
                chr->pendingDamage += add;
                if (chr->damage + chr->pendingDamage > chr->maxLife) {
                    chr->pendingDamage = chr->maxLife - chr->damage;
                }
            }
            break;
        case 2:
            val = enemy->attackPower * val;
            val = val * enemy->attackScale / 256;
            val = val * chr->damageScale / 256;
            val += chr->addedDamage;
            chr->addedDamage = val & 0x7F;
            val >>= 7;
            if (chr->downTime >= 0) {
                chr->downTime = val << 8;
            }
            chr->ukemiTime = 0;
            chr->pendingDamage += val;
            if (!(enemy->stance & 0xF0) && !(chr->effectFlags & 0x8000)) {
                enemy->pendingBeast += val * 60 / 2;
            }
            if (!(chr->stance & 0xF0)) {
                chr->pendingBeast += val * 60 / 3;
            } else {
                chr->pendingBeast -= val * 120;
            }
            if (enemy->formFlags & 0x80000) {
                lifeRecover(enemy, val / 3);
            }
            break;
        case 3:
            if (chr->downTime >= 0) {
                chr->downTime = val << 8;
            }
            chr->ukemiTime = 0;
            chr->pendingDamage += val;
            if (enemy->formFlags & 0x80000) {
                lifeRecover(enemy, val / 3);
            }
            break;
        }
        if (chr->stance & 0xF0) {
            if (((chr->flags & 0x10) && (chr->flags & 0x4000)) || !gaugeExists(chr)) {
                chrEndBeast(chr, 0, 0);
            }
        }
        p += 2;
        break;
    }
    case 14: {
        s32 op = scrGetSignedArg(cmd);
        s32 val = SCR_HI(p[1]);
        switch (op) {
        case 0:
            chr->damageSpeed = chr->damageSpeed * val / 128.0f;
            break;
        case 1:
            enemy->damageSpeed = enemy->damageSpeed * val / 128.0f;
            break;
        case 2:
            chr->damageDir = chr->modelAngle + val * 16;
            break;
        case 3:
            chr->damageDir = chr->modelAngle + chr->centerAngle + val * 16;
            break;
        case 4:
            chr->damageBrake = val / 128.0f;
            chr->damageSpeed += scrAbs(chr->jumpSpeed);
            chr->jumpSpeed = 0.0f;
            break;
        case 5:
            chr->damageBrake = val / 128.0f;
            break;
        case 6:
            chr->damageSpeed = chr->centerDist * val / 128.0f;
            break;
        case 7:
            chr->damageSpeed = chr->centerDist / val;
            break;
        }
        p += 2;
        break;
    }
    case 15: {
        ScrChr *t = chr;
        s32 op = scrGetSignedArg(cmd);
        s32 val;
        if (scrIsEnemy(cmd)) {
            t = enemy;
        }
        val = SCR_HI(p[1]);
        switch (op) {
        case 0:
            thread->cond = TO_FIXED(SCR_POS(-val) - t->pos[1]);
            break;
        case 1:
            thread->cond = TO_FIXED(SCR_SPEED(-val) - t->speedY);
            break;
        case 2:
            thread->cond = t->action - val;
            break;
        case 3:
            thread->cond = t->anim->id - val;
            break;
        case 4:
            thread->cond = *(s32 *)(*(u8 **)((u8 *)&gameWork + 0x664) + 0x18) - val;
            break;
        case 6:
            thread->cond = TO_FIXED(t->jumpSpeed - SCR_SPEED(val));
            break;
        case 7:
            thread->cond = t->anim->flags & 4;
            break;
        case 8:
            thread->cond = t->leverTime - val;
            break;
        case 9:
            thread->cond = TO_FIXED(t->enemyDist - SCR_POS(val));
            break;
        }
        p += 2;
        break;
    }
    case 16: {
        ScrChr *t = chr;
        s32 op = scrGetSignedArg(cmd);
        if (scrIsEnemy(cmd)) {
            t = enemy;
        }
        p++;
        switch (op) {
        case 0:
            thread->cond = 0;
            if ((t->stateFlags & 0x80000000) || !(t->model->node->joint->mtx[1][3] > 25.0 + chr->groundY)) {
                if (t->stateFlags & 0x1000000) {
                    thread->cond = 1;
                }
            }
            break;
        case 1:
            thread->cond = 0;
            if ((t->stateFlags & 0x80000000) || !(t->model->node->joint->mtx[1][3] > 25.0 + chr->groundY)) {
                if (t->stateFlags & 0x1000000) {
                    thread->cond = 1;
                }
            }
            break;
        case 2:
            thread->cond = (t->actionFlags & 0x80000000) && t->attackDelay != 0;
            break;
        case 3:
            thread->cond = scrIsWaiting(t) && t->attackEnd != 0;
            break;
        case 4:
            thread->cond = (t->actionFlags & 0x80000000) && t->attackAfter > 0;
            break;
        case 5:
            thread->cond = !(t->actionFlags & 0x800) && (t->actionFlags & 0x8030000);
            break;
        case 6:
            if (chr->stateFlags & 0x28) {
                thread->cond = 1;
            } else if (chr->attackAfter > 0) {
                thread->cond = 1;
            } else {
                thread->cond = 0;
            }
            break;
        }
        break;
    }
    case 17: {
        s32 rnd = scrRandByte();
        s32 chance = scrGetArg(cmd);
        if (chance > rnd) {
            p += 2;
        } else {
            p = scrGetData(owner, p[1]);
        }
        break;
    }
    case 18:
        if (!(chr->stance & 0xF0) && !gaugeIsReady(chr, 0)) {
            p += 2;
        } else {
            p = scrGetData(owner, p[1]);
        }
        break;
    case 19:
        chr->comboPower[chr->comboCount] = scrGetArg(cmd);
        p++;
        break;
    case 20: {
        s32 op = scrGetSignedArg(cmd);
        s32 hi = SCR_HI(p[1]);
        s32 lo = SCR_LO(p[1]);
        switch (op) {
        case 0:
            chr->moveDir = hi * 16;
            chr->moveSpeed = SCR_SPEED(lo);
            break;
        case 1:
            chr->jumpDir = hi * 16;
            chr->jumpSpeed = SCR_SPEED(lo);
            break;
        case 2:
            chr->speedY = -SCR_SPEED(hi);
            chr->accelY = -SCR_SPEED(lo);
            break;
        case 3:
            chr->moveAccel = SCR_SPEED(hi);
            break;
        case 4:
            chr->jumpDir = chr->angleDiff;
            if (chr->enemyDist > SCR_POS(hi)) {
                chr->jumpSpeed = SCR_POS(hi) / lo;
            } else {
                chr->jumpSpeed = chr->enemyDist / lo;
            }
            break;
        case 5:
            chr->jumpDir = ((chr->centerAngle + hi * 16) << 16) >> 16;
            chr->jumpSpeed = SCR_SPEED(lo);
            break;
        case 6:
            chr->jumpDir = hi * 16;
            break;
        case 7:
            chr->accelY = -SCR_SPEED(hi);
            break;
        case 8:
            chr->jumpSpeed += SCR_SPEED(hi);
            break;
        case 9:
            chr->jumpSpeed += SCR_SPEED(hi);
            if (chr->jumpSpeed > 1.25) {
                chr->jumpSpeed = 1.25f;
            } else if (chr->jumpSpeed < -0.390625) {
                chr->jumpSpeed = -0.390625f;
            }
            break;
        case 10:
            chr->jumpSpeed = chr->jumpSpeed * hi / 128.0f;
            break;
        case 11:
            chr->moveDir = chr->angleDiff + hi * 16;
            chr->moveSpeed = SCR_SPEED(lo);
            break;
        }
        p += 2;
        break;
    }
    case 21: {
        s32 val = SCR_HI(p[1]);
        s32 frame;
        s32 n;
        f32 time;
        p += 2;
        switch (scrGetSignedArg(cmd)) {
        case 0:
            chr->anim->endTime = val / 60.0f;
            break;
        case 1:
            time = motKeyToTime(chr->anim, val);
            chr->anim->flags |= 0x40;
            if (!(chr->anim->flags & 0x80)) {
                motBeginBlend(chr->anim, 0);
            }
            motBindTracks(chr->anim);
            chr->anim->time = time - 0.016666667f;
            chr->anim->prevTime = time - 0.016666667f;
            chr->anim->endTime = motKeyToTime(chr->anim, val + 1);
            break;
        case 2:
            n = chr->guardTime;
            chrSetMotionRate(chr, n, chr->anim->time, scrNextTime(chr));
            break;
        case 3:
            frame = scrAnimFrame(chr);
            time = motKeyToTime(chr->anim, frame + 2);
            chrSetMotionRateAdd(chr, val, motKeyToTime(chr->anim, frame + 1), time);
            break;
        case 4:
            n = chr->damageSpeed / 200.0f + val;
            if (n > 15) {
                n = 15;
            }
            chrSetMotionRate(chr, n, chr->anim->time, scrNextTime(chr));
            break;
        case 5:
            n = chr->damageTime;
            frame = scrAnimFrame(chr);
            time = motKeyToTime(chr->anim, frame + 2);
            chrSetMotionRateAdd(chr, n, motKeyToTime(chr->anim, frame + 1), time);
            break;
        case 6:
            n = chr->guardTime;
            frame = scrAnimFrame(chr);
            time = motKeyToTime(chr->anim, frame + 2);
            chrSetMotionRateAdd(chr, n, motKeyToTime(chr->anim, frame + 1), time);
            break;
        case 7:
            chrSetMotionRate(chr, val, chr->anim->time, scrNextTime(chr));
            break;
        case 8:
            if (0.0001f + chr->anim->time < motKeyToTime(chr->anim, val)) p = NULL;
            break;
        case 9:
            if (scrCurFrame(chr) < val) p = NULL;
            break;
        case 10:
            thread->cond = scrCurFrame(chr) - val;
            break;
        }
        break;
    }
    case 22: {
        s32 op;
        s32 v0, v1, v2, v3;
        editZan(owner, thread, p);
        op = scrGetSignedArg(cmd);
        v0 = SCR_HI(p[1]);
        v1 = SCR_LO(p[1]);
        v2 = SCR_HI(p[2]);
        v3 = SCR_LO(p[2]);
        p += 3;
        switch (op) {
        case 0:
            chr->unk7F4 = v0;
            break;
        case 1:
            chr->unk7F8 = v0;
            break;
        case 2:
            chr->unk7FC = v0;
            break;
        case 3:
            chr->unk800 = v0;
            break;
        case 4:
            chr->unk7F4 = v0;
            chr->unk7F8 = v1;
            chr->unk7FC = v2;
            chr->unk800 = v3;
            break;
        }
        break;
    }
    case 23: {
        ScrChr *t = chr;
        s32 op = scrGetSignedArg(cmd);
        s32 hi, lo;
        s32 id;
        editSe(owner, thread, p);
        if (scrIsEnemy(*p)) {
            t = enemy;
        }
        hi = SCR_HI(p[1]);
        lo = SCR_LO(p[1]);
        p += 2;
        switch (op) {
        case 0:
            PLAY_VOICE(t, hi, 0);
            break;
        case 1:
            switch (t->damageVoice) {
            case -1:
                break;
            case 0x100:
                switch (t->damageFlags & 0x70) {
                case 0x10:
                    sndRequest(0x300, 0x100, 0x7F00, 0);
                    break;
                case 0x20:
                    sndRequest(0x300, 0x101, 0x7F00, 0);
                    break;
                case 0x40:
                    sndRequest(0x300, 0x102, 0x7F00, 0);
                    break;
                }
                break;
            case 0x10B:
                switch (t->damageFlags & 0x70) {
                case 0x10:
                    sndRequest(0x300, 0x10B, 0x7F00, 0);
                    break;
                case 0x20:
                    sndRequest(0x300, 0x10C, 0x7F00, 0);
                    break;
                case 0x40:
                    sndRequest(0x300, 0x10D, 0x7F00, 0);
                    break;
                }
                break;
            default:
                PLAY_VOICE(t, t->damageVoice, 0);
                break;
            }
            break;
        case 2:
            t->enemy->damageVoice = hi;
            break;
        case 3:
            t->attackVoice = hi;
            break;
        case 4:
            t->attackVoiceTime = lo << 8;
            break;
        case 5:
            if (chr->flags & 0x80000) {
                stageShake(6);
            } else {
                id = fn_8001D07C(t);
                if (id >= 0) {
                    PLAY_VOICE(t, id, 0);
                }
            }
            break;
        case 7:
            if (chr->stateFlags & 0x80000) {
                stageShake(hi + 3);
            } else {
                stageShake(hi + 1);
            }
            break;
        case 8:
            if (chr->flags & 0x80000) {
                stageShake(6);
            } else {
                id = fn_8001D0BC(t);
                if (id >= 0) {
                    PLAY_VOICE(t, id, 0);
                    PLAY_VOICE(t, id, 4);
                }
            }
            break;
        case 9:
            if (chr->stateFlags & 0x80000) {
                f32(*mtx)[4] = chr->model->node->joint->mtx;
                if (mtx[1][3] > 30.0 + stageGetGroundY(0)) break;
            }
            switch (hi) {
            case 0:
                sndRequest(0x300, 0x108, 0x7F00, 0);
                break;
            default:
                sndRequest(0x300, 0x109, 0x7F00, 0);
                break;
            }
            break;
        case 10:
            PLAY_VOICE(t, hi, (lo << 8) / chr->rate);
            break;
        case 11:
            if (!(chr->moveSetFlags & 2)) {
                id = chrMapVoice(t, hi);
                if (id >= 0) {
                    t->voice = id;
                    t->voiceTime = lo << 8;
                }
            }
            break;
        }
        break;
    }
    case 24: {
        s32 op = scrGetSignedArg(cmd);
        s32 val = SCR_HI(p[1]);
        p += 2;
        if (!(chr->moveSetFlags & 2)) {
            switch (op) {
            case 0:
                fightCamShake(val, -1);
                break;
            case 1:
                if (!(chr->stateFlags & 0x80000)) {
                    *chr->effect->flags &= ~1;
                    if (colTestShape(chr->effect, 0, 0x1000, 0, btlHitWork + 0x18) != NULL) {
                        sysWork.msgArg0 = 1;
                        sysWork.msgArg1 = chr->weight / 50;
                        sysWork.msgArg2 = 2;
                        if (sysWork.msgArg1 < 5) {
                            sysWork.msgArg1 = 5;
                        }
                        taskSendAll(0x200);
                    }
                }
                break;
            case 2:
                fightCamShake(chr->weight / 2, -1);
                fn_800470B0(chr->weight / 2, -1);
                break;
            case 3:
                fightCamShake(chr->weight / 16, -1);
                fn_800470B0(chr->weight / 16, -1);
                break;
            case 4:
                if (!(chr->stateFlags & 0x80000)) {
                    fightCamShake(chr->weight, -1);
                    fn_800470B0(chr->weight, -1);
                }
                if ((!(chr->flags & 0x20000) && (chr->flags & 0x40000)) || (chr->flags & 0x80000)) {
                    stageShake(4);
                } else {
                    stageShake(0);
                }
                break;
            }
        }
        break;
    }
    case 25: {
        s32 op = scrGetSignedArg(cmd);
        s32 hi = SCR_HI(p[1]);
        s32 lo = SCR_LO(p[1]);
        p += 2;
        switch (op) {
        case 0:
            if (hi == 0) {
                sysWork.msgArg0 = 5;
                sysWork.msgArg1 = -4;
                taskSendAll(0x200);
            } else {
                sysWork.msgArg0 = 5;
                sysWork.msgArg1 = 8;
                taskSendAll(0x200);
            }
            break;
        case 2:
            if (fn_8001C210(chr) != 0) break;
        case 1:
            fn_8001C1B8(chr, (__abs(hi) + 0xFF) / hi, lo);
            break;
        }
        break;
    }
    case 26: {
        s32 who = scrGetArg2(cmd);
        s32 op = scrGetArg(cmd);
        u32 mask = p[1];
        ScrChr *t;
        s32 r;
        p += 2;
        switch (who) {
        case 0:
            break;
        case 1:
            if (chr->stance & 0xF) goto end;
            break;
        case 2:
            if (!(chr->stance & 0xF)) goto end;
            break;
        case 3:
            if (chr->stance / 16 != 3) goto end;
            break;
        }
        switch (who >> 4) {
        case 0:
            t = chr;
            break;
        case 1:
            t = enemy;
            break;
        }
        switch (op) {
        SCR_FLAG_OPS(0, actionFlags)
        SCR_FLAG_OPS(6, moveSetFlags)
        SCR_FLAG_OPS(12, stateFlags)
        SCR_FLAG_OPS(18, attackFlags)
        SCR_FLAG_OPS(24, damageFlags)
        SCR_FLAG_OPS(30, effectFlags)
        SCR_FLAG_OPS(36, chrFlags)
        SCR_FLAG_OPS(42, flags138)
        }
        break;
    }
    }
end:
    return p;
}

extern s32 replayAlloc();
u32 *scrOpReplay(void *a0, u8 *a1, u32 *p) {
    extern u32 *scrGetTwoOperands(void *, void *, s32 **, s32 **, u32 *);
    s32 *a;
    s32 *b;
    s32 r;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        replayInit((s32 *)*a, *b);
        break;
    case 1:
        p += 1;
        replayFree(0);
        break;
    case 2:
        p += 1;
        replayPrepare(0);
        break;
    case 3:
        p += 1;
        replayRecord(0);
        break;
    case 4:
        p += 1;
        replayPause(0);
        break;
    case 5:
        p += 1;
        replayStop(0);
        break;
    case 6:
        p = scrGetOperand(a0, a1, &a, p);
        replayStart(*a, 0);
        break;
    case 7:
        p = scrGetOperand(a0, a1, &a, p);
        replayRestart(*a, 0);
        break;
    case 8:
        p += 1;
        fn_8003FF2C(0);
        break;
    case 9:
        {
            extern void replayEnd();
            p += 1;
            replayEnd(0);
        }
        break;
    case 10:
        p = scrGetOperand(a0, a1, &a, p);
        r = replayState(*a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 11:
        p = scrGetOperand(a0, a1, &a, p);
        r = fn_8003FFA8(*a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 12:
        p = scrGetOperand(a0, a1, &a, p);
        r = replayAlloc(*a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 13:
        p = scrGetOperand(a0, a1, &a, p);
        r = fn_8003E648(*a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    }
    return p;
}
