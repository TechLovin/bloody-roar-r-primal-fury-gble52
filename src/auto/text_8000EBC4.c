/* 0x8000EBC4-0x80010120. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern void *memcpy(void *, const void *, unsigned long);
extern void *memcpy(void *, const void *, u32);
extern void *fn_8000F478(s32, s32);
typedef struct PNode { u32 *item; void *unk4; struct PNode *next; } PNode;
typedef struct PHead { u32 unk0; s16 unk4; u32 *unk8; u32 unkC; PNode *unk10; PNode *unk14; } PHead;
typedef struct PLnk { u32 unk0; struct PLnk **unk4; } PLnk;
typedef struct PRing { u32 unk0; u32 unk4; PLnk *unk8; } PRing;
typedef struct PFree { struct PFree *next; } PFree;
typedef struct PEnt { u32 unk0; u32 unk4; void *unk8; void *unkC; void *unk10; char name[0x10]; u32 unk24; u32 unk28; u32 unk2C; u32 unk30; u32 unk34; u32 unk38; u32 unk3C; } PEnt;
extern PHead lbl_801AA428;
void fn_8000F230(void *, const char *);
extern void strcpy(void *, u32 *);
extern s32 strlen(const char *);
extern u32 fn_8000EEAC(u32 *);
extern s32 fn_8000F288(void *, s32);
extern char lbl_801A8760[];
extern int fn_80007870();
void fn_800077F8();
int fn_80007870();
void *fn_8000790C(char *heap, s32 size);
s32 fn_80007DC4(s32 arg0, s32 arg1);
s32 fn_8000BB98(s32 arg0);
s32 fn_8000BC78(s32 arg0);
s32 fn_8000BF08(s32 arg0);
extern s32 fn_8000BB98(s32);
extern void fn_800077F8(void *, s32);
void fn_8000EBC4(s32 arg0) {
    s32 fn_80007DC4(M2C_UNK, M2C_UNK);
    PHead *h = &lbl_801AA428;
    if (arg0 == 0) {
        h->unk0 = 0;
        h->unk4 = 0;
        *(s16 *)((u8 *)h + 6) = 0;
        h->unk8 = 0;
    } else {
        PNode *n;
        h->unk0 = 0;
        h->unk4 = 0;
        *(s16 *)((u8 *)h + 6) = arg0;
        h->unk8 = (u32 *)fn_80007DC4(*(s16 *)((u8 *)h + 6), 0x40);
        n = (PNode *)&h->unkC;
        n->item = (u32 *)1;
        h->unk10 = n;
        h->unk14 = n;
    }
}

s32 fn_8000EC4C(u32 arg0, u32 arg1) {
    PNode *n;
    PEnt *e;
    PNode *next;
    s32 i = 0;
    if (lbl_801AA428.unk8 == NULL) {
        return 0;
    }
    n = lbl_801AA428.unk14;
    while ((u32)n->item != 1) {
        next = n->next;
        e = (PEnt *)n->item;
        if ((arg1 & 2) && e->unk30 == arg0) { fn_8000EEAC((u32 *)e); i++; }
        if ((arg1 & 4) && e->unk34 == arg0) { fn_8000EEAC((u32 *)e); i++; }
        if ((arg1 & 8) && e->unk38 == arg0) { fn_8000EEAC((u32 *)e); i++; }
        if ((arg1 & 0x10) && e->unk3C == arg0) { fn_8000EEAC((u32 *)e); i++; }
        n = next;
    }
    return i;
}

s32 fn_8000ED48(s32 arg0, u32 arg1, u32 arg2) {
    PNode *n;
    u32 v;
    u32 *it;
    PNode *next;
    s32 i = 0;
    if (lbl_801AA428.unk8 == NULL) {
        return 0;
    }
    n = lbl_801AA428.unk14;
    while ((v = (u32)n->item) != 1) {
        next = n->next;
        it = (u32 *)v;
        if (fn_8000F288(it + 5, arg0) == 0 && (arg1 == 0 || (*it & arg1)) && !(*it & arg2)) {
            fn_8000EEAC(it);
            i++;
        }
        n = next;
    }
    return i;
}

s32 fn_8000EDFC(u32 arg0, u32 arg1) {
    PNode *n;
    PNode *next;
    u32 v;
    s32 i = 0;
    if (lbl_801AA428.unk8 == NULL) {
        return 0;
    }
    n = lbl_801AA428.unk14;
    while ((v = (u32)n->item) != 1) {
        u32 *it;
        next = n->next;
        it = (u32 *)v;
        if ((arg0 == 0 || (*it & arg0)) && !(*it & arg1)) {
            fn_8000EEAC(it);
            i++;
        }
        n = next;
    }
    return i;
}

u32 fn_8000EEAC(u32 *arg0) {
    extern char lbl_801A8760[];
    void fn_800077F8(void *, void *);
    void fn_8000FF1C(u8 *);
    PEnt *e = (PEnt *)arg0;
    PNode *ret;
    PNode *b;
    PNode *a;
    u32 **head;
    u32 *q;
    if (e == NULL) {
        return (u32)arg0;
    }
    if (e->unk0 == 0U) {
        return (u32)arg0;
    }
    lbl_801AA428.unk4--;
    ret = (PNode *)e->unk10;
    e->unk0 = 0;
    e->unk4 = 0;
    e->name[0] = 0;
    if (e->unk24 != 0U) {
        fn_8000FF1C((u8 *)e->unk24);
        e->unk24 = 0;
    }
    if (e->unk28 != 0U) {
        e->unk28 = 0;
    }
    if (e->unk2C != 0U) {
        fn_800077F8(lbl_801A8760, (void *)e->unk2C);
        e->unk2C = 0;
    }
    if (e->unk30 != 0U) {
        fn_800077F8(lbl_801A8760, (void *)e->unk30);
        e->unk30 = 0;
    }
    if (e->unk34 != 0U) {
        u32 *p = (u32 *)e->unk34;
        if (p[0] != 0U) {
            fn_800077F8(lbl_801A8760, (void *)p[0]);
        }
        if (((u32 *)e->unk34)[1] != 0U) {
            fn_800077F8(lbl_801A8760, (void *)((u32 *)e->unk34)[1]);
        }
        if (((u32 *)e->unk34)[2] != 0U) {
            fn_800077F8(lbl_801A8760, (void *)((u32 *)e->unk34)[2]);
        }
        if (((u32 *)e->unk34)[3] != 0U) {
            fn_800077F8(lbl_801A8760, (void *)((u32 *)e->unk34)[3]);
        }
        fn_800077F8(lbl_801A8760, (void *)e->unk34);
        e->unk34 = 0;
    }
    if (e->unk38 != 0U) {
        fn_800077F8(lbl_801A8760, (void *)e->unk38);
        e->unk3C = 0;
    }
    if (e->unk3C != 0U) {
        fn_800077F8(lbl_801A8760, (void *)e->unk3C);
        e->unk3C = 0;
    }
    a = (PNode *)e->unkC;
    b = (PNode *)e->unk10;
    a->next = b;
    b->unk4 = a;
    q = (u32 *)e - 1;
    head = (u32 **)lbl_801AA428.unk8;
    *q = (u32)*head;
    *head = q;
    return *(u32 *)ret;
}

s32 fn_8000F094(s32 arg0) {
    s32 old = *(s32 *)&lbl_801AA428;
    *(s32 *)&lbl_801AA428 = arg0;
    return old;
}

PEnt *fn_8000F0A8(const char *name) {
    PHead *h = &lbl_801AA428;
    PEnt *e;
    PFree *f;
    PRing *r;
    u32 pad[2];
    h->unk4++;
    f = *(PFree **)h->unk8;
    if (f == NULL) {
        e = NULL;
    } else {
        e = (PEnt *)((u32 *)f + 1);
        *(PFree **)h->unk8 = f->next;
    }
    if (e == NULL) {
        *(u32 *)1 = 0;
    }
    r = (PRing *)h->unk10;
    r->unk8->unk4 = (PLnk **)&e->unk8;
    e->unk8 = e;
    e->unkC = r;
    e->unk10 = r->unk8;
    r->unk8 = (PLnk *)&e->unk8;
    fn_8000F230(e->name, name);
    e->unk0 = 0;
    e->unk4 = 0;
    e->unk24 = 0;
    e->unk28 = 0;
    e->unk2C = 0;
    e->unk30 = 0;
    e->unk34 = 0;
    e->unk3C = 0;
    e->unk38 = 0;
    return e;
}

u32 *fn_8000F170(u32 arg0, u32 arg1, s32 arg2) {
    u32 f;
    u32 *it;
    PNode *n;
    s32 i = 0;
    if (lbl_801AA428.unk8 == NULL) {
        return NULL;
    }
    n = lbl_801AA428.unk14;
    while ((u32)(it = n->item) != 1) {
        f = *it;
        n = n->next;
        if ((f & arg0) && !(f & arg1)) {
            if (i >= arg2) {
                return it;
            }
            i++;
        }
    }
    return NULL;
}

s32 fn_8000F1D8(u32 arg0, u32 arg1) {
    PNode *n;
    s32 i = 0;
    if (lbl_801AA428.unk8 == NULL) {
        return 0;
    }
    n = lbl_801AA428.unk14;
    while ((u32)n->item != 1) {
        u32 f = *n->item;
        n = n->next;
        if ((f & arg0) && !(f & arg1)) {
            i++;
        }
    }
    return i;
}

void fn_8000F230(void *dst, const char *s) {
    s32 len = strlen(s);
    if (len > 15) {
        s = &s[len - 15];
    }
    strcpy(dst, (u32 *)s);
}

s32 fn_8000F288(void *dst, s32 s) {
    s32 len = strlen((const char *)s);
    if (len > 15) {
        s = len + s;
        s -= 15;
    }
    return strcmp((const char *)dst, (void *)s);
}

s32 fn_8000F2E0(u8 *name) {
    s32 tolower(s32);
    char *strchr(const char *, int);
    u8 *ext;

    ext = (u8 *)strchr((char *)name, 0x2E);
    if (ext != NULL && (s32)ext[0] == 0x2E) {
        if (tolower((s8)ext[1]) == 0x64 && tolower((s8)ext[2]) == 0x61 && tolower((s8)ext[3]) == 0x74) {
            return 1;
        }
        if (tolower((s8)ext[1]) == 0x6D && tolower((s8)ext[2]) == 0x6F && tolower((s8)ext[3]) == 0x74) {
            return 2;
        }
        if (tolower((s8)ext[1]) == 0x70 && tolower((s8)ext[2]) == 0x74 && tolower((s8)ext[3]) == 0x6C) {
            return 4;
        }
        if (tolower((s8)ext[1]) == 0x74 && tolower((s8)ext[2]) == 0x78 && tolower((s8)ext[3]) == 0x67) {
            return 8;
        }
        if (tolower((s8)ext[1]) == 0x73 && tolower((s8)ext[2]) == 0x65 && tolower((s8)ext[3]) == 0x71) {
            return 0x10;
        }
    }
    return 0;
}

static inline PEnt *findEntry(const char *name) {
    PNode *n = lbl_801AA428.unk14;
    PEnt *e;
    while ((u32)(e = (PEnt *)n->item) != 1) {
        if (fn_8000F288(e->name, (s32)name) == 0) {
            return e;
        }
        n = n->next;
    }
    return NULL;
}

static inline void setExtension(char *path, const char *name, char *newExt) {
    extern char *strchr(const char *, int);
    extern void strcat(void *, void *);
    char *ext;
    strcpy(path, (u32 *)name);
    ext = strchr(path, '.');
    if (ext != NULL && *ext == '.') {
        *ext = 0;
    }
    strcat(path, newExt);
}

void *fn_8000F478(s32 arg0, s32 flags) {
    extern char *strchr(const char *, int);
    extern void strcat(void *, void *);
    extern void *fn_8000FCBC(void *, u32);
    extern void *HSD_ArchiveGetPublicAddress(void *, void *);
    extern void fn_8000FF1C(void *);
    extern s32 fn_8000BF08(void *);
    extern void *fn_8000FEEC(void *, u32);
    extern void *fn_8000FEA8(s32, u32);
    extern void GXInvalidateVtxCache(void);
    extern void GXInvalidateTexAll(void);
    extern void fn_80016C24(void *);
    extern void fn_8001A3FC(void *, s32);
    extern void fn_800077F8(void *, void *);
    extern char lbl_8017C090[];
    extern char lbl_801FD8D0[4], lbl_801FD8D8[4], lbl_801FD8E0[4], lbl_801FD8E4[4], lbl_801FD8EC[4];
    extern char lbl_801FD8F4[4], lbl_801FD8FC[4], lbl_801FD904[4], lbl_801FD90C[4];
    union { s64 al; char c[0x100]; } u;
    PEnt *ent = NULL;
    s32 cnt;
    PNode *n;
    PEnt *found;
    u32 low;
    char *ext;
    void *a;
    void *b;
    u32 *t;
    s32 i;

    flags |= lbl_801AA428.unk0;
    if (flags & 1) {
        strcpy(u.c, (u32 *)arg0);
        ext = strchr(u.c, 0x2E);
        if (ext != NULL && *ext == 0x2E) {
            *ext = 0;
        }
        strcat(u.c, lbl_801FD8D0);
    }
    if (flags & 2) {
        strcpy(u.c, (u32 *)arg0);
        ext = strchr(u.c, 0x2E);
        if (ext != NULL && *ext == 0x2E) {
            *ext = 0;
        }
        strcat(u.c, lbl_801FD8D8);
    }
    if (flags & 4) {
        strcpy(u.c, (u32 *)arg0);
        ext = strchr(u.c, 0x2E);
        if (ext != NULL && *ext == 0x2E) {
            *ext = 0;
        }
        strcat(u.c, lbl_801FD8E0);
    }
    if (flags & 8) {
        strcpy(u.c, (u32 *)arg0);
        ext = strchr(u.c, 0x2E);
        if (ext != NULL && *ext == 0x2E) {
            *ext = 0;
        }
        strcat(u.c, lbl_801FD8E4);
    }
    if (flags & 0x10) {
        strcpy(u.c, (u32 *)arg0);
        ext = strchr(u.c, 0x2E);
        if (ext != NULL && *ext == 0x2E) {
            *ext = 0;
        }
        strcat(u.c, lbl_801FD8EC);
    }
    low = flags & 0x1F;
    if (low == 0) {
        strcpy(u.c, (u32 *)arg0);
    }
    if (!(flags & 0x2000)) {
        n = lbl_801AA428.unk14;
        while ((u32)(found = (PEnt *)n->item) != 1) {
            if (fn_8000F288(found->name, (s32)u.c) == 0) {
                goto done;
            }
            n = n->next;
        }
        found = NULL;
done:
        ent = found;
        if (found != NULL) {
            return found;
        }
    }
    if (low == 0) {
        flags |= fn_8000F2E0((u8 *)arg0);
    }
    if (flags & 1) {
        u32 f800 = flags & 0x800;
        a = fn_8000FCBC(u.c, f800);
        if (a == NULL) {
            return NULL;
        }
        b = HSD_ArchiveGetPublicAddress(a, lbl_8017C090);
        if (b == NULL) {
            fn_8000FF1C(a);
            return NULL;
        }
        ent = fn_8000F0A8(u.c);
        ent->unk24 = (u32)a;
        ent->unk28 = (u32)b;
        ent->unk0 = flags;
        ent->unk2C = 0;
        strcpy(u.c, (u32 *)arg0);
        ext = strchr(u.c, 0x2E);
        if (ext != NULL && *ext == 0x2E) {
            *ext = 0;
        }
        strcat(u.c, lbl_801FD8F4);
        if (fn_8000BF08(u.c) == 0) {
            cnt = 0;
            ent->unk2C = (u32)fn_8000FEEC(u.c, f800);
            while (((u32 *)ent->unk2C)[cnt] != 0) {
                ((u32 *)ent->unk2C)[cnt] += ent->unk2C;
                cnt++;
            }
            for (i = 0; i < cnt; i++) {
                t = ((u32 **)ent->unk2C)[i];
                t[0] += ent->unk2C;
                t[1] += ent->unk2C;
            }
        }
        GXInvalidateVtxCache();
        GXInvalidateTexAll();
    }
    if (flags & 2) {
        a = fn_8000FEEC(u.c, flags & 0x800);
        if (a == NULL) {
            return NULL;
        }
        fn_80016C24(a);
        ent = fn_8000F0A8(u.c);
        ent->unk30 = (u32)a;
        ent->unk0 = flags;
    }
    if (flags & 4) {
        u32 f800 = flags & 0x800;
        u32 *r = fn_8000FEA8(0x10, f800);
        if (r == NULL) {
            return NULL;
        }
        strcpy(u.c, (u32 *)arg0);
        ext = strchr(u.c, 0x2E);
        if (ext != NULL && *ext == 0x2E) {
            *ext = 0;
        }
        strcat(u.c, lbl_801FD8FC);
        r[0] = (u32)fn_8000FEEC(u.c, f800);
        if (r[0] == 0) {
            fn_800077F8(lbl_801A8760, r);
            return NULL;
        }
        strcpy(u.c, (u32 *)arg0);
        ext = strchr(u.c, 0x2E);
        if (ext != NULL && *ext == 0x2E) {
            *ext = 0;
        }
        strcat(u.c, lbl_801FD8E4);
        r[1] = (u32)fn_8000FEEC(u.c, f800);
        if (r[1] == 0) {
            fn_800077F8(lbl_801A8760, (void *)r[0]);
            fn_800077F8(lbl_801A8760, r);
            return NULL;
        }
        strcpy(u.c, (u32 *)arg0);
        ext = strchr(u.c, 0x2E);
        if (ext != NULL && *ext == 0x2E) {
            *ext = 0;
        }
        strcat(u.c, lbl_801FD904);
        r[2] = (u32)fn_8000FEEC(u.c, f800);
        if (r[2] == 0) {
            fn_800077F8(lbl_801A8760, (void *)r[0]);
            fn_800077F8(lbl_801A8760, (void *)r[1]);
            fn_800077F8(lbl_801A8760, r);
            return NULL;
        }
        strcpy(u.c, (u32 *)arg0);
        ext = strchr(u.c, 0x2E);
        if (ext != NULL && *ext == 0x2E) {
            *ext = 0;
        }
        strcat(u.c, lbl_801FD90C);
        r[3] = (u32)fn_8000FEEC(u.c, f800);
        strcpy(u.c, (u32 *)arg0);
        ext = strchr(u.c, 0x2E);
        if (ext != NULL && *ext == 0x2E) {
            *ext = 0;
        }
        strcat(u.c, lbl_801FD8FC);
        ent = fn_8000F0A8(u.c);
        ent->unk34 = (u32)r;
        ent->unk0 = flags;
    }
    if (flags & 8) {
        a = fn_8000FEEC(u.c, flags & 0x800);
        if (a == NULL) {
            return NULL;
        }
        ent = fn_8000F0A8(u.c);
        ent->unk38 = (u32)a;
        fn_8001A3FC((void *)ent->unk38, 0);
        ent->unk0 = flags;
    }
    if (flags & 0x10) {
        a = fn_8000FEEC(u.c, flags & 0x800);
        if (a == NULL) {
            return NULL;
        }
        ent = fn_8000F0A8(u.c);
        ent->unk3C = (u32)a;
        ent->unk0 = flags;
    }
    return ent;
}

extern void *fn_8001000C(s32, u32);
extern void *HSD_ArchiveGetExtern(void *, s32);
extern void HSD_ArchiveLocateExtern(void *, void *, s32);
extern void fn_80158BB4(void);
extern void fn_80158FB0(void *, s32, void *, s32);
extern void fn_80159100(void *, s32);
void fn_8000FE3C(u32 **a);
void fn_8000FE38(void);
void fn_8000FEA0(void);
void fn_8000FEA4(void);
void *fn_8000FCBC(s32 a, u32 flags) {
    s32 i;
    void *p = fn_8001000C(a, flags & 0x800);
    void *q;
    if (p == 0) {
        return 0;
    }
    fn_80158FB0(p, 0, (void *)fn_80158BB4, 0);
    fn_80159100(p, 0);
    i = 0;
    for (;;) {
        q = HSD_ArchiveGetExtern(p, i);
        if (q == 0) break;
        HSD_ArchiveLocateExtern(p, q, 0);
        i++;
    }
    return p;
}

void fn_8000FD54(s32 arg0) {
    PEnt *e;
    PNode *n = lbl_801AA428.unk14;
    while ((u32)(e = (PEnt *)n->item) != 1) {
        u32 a = e->unk24;
        u32 b = e->unk28;
        u32 c = e->unk30;
        u32 d = e->unk34;
        u32 f = *(u32 *)((u8 *)e + 0x3c);
        u32 g = *(u32 *)((u8 *)e + 0x38);
        if (arg0 != 0 && a != 0) fn_8000FE38();
        if (arg0 != 0 && e->unk28 != 0) fn_8000FE3C((u32 **)e->unk28);
        if (arg0 != 0 && e->unk30 != 0) fn_8000FEA0();
        if (arg0 != 0 && e->unk34 != 0) fn_8000FEA4();
        n = n->next;
    }
}

void fn_8000FE38(void) {

}

#pragma push
#pragma optimization_level 1
void fn_8000FE3C(u32 **a) {
    u32 *q;
    u32 *p;
    p = a[0];
    if (p != 0) {
        for (q = p; *p != 0; p++) q++;
    }
    p = a[2];
    if (p != 0) {
        for (q = p; *p != 0; p++) q++;
    }
    switch ((u32)a[1]) { case 0: break; }
    switch ((u32)a[3]) { case 0: break; }
}
#pragma pop

void fn_8000FEA0(void) {

}

void fn_8000FEA4(void) {

}

void fn_8000FEA8(void *arg0, u32 arg1) {
    void fn_80007870(void *, void *);
    void fn_8000790C(void *, void *);
    extern char lbl_801A8760[];
    if (arg1 == 0U) {
        fn_80007870(lbl_801A8760, arg0);
    } else {
        fn_8000790C(lbl_801A8760, arg0);
    }
}

void fn_8000FEEC(void *arg0, u32 arg1) {
    void fn_8000BB98();
    void fn_8000BC78();
    if (arg1 == 0U) {
        fn_8000BB98();
    } else {
        fn_8000BC78();
    }
}

void fn_8000FF1C(u8 *p) {
    void fn_800077F8(void *, void *);
    extern char lbl_801A8760[];
    if (p != NULL) {
        if (!(*(u32 *)(p + 0x3c) & 1)) {
            if (*(u32 *)(p + 0x20) != 0U) fn_800077F8(lbl_801A8760, *(void **)(p + 0x20));
            if (*(u32 *)(p + 0x24) != 0U) fn_800077F8(lbl_801A8760, *(void **)(p + 0x24));
            if (*(u32 *)(p + 0x28) != 0U) fn_800077F8(lbl_801A8760, *(void **)(p + 0x28));
            if (*(u32 *)(p + 0x2c) != 0U) fn_800077F8(lbl_801A8760, *(void **)(p + 0x2c));
            if (*(u32 *)(p + 0x30) != 0U) fn_800077F8(lbl_801A8760, *(void **)(p + 0x30));
            if (*(u32 *)(p + 0x38) != 0U) fn_800077F8(lbl_801A8760, *(void **)(p + 0x38));
        } else {
            fn_800077F8(lbl_801A8760, (void *)(*(u32 *)(p + 0x20) - 0x20));
        }
        fn_800077F8(lbl_801A8760, p);
    }
}

void *fn_8001000C(s32 arg0, u32 arg1) {
    extern u32 fn_8000BB98();
    extern u32 fn_8000BC78();
    extern void *fn_8000790C();
    extern s32 HSD_ArchiveParse();
    extern void *memcpy(void *, const void *, unsigned long);
    u32 var_r31;
    u32 var_r3;
    u8 pad[8];

    var_r3 = (arg1 == 0U) ? fn_8000BB98() : fn_8000BC78();
    if (var_r3 == 0) {
        return NULL;
    }
    var_r31 = (arg1 == 0U) ? fn_80007870(lbl_801A8760, 0x44) : (u32)fn_8000790C(lbl_801A8760, 0x44);
    arg1 = var_r31;
    if (var_r31 == 0) {
        fn_800077F8(lbl_801A8760, var_r3);
        return NULL;
    }
    memcpy((void *)arg1, (void *)var_r3, 0x20);
    if (HSD_ArchiveParse(arg1, var_r3, *(s32 *)var_r31) != 0) {
        fn_800077F8(lbl_801A8760, arg1);
        fn_800077F8(lbl_801A8760, var_r3);
        return NULL;
    }
    return (void *)var_r31;
}
