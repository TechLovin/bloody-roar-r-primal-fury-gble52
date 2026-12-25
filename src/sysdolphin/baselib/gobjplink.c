/* 0x80162114-0x80162874. File name from an assert. */
#include "common.h"

extern void __assert(void *, int, void *);
extern void __assert(void *, int, void *);
extern void __assert(void *, int, void *);
void *HSD_ObjAlloc(void *);
typedef struct Nd161 Nd161;
typedef struct Ty161 Ty161;

struct Ty161 { u8 pad0[2]; u8 idx; u8 pad3[9]; Ty161 *parent; u8 pad10[8]; Nd161 *head; };
typedef struct Fl161 { u8 a:1; u8 b:1; u8 c:1; u8 rest:5; } Fl161;
typedef struct Fl388 {
    u8 a:1;
    u8 b:1;
    u8 c:1;
    u8 d:1;
    u8 rest:4;
    u8 pad1[3];
    s32 gobj;
    u8 p_link;
    u8 p_prio;
    u8 padA[2];
    s32 ref;
} Fl388;

struct Nd161 { Nd161 *next0; Nd161 *next; Nd161 *prev; u8 lvl; u8 pad2[3]; Ty161 *type; };
typedef struct Q568 {
    u16 id;
    u8 idx;
    u8 b3;
    u8 pri;
    u8 pad5[3];
    struct Q568 *next;
    struct Q568 *prev;
    u8 pad10[8];
    Nd161 *list;
} Q568;
typedef struct L568 {
    struct L568 *next0;
    u8 pad4[9];
    u8 f;
} L568;
typedef struct GObjProc568 {
    struct GObjProc568 *next0;
    u8 pad4[9];
    u8 flag0:1;
    u8 flag1:1;
    u8 slot:2;
    u8 rest:4;
} GObjProc568;

static inline s32 GObj_PrevProcSlot(s32 slot) {
    return (slot == 0) ? 2 : slot - 1;
}
void __assert(void *, int, void *);
typedef struct Q170 {
    u16 id; u8 idx; u8 gx_link; u8 pri; u8 render_priority; u8 obj_kind; u8 user_data_kind;
    struct Q170 *next; struct Q170 *prev;
    s32 next_gx, prev_gx, proc, x1c, gxlink_prios, x24, hsd_obj, x2c, user_data_remove_func;
} Q170;
typedef struct N163 { u16 id; u8 idx; u8 pad; struct N163 *next0; struct N163 *next; struct N163 *prev; } N163;
void HSD_ObjFree(void *, s32);
void *HSD_ObjAlloc(void *a0);
void HSD_ObjFree(void *a0, s32 a1);
void __assert(void *a, int b, void *c);
void HSD_GObjProc_QueueProc(Nd161 *n);
void HSD_GObjProc_UnqueueProc(Nd161 *n);
extern Fl161 gobjRunState[];
void HSD_GObjProc_RemoveAllProcs(Ty161 *t);
void GObj_PReorder(N163 *n, N163 *p) {
    extern N163 **gobjPLinkTails;
    extern N163 **gobjPLinkHeads;
    u8 i = n->idx;
    n->prev = p;
    if (p != NULL) {
        n->next = p->next;
        p->next = n;
    } else {
        n->next = gobjPLinkHeads[i];
        gobjPLinkHeads[i] = n;
    }
    if (n->next != NULL) {
        n->next->prev = n;
        return;
    }
    gobjPLinkTails[i] = n;
}

static inline Q170 *GObj_Alloc(void) {
    extern u8 gobjAllocData[];
    Q170 *n = HSD_ObjAlloc(gobjAllocData);
    return n;
}

static inline void GObj_PLinkLast(Q170 *n) {
    extern Q170 **gobjPLinkTails;
    Q170 *p = gobjPLinkTails[n->idx];
    while (p != NULL && p->pri > n->pri) {
        p = p->prev;
    }
    GObj_PReorder((N163 *)n, (N163 *)p);
}

static inline void GObj_PLinkFirst(Q170 *n) {
    extern Q170 **gobjPLinkTails;
    extern Q170 **gobjPLinkHeads;
    Q170 *p = gobjPLinkHeads[n->idx];
    while (p != NULL && p->pri < n->pri) {
        p = p->next;
    }
    if (p != NULL) {
        p = p->prev;
    } else {
        p = gobjPLinkTails[n->idx];
    }
    GObj_PReorder((N163 *)n, (N163 *)p);
}

