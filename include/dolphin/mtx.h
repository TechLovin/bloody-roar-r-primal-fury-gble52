#ifndef DOLPHIN_MTX_H
#define DOLPHIN_MTX_H

#include <dolphin/types.h>

typedef struct Vec {
    f32 x, y, z;
} Vec, *VecPtr;

typedef struct Quaternion {
    f32 x, y, z, w;
} Quaternion;

typedef f32 Mtx[3][4];
typedef f32 (*MtxPtr)[4];
typedef f32 Mtx44[4][4];
typedef f32 (*Mtx44Ptr)[4];

#ifdef __cplusplus
extern "C" {
#endif

void C_MTXIdentity(Mtx m);
void PSMTXIdentity(Mtx m);
void PSMTXCopy(Mtx src, Mtx dst);
void PSMTXConcat(Mtx a, Mtx b, Mtx ab);
void PSMTXTranspose(Mtx src, Mtx xPose);
u32 PSMTXInverse(Mtx src, Mtx inv);
void PSMTXRotRad(Mtx m, char axis, f32 rad);
void PSMTXRotTrig(Mtx m, char axis, f32 sinA, f32 cosA);
void PSMTXRotAxisRad(Mtx m, Vec* axis, f32 rad);
void PSMTXTrans(Mtx m, f32 xT, f32 yT, f32 zT);
void PSMTXScale(Mtx m, f32 xS, f32 yS, f32 zS);
void PSMTXQuat(Mtx m, Quaternion* q);
void C_MTXLookAt(Mtx m, Vec* camPos, Vec* camUp, Vec* target);
void C_MTXLightFrustum(Mtx m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 scaleS, f32 scaleT, f32 transS, f32 transT);
void C_MTXLightPerspective(Mtx m, f32 fovY, f32 aspect, f32 scaleS, f32 scaleT, f32 transS, f32 transT);
void C_MTXLightOrtho(Mtx m, f32 t, f32 b, f32 l, f32 r, f32 scaleS, f32 scaleT, f32 transS, f32 transT);
void PSMTXMultVecSR(Mtx m, Vec* src, Vec* dst);
void C_MTXFrustum(Mtx44 m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f);
void C_MTXPerspective(Mtx44 m, f32 fovY, f32 aspect, f32 n, f32 f);
void PSVECAdd(Vec* a, Vec* b, Vec* ab);
void PSVECSubtract(Vec* a, Vec* b, Vec* a_b);
void PSVECScale(Vec* src, Vec* dst, f32 scale);
f32 PSVECSquareMag(Vec* v);
f32 PSVECMag(Vec* v);
f32 PSVECDotProduct(Vec* a, Vec* b);
f32 PSVECSquareDistance(Vec* a, Vec* b);
f32 PSVECDistance(Vec* a, Vec* b);
void PSMTXMultVec(Mtx m, Vec* src, Vec* dst);
void C_MTXOrtho(Mtx44 m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f);
void PSVECNormalize(Vec* src, Vec* unit);
void PSVECCrossProduct(Vec* a, Vec* b, Vec* axb);

#ifdef __cplusplus
}
#endif

#endif
