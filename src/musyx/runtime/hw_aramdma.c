/* musyx/runtime/hw_aramdma.c: 0x80137184-0x80137968. MusyX, the sound library; file and function names from the public MusyX source (AxioDL/musyx), whose compiled code matches (docs/library_functions.tsv). */
#include "common.h"

typedef struct Entry80137184 {
    u8 pad[0x20];
    void (*func)(void *);
    void *arg;
} Entry80137184;
void aramQueueCallback(Entry80137184 *p) {
    extern Entry80137184 lbl_801F7208[16];
    extern u8 lbl_801FFE0D;
    u32 i;
    Entry80137184 *e = lbl_801F7208;
    for (i = 0; i < 16; i++) {
        if (p == &lbl_801F7208[i] && lbl_801F7208[i].func != NULL) {
            lbl_801F7208[i].func(lbl_801F7208[i].arg);
        }
    }
    lbl_801FFE0D--;
}

typedef struct Ent80137204 {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fC;
    u32 f10;
    u32 f14;
    u32 f18;
    void (*f1C)(void *);
    u32 f20;
    u32 f24;
} Ent80137204;
extern volatile u8 lbl_801FFE0C;
extern void ARQPostRequest(void *, u32, u32, u32, u32, u32, u32, void *);
typedef struct B28 { u8 b[0x28]; } B28;
#define F(o) (*(u32 *)(((B28 *)((char *)lbl_801F7208 + (o)))[lbl_801FFE0C].b))
#define H(o) (*(u32 *)(((B28 *)((char *)base + (o)))[lbl_801FFE0C].b))
#define G(o) (*(u32 *)(((B28 *)(base + (o)))[lbl_801FFE0C].b))
extern int OSDisableInterrupts(void);
extern void OSRestoreInterrupts(int);
void aramUploadData(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    extern Ent80137204 lbl_801F7208[16];
    extern volatile u8 lbl_801FFE0D;
    extern void aramQueueCallback(void *);
    Ent80137204 *base = lbl_801F7208;
    int en;
    while (lbl_801FFE0D >= 16) {
    }
    en = OSDisableInterrupts();
    H(4) = 0x2A;
    H(8) = 0;
    H(0xC) = (a3 != 0) ? 1 : 0;
    H(0x10) = a0;
    H(0x14) = a1;
    H(0x18) = a2;
    H(0x1C) = (u32)aramQueueCallback;
    base[lbl_801FFE0C].f20 = a4;
    base[lbl_801FFE0C].f24 = a5;
    ARQPostRequest(&base[lbl_801FFE0C], H(4), H(8), H(0xC), H(0x10), H(0x14), H(0x18), (void *)H(0x1C));
    lbl_801FFE0D++;
    lbl_801FFE0C = (lbl_801FFE0C + 1) % 16;
    OSRestoreInterrupts(en);
}

void aramSyncTransferQueue(void) {
    extern volatile u8 lbl_801FFE0D;
    do {
    } while (lbl_801FFE0D != 0);
}

extern void DCFlushRange(void *, u32);
extern s32 ARGetBaseAddress(void);
extern u32 ARGetSize(void);
extern u16 *salMalloc(s32);
extern void salFree(void *);
extern void InitStreamBuffers(void);
void aramInit(s32 arg0) {
    extern void aramUploadData(void *, s32, s32, s32, s32, s32);
    extern u32 lbl_801FFE00;
    extern s32 lbl_801FFE04;
    extern volatile u8 lbl_801FFE0D;
    u16 *buf;
    s32 base;
    int i;
    base = ARGetBaseAddress();
    buf = salMalloc(0x500);
    for (i = 0; i < 0x280; i++) {
        buf[i] = 0;
    }
    DCFlushRange(buf, 0x500);
    lbl_801FFE0D = 0;
    lbl_801FFE0C = 0;
    aramUploadData(buf, base, 0x500, 0, 0, 0);
    while (lbl_801FFE0D != 0) {
    }
    salFree(buf);
    lbl_801FFE00 = base + arg0;
    if (lbl_801FFE00 > ARGetSize()) {
        lbl_801FFE00 = ARGetSize();
    }
    lbl_801FFE04 = base + 0x500;
    InitStreamBuffers();
}

void aramGetZeroBuffer(void) {
    M2C_UNK ARGetBaseAddress();
    ARGetBaseAddress();
}

