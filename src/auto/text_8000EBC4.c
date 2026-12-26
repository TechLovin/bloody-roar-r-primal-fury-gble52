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

/* The loaded files. */
typedef struct AssetList {
    /* 0x00 */ u32 flags; /* added to those given to assetLoad */
    /* 0x04 */ s16 count;
    /* 0x06 */ s16 max;
    /* 0x08 */ u32 *pool;
    /* 0x0C */ ListNode list;
} AssetList;

/* Debug reports are compiled out; their arguments are still evaluated. */
#define SCENE_REPORT (void)

s32 poolCreate(s32 count, s32 blockSize);

static AssetList assetList;

void assetInit(s32 maxAssets) {
    AssetList *h = &assetList;
    if (maxAssets == 0) {
        h->flags = 0;
        h->count = 0;
        h->max = 0;
        h->pool = 0;
    } else {
        ListNode *n;
        s16 *max;
        h->flags = 0;
        h->count = 0;
        h->max = maxAssets;
        max = &h->max;
        h->pool = (u32 *)poolCreate(*max, sizeof(Asset));
        n = &h->list;
        n->item = LIST_END;
        h->list.prev = n;
        h->list.next = n;
    }
}

s32 assetFreeByData(u32 address, u32 types) {
    ListNode *n;
    Asset *e;
    u32 item;
    ListNode *next;
    s32 i = 0;
    if (assetList.pool == NULL) {
        return 0;
    }
    n = assetList.list.next;
    while ((item = (u32)n->item) != (u32)LIST_END) {
        next = n->next;
        e = (Asset *)item;
        if ((types & 2) && e->motion == address) { assetFree(e); i++; }
        if ((types & 4) && (u32) e->particles == address) { assetFree(e); i++; }
        if ((types & 8) && e->textures == address) { assetFree(e); i++; }
        if ((types & 0x10) && e->sequence == address) { assetFree(e); i++; }
        n = next;
    }
    return i;
}

s32 assetFreeByName(s32 name, u32 include, u32 exclude) {
    ListNode *n;
    u32 item;
    Asset *it;
    ListNode *next;
    s32 i = 0;
    if (assetList.pool == NULL) {
        return 0;
    }
    n = assetList.list.next;
    while ((item = (u32)n->item) != (u32)LIST_END) {
        next = n->next;
        it = (Asset *)item;
        if (assetCompareName(it->name, (const char *) name) == 0 && (include == 0 || (it->flags & include)) && !(it->flags & exclude)) {
            assetFree(it);
            i++;
        }
        n = next;
    }
    return i;
}

s32 assetFreeByFlags(u32 include, u32 exclude) {
    ListNode *n;
    ListNode *next;
    u32 item;
    Asset *it;
    s32 i = 0;
    if (assetList.pool == NULL) {
        return 0;
    }
    n = assetList.list.next;
    while ((item = (u32)n->item) != (u32)LIST_END) {
        next = n->next;
        it = (Asset *)item;
        if ((include == 0 || (it->flags & include)) && !(it->flags & exclude)) {
            assetFree(it);
            i++;
        }
        n = next;
    }
    return i;
}

u32 assetFree(Asset *e) {
    ListNode *ret;
    ListNode *b;
    ListNode *a;
    u32 **head;
    u32 *q;
    if (e == NULL) {
        return (u32)e;
    }
    if (e->flags == 0U) {
        return (u32)e;
    }
    assetList.count--;
    ret = e->node.next;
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
        heapFree(&mainHeap, (void *)e->jcv);
        e->jcv = 0;
    }
    if (e->motion != 0U) {
        heapFree(&mainHeap, (void *)e->motion);
        e->motion = 0;
    }
    if (e->particles != NULL) {
        if (e->particles->ptl != NULL) {
            heapFree(&mainHeap, e->particles->ptl);
        }
        if (e->particles->txg != NULL) {
            heapFree(&mainHeap, e->particles->txg);
        }
        if (e->particles->ref != NULL) {
            heapFree(&mainHeap, e->particles->ref);
        }
        if (e->particles->txf != NULL) {
            heapFree(&mainHeap, e->particles->txf);
        }
        heapFree(&mainHeap, e->particles);
        e->particles = NULL;
    }
    if (e->textures != 0U) {
        heapFree(&mainHeap, (void *)e->textures);
        e->sequence = 0;
    }
    if (e->sequence != 0U) {
        heapFree(&mainHeap, (void *)e->sequence);
        e->sequence = 0;
    }
    a = e->node.prev;
    b = e->node.next;
    a->next = b;
    b->prev = a;
    q = (u32 *)e - 1;
    head = (u32 **)assetList.pool;
    *q = (u32)*head;
    *head = q;
    return (u32)ret->item;
}

