/* 0x80013F24-0x80016DE4. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_80007778.h"
#include "auto/text_800086DC.h"
#include "auto/text_80010120.h"
#include "auto/text_80013F24.h"
#include "dolphin/mtx.h"

static f32 motAxisX[3] = { 1.0f, 0.0f, 0.0f };

/* values of a joint that no motion moves */
static f32 motRestValues[16] = {
    0.0f, 0.0f, 0.0f, 0.0f, /* translation */
    1.0f, 1.0f, 1.0f, 0.0f, /* scale */
    1.0f, 0.0f, 0.0f, 0.0f, /* rotation */
    0.0f, 0.0f, 0.0f, 0.0f,
};
static f32 motDefaultOut[4][4] = {
    { 0.0f, 0.0f, 0.0f, 0.0f }, /* translation */
    { 1.0f, 1.0f, 1.0f, 0.0f }, /* scale */
    { 1.0f, 0.0f, 0.0f, 0.0f }, /* rotation */
    { 0.0f, 0.0f, 0.0f, 0.0f },
};

/* For each joint of a model the joint of the motion that moves it, and the same for a mirrored motion. */
static s16 motJointMap[92] = {
    90, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14,
    15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30,
    31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46,
    47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62,
    63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78,
    79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 0,
};
static s16 motJointMirrorMap[92] = {
    90, 0, 1, 2, 3, 4, 5, 6, 11, 12, 13, 14, 7, 8, 9, 10,
    18, 19, 20, 15, 16, 17, 21, 22, 23, 24, 25, 26, 27, 28, 29, 35,
    36, 37, 38, 39, 30, 31, 32, 33, 34, 46, 47, 48, 49, 50, 51, 40,
    41, 42, 43, 44, 45, 52, 53, 54, 55, 56, 57, 58, 59, 75, 76, 77,
    78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 60, 61, 62, 63,
    64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 0,
};



#define AN_COPY(d, s) do { (d)->flags = (s)->flags; (d)->value[0] = (s)->value[0]; (d)->value[1] = (s)->value[1]; (d)->value[2] = (s)->value[2]; (d)->value[3] = (s)->value[3]; } while (0)


static inline s32 secToIndex(f32 time) {
    s32 count;
    s32 frame;
    if (60.0f * time > 0.0f) {
        count = 60.0f * time + 0.5f;
    } else {
        count = 60.0f * time - 0.5f;
    }
    frame = count - 1;
    if (count - 1 < 0) {
        frame = 0;
    }
    return frame;
}

typedef union { u32 i; f32 f; } U32F_80015F44;

static inline void ldp_80015F44(Quaternion *r, u16 *p) {
    U32F_80015F44 a, b, c, d;
    a.i = p[0] << 16;
    b.i = p[1] << 16;
    c.i = p[2] << 16;
    d.i = p[3] << 16;
    r->x = a.f;
    r->y = b.f;
    r->z = c.f;
    r->w = d.f;
}

static inline void V4Copy_800160D4(Quaternion *dst, Quaternion *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
    dst->w = src->w;
}

static inline void V4Lerp_800160D4(Quaternion *out, Quaternion *a, Quaternion *b, f32 r) {
    out->x = r * (b->x - a->x) + a->x;
    out->y = r * (b->y - a->y) + a->y;
    out->z = r * (b->z - a->z) + a->z;
    out->w = r * (b->w - a->w) + a->w;
}

static inline f32 GetDuration_800160D4(f32 start, f32 end) {
    return end - start;
}