u8 *aramStoreData(void *arg0, u32 arg1) {
    extern s32 aramUploadData(void *, u8 *, u32, s32, s32, s32);
    extern u8 *lbl_801FFE04;
    u32 size = (arg1 + 0x1F) & ~0x1F;
    u8 *old;
    DCFlushRange(arg0, size);
    aramUploadData(arg0, lbl_801FFE04, size, 0, 0, 0);
    old = lbl_801FFE04;
    lbl_801FFE04 = old + size;
    return old;
}

typedef struct Node {
    struct Node *next;
    u32 size;
    u32 unk8;
    u32 unkC;
} Node;
typedef struct NodePool {
    u8 pad[0x280];
    Node nodes[64];
} NodePool;
extern Node lbl_801F7488[64];
extern s32 lbl_801FFE08;
extern Node *lbl_801FFE10;
extern Node *lbl_801FFE14;
extern Node *lbl_801FFE18;
void aramRemoveData(s32 arg0, s32 arg1) {
    extern s32 lbl_801FFE04;
    lbl_801FFE04 -= (arg1 + 0x1F) & 0xFFFFFFE0;
}

void InitStreamBuffers(void) {
    extern s32 lbl_801FFE00;
    u32 i;
    Node *p = lbl_801F7488;
    lbl_801FFE10 = NULL;
    lbl_801FFE14 = NULL;
    lbl_801FFE18 = p;
    for (i = 1; i < 64; i++) {
        p[i - 1].next = &p[i];
    }
    p[i - 1].next = NULL;
    lbl_801FFE08 = lbl_801FFE00;
}

void fn_80137724(void) {

}

u8 aramAllocateStreamBuffer(s32 arg0) {
    extern s32 lbl_801FFE04;
    Node *cur = lbl_801FFE14;
    Node *best = NULL;
    Node *prev = NULL;
    u32 min = -1;
    u32 size = (arg0 + 0x1F) & 0xFFFFFFE0;

    while (cur != NULL) {
        if (cur->unkC == size) {
            best = cur;
            goto found;
        }
        if (cur->unkC > size && min > cur->unkC) {
            best = cur;
            min = cur->unkC;
        }
        prev = cur;
        cur = cur->next;
    }
found:
    if (best == NULL) {
        prev = lbl_801FFE18;
        if (prev != NULL && (u32)(lbl_801FFE08 - size) >= (u32)lbl_801FFE04) {
            best = prev;
            lbl_801FFE18 = prev->next;
            prev->unkC = size;
            prev->unk8 = size;
            lbl_801FFE08 -= size;
            prev->size = lbl_801FFE08;
            prev->next = lbl_801FFE10;
            lbl_801FFE10 = prev;
        }
    } else {
        if (prev != NULL) {
            prev->next = best->next;
        } else {
            lbl_801FFE14 = best->next;
        }
        best->unk8 = size;
        best->next = lbl_801FFE10;
        lbl_801FFE10 = best;
    }
    if (best == NULL) {
        return 0xFF;
    }
    return best - lbl_801F7488;
}

s32 aramGetStreamBufferAddress(u8 arg0, u32 *arg1) {
    if (arg1 != NULL) {
        *arg1 = lbl_801F7488[arg0].unk8;
    }
    return lbl_801F7488[arg0].size;
}

void aramFreeStreamBuffer(u8 arg0) {
    extern s32 lbl_801FFE00;
    Node *node = &lbl_801F7488[arg0];
    Node *cur = lbl_801FFE10;
    Node *prev = NULL;
    u32 min;

    while (cur != NULL) {
        if (cur == node) {
            if (prev != NULL) {
                prev->next = node->next;
            } else {
                lbl_801FFE10 = node->next;
            }
            break;
        }
        prev = cur;
        cur = cur->next;
    }
    if (node->size == lbl_801FFE08) {
        Node *n;
        min = -1;
        node->next = lbl_801FFE18;
        lbl_801FFE18 = node;
        for (n = lbl_801FFE10; n != NULL; n = n->next) {
            if (n->size <= min) {
                min = n->size;
            }
        }
        prev = lbl_801FFE14;
        while (prev != NULL) {
            cur = prev->next;
            if (prev->size < min) {
                lbl_801FFE14 = cur;
                prev->next = lbl_801FFE18;
                lbl_801FFE18 = prev;
            }
            prev = cur;
        }
        lbl_801FFE08 = (min + 0x10000 != 0xFFFF) ? min : lbl_801FFE00;
        return;
    }
    node->next = lbl_801FFE14;
    lbl_801FFE14 = node;
}