s32 assetSetDefaultFlags(s32 flags) {
    s32 old = assetList.flags;
    assetList.flags = flags;
    return old;
}

/* Takes an object from its pool. */
static inline void *poolGet(Pool *pool) {
    void **obj = pool->free;
    void *data;
    if (obj == NULL) {
        data = NULL;
    } else {
        data = obj + 1;
        pool->free = *obj;
    }
    return data;
}

/* Puts a node behind another one of the list. */
static inline void listInsert(ListNode *prev, ListNode *node, void *item) {
    prev->next->prev = node;
    node->item = item;
    node->prev = prev;
    node->next = prev->next;
    prev->next = node;
}

/* Puts a node at the end of the list. */
static inline void listAppend(ListNode *head, ListNode *node, void *item) {
    ListNode *prev = head->prev;
    listInsert(prev, node, item);
}

Asset *assetNew(const char *name) {
    AssetList *h = &assetList;
    Asset *e;
    h->count++;
    e = poolGet((Pool *) h->pool);
    if (e == NULL) {
        *(u32 *)1 = 0;
    }
    listAppend(&h->list, &e->node, e);
    assetCopyName(e->name, name);
    e->flags = 0;
    e->unk4 = 0;
    e->archive = NULL;
    e->sceneData = NULL;
    e->jcv = 0;
    e->motion = 0;
    e->particles = NULL;
    e->sequence = 0;
    e->textures = 0;
    return e;
}

Asset *assetGetNth(u32 include, u32 exclude, s32 index) {
    u32 f;
    Asset *it;
    ListNode *n;
    s32 i = 0;
    if (assetList.pool == NULL) {
        return NULL;
    }
    n = assetList.list.next;
    while ((it = n->item) != LIST_END) {
        f = it->flags;
        n = n->next;
        if ((f & include) && !(f & exclude)) {
            if (i >= index) {
                return it;
            }
            i++;
        }
    }
    return NULL;
}

