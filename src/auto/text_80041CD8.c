/* 0x80041CD8-0x80042844. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "math.h"

static inline int throwUpdate_chk3(u8 *s, u8 *t, u8 *o);

static inline int throwUpdate_chk3(u8 *s, u8 *t, u8 *o) {
    int r = 0;
    if ((*(u32 *)(o + 0x124) & 0x80000) || *(f32 *)(s + 0x154) != *(f32 *)(t + 0x154)) {
        r = 1;
    } else if (*(u32 *)(o + 0x818) & 0x200) {
        r = 1;
    } else if (*(s32 *)(o + 0x2B0) > 0) {
                  u32 f;
        if ((*(u32 *)(o + 0x130) & 0x40000F) == 0x40000F) {
            r = 1;
        } else if (*(u16 *)(o + 0x370) & 0x270) {
            *(s32 *)(o + 0x2B0) = 0;
            f = *(u32 *)(o + 0x130);
            if (f & 0x400000) {
                if (f & 1) {
                    if (*(u16 *)(o + 0x36E) & 1) r = 1;
                } else if (f & 2) {
                    if (*(u16 *)(o + 0x36E) & 2) r = 1;
                } else if (f & 4) {
                    if (*(u16 *)(o + 0x36E) & 4) r = 1;
                } else if (f & 8) {
                    if (*(u16 *)(o + 0x36E) & 8) r = 1;
                } else {
                    if (!(*(u16 *)(o + 0x36E) & 0xF)) r = 1;
                }
            }
        }
    }
    return r;
}

void chrClearThrow(void *);
typedef struct { f32 x, y, z; } V3_39694;

typedef struct JObj41CD8 {
    u8 pad0[0x44];
    f32 mtx[3][4];
} JObj41CD8;

typedef struct Part41CD8 {
    u8 pad0[0xA8];
    JObj41CD8 *jobj;
    u8 padAC[8];
} Part41CD8;

typedef struct Model41CD8 {
    u8 pad0[0x38];
    Part41CD8 *parts;
} Model41CD8;

typedef struct Chara41CD8 {
    u8 pad0[0x108];
    Model41CD8 *model;
} Chara41CD8;

static inline f32 (*modelGetJointMtx(Model41CD8 *model, int joint))[4] {
    return model->parts[joint].jobj->mtx;
}

static inline void mtxGetPos(f32 (*mtx)[4], V3_39694 *pos) {
    pos->x = mtx[0][3];
    pos->y = mtx[1][3];
    pos->z = mtx[2][3];
}

extern f32 PSVECDistance(f32 *, f32 *);
s32 motApplyFlip(s32 *arg0);
extern void throwUpdate(void *, s32);
void chrClearThrow(void *arg0);

f32 throwGetDistance(char *arg0, char *arg1) {
    Chara41CD8 *self = (Chara41CD8 *)arg0;
    Chara41CD8 *other = (Chara41CD8 *)arg1;
    f32 d1, d2;
    f32 a[3];
    f32 b[3];
    f32 c[3];

    mtxGetPos(modelGetJointMtx(self->model, 6), (V3_39694 *)a);
    mtxGetPos(modelGetJointMtx(other->model, 6), (V3_39694 *)b);
    mtxGetPos(modelGetJointMtx(other->model, 3), (V3_39694 *)c);
    c[1] = b[1] = a[1] = 0.0f;
    d1 = PSVECDistance(a, b);
    d2 = PSVECDistance(a, c);
    if (d1 > d2) {
        return d2;
    }
    return d1;
}

/* World height of one of the character's joints. */
static inline f32 charaGetJointPosY(u8 *chara, int joint) {
    return ((Chara41CD8 *)chara)->model->parts[joint].jobj->mtx[1][3];
}

static f32 charaGetReachBonus(u8 *chara) {
    if (*(u32 *)(chara + 0x818) & 0x2000000) return 1.0f;
    if (*(u32 *)(chara + 0x818) & 0x4000000) return 2.0f;
    if (*(u32 *)(chara + 0x818) & 0x8000000) return 4.0f;
    return 0.0f;
}

