/* 0x8000EBC4-0x80010120. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_80007778.h"
#include "auto/text_8000B850.h"
#include "auto/text_8000EBC4.h"
#include "auto/text_80013F24.h"
#include "dolphin/gx.h"
#include "ctype.h"
#include "string.h"

typedef struct PNode { u32 *item; void *prev; struct PNode *next; } PNode;
typedef struct PHead { u32 unk0; s16 count; u32 *pool; u32 unkC; PNode *unk10; PNode *unk14; } PHead;
typedef struct PLnk { u32 unk0; struct PLnk **unk4; } PLnk;
typedef struct PRing { u32 unk0; u32 unk4; PLnk *unk8; } PRing;
typedef struct PFree { struct PFree *next; } PFree;

/* Debug reports are compiled out; their arguments are still evaluated. */
#define SCENE_REPORT (void)

s32 poolCreate(s32 arg0, s32 arg1);

static PHead assetList;

void assetInit(s32 arg0) {
    s32 poolCreate(M2C_UNK, M2C_UNK);
    PHead *h = &assetList;
    if (arg0 == 0) {
        h->unk0 = 0;
        h->count = 0;
        *(s16 *)((u8 *)h + 6) = 0;
        h->pool = 0;
    } else {
        PNode *n;
        h->unk0 = 0;
        h->count = 0;
        *(s16 *)((u8 *)h + 6) = arg0;
        h->pool = (u32 *)poolCreate(*(s16 *)((u8 *)h + 6), 0x40);
        n = (PNode *)&h->unkC;
        n->item = (u32 *)1;
        h->unk10 = n;
        h->unk14 = n;
    }
}

s32 assetFreeByData(u32 arg0, u32 arg1) {
    PNode *n;
    Asset *e;
    PNode *next;
    s32 i = 0;
    if (assetList.pool == NULL) {
        return 0;
    }
    n = assetList.unk14;
    while ((u32)n->item != 1) {
        next = n->next;
        e = (Asset *)n->item;
        if ((arg1 & 2) && e->motion == arg0) { assetFree((u32 *)e); i++; }
        if ((arg1 & 4) && e->particles == arg0) { assetFree((u32 *)e); i++; }
        if ((arg1 & 8) && e->unk38 == arg0) { assetFree((u32 *)e); i++; }
        if ((arg1 & 0x10) && e->unk3C == arg0) { assetFree((u32 *)e); i++; }
        n = next;
    }
    return i;
}

s32 assetFreeByName(s32 arg0, u32 arg1, u32 arg2) {
    PNode *n;
    u32 v;
    u32 *it;
    PNode *next;
    s32 i = 0;
    if (assetList.pool == NULL) {
        return 0;
    }
    n = assetList.unk14;
    while ((v = (u32)n->item) != 1) {
        next = n->next;
        it = (u32 *)v;
        if (assetCompareName((const char *) (it + 5), (const char *) arg0) == 0 && (arg1 == 0 || (*it & arg1)) && !(*it & arg2)) {
            assetFree(it);
            i++;
        }
        n = next;
    }
    return i;
}

s32 assetFreeByFlags(u32 arg0, u32 arg1) {
    PNode *n;
    PNode *next;
    u32 v;
    s32 i = 0;
    if (assetList.pool == NULL) {
        return 0;
    }
    n = assetList.unk14;
    while ((v = (u32)n->item) != 1) {
        u32 *it;
        next = n->next;
        it = (u32 *)v;
        if ((arg0 == 0 || (*it & arg0)) && !(*it & arg1)) {
            assetFree(it);
            i++;
        }
        n = next;
    }
    return i;
}

