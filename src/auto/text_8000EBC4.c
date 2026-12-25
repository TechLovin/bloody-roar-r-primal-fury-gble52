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

/* Debug reports are compiled out; their arguments are still evaluated. */
#define SCENE_REPORT (void)

void fn_8000F230(void *, const char *);
extern void strcpy(void *, u32 *);
extern s32 strlen(const char *);
extern u32 fn_8000EEAC(u32 *);
extern s32 fn_8000F288();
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

s32 fn_8000F288(const char *entryName, const char *name) {
    const char *tail = name;
    s32 len = strlen(tail);
    if (len > 15) {
        tail = &tail[len - 15];
    }
    return strcmp(entryName, (void *)tail);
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

static inline PNode *firstEntry(void) {
    return lbl_801AA428.unk14;
}

/* Entries only keep the last 15 characters of a name. */
static inline PEnt *findEntry(const char *name) {
    PEnt *e;
    s32 len;
    s32 tail;
    char *entryName;
    PNode *n;
    for (n = firstEntry(); (u32)(e = (PEnt *)n->item) != 1; n = n->next) {
        tail = (s32)name;
        entryName = e->name;
        len = strlen((char *)tail);
        if (len > 15) {
            tail = len + tail;
            tail -= 15;
        }
        if (strcmp(entryName, (void *)tail) == 0) {
            return e;
        }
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
    char path[0x100];
    PEnt *ent = NULL;
    void *data;

    flags |= lbl_801AA428.unk0;
    if (flags & 1) {
        setExtension(path, (const char *)arg0, ".dat");
    }
    if (flags & 2) {
        setExtension(path, (const char *)arg0, ".mot");
    }
    if (flags & 4) {
        setExtension(path, (const char *)arg0, "ptl");
    }
    if (flags & 8) {
        setExtension(path, (const char *)arg0, ".txg");
    }
    if (flags & 0x10) {
        setExtension(path, (const char *)arg0, ".seq");
    }
    if ((flags & 0x1FU) == 0) {
        strcpy(path, (u32 *)arg0);
    }
    if (!(flags & 0x2000)) {
        ent = findEntry(path);
        if (ent != NULL) {
            return ent;
        }
    }
    if ((flags & 0x1FU) == 0) {
        flags |= fn_8000F2E0((u8 *)arg0);
    }
    if (flags & 1) {
        void *scene;
        data = fn_8000FCBC(path, flags & 0x800);
        if (data == NULL) {
            return NULL;
        }
        scene = HSD_ArchiveGetPublicAddress(data, "scene_data");
        if (scene == NULL) {
            fn_8000FF1C(data);
            return NULL;
        }
        ent = fn_8000F0A8(path);
        ent->unk24 = (u32)data;
        ent->unk28 = (u32)scene;
        ent->unk0 = flags;
        ent->unk2C = 0;
        setExtension(path, (const char *)arg0, ".jcv");
        if (fn_8000BF08(path) == 0) {
            s32 i;
            s32 cnt = 0;
            ent->unk2C = (u32)fn_8000FEEC(path, flags & 0x800);
            for (i = 0; ((u32 *)ent->unk2C)[i] != 0; i++) {
                ((u32 *)ent->unk2C)[i] += ent->unk2C;
                cnt++;
            }
            for (i = 0; i < cnt; i++) {
                ((u32 **)ent->unk2C)[i][0] += ent->unk2C;
                ((u32 **)ent->unk2C)[i][1] += ent->unk2C;
            }
        }
        GXInvalidateVtxCache();
        GXInvalidateTexAll();
    }
    if (flags & 2) {
        data = fn_8000FEEC(path, flags & 0x800);
        if (data == NULL) {
            return NULL;
        }
        fn_80016C24(data);
        ent = fn_8000F0A8(path);
        ent->unk30 = (u32)data;
        ent->unk0 = flags;
    }
    if (flags & 4) {
        u32 *ptl = fn_8000FEA8(0x10, flags & 0x800);
        if (ptl == NULL) {
            return NULL;
        }
        setExtension(path, (const char *)arg0, ".ptl");
        ptl[0] = (u32)fn_8000FEEC(path, flags & 0x800);
        if (ptl[0] == 0) {
            fn_800077F8(lbl_801A8760, ptl);
            return NULL;
        }
        setExtension(path, (const char *)arg0, ".txg");
        ptl[1] = (u32)fn_8000FEEC(path, flags & 0x800);
        if (ptl[1] == 0) {
            fn_800077F8(lbl_801A8760, (void *)ptl[0]);
            fn_800077F8(lbl_801A8760, ptl);
            return NULL;
        }
        setExtension(path, (const char *)arg0, ".ref");
        ptl[2] = (u32)fn_8000FEEC(path, flags & 0x800);
        if (ptl[2] == 0) {
            fn_800077F8(lbl_801A8760, (void *)ptl[0]);
            fn_800077F8(lbl_801A8760, (void *)ptl[1]);
            fn_800077F8(lbl_801A8760, ptl);
            return NULL;
        }
        setExtension(path, (const char *)arg0, ".txf");
        ptl[3] = (u32)fn_8000FEEC(path, flags & 0x800);
        setExtension(path, (const char *)arg0, ".ptl");
        ent = fn_8000F0A8(path);
        ent->unk34 = (u32)ptl;
        ent->unk0 = flags;
    }
    if (flags & 8) {
        data = fn_8000FEEC(path, flags & 0x800);
        if (data == NULL) {
            return NULL;
        }
        ent = fn_8000F0A8(path);
        ent->unk38 = (u32)data;
        fn_8001A3FC((void *)ent->unk38, 0);
        ent->unk0 = flags;
    }
    if (flags & 0x10) {
        data = fn_8000FEEC(path, flags & 0x800);
        if (data == NULL) {
            return NULL;
        }
        ent = fn_8000F0A8(path);
        ent->unk3C = (u32)data;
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
void fn_8000FE38();
void fn_8000FEA0();
void fn_8000FEA4();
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
        if (e->unk24 != 0) {
            SCENE_REPORT(e->unk24);
        }
        if (e->unk28 != 0) {
            SCENE_REPORT(e->unk28);
        }
        if (e->unk30 != 0) {
            SCENE_REPORT(e->unk30);
        }
        if (e->unk34 != 0) {
            SCENE_REPORT(e->unk34);
        }
        if (e->unk3C != 0) {
            SCENE_REPORT(e->unk3C);
        }
        if (e->unk38 != 0) {
            SCENE_REPORT(e->unk38);
        }
        if (arg0 != 0 && e->unk24 != 0) {
            fn_8000FE38((void *)e->unk24);
        }
        if (arg0 != 0 && e->unk28 != 0) {
            fn_8000FE3C((u32 **)e->unk28);
        }
        if (arg0 != 0 && e->unk30 != 0) {
            fn_8000FEA0((void *)e->unk30);
        }
        if (arg0 != 0 && e->unk34 != 0) {
            fn_8000FEA4((void *)e->unk34);
        }
        n = n->next;
    }
}

void fn_8000FE38(void *data) {
}

typedef struct SceneData {
    void **models;
    void *camera;
    void **lights;
    void *fog;
} SceneData;

static inline void reportSceneList(void **list) {
    void **obj;
    for (obj = list; *list != NULL; obj++, list++) {
        SCENE_REPORT("%x\n", *(u32 *)*obj);
    }
}

void fn_8000FE3C(u32 **a) {
    SceneData *scene = (SceneData *)a;
    if (scene->models != NULL) {
        reportSceneList(scene->models);
    }
    if (scene->lights != NULL) {
        reportSceneList(scene->lights);
    }
    if (scene->camera != NULL) {
        SCENE_REPORT("camera %x\n", scene->camera);
    }
    if (scene->fog != NULL) {
        SCENE_REPORT("fog %x\n", scene->fog);
    }
}

void fn_8000FEA0(void *motion) {
}

void fn_8000FEA4(void *particle) {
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