s32 throwCheck(void *self, void *other) {
    u8 *a = self;
    u8 *b = other;
    if (*(s16 *)(a + 0x7DC) < 0) return 0;
    if (*(u32 *)(a + 0x7D8) == 0) return 0;
    if (*(s32 *)(a + 0x2A4) > 0) return 0;
    if (!(*(u16 *)(a + 0x370) & 0x200) && (*(u16 *)(a + 0x36E) & 0x200)) return 0;
    if (!(*(u32 *)(a + 0x124) & 0x80000) && (*(u32 *)(b + 0x124) & 0x80000)) return 0;
    if ((*(u32 *)(b + 0x120) & 0x10000000) && !(*(u32 *)(b + 0x124) & 0x40000) && !(*(u32 *)(b + 0x12C) & 0x8000)) return 0;
    if (*(u32 *)(a + 0x120) & 0x1040000) return 0;
    if (*(u32 *)(a + 0x120) & 0x400) return 0;
    if (*(u32 *)(a + 0x124) & 0x40) return 0;
    if (*(u32 *)(a + 0x7D8) & 0x100) {
        f64 height = 15.0 + *(f32 *)(a + 0x154);
        if (charaGetJointPosY(a, 3) < height) return 0;
        if (charaGetJointPosY(b, 3) < height) return 0;
        if (fabs(*(f32 *)(a + 0x1A8)) > *(f32 *)(a + 0x7E0) + charaGetReachBonus(b)) return 0;
        if (!(*(u32 *)(a + 0x124) & 0x80)) return 0;
        if (!(*(u32 *)(a + 0x120) & 0x1000)) return 0;
        if (*(u32 *)(a + 0x120) & 0x4000) return 0;
    }
    if (*(u32 *)(a + 0x7D8) & 0x80) {
        if (fabs(*(f32 *)(a + 0x1A8)) > 5.0) return 0;
        if (*(u32 *)(a + 0x120) & 0x1000) {
            if (*(u32 *)(a + 0x120) & 0x2800) return 0;
        } else if (*(u32 *)(a + 0x120) & 0x800) return 0;
    }
    if ((*(u32 *)(a + 0x120) & 0x80000000) && (*(u32 *)(a + 0x120) & 0x20000000)) return 0;
    if (!(*(u32 *)(a + 0x124) & 0x4000)) return 0;
    if (*(s32 *)(b + 0x2A8) != 0) return -1;
    if (*(u32 *)(b + 0x128) & 0x40000000) return -1;
    if ((!(*(u32 *)(b + 0x124) & 0x400000) || ((*(u32 *)(b + 0x120) & 0x80000000) && (*(u32 *)(b + 0x120) & 0x80000)))
        && (!(*(u32 *)(b + 0x120) & 0x80000000) || !(*(u32 *)(b + 0x12C) & 0x8000))
        && (*(u32 *)(b + 0x120) & 0x80000000) && *(s32 *)(b + 0x274) <= 0) return -1;
    if (throwGetDistance((char *)a, (char *)b) > *(f32 *)(a + 0x7E0) + charaGetReachBonus(b)) return -1;
    if (*(s32 *)(a + 0x19C) < -0xAAA || *(s32 *)(a + 0x19C) > 0xAAA) return -1;
    if ((!(*(u32 *)(a + 0x7D8) & 0x1000) || (*(u32 *)(b + 0x124) & 0x400000)) && (!(*(u32 *)(a + 0x7D8) & 0x2000) || !(*(u32 *)(b + 0x124) & 0x400000))) return -1;
    if (*(u32 *)(a + 0x7D8) & 0x200) {
        if (*(u32 *)(b + 0x124) & 0x40000) return -1;
        if (*(u32 *)(b + 0x120) & 1) return 1;
    }
    if (*(u32 *)(a + 0x7D8) & 0x400) {
        if (*(u32 *)(b + 0x124) & 0x40000) return -1;
        if (*(u32 *)(b + 0x120) & 0x30) return 1;
    }
    if ((*(u32 *)(a + 0x7D8) & 0x800) && (*(u32 *)(b + 0x124) & 0x40000)) return 1;
    return -1;
}