Q170 *CreateGObj(where, id, idx, pri, ref)
s32 where;
u16 id;
u8 idx;
u8 pri;
Q170 *ref;
{
    extern char lbl_801A7C68[];
    extern char lbl_801A7C74[];
    extern u8 HSD_GObjLibInitData;
    Q170 *n;
    Q170 *gobj;
    if (idx > HSD_GObjLibInitData) {
        __assert(lbl_801A7C68, 0xA8, lbl_801A7C74);
    }
    gobj = n = GObj_Alloc();
    if (gobj == NULL) {
        return NULL;
    }
    n->id = id;
    n->idx = idx;
    n->gx_link = 0xFF;
    n->pri = pri;
    n->render_priority = 0;
    n->obj_kind = 0xFF;
    n->user_data_kind = 0xFF;
    n->prev_gx = 0;
    n->next_gx = 0;
    n->proc = 0;
    n->x1c = 0;
    n->x24 = 0;
    n->gxlink_prios = 0;
    n->hsd_obj = 0;
    n->x2c = 0;
    n->user_data_remove_func = 0;
    switch (where) {
    case 0:
        GObj_PLinkLast(n);
        break;
    case 1:
        GObj_PLinkFirst(n);
        break;
    case 2:
        GObj_PReorder((N163 *)n, (N163 *)ref);
        break;
    case 3:
        GObj_PReorder((N163 *)n, (N163 *)ref->prev);
        break;
    }
    return n;
}

void GObj_Create(s32 arg0, s32 arg1, s32 arg2) {
    CreateGObj(0, arg0, arg1, arg2, 0);
}

void gobjCreateFirst(s32 arg0, s32 arg1, s32 arg2) {
    CreateGObj(1, arg0, arg1, arg2, 0);
}

void gobjCreateAfter(s32 arg0, void *arg1) {
    M2C_UNK CreateGObj(M2C_UNK, s32, u8, u8, void *);
    CreateGObj(2, arg0, M2C_FIELD(arg1, u8 *, 2), M2C_FIELD(arg1, u8 *, 4), arg1);
}

void gobjCreateBefore(s32 arg0, void *arg1) {
    CreateGObj(3, arg0, M2C_FIELD(arg1, u8 *, 2), M2C_FIELD(arg1, u8 *, 4), arg1);
}

void HSD_GObjFree(N163 *n) {
    extern N163 *gobjProcCurrent;
    extern N163 **gobjPLinkTails;
    extern N163 **gobjPLinkHeads;
    extern u8 gobjAllocData[];
    extern void GObj_RemoveUserData();
    extern void gobjFreeObj();
    extern int gobjRemoveGXLink();
    if (!gobjRunState[0].a && n == gobjProcCurrent) {
        gobjRunState[0].b = 1;
        return;
    }
    GObj_RemoveUserData(n);
    gobjFreeObj(n);
    HSD_GObjProc_RemoveAllProcs((Ty161 *)n);
    if (n->pad != 0xFF) {
        gobjRemoveGXLink(n);
    }
    if (n->prev != NULL) {
        n->prev->next = n->next;
    } else {
        gobjPLinkHeads[n->idx] = n->next;
    }
    if (n->next != NULL) {
        n->next->prev = n->prev;
    } else {
        gobjPLinkTails[n->idx] = n->prev;
    }
    HSD_ObjFree(gobjAllocData, (s32)n);
}

void gobjMovePLink(s32 arg0, Q568 *n, u8 idx, u8 pri, Q568 *ref) {
    extern char lbl_801A7C68[];
    extern char lbl_801A7C74[];
    extern u8 HSD_GObjLibInitData;
    extern Q568 *gobjProcCurrent;
    extern Q568 **gobjPLinkTails;
    extern Q568 **gobjPLinkHeads;
    extern s32 gobjProcStamp;
    extern void HSD_GObjProc_QueueProc(void *);
    extern void HSD_GObjProc_UnqueueProc(void *);
#define FL ((Fl388 *)gobjRunState)
    GObjProc568 *head;
    GObjProc568 *p;
    GObjProc568 *nx;
    s32 old;
    s32 new_;

    if (idx > HSD_GObjLibInitData) {
        __assert(lbl_801A7C68, 0x19F, lbl_801A7C74);
    }
    if (!FL->a && n == gobjProcCurrent) {
        FL->d = 1;
        FL->gobj = arg0;
        FL->p_link = idx;
        FL->p_prio = pri;
        FL->ref = (s32)ref;
        return;
    }
    p = (GObjProc568 *)n->list;
    head = NULL;
    while (p != NULL) {
        HSD_GObjProc_UnqueueProc(p);
        nx = p->next0;
        p->next0 = head;
        head = p;
        p = nx;
    }
    n->list = NULL;
    if (n->prev != NULL) {
        n->prev->next = n->next;
    } else {
        gobjPLinkHeads[n->idx] = n->next;
    }
    if (n->next != NULL) {
        n->next->prev = n->prev;
    } else {
        gobjPLinkTails[n->idx] = n->prev;
    }
    n->idx = idx;
    n->pri = pri;
    switch (arg0) {
    case 0:
        GObj_PLinkLast((Q170 *)n);
        break;
    case 1:
        GObj_PLinkFirst((Q170 *)n);
        break;
    case 2:
        GObj_PReorder((N163 *)n, (N163 *)ref);
        break;
    case 3:
        GObj_PReorder((N163 *)n, (N163 *)ref->prev);
        break;
    }
    new_ = GObj_PrevProcSlot(gobjProcStamp);
    old = GObj_PrevProcSlot(new_);
    p = head;
    while (p != NULL) {
        nx = p->next0;
        HSD_GObjProc_QueueProc(p);
        if (p->slot == old) {
            p->slot = new_;
        }
        p = nx;
    }
#undef FL
}