u32 assetFree(u32 *arg0) {
    Asset *e = (Asset *)arg0;
    PNode *ret;
    PNode *b;
    PNode *a;
    u32 **head;
    u32 *q;
    if (e == NULL) {
        return (u32)arg0;
    }
    if (e->flags == 0U) {
        return (u32)arg0;
    }
    assetList.count--;
    ret = (PNode *)e->next;
    e->flags = 0;
    e->unk4 = 0;
    e->name[0] = 0;
    if (e->archive != NULL) {
        assetFreeArchive(e->archive);
        e->archive = NULL;
    }
    if (e->sceneData != NULL) {
        e->sceneData = NULL;
    }
    if (e->jcv != 0U) {
        heapFree((Blk **) mainHeap, (void *)e->jcv);
        e->jcv = 0;
    }
    if (e->motion != 0U) {
        heapFree((Blk **) mainHeap, (void *)e->motion);
        e->motion = 0;
    }
    if (e->particles != 0U) {
        u32 *p = (u32 *)e->particles;
        if (p[0] != 0U) {
            heapFree((Blk **) mainHeap, (void *)p[0]);
        }
        if (((u32 *)e->particles)[1] != 0U) {
            heapFree((Blk **) mainHeap, (void *)((u32 *)e->particles)[1]);
        }
        if (((u32 *)e->particles)[2] != 0U) {
            heapFree((Blk **) mainHeap, (void *)((u32 *)e->particles)[2]);
        }
        if (((u32 *)e->particles)[3] != 0U) {
            heapFree((Blk **) mainHeap, (void *)((u32 *)e->particles)[3]);
        }
        heapFree((Blk **) mainHeap, (void *)e->particles);
        e->particles = 0;
    }
    if (e->unk38 != 0U) {
        heapFree((Blk **) mainHeap, (void *)e->unk38);
        e->unk3C = 0;
    }
    if (e->unk3C != 0U) {
        heapFree((Blk **) mainHeap, (void *)e->unk3C);
        e->unk3C = 0;
    }
    a = (PNode *)e->prev;
    b = (PNode *)e->next;
    a->next = b;
    b->prev = a;
    q = (u32 *)e - 1;
    head = (u32 **)assetList.pool;
    *q = (u32)*head;
    *head = q;
    return *(u32 *)ret;
}

s32 assetSetDefaultFlags(s32 arg0) {
    s32 old = *(s32 *)&assetList;
    *(s32 *)&assetList = arg0;
    return old;
}

Asset *assetNew(const char *name) {
    PHead *h = &assetList;
    Asset *e;
    PFree *f;
    PRing *r;
    u32 pad[2];
    h->count++;
    f = *(PFree **)h->pool;
    if (f == NULL) {
        e = NULL;
    } else {
        e = (Asset *)((u32 *)f + 1);
        *(PFree **)h->pool = f->next;
    }
    if (e == NULL) {
        *(u32 *)1 = 0;
    }
    r = (PRing *)h->unk10;
    r->unk8->unk4 = (PLnk **)&e->unk8;
    e->unk8 = e;
    e->prev = r;
    e->next = r->unk8;
    r->unk8 = (PLnk *)&e->unk8;
    assetCopyName(e->name, name);
    e->flags = 0;
    e->unk4 = 0;
    e->archive = NULL;
    e->sceneData = NULL;
    e->jcv = 0;
    e->motion = 0;
    e->particles = 0;
    e->unk3C = 0;
    e->unk38 = 0;
    return e;
}