s32 assetGetCount(u32 include, u32 exclude) {
    ListNode *n;
    s32 i = 0;
    if (assetList.pool == NULL) {
        return 0;
    }
    n = assetList.list.next;
    while (n->item != LIST_END) {
        u32 f = ((Asset *)n->item)->flags;
        n = n->next;
        if ((f & include) && !(f & exclude)) {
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

static inline ListNode *firstEntry(void) {
    return assetList.list.next;
}

/* Entries only keep the last 15 characters of a name. */
static inline Asset *findEntry(const char *name) {
    Asset *e;
    s32 len;
    s32 tail;
    char *entryName;
    ListNode *n;
    for (n = firstEntry(); (e = n->item) != LIST_END; n = n->next) {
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

void *assetLoad(s32 name, s32 flags) {
    char path[0x100];
    Asset *ent = NULL;
    void *data;

    flags |= assetList.flags;
    if (flags & 1) {
        setExtension(path, (const char *)name, ".dat");
    }
    if (flags & 2) {
        setExtension(path, (const char *)name, ".mot");
    }
    if (flags & 4) {
        setExtension(path, (const char *)name, "ptl");
    }
    if (flags & 8) {
        setExtension(path, (const char *)name, ".txg");
    }
    if (flags & 0x10) {
        setExtension(path, (const char *)name, ".seq");
    }
    if ((flags & 0x1FU) == 0) {
        strcpy(path, (const char *) name);
    }
    if (!(flags & 0x2000)) {
        ent = findEntry(path);
        if (ent != NULL) {
            return ent;
        }
    }
    if ((flags & 0x1FU) == 0) {
        flags |= assetGetType((u8 *)name);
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
        setExtension(path, (const char *)name, ".jcv");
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
        ParticleFiles *ptl = assetAlloc(sizeof(ParticleFiles), flags & 0x800);
        if (ptl == NULL) {
            return NULL;
        }
        setExtension(path, (const char *)name, ".ptl");
        ptl->ptl = assetLoadFile(path, flags & 0x800);
        if (ptl->ptl == NULL) {
            heapFree(&mainHeap, ptl);
            return NULL;
        }
        setExtension(path, (const char *)name, ".txg");
        ptl->txg = assetLoadFile(path, flags & 0x800);
        if (ptl->txg == NULL) {
            heapFree(&mainHeap, ptl->ptl);
            heapFree(&mainHeap, ptl);
            return NULL;
        }
        setExtension(path, (const char *)name, ".ref");
        ptl->ref = assetLoadFile(path, flags & 0x800);
        if (ptl->ref == NULL) {
            heapFree(&mainHeap, ptl->ptl);
            heapFree(&mainHeap, ptl->txg);
            heapFree(&mainHeap, ptl);
            return NULL;
        }
        setExtension(path, (const char *)name, ".txf");
        ptl->txf = assetLoadFile(path, flags & 0x800);
        setExtension(path, (const char *)name, ".ptl");
        ent = assetNew(path);
        ent->particles = ptl;
        ent->flags = flags;
    }
    if (flags & 8) {
        data = assetLoadFile(path, flags & 0x800);
        if (data == NULL) {
            return NULL;
        }
        ent = assetNew(path);
        ent->textures = (u32)data;
        txgRelocate((void *)ent->textures, 0);
        ent->flags = flags;
    }
    if (flags & 0x10) {
        data = assetLoadFile(path, flags & 0x800);
        if (data == NULL) {
            return NULL;
        }
        ent = assetNew(path);
        ent->sequence = (u32)data;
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

void assetReport(s32 detailed) {
    Asset *e;
    ListNode *n = assetList.list.next;
    while ((e = n->item) != LIST_END) {
        if (e->archive != NULL) {
            SCENE_REPORT(e->archive);
        }
        if (e->sceneData != NULL) {
            SCENE_REPORT(e->sceneData);
        }
        if (e->motion != 0) {
            SCENE_REPORT(e->motion);
        }
        if (e->particles != NULL) {
            SCENE_REPORT(e->particles);
        }
        if (e->sequence != 0) {
            SCENE_REPORT(e->sequence);
        }
        if (e->textures != 0) {
            SCENE_REPORT(e->textures);
        }
        if (detailed != 0 && e->archive != NULL) {
            assetReportArchive(e->archive);
        }
        if (detailed != 0 && e->sceneData != NULL) {
            assetReportScene(e->sceneData);
        }
        if (detailed != 0 && e->motion != 0) {
            assetReportMot((void *)e->motion);
        }
        if (detailed != 0 && e->particles != NULL) {
            assetReportPtl((void *)e->particles);
        }
        n = n->next;
    }
}

void assetReportArchive(void *data) {
}

static inline void reportSceneList(void *objects) {
    void **list = objects;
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

void *assetAlloc(s32 size, u32 atEnd) {
    void *mem;
    if (atEnd == 0) {
        mem = (void *) heapAlloc(&mainHeap, size);
    } else {
        mem = heapAllocEnd(&mainHeap, size);
    }
    return mem;
}

void *assetLoadFile(void *path, u32 atEnd) {
    void *mem;
    if (atEnd == 0) {
        mem = (void *) fileLoadAlloc((s32) path);
    } else {
        mem = (void *) fileLoadAllocEnd((s32) path);
    }
    return mem;
}

void assetFreeArchive(HSD_Archive *archive) {
    if (archive != NULL) {
        if (!(archive->flags & HSD_ARCHIVE_DONT_FREE)) {
            if (archive->data != NULL) heapFree(&mainHeap, archive->data);
            if (archive->reloc_info != NULL) heapFree(&mainHeap, archive->reloc_info);
            if (archive->public_info != NULL) heapFree(&mainHeap, archive->public_info);
            if (archive->extern_info != NULL) heapFree(&mainHeap, archive->extern_info);
            if (archive->symbols != NULL) heapFree(&mainHeap, archive->symbols);
            if (archive->name != NULL) heapFree(&mainHeap, archive->name);
        } else {
            /* the data follows the header in the file as it was loaded */
            heapFree(&mainHeap, archive->data - sizeof(HSD_ArchiveHeader));
        }
        heapFree(&mainHeap, archive);
    }
}

HSD_Archive *assetParseArchive(s32 path, u32 atEnd) {
    void *data;
    s32 size;
    HSD_Archive *archive;

    data = assetLoadFile((void *) path, atEnd);
    if (data == NULL) {
        return NULL;
    }
    archive = assetAlloc(sizeof(HSD_Archive), atEnd);
    if (archive == NULL) {
        heapFree(&mainHeap, data);
        return NULL;
    }
    memcpy(archive, data, 0x20);
    size = archive->header.file_size;
    if (HSD_ArchiveParse(archive, data, size) != 0) {
        heapFree(&mainHeap, archive);
        heapFree(&mainHeap, data);
        return NULL;
    }
    return archive;
}