static inline void V3Cross_80015538(Vec *a, Vec *b, Vec *out) {
    f32 x = a->y * b->z - a->z * b->y;
    f32 y = a->z * b->x - a->x * b->z;
    f32 z = a->x * b->y - a->y * b->x;
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline void V3Normalize_80015538(Vec *v) {
    f32 len = PSVECMag(v);
    if (0.0f != len) {
        f32 s = 1.0f / len;
        v->x *= s;
        v->y *= s;
        v->z *= s;
    }
}

s32 motBankCheck(Motion *motion, MotBank *bank, s32 actNo);
s32 motBankStart(Motion *motion, MotBank *bank, s32 actNo, f32 blendEnd);
void motClear(Motion *a, s32 unused1);
void motInitJointGroups(Motion *motion, s32 unused1);
void motBlendToRest(MotValue *o, s32 idx, f32 a, f32 b, f32 c);
void jointInit(ModelJoint *joint, s32 unused1) {
    joint->flags = 0;
    joint->jobj = NULL;
    joint->joint = NULL;
    joint->dobj = NULL;
    joint->model = NULL;
    joint->flags |= 0x1C0;
    PSMTXIdentity(joint->unk44);
    PSMTXIdentity(joint->mtx);
    V4Copy_800160D4((Quaternion *)&joint->translate, (Quaternion *)&motRestValues[0]);
    V4Copy_800160D4((Quaternion *)&joint->scale, (Quaternion *)&motRestValues[4]);
    V4Copy_800160D4((Quaternion *)&joint->quat, (Quaternion *)&motRestValues[8]);
    V4Copy_800160D4((Quaternion *)&joint->rotate, (Quaternion *)&motRestValues[12]);
}

Motion *motCreate(Model *model, s32 count, s32 bankCount) {
    s32 size;
    Motion *r;
    Motion *p;
    MotTrack *tracks;
    MotBank **banks;
    s32 off2;
    s32 off1;
    s32 i;
    s16 v = *model->jointTable;

    if (model->count <= 0) return NULL;
    size = v * sizeof(MotTrack);
    off1 = count * sizeof(Motion);
    off2 = bankCount * sizeof(MotBank *) + 0xF;
    off2 = (off1 + off2) & ~0xF;
    r = (Motion *) (heapAlloc(&mainHeap, size + off2));
    p = r;
    tracks = (MotTrack *)((char *)r + off2);
    banks = (MotBank **)((char *)r + off1);
    for (i = 0; i < count; i++, p++) {
        p->flags = 2;
        p->tracks = tracks;
        p->joints = model->joints;
        p->time = 0.0f;
        p->timeStep = 1.0f / 60.0f;
        p->data = NULL;
        p->actNo = 0;
        p->map = NULL;
        p->mirrorMap = NULL;
        p->jointCount = v;
        p->mtx = model->mtx;
        p->banks = banks;
        p->bankCount = bankCount;
        p->model = model;
    }
    for (i = 0; i < bankCount; i++) {
        r->banks[i] = NULL;
    }
    motClear(r, 0);
    motInitJointGroups(r, 0);
    return r;
}

void motFree(Motion *motions) {
    if (motions != NULL) {
        heapFree(&mainHeap, motions);
    }
}

void motSetBank(Motion *motions, s32 count, s32 index, MotBank *bank) {
    s32 i;
    if (index < motions->bankCount) {
        for (i = 0; i < count; i++) {
            motions[i].banks[index] = bank;
        }
    }
}

s32 motFindBank(Motion *motion, s32 actNo) {
    s32 i;
    for (i = 0; i < motion->bankCount; i++) {
        if (motBankCheck(motion, motion->banks[i], actNo) != 0) {
            return i;
        }
    }
    return -1;
}

s32 motStart(Motion *motion, s32 actNo, f32 blendEnd) {
    s32 i;

    motion->blendStart = motion->time = 0.016666668f;
    if (motion->flags & 0x200) {
        motion->flags &= ~0x200;
        motion->flags ^= 4;
    }
    for (i = 0; i < motion->bankCount; i++) {
        if (motBankStart(motion, motion->banks[i], actNo, blendEnd) != 0) {
            return i;
        }
    }
    return -1;
}

s32 motApplyFlip(Motion *motion) {
    s32 temp_r4;

    temp_r4 = motion->flags;
    if (temp_r4 & 0x200) {
        motion->flags = temp_r4 & 0xFFFFFDFF;
        motion->flags ^= 4;
        return 1;
    }
    return 0;
}

s32 motFindBankOf(Motion *motion, Motion *owner, s32 actNo) {
    s32 i;
    for (i = 0; i < owner->bankCount; i++) {
        if (motBankCheck(motion, owner->banks[i], actNo) != 0) {
            return i;
        }
    }
    return -1;
}

s32 motStartFrom(Motion *motion, Motion *owner, s32 actNo, f32 blendEnd) {
    s32 i;

    motion->blendStart = motion->time = 0.016666668f;
    if (motion->flags & 0x200) {
        motion->flags &= ~0x200;
        motion->flags ^= 4;
    }
    for (i = 0; i < owner->bankCount; i++) {
        if (motBankStart(motion, owner->banks[i], actNo, blendEnd) != 0) {
            return i;
        }
    }
    return -1;
}

s32 motCopyOne(Motion *a, Motion *b, s32 n) {
    MotTrack *e, *se;
    MotKeys *node;
    s32 i, j, k;
    s16 *map;
    MotValue *ds, *ss;
    ModelJoint *t;
    u32 nf;
    int idx;
    a->flags = b->flags;
    a->time = b->time;
    a->blendStart = b->blendStart;
    a->timeStep = b->timeStep;
    a->blendEnd = b->blendEnd;
    a->data = b->data;
    a->actNo = b->actNo;
    if (a->data == 0) {
        return 0;
    }
    for (i = 0; i < a->jointCount; i++) {
        e = &a->tracks[i];
        se = &b->tracks[i];
        if ((a->flags & 0x100) && !(e->flags & (a->flags & 0xFF000000))) continue;
        if (e->joint == 0) continue;
        for (j = 0; j < 3; j++) {
            ds = &e->values[j];
            ss = &se->values[j];
            if (i < n) {
                AN_COPY(ds, ss);
            } else {
                ds->flags |= 2;
            }
            ds->flags = 0;
            ds->key = 0;
            ds->time = 0.0f;
            ds->keys = 0;
            ds->interpolate = 0;
            ds->keySize = 0;
        }
    }
    if (a->flags & 4) {
        map = a->mirrorMap;
    } else {
        map = a->map;
    }
    node = a->data->keys;
    for (k = 0; k < a->data->count; k++, node++) {
        s32 no = node->joint;
        idx = no;
        if (no < 0) continue;
        if (map != 0 && idx < map[0]) {
            idx = map[idx + 1];
            if (idx < 0) continue;
        }
        if (idx >= a->jointCount) continue;
        e = &a->tracks[idx];
        se = &b->tracks[idx];
        if ((a->flags & 0x100) && !(e->flags & (a->flags & 0xFF000000))) continue;
        t = &a->joints[idx];
        if (t->jobj == NULL) continue;
        e->joint = t;
        nf = node->flags;
        if (nf & 0x02000000) {
            if (nf & 1) { ds = &e->values[0]; ss = &se->values[0]; ds->interpolate = motLerpKey; ds->keySize = 8; }
            if (nf & 2) { ds = &e->values[1]; ss = &se->values[1]; ds->interpolate = motLerpKey; ds->keySize = 8; }
            if (nf & 0x1C) { ds = &e->values[2]; ss = &se->values[2]; ds->interpolate = motLerpKey; ds->keySize = 8; }
        } else if (nf & 0x04000000) {
            if (nf & 1) { ds = &e->values[0]; ss = &se->values[0]; ds->interpolate = fn_800160D0; ds->keySize = 0x28; }
            if (nf & 2) { ds = &e->values[1]; ss = &se->values[1]; ds->interpolate = fn_800160D0; ds->keySize = 0x28; }
            if (nf & 0x1C) { ds = &e->values[2]; ss = &se->values[2]; ds->interpolate = fn_800160D0; ds->keySize = 0x28; }
        }
        ds->keys = node;
        ds->flags = ss->flags;
        ds->key = ss->key;
        ds->time = ss->time;
        if (nf & 1) ds->out = (f32 *) &t->translate;
        if (nf & 2) ds->out = (f32 *) &t->scale;
        if (nf & 0x1C) ds->out = (f32 *) &t->quat;
        ds->value[0] = ss->value[0];
        ds->value[1] = ss->value[1];
        ds->value[2] = ss->value[2];
        ds->value[3] = ss->value[3];
        e->flags &= ~0x2000;
        e->flags |= se->flags & 0x2000;
    }
    return 1;
}

void motCopy(Motion *dst, Motion *src, s32 count, s32 unused3, s32 jointCount) {
    s32 i;
    for (i = 0; i < count; i++) {
        motCopyOne(&dst[i], &src[i], jointCount);
    }
}

s32 motExists(Motion *motion, s32 actNo) {
    s32 i;
    for (i = 0; i < motion->bankCount; i++) {
        if (motBankGet(motion->banks[i], actNo) != NULL) {
            return 1;
        }
    }
    return 0;
}

void motInitJointGroups(Motion *motion, s32 unused1) {
    if (motion->jointCount >= 0x5A) {
        f32 z;
        motion->map = motJointMap;
        motion->mirrorMap = motJointMirrorMap;
        motion->tracks[0].flags = 0x010044C1;
        z = 1.0f;
        motion->tracks[0].adjust = z;
        motion->tracks[1].flags = 0x01002140;
        motion->tracks[1].scale = z;
        motion->tracks[2].flags = 0x010004C0; motion->tracks[3].flags = 0x010004C0; motion->tracks[4].flags = 0x010004C0; motion->tracks[5].flags = 0x010004C0;
        motion->tracks[6].flags = 0x010004C0; motion->tracks[7].flags = 0x010004C0; motion->tracks[8].flags = 0x010004C0; motion->tracks[9].flags = 0x010004C0;
        motion->tracks[10].flags = 0x010004C0; motion->tracks[11].flags = 0x010004C0; motion->tracks[12].flags = 0x010004C0; motion->tracks[13].flags = 0x010004C0;
        motion->tracks[14].flags = 0x010004C0; motion->tracks[15].flags = 0x010004C0; motion->tracks[16].flags = 0x010004C0; motion->tracks[17].flags = 0x010004C0;
        motion->tracks[18].flags = 0x010004C0; motion->tracks[19].flags = 0x010004C0; motion->tracks[20].flags = 0x010004C0;
        motion->tracks[60].flags = 0x020004C0; motion->tracks[61].flags = 0x020004C0; motion->tracks[62].flags = 0x020004C0; motion->tracks[63].flags = 0x020004C0;
        motion->tracks[64].flags = 0x020004C0; motion->tracks[65].flags = 0x020004C0; motion->tracks[66].flags = 0x020004C0; motion->tracks[67].flags = 0x020004C0;
        motion->tracks[68].flags = 0x020004C0; motion->tracks[69].flags = 0x020004C0; motion->tracks[70].flags = 0x020004C0; motion->tracks[71].flags = 0x020004C0;
        motion->tracks[72].flags = 0x020004C0; motion->tracks[73].flags = 0x020004C0; motion->tracks[74].flags = 0x020004C0;
        motion->tracks[75].flags = 0x040004C0; motion->tracks[76].flags = 0x040004C0; motion->tracks[77].flags = 0x040004C0; motion->tracks[78].flags = 0x040004C0;
        motion->tracks[79].flags = 0x040004C0; motion->tracks[80].flags = 0x040004C0; motion->tracks[81].flags = 0x040004C0; motion->tracks[82].flags = 0x040004C0;
        motion->tracks[83].flags = 0x040004C0; motion->tracks[84].flags = 0x040004C0; motion->tracks[85].flags = 0x040004C0; motion->tracks[86].flags = 0x040004C0;
        motion->tracks[87].flags = 0x040004C0; motion->tracks[88].flags = 0x040004C0; motion->tracks[89].flags = 0x040004C0;
    }
}

MotData *motBankGet(MotBank *bank, s32 actNo) {
    s16 a;
    if (bank == NULL) {
        return NULL;
    }
    a = bank->first;
    if (actNo < a || actNo >= a + bank->count) {
        return NULL;
    }
    return bank->motions[actNo - a];
}

s32 motBankCheck(Motion *motion, MotBank *bank, s32 actNo) {
    s16 a;
    if (bank == NULL) {
        return 0;
    }
    motion->data = NULL;
    a = bank->first;
    if (actNo < a || actNo >= a + bank->count) {
        return 0;
    }
    if (bank->motions[actNo - a] == NULL) {
        return 0;
    }
    return 1;
}

s32 motBankStart(Motion *o, MotBank *bank, s32 actNo, f32 blendEnd) {
    s16 a;
    MotData *t;
    if (bank == NULL) {
        return 0;
    }
    o->data = NULL;
    a = bank->first;
    if (actNo < a || actNo >= a + bank->count) {
        return 0;
    }
    t = bank->motions[actNo - a];
    if (t == NULL) {
        return 0;
    }
    o->data = t;
    o->actNo = actNo;
    if (0.0f == blendEnd) {
        o->blendEnd = o->data->start;
    } else {
        o->blendEnd = blendEnd;
    }
    if (!(o->flags & 0x80)) {
        motBeginBlend(o, 0);
    }
    o->flags &= ~2;
    return motBindTracks(o);
}

static inline void setSubValue(MotValue *s, f32 *v) {
    s->value[0] = v[0];
    s->value[1] = v[1];
    s->value[2] = v[2];
    s->value[3] = v[3];
}

static inline void scaleAbout(MotValue *s, f32 *y, f32 *z, f32 *center, f32 scale) {
    s->value[0] = scale * (s->value[0] - center[0]) + center[0];
    *y = scale * (*y - center[1]) + center[1];
    *z = scale * (*z - center[2]) + center[2];
}

s32 motBindTracks(Motion *a) {
    f32 *c = motAxisX;
    MotTrack *e;
    MotKeys *node;
    s32 i, j, k;
    s16 *map;
    MotValue *ds;
    ModelJoint *t;
    u32 nf;
    int idx;
    s32 v;
    MotData *hdr = a->data;
    if (hdr == 0) {
        return 0;
    }
    if (a->flags & 4) {
        map = a->mirrorMap;
    } else {
        map = a->map;
    }
    node = hdr->keys;
    for (k = 0; k < a->data->count; k++, node++) {
        s32 no = node->joint;
        idx = no;
        if (no < 0) continue;
        if (map != 0 && idx < map[0]) {
            idx = map[idx + 1];
            if (idx < 0) continue;
        }
        if (idx >= a->jointCount) continue;
        e = &a->tracks[idx];
        if ((a->flags & 0x100) && !(e->flags & (a->flags & 0xFF000000))) continue;
        t = &a->joints[idx];
        if (t->jobj == NULL) continue;
        e->joint = t;
        nf = node->flags;
        if (nf & 0x02000000) {
            if (nf & 1) { ds = &e->values[0]; ds->interpolate = motLerpKey; ds->keySize = 8; }
            if (nf & 2) { ds = &e->values[1]; ds->interpolate = motLerpKey; ds->keySize = 8; }
            if (nf & 0x1C) { ds = &e->values[2]; ds->interpolate = motLerpKey; ds->keySize = 8; }
        } else if (nf & 0x04000000) {
            if (nf & 1) { ds = &e->values[0]; ds->interpolate = fn_800160D0; ds->keySize = 0x28; }
            if (nf & 2) { ds = &e->values[1]; ds->interpolate = fn_800160D0; ds->keySize = 0x28; }
            if (nf & 0x1C) { ds = &e->values[2]; ds->interpolate = fn_800160D0; ds->keySize = 0x28; }
        }
        ds->keys = node;
        ds->flags &= ~1;
        if (nf & 1) {
            ds->out = (f32 *) &t->translate;
            if (ds->flags & 2) {
                setSubValue(ds, ds->out);
                if (a->flags & 4) {
                    if (e->flags & 0x100) {
                        ds->value[0] = -ds->value[0];
                    } else if (e->flags & 0x200) {
                        ds->value[1] = -ds->value[1];
                    } else if (e->flags & 0x400) {
                        ds->value[2] = -ds->value[2];
                    }
                }
                if (e->flags & 0x22000) {
                    if (ds->value[2] > 0.0f) {
                        ds->value[2] /= e->scale;
                    }
                }
                if (e->flags & 0x180000) {
                    ds->value[2] += e->adjust;
                }
                if (e->flags & 0x14000) {
                    ds->value[1] /= e->adjust;
                }
                if (e->flags & 0x8000) {
                    ds->value[0] /= e->adjust;
                }
            }
        }
        if (nf & 2) {
            ds->out = (f32 *) &t->scale;
            if (ds->flags & 2) {
                setSubValue(ds, ds->out);
            }
        }
        if (nf & 0x1C) {
            ds->out = (f32 *) &t->quat;
            if (ds->flags & 2) {
                f32 *y = &ds->value[1];
                f32 *z = &ds->value[2];
                setSubValue(ds, ds->out);
                if (a->flags & 4) {
                    if (e->flags & 0x10) {
                        ds->value[0] = -ds->value[0];
                    } else if (e->flags & 0x20) {
                        ds->value[1] = -ds->value[1];
                    } else if (e->flags & 0x40) {
                        ds->value[2] = -ds->value[2];
                    }
                    if (e->flags & 0x80) {
                        ds->value[3] = -ds->value[3];
                    }
                }
                if (e->flags & 0x1000) {
                    scaleAbout(ds, y, z, c, 1.0f / e->scale);
                    ds->value[3] *= 1.0f / e->scale;
                }
                v = 182.04445f * ds->value[3];
                v = (v << 16) >> 16;
                ds->value[3] = 0.0054931640625f * v;
            }
        }
    }
    for (i = 0; i < a->jointCount; i++) {
        e = &a->tracks[i];
        if (e->joint == 0) continue;
        if ((a->flags & 0x100) && !(e->flags & (a->flags & 0xFF000000))) continue;
        t = &a->joints[i];
        for (j = 0; j < 3; j++) {
            MotValue *sub = &e->values[j];
            if (sub->flags & 1) {
                sub->flags &= ~1;
                switch (j) {
                case 0:
                    sub->out = (f32 *) &t->translate;
                    break;
                case 1:
                    sub->out = (f32 *) &t->scale;
                    break;
                case 2:
                    sub->out = (f32 *) &t->quat;
                    break;
                }
                setSubValue(sub, sub->out);
                if (j == 2) {
                    v = 182.04445f * sub->value[3];
                    v = (v << 16) >> 16;
                    sub->value[3] = 0.0054931640625f * v;
                }
            }
        }
    }
    return 1;
}

void mtxOrthonormalize(f32 *m) {
    f32 x[3], y[3], z[3];

    x[0] = 1.0f;
    x[1] = 0.0f;
    x[2] = 0.0f;
    y[0] = m[1];
    y[1] = m[5];
    y[2] = m[9];
    z[0] = m[2];
    z[1] = m[6];
    z[2] = m[10];
    V3Normalize_80015538((Vec *)y);
    V3Cross_80015538((Vec *)x, (Vec *)y, (Vec *)z);
    V3Normalize_80015538((Vec *)z);
    m[0] = x[0];
    m[4] = x[1];
    m[8] = x[2];
    m[1] = y[0];
    m[5] = y[1];
    m[9] = y[2];
    m[2] = z[0];
    m[6] = z[1];
    m[10] = z[2];
}

static inline void resetXf(ModelJoint *c) {
    V4Copy_800160D4((Quaternion *)&c->translate, (Quaternion *)&motRestValues[0]);
    V4Copy_800160D4((Quaternion *)&c->scale, (Quaternion *)&motRestValues[4]);
    V4Copy_800160D4(&c->quat, (Quaternion *)&motRestValues[8]);
}

static inline void concatMtx(MtxPtr out, MtxPtr a, MtxPtr b) {
    PSMTXConcat(a, b, out);
}

void motBeginBlend(Motion *o, s32 unused) {
    MotTrack *e;
    ModelJoint *c;
    s32 i;
    s32 j;
    o->flags |= 0x80;
    for (i = 0; i < o->jointCount; i++) {
        e = &o->tracks[i];
        if ((c = e->joint) == NULL) continue;
        if ((o->flags & 0x100) && !(e->flags & (o->flags & 0xFF000000))) continue;
        for (j = 0; j < 3; j++) {
            MotValue *p = &e->values[j];
            s32 v;
            switch (j) {
            case 2:
                if (p->keys != NULL) {
                    v = 182.04445f * p->value[3];
                } else {
                    v = 182.04445f * p->out[3];
                }
                v = (v << 16) >> 16;
                p->value[3] = 0.0054931640625f * v;
                break;
            case 0:
            case 1:
                break;
            }
            if (p->keys != NULL) {
                p->flags |= 3;
            } else {
                p->flags |= 2;
            }
            p->key = 0;
            p->time = 0.0f;
            p->keys = 0;
            p->interpolate = 0;
            p->keySize = 0;
        }
        if (!(c->flags & 1) && (o->flags & 0x20) && (e->flags & 1)) {
            e->values[0].flags &= ~2;
            e->values[1].flags &= ~2;
            e->values[2].flags &= ~2;
            V4Copy_800160D4((Quaternion *)e->values[0].value, (Quaternion *)&motRestValues[0]);
            V4Copy_800160D4((Quaternion *)e->values[1].value, (Quaternion *)&motRestValues[4]);
            V4Copy_800160D4((Quaternion *)e->values[2].value, (Quaternion *)&motRestValues[8]);
            resetXf(c);
            concatMtx(o->mtx, o->mtx, o->model->poseMtx);
            mtxOrthonormalize(o->mtx[0]);
            c->flags &= ~0x10;
        }
    }
}

void motClear(Motion *a, s32 unused1) {
    MotTrack *e;
    s32 i, j;
    ModelJoint *t;
    for (i = 0; i < a->jointCount; i++) {
        e = &a->tracks[i];
        e->flags = 0x01000000;
        e->joint = 0;
        if (i < a->jointCount) {
            t = &a->joints[i];
            if (t->jobj == NULL) continue;
            e->joint = t;
        }
        for (j = 0; j < 3; j++) {
            e->values[j].flags = 0;
            e->values[j].key = 0;
            e->values[j].time = 0.0f;
            e->values[j].keys = 0;
            e->values[j].interpolate = 0;
            e->values[j].value[0] = motRestValues[j * 4];
            e->values[j].value[1] = motRestValues[j * 4 + 1];
            e->values[j].value[2] = motRestValues[j * 4 + 2];
            e->values[j].value[3] = motRestValues[j * 4 + 3];
            e->values[j].out = motDefaultOut[j];
        }
    }
}

static inline void scaleAboutV(f32 *v, f32 *y, f32 *z, f32 *center, f32 scale) {
    v[0] = scale * (v[0] - center[0]) + center[0];
    *y = scale * (*y - center[1]) + center[1];
    *z = scale * (*z - center[2]) + center[2];
}

s32 motUpdate(Motion *o) {
    f32 *s = motAxisX;
    f32 limit = 0.0f;
    s32 fl;
    f32 *q1;
    f32 *q2;
    s32 j;
    s32 i;
    MotTrack *e;
    ModelJoint *c;
    fl = o->flags;
    if (o->data == 0) {
        return 0;
    }
    if (fl & 1) {
        return 0;
    }
    o->time += o->timeStep;
    if (o->flags & 2) {
        o->flags &= ~2;
        if (fl & 8) {
            f32 t = o->time;
            f32 mx = o->data->end;
            if (t >= mx) {
                o->time = t - mx;
            } else if (t <= limit) {
                o->time = t + mx;
            }
            o->flags |= 0x40;
            motBeginBlend(o, 0);
            motBindTracks(o);
            fl = o->flags;
        }
    }
    if (fl & 0x40) {
        if (o->time >= o->blendEnd) {
            o->flags &= ~0x40;
        } else {
            limit = o->blendEnd;
        }
    }
    o->flags &= ~0x80;
    for (i = 0; i < o->jointCount; i++) {
        e = &o->tracks[i];
        if ((c = e->joint) == 0) continue;
        if (c->flags & 1) continue;
        if (e->flags & 0x800) continue;
        if ((fl & 0x100) && !(e->flags & (fl & 0xFF000000))) continue;
        for (j = 0; j < 3; j++) {
            if (e->values[j].keys != 0) {
                u32 tf = e->values[j].keys->flags;
                motEvalTrack(&e->values[j], o->time, limit, o->blendStart);
                if (fl & 4) {
                    if (tf & 1) {
                        if (e->flags & 0x100) {
                            c->translate.x = -c->translate.x;
                        } else if (e->flags & 0x200) {
                            c->translate.y = -c->translate.y;
                        } else if (e->flags & 0x400) {
                            c->translate.z = -c->translate.z;
                        }
                    }
                    if (tf & 0x1C) {
                        if (e->flags & 0x10) {
                            c->quat.x = -c->quat.x;
                        } else if (e->flags & 0x20) {
                            c->quat.y = -c->quat.y;
                        } else if (e->flags & 0x40) {
                            c->quat.z = -c->quat.z;
                        }
                        if (e->flags & 0x80) {
                            c->quat.w = -c->quat.w;
                        }
                    }
                }
                if ((e->flags & 0x1000) && (tf & 0x1C)) {
                    q1 = &c->quat.y;
                    q2 = &c->quat.z;
                    scaleAboutV(&c->quat.x, q1, q2, s, e->scale);
                    c->quat.w *= e->scale;
                }
                if ((e->flags & 0x22000) && (tf & 1)) {
                    if (c->translate.z > 0.0f) {
                        c->translate.z *= e->scale;
                    }
                }
                if ((e->flags & 0x180000) && (tf & 1)) {
                    c->translate.z -= e->adjust;
                }
                if ((e->flags & 0x14000) && (tf & 1)) {
                    c->translate.y *= e->adjust;
                }
                if ((e->flags & 0x8000) && (tf & 1)) {
                    c->translate.x *= e->adjust;
                }
                if ((e->flags & 1) && (tf & 0x1C)) {
                    c->quat.x = 1.0f;
                    c->quat.y = 0.0f;
                    c->quat.z = 0.0f;
                }
                c->flags |= 0x1C0;
            } else if (e->values[j].flags & 2) {
                motBlendToRest(&e->values[j], j, o->time, limit, o->blendStart);
                c->flags |= 0x1C0;
            }
        }
    }
    if (o->time + o->timeStep >= o->data->end) {
        o->flags |= 2;
    } else if (o->time + o->timeStep <= 0.0f) {
        o->flags |= 2;
    }
    return 1;
}
void motLerpKey(f32 *out, MotKeys *keys, s32 idx, f32 t) {
    f32 *times = keys->times;
    u16 *p = keys->values + idx * 4;
    f32 t0 = times[idx];
    f32 dt = times[idx + 1] - t0;
    f32 a[4];
    f32 b[4];
    f32 k;
    if (dt <= 0.016766667f) {
        ldp_80015F44((Quaternion *)out, p + 4);
        return;
    }
    k = (t - t0) / dt;
    ldp_80015F44((Quaternion *)a, p);
    ldp_80015F44((Quaternion *)b, p + 4);
    out[0] = a[0] + k * (b[0] - a[0]);
    out[1] = a[1] + k * (b[1] - a[1]);
    out[2] = a[2] + k * (b[2] - a[2]);
    out[3] = a[3] + k * (b[3] - a[3]);
}

void fn_800160D0(f32 *unused0, MotKeys *unused1, s32 unused2, f32 unused3) {

}

void motEvalTrack(MotValue *a, f32 t, f32 t1, f32 t0) {
    MotKeys *trk = a->keys;
    Quaternion v;
    s32 i;

    if (a->flags & 2) {
        if (0.0f == t1) {
            a->flags &= ~2;
            V4Copy_800160D4((Quaternion *)a->value, (Quaternion *)a->out);
        } else {
            if (trk->times[trk->count - 1] <= t1) {
                ldp_80015F44(&v, (u16 *)((u8 *)trk->values + (trk->count - 1) * a->keySize));
            } else if (trk->times[0] >= t1) {
                ldp_80015F44(&v, trk->values);
            } else {
                for (i = 0; i < trk->count - 1; i++) {
                    if (t1 == trk->times[i]) {
                        ldp_80015F44(&v, (u16 *)((u8 *)trk->values + i * a->keySize));
                        break;
                    }
                    if (t1 == trk->times[i + 1]) {
                        ldp_80015F44(&v, (u16 *)((u8 *)trk->values + (i + 1) * a->keySize));
                        break;
                    }
                    if (trk->times[i + 1] > t1) {
                        a->interpolate((f32 *)&v, trk, i, t1);
                        break;
                    }
                }
            }
            V4Lerp_800160D4((Quaternion *)a->out, (Quaternion *)a->value, &v, GetDuration_800160D4(t0, t) / GetDuration_800160D4(t0, t1));
            return;
        }
    }
    if (trk->times[trk->count - 1] <= t) {
        ldp_80015F44((Quaternion *)a->out, (u16 *)((u8 *)trk->values + (trk->count - 1) * a->keySize));
        V4Copy_800160D4((Quaternion *)a->value, (Quaternion *)a->out);
        return;
    }
    if (trk->times[0] >= t) {
        ldp_80015F44((Quaternion *)a->out, trk->values);
        V4Copy_800160D4((Quaternion *)a->value, (Quaternion *)a->out);
        return;
    }
    if (trk->times[a->key] <= t) {
        for (i = a->key; i < trk->count - 1; i++) {
            if (t == trk->times[i]) {
                a->key = i;
                ldp_80015F44((Quaternion *)a->value, (u16 *)((u8 *)trk->values + i * a->keySize));
                break;
            }
            if (t == trk->times[i + 1]) {
                a->key = i;
                ldp_80015F44((Quaternion *)a->value, (u16 *)((u8 *)trk->values + (i + 1) * a->keySize));
                break;
            }
            if (trk->times[i + 1] > t) {
                a->key = i;
                a->interpolate(a->value, trk, i, t);
                break;
            }
        }
    } else {
        for (i = a->key - 1; i >= 0; i--) {
            if (t == trk->times[i]) {
                a->key = i;
                ldp_80015F44((Quaternion *)a->value, (u16 *)((u8 *)trk->values + i * a->keySize));
                break;
            }
            if (t == trk->times[i + 1]) {
                a->key = i;
                ldp_80015F44((Quaternion *)a->value, (u16 *)((u8 *)trk->values + (i + 1) * a->keySize));
                break;
            }
            if (trk->times[i] < t) {
                a->key = i;
                a->interpolate(a->value, trk, i, t);
                break;
            }
        }
    }
    a->time = t;
    V4Copy_800160D4((Quaternion *)a->out, (Quaternion *)a->value);
}

void motBlendToRest(MotValue *o, s32 idx, f32 a, f32 b, f32 c) {
    f32 *src;
    f32 *out;
    f32 t;
    if (0.0f == b || a >= b) {
        out = o->out;
        src = motRestValues + idx * 4;
        out[0] = src[0];
        out[1] = src[1];
        out[2] = src[2];
        out[3] = src[3];
        o->value[0] = src[0];
        o->value[1] = src[1];
        o->value[2] = src[2];
        o->value[3] = src[3];
        o->flags &= ~2;
        return;
    }
    t = (a - c) / (b - c);
    src = motRestValues + idx * 4;
    out = o->out;
    out[0] = t * (src[0] - o->value[0]) + o->value[0];
    out[1] = t * (src[1] - o->value[1]) + o->value[1];
    out[2] = t * (src[2] - o->value[2]) + o->value[2];
    out[3] = t * (src[3] - o->value[3]) + o->value[3];
}

s32 motTimeToKey(Motion *motion, f32 val) {
    s32 idx;
    MotKeys *t = motion->data->keys;
    f32 *vals = t->times;
    f32 *p;
    if (t->joint < 0) {
        p = vals;
        val = 0.0001f + val;
        for (idx = 0; idx < t->count; idx++) {
            if (*p > val) {
                return idx - 1;
            }
            p++;
        }
    }
    return idx - 1;
}

f32 motKeyToTime(Motion *motion, s32 idx) {
    MotKeys *t = motion->data->keys;
    f32 *vals = t->times;
    if (t->joint < 0 && idx < t->count) {
        return vals[idx];
    }
    return 0.0f;
}


#pragma push
/* needs 60.0f * time computed twice in the second and third secToIndex: without this it is kept (8 instructions) */
#pragma opt_common_subs off
void motDebugPrint(Motion *motion) {
    MotData *in;
    s32 i;
    f32 *v;
    MotKeys *r;
    f32 start, end;

    if (motion->data != NULL) {
        motPrintFlags(motion);
        dbgPrintf("flag%04x act_no%04x time%4.3f fps%4.3f\n", motion->flags, motion->actNo, motion->time, motion->timeStep);
        dbgPrintf("%3d (%3d:%4.3f)-(%3d:%4.3f)\n", secToIndex(motion->time),
                    secToIndex(start = (in = motion->data)->start), start,
                    secToIndex(end = in->end), end);
        r = motion->data->keys;
        v = r->times;
        if (r->joint < 0) {
            for (i = 0; i < r->count; i++) {
                dbgPrintf("%d ", secToIndex(v[i]));
            }
            dbgPrintf("\n");
        }
    }
}
#pragma pop

static char *motFlagNames[37] = {
    "STOP", "END", "REV", "LOOP", "DEBUG", "MOVE", "INTER", "UPDATE", "GROUP", "RESREV",
    "HANDREV", "11", "12", "13", "14", "15", "16", "17", "18", "19", "20", "21", "22", "23",
    "24", "25", "26", "27", "28", "29", "30", "31", NULL, NULL, NULL, NULL, NULL,
};

void motPrintFlags(Motion *motion) {
    u32 flags;
    u32 i;
    dbgPrintf("MOTF");
    flags = motion->flags;
    for (i = 0; i < 32; i++) {
        if (flags & 1) {
            dbgPrintf(" %s", motFlagNames[i]);
        }
        flags >>= 1;
    }
    dbgPrintf("\n");
}

s32 motRelocate(MotBank *bank) {
    MotData **pp;
    s32 i, j;
    if (bank->relocated != 0) {
        return 1;
    }
    bank->relocated = 1;
    bank->motions = (MotData **)((u8 *)bank->motions + (u32)bank);
    pp = bank->motions;
    for (i = 0; i < bank->count; pp++, i++) {
        if (*pp != NULL) {
            MotData *q;
            MotKeys *e;
            *pp = (MotData *)((u8 *)*pp + (u32)bank);
            q = *pp;
            q->keys = (MotKeys *)((u8 *)q->keys + (u32)q);
            e = q->keys;
            for (j = 0; j < q->count; j++, e++) {
                e->times = (f32 *)((u8 *)e->times + (u32)q);
                e->values = (u16 *)((u8 *)e->values + (u32)q);
            }
        }
    }
    return 0;
}
void colListInit(ColList *list, int n) {
    int i;
    for (i = 0; i < n; i++, list++) {
        list->end = (ColSet *)1;
        list->last = (ColSet *)list;
        list->first = (ColSet *)list;
        list->hits = NULL;
        list->hitCount = 0;
        list->count = 0;
    }
}