void throwUpdate(void *self, s32 unused) {
    extern s32 motApplyFlip(s32);
    extern s32 chrClearThrow(void *);
    extern s32 fn_80047FFC(s32);
    s32 ra, rb;
    u8 *b;
    u8 *a = self;
    b = *(u8 **)(a + 0x38);

    if (b != NULL && *(u32 *)(b + 0x108) != 0) {
        if (!(*(u32 *)a & 0x200) && !(*(u32 *)b & 0x200)) {
            *(u32 *)a |= 0x200;
            *(u32 *)b |= 0x200;
            if (fn_80047FFC(0) != 0) {
                if (!(*(u32 *)(a + 0x7D8) & 0x8000)) chrClearThrow(a);
                if (!(*(u32 *)(b + 0x7D8) & 0x8000)) chrClearThrow(b);
            }
            if (*(u32 *)(a + 0x7D8) & 0x8000) {
                *(u32 *)(a + 0x7D8) = 0;
                *(u32 *)(a + 0x134) |= 0x400000;
                *(u32 *)(b + 0x134) |= 0x800000;
                *(s16 *)(b + 0x7E6) = *(s16 *)(a + 0x7DC);
                motApplyFlip(*(s32 *)(a + 0x10C));
                motApplyFlip(*(s32 *)(b + 0x10C));
                return;
            }
            if (*(u32 *)(b + 0x7D8) & 0x8000) {
                *(u32 *)(b + 0x7D8) = 0;
                *(u32 *)(b + 0x134) |= 0x400000;
                *(u32 *)(a + 0x134) |= 0x800000;
                *(s16 *)(a + 0x7E6) = *(s16 *)(b + 0x7DC);
                motApplyFlip(*(s32 *)(a + 0x10C));
                motApplyFlip(*(s32 *)(b + 0x10C));
                return;
            }
            if (!(*(u32 *)(a + 0x128) & 0x10000)) {
                u32 fl = *(u32 *)(a + 0x120);
                if (!(fl & 0x40100000) && !(*(u32 *)(b + 0x120) & 0x40100000)) {
                    if (!(*(u32 *)(a + 0x124) & 0x6000000) && !(*(u32 *)(b + 0x124) & 0x6000000)) {
                        ra = throwCheck(a, b);
                        rb = throwCheck(b, a);
                        if ((ra | rb) != 0) {
                            if (ra == rb) {
                                if (*(u32 *)(a + 0x7D8) & 0x4000) *(u32 *)(a + 0x134) |= 0x600000;
                                if (*(u32 *)(b + 0x7D8) & 0x4000) *(u32 *)(b + 0x134) |= 0x600000;
                                *(u32 *)(a + 0x7D8) = 0;
                                *(u32 *)(b + 0x7D8) = 0;
                                return;
                            }
                            switch (ra) {
                            case 0:
                                break;
                            case -1:
                                if (*(u32 *)(a + 0x7D8) & 0x4000) *(u32 *)(a + 0x134) |= 0x600000;
                                *(u32 *)(a + 0x7D8) = 0;
                                break;
                            case 1:
                                if (*(u32 *)(a + 0x7D8) & 0x100000) *(u32 *)(a + 0x134) |= 0x100;
                                *(u32 *)(a + 0x134) |= 0x400000;
                                *(u32 *)(b + 0x134) |= 0x800000;
                                *(s16 *)(b + 0x7E6) = *(s16 *)(a + 0x7DC);
                                *(u32 *)(a + 0x7D8) = 0;
                                motApplyFlip(*(s32 *)(a + 0x10C));
                                motApplyFlip(*(s32 *)(b + 0x10C));
                                break;
                            }
                            switch (rb) {
                            case 0:
                                break;
                            case -1:
                                if (*(u32 *)(b + 0x7D8) & 0x4000) *(u32 *)(b + 0x134) |= 0x600000;
                                *(u32 *)(b + 0x7D8) = 0;
                                break;
                            case 1:
                                if (*(u32 *)(b + 0x7D8) & 0x100000) *(u32 *)(b + 0x134) |= 0x100;
                                *(u32 *)(b + 0x134) |= 0x400000;
                                *(u32 *)(a + 0x134) |= 0x800000;
                                *(s16 *)(a + 0x7E6) = *(s16 *)(b + 0x7DC);
                                *(u32 *)(b + 0x7D8) = 0;
                                motApplyFlip(*(s32 *)(a + 0x10C));
                                motApplyFlip(*(s32 *)(b + 0x10C));
                                break;
                            }
                        }
                    }
                    return;
                }
                if ((fl & 0x40000000) && (*(u32 *)(b + 0x120) & 0x100000)) {
                    if (throwUpdate_chk3(a, b, b)) {
                        *(s32 *)(b + 0x2AC) = 0;
                        *(s32 *)(b + 0x2B0) = 0;
                        *(u32 *)(a + 0x134) |= 0x4000000;
                        *(u32 *)(b + 0x134) |= 0x4000000;
                    }
                    return;
                }
                if ((*(u32 *)(b + 0x120) & 0x40000000) && (fl & 0x100000)) {
                    if (throwUpdate_chk3(a, b, a)) {
                        *(s32 *)(a + 0x2AC) = 0;
                        *(s32 *)(a + 0x2B0) = 0;
                        *(u32 *)(b + 0x134) |= 0x4000000;
                        *(u32 *)(a + 0x134) |= 0x4000000;
                    }
                }
            }
        }
    }
}