u32 *assetGetNth(u32 arg0, u32 arg1, s32 arg2) {
    u32 f;
    u32 *it;
    PNode *n;
    s32 i = 0;
    if (assetList.pool == NULL) {
        return NULL;
    }
    n = assetList.unk14;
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

s32 assetGetCount(u32 arg0, u32 arg1) {
    PNode *n;
    s32 i = 0;
    if (assetList.pool == NULL) {
        return 0;
    }
    n = assetList.unk14;
    while ((u32)n->item != 1) {
        u32 f = *n->item;
        n = n->next;
        if ((f & arg0) && !(f & arg1)) {
            i++;
        }
    }
    return i;
}

void assetCopyName(void *dst, const char *s) {
    s32 len = strlen(s);
    if (len > 15) {
        s = &s[len - 15];
    }
    strcpy(dst, (const char *) s);
}

s32 assetCompareName(const char *entryName, const char *name) {
    const char *tail = name;
    s32 len = strlen(tail);
    if (len > 15) {
        tail = &tail[len - 15];
    }
    return strcmp(entryName, (void *)tail);
}

s32 assetGetType(u8 *name) {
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
    return assetList.unk14;
}

/* Entries only keep the last 15 characters of a name. */
static inline Asset *findEntry(const char *name) {
    Asset *e;
    s32 len;
    s32 tail;
    char *entryName;
    PNode *n;
    for (n = firstEntry(); (u32)(e = (Asset *)n->item) != 1; n = n->next) {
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
    char *ext;
    strcpy(path, (const char *) name);
    ext = strchr(path, '.');
    if (ext != NULL && *ext == '.') {
        *ext = 0;
    }
    strcat(path, newExt);
}

void *assetLoad(s32 arg0, s32 flags) {
    char path[0x100];
    Asset *ent = NULL;
    void *data;

    flags |= assetList.unk0;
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
        strcpy(path, (const char *) arg0);
    }
    if (!(flags & 0x2000)) {
        ent = findEntry(path);
        if (ent != NULL) {
            return ent;
        }
    }
    if ((flags & 0x1FU) == 0) {
        flags |= assetGetType((u8 *)arg0);
    }
    if (flags & 1) {
        SceneData *scene;
        data = assetLoadArchive((s32) path, flags & 0x800);
        if (data == NULL) {
            return NULL;
        }
        scene = (SceneData *) HSD_ArchiveGetPublicAddress(data, "scene_data");
        if (scene == NULL) {
            assetFreeArchive(data);
            return NULL;
        }
        ent = assetNew(path);
        ent->archive = data;
        ent->sceneData = scene;
        ent->flags = flags;
        ent->jcv = 0;
        setExtension(path, (const char *)arg0, ".jcv");
        if (F_IsFile((s32) path) == 0) {
            s32 i;
            s32 cnt = 0;
            ent->jcv = (u32)assetLoadFile(path, flags & 0x800);
            for (i = 0; ((u32 *)ent->jcv)[i] != 0; i++) {
                ((u32 *)ent->jcv)[i] += ent->jcv;
                cnt++;
            }
            for (i = 0; i < cnt; i++) {
                ((u32 **)ent->jcv)[i][0] += ent->jcv;
                ((u32 **)ent->jcv)[i][1] += ent->jcv;
            }
        }
        GXInvalidateVtxCache();
        GXInvalidateTexAll();
    }
    if (flags & 2) {
        data = assetLoadFile(path, flags & 0x800);
        if (data == NULL) {
            return NULL;
        }
        motRelocate(data);
        ent = assetNew(path);
        ent->motion = (u32)data;
        ent->flags = flags;
    }
    if (flags & 4) {
        u32 *ptl = assetAlloc((void *) 0x10, flags & 0x800);
        if (ptl == NULL) {
            return NULL;
        }
        setExtension(path, (const char *)arg0, ".ptl");
        ptl[0] = (u32)assetLoadFile(path, flags & 0x800);
        if (ptl[0] == 0) {
            heapFree((Blk **) mainHeap, ptl);
            return NULL;
        }
        setExtension(path, (const char *)arg0, ".txg");
        ptl[1] = (u32)assetLoadFile(path, flags & 0x800);
        if (ptl[1] == 0) {
            heapFree((Blk **) mainHeap, (void *)ptl[0]);
            heapFree((Blk **) mainHeap, ptl);
            return NULL;
        }
        setExtension(path, (const char *)arg0, ".ref");
        ptl[2] = (u32)assetLoadFile(path, flags & 0x800);
        if (ptl[2] == 0) {
            heapFree((Blk **) mainHeap, (void *)ptl[0]);
            heapFree((Blk **) mainHeap, (void *)ptl[1]);
            heapFree((Blk **) mainHeap, ptl);
            return NULL;
        }
        setExtension(path, (const char *)arg0, ".txf");
        ptl[3] = (u32)assetLoadFile(path, flags & 0x800);
        setExtension(path, (const char *)arg0, ".ptl");
        ent = assetNew(path);
        ent->particles = (u32)ptl;
        ent->flags = flags;
    }
    if (flags & 8) {
        data = assetLoadFile(path, flags & 0x800);
        if (data == NULL) {
            return NULL;
        }
        ent = assetNew(path);
        ent->unk38 = (u32)data;
        txgRelocate((void *)ent->unk38, 0);
        ent->flags = flags;
    }
    if (flags & 0x10) {
        data = assetLoadFile(path, flags & 0x800);
        if (data == NULL) {
            return NULL;
        }
        ent = assetNew(path);
        ent->unk3C = (u32)data;
        ent->flags = flags;
    }
    return ent;
}

HSD_Archive *assetLoadArchive(s32 a, u32 flags) {
    s32 i;
    HSD_Archive *archive = assetParseArchive(a, flags & 0x800);
    char *name;
    if (archive == NULL) {
        return NULL;
    }
    archiveLoadExterns(archive, NULL, (CreateArchiveFn) archiveLoadFile, NULL);
    archiveLinkExterns(archive, NULL);
    i = 0;
    for (;;) {
        name = HSD_ArchiveGetExtern(archive, i);
        if (name == NULL) break;
        HSD_ArchiveLocateExtern(archive, name, NULL);
        i++;
    }
    return archive;
}

void assetReport(s32 arg0) {
    Asset *e;
    PNode *n = assetList.unk14;
    while ((u32)(e = (Asset *)n->item) != 1) {
        if (e->archive != NULL) {
            SCENE_REPORT(e->archive);
        }
        if (e->sceneData != NULL) {
            SCENE_REPORT(e->sceneData);
        }
        if (e->motion != 0) {
            SCENE_REPORT(e->motion);
        }
        if (e->particles != 0) {
            SCENE_REPORT(e->particles);
        }
        if (e->unk3C != 0) {
            SCENE_REPORT(e->unk3C);
        }
        if (e->unk38 != 0) {
            SCENE_REPORT(e->unk38);
        }
        if (arg0 != 0 && e->archive != NULL) {
            assetReportArchive(e->archive);
        }
        if (arg0 != 0 && e->sceneData != NULL) {
            assetReportScene(e->sceneData);
        }
        if (arg0 != 0 && e->motion != 0) {
            assetReportMot((void *)e->motion);
        }
        if (arg0 != 0 && e->particles != 0) {
            assetReportPtl((void *)e->particles);
        }
        n = n->next;
    }
}

void assetReportArchive(void *data) {
}

static inline void reportSceneList(void *arg0) {
    void **list = arg0;
    void **obj;
    for (obj = list; *list != NULL; obj++, list++) {
        SCENE_REPORT("%x\n", *(u32 *)*obj);
    }
}

void assetReportScene(SceneData *scene) {
    if (scene->models != NULL) {
        reportSceneList(scene->models);
    }
    if (scene->lights != NULL) {
        reportSceneList(scene->lights);
    }
    if (scene->cameras != NULL) {
        SCENE_REPORT("camera %x\n", scene->cameras);
    }
    if (scene->fogs != NULL) {
        SCENE_REPORT("fog %x\n", scene->fogs);
    }
}

void assetReportMot(void *motion) {
}

void assetReportPtl(void *particle) {
}

void *assetAlloc(void *arg0, u32 arg1) {
    if (arg1 == 0U) {
        heapAlloc((Blk **) mainHeap, (s32) arg0);
    } else {
        heapAllocEnd((Heap *) mainHeap, (s32) arg0);
    }
}

void *assetLoadFile(void *arg0, u32 arg1) {
    if (arg1 == 0U) {
        fileLoadAlloc();
    } else {
        fileLoadAllocEnd();
    }
}

void assetFreeArchive(HSD_Archive *archive) {
    if (archive != NULL) {
        if (!(archive->flags & HSD_ARCHIVE_DONT_FREE)) {
            if (archive->data != NULL) heapFree((Blk **) mainHeap, archive->data);
            if (archive->reloc_info != NULL) heapFree((Blk **) mainHeap, archive->reloc_info);
            if (archive->public_info != NULL) heapFree((Blk **) mainHeap, archive->public_info);
            if (archive->extern_info != NULL) heapFree((Blk **) mainHeap, archive->extern_info);
            if (archive->symbols != NULL) heapFree((Blk **) mainHeap, archive->symbols);
            if (archive->name != NULL) heapFree((Blk **) mainHeap, archive->name);
        } else {
            /* the data follows the header in the file as it was loaded */
            heapFree((Blk **) mainHeap, archive->data - sizeof(HSD_ArchiveHeader));
        }
        heapFree((Blk **) mainHeap, archive);
    }
}

HSD_Archive *assetParseArchive(s32 arg0, u32 arg1) {
    u32 var_r31;
    u32 var_r3;
    u8 pad[8];

    var_r3 = (arg1 == 0U) ? fileLoadAlloc() : fileLoadAllocEnd();
    if (var_r3 == 0) {
        return NULL;
    }
    var_r31 = (arg1 == 0U) ? heapAlloc((Blk **) mainHeap, sizeof(HSD_Archive)) : (u32)heapAllocEnd((Heap *) mainHeap, sizeof(HSD_Archive));
    arg1 = var_r31;
    if (var_r31 == 0) {
        heapFree((Blk **) mainHeap, (void *) var_r3);
        return NULL;
    }
    memcpy((void *)arg1, (void *)var_r3, 0x20);
    if (HSD_ArchiveParse((HSD_Archive *) arg1, (u8 *) var_r3, *(s32 *)var_r31) != 0) {
        heapFree((Blk **) mainHeap, (void *) arg1);
        heapFree((Blk **) mainHeap, (void *) var_r3);
        return NULL;
    }
    return (void *)var_r31;
}
