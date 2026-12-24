/* 0x800BBB4C-0x800BD7EC. Original file name unknown; boundaries from constant pools. */
#include "common.h"

static inline s32 fn_800BBC24_a(void) {
    extern s32 lbl_801FF7AC;
    extern s32 fn_8011591C();
    if (lbl_801FF7AC == 0) {
        return 1;
    }
    if (fn_8011591C() == 0) {
        return 3;
    }
    return 0;
}

static inline s32 fn_800BBC24_b(s32 v) {
    extern void fn_800BBB58(s32);
    if (v != 0) {
        if (v != 1) {
            fn_800BBB58(1);
        }
        return 1;
    }
    return 0;
}

typedef struct MenuNode {
    struct MenuNode *next;
    u8 *entries;
    s16 count;
    s16 sel;
    char path[1];
} MenuNode;
typedef struct BcNode {
    struct BcNode *next;
    char *entries;
    s16 count;
    s16 sel;
    char name[1];
} BcNode;
typedef struct Unk911F8 { struct Unk911F8 *prev; struct Unk911F8 *next; s32 a; u32 flags; s32 (*cb)(void); } Unk911F8;
extern u32 lbl_801A8C34[];
typedef struct FNode { struct FNode *next; void *data; } FNode;
extern void strcpy(void *, u32 *);
extern char lbl_801A8760[];
extern int fn_80007870();
extern s32 fn_80008924(const char *, ...);
void fn_800072EC(void);
void fn_800077F8();
int fn_80007870();
void fn_80008828(s32 arg0);
void fn_8000885C(s32 arg0, s32 arg1, s32 arg2);
s32 fn_80008924(const char *fmt, ...);
s32 fn_80008D70(s32 arg0, const char *fmt, f32 x, f32 y, ...);
void fn_80009DF8(void);
extern void fn_800077F8(void *, s32);
extern u32 OSGetTick();
extern void strcpy(void *, u32 *);
extern s32 fn_800911F8(s32 arg0, Unk911F8 *arg1, u32 arg2, s32 (*arg3)(void));
extern void fn_800BD6EC(void);
void fn_800A83C0(u16 arg0, s16 arg1, s16 arg2, u32 arg3, s16 arg4, s16 arg5, u32 arg6);
u8 fn_800B3764(void);
extern s32 lbl_801B1DE0[];
s32 fn_800BBB4C(s32 arg0) {
    extern s32 lbl_801FF798;
    lbl_801FF798 = arg0;
    return 0;
}

void fn_800BBB58(s32 arg0) {
    extern s32 lbl_801B1DE0[];
    extern s32 lbl_801FF7A0;
    extern s32 lbl_801FF7A4;
    extern s32 lbl_801FF7A8;
    s32 n = lbl_801FF7A0;
    if (n <= 0x100) {
        if (arg0 == 5 && n != 0) {
            s32 idx = lbl_801FF7A4;
            idx += n;
            idx--;
            if (lbl_801B1DE0[idx % 256] == 5) {
                lbl_801FF7A8++;
                return;
            }
        }
        lbl_801B1DE0[(lbl_801FF7A4 + n) % 256] = arg0;
        lbl_801FF7A0++;
    }
}

void fn_800BBBF8(void) {
    M2C_UNK fn_800BBC24(M2C_UNK);
    M2C_UNK fn_800BBC94(M2C_UNK);
    fn_800BBC94(-1);
    fn_800BBC24(0);
}

void fn_800BBC24(void) {
    if (fn_800BBC24_b(fn_800BBC24_a()) != 0) {
        return;
    }
}

s32 fn_800BBC94(s32 arg0) {
    extern s32 fn_80114328(s32, s32, void *);
    extern void fn_80114694(void *);
    extern void fn_801146EC(void);
    extern s32 fn_800BBB4C(s32);
    extern s32 fn_800BBB58(s32);
    extern s32 lbl_801FF798;
    extern s32 lbl_801FF79C;
    extern s32 lbl_801FF7A0;
    extern s32 lbl_801FF7A4;
    extern s32 lbl_801FF7A8;
    extern s32 lbl_801FF7AC;
    extern s32 lbl_801FF7B0;
    extern s32 lbl_801FF7B4;
    s32 var_r3;
    s32 pad[2];

    var_r3 = arg0;
    if (var_r3 < 0) {
        lbl_801FF798 = -1;
        fn_80114694(&fn_800BBB4C);
        var_r3 = lbl_801FF798;
        if (var_r3 < 0) {
            var_r3 = 0;
        }
    }
    lbl_801FF79C = var_r3;
    lbl_801FF7B4 = 1;
    lbl_801FF7AC = 0;
    lbl_801FF7A8 = 0;
    lbl_801FF7A0 = 0;
    lbl_801FF7A4 = 0;
    if (fn_80114328(lbl_801FF79C, 0, &fn_800BBB58) == 0) {
        fn_801146EC();
        return 0;
    }
    lbl_801FF7B0 = 1;
    return 1;
}

void fn_800BBD34(void) {
    extern s32 lbl_801FF790;
    extern s32 lbl_801FF7A0;
    extern s32 lbl_801FF7A4;
    extern s32 lbl_801FF7AC;
    extern s32 lbl_801FF7B0;
    extern void fn_801145CC(void);
    extern void fn_801158B0(void);
    lbl_801FF790 = 0;
    lbl_801FF7AC = 0;
    lbl_801FF7A0 = 0;
    lbl_801FF7A4 = 0;
    fn_801158B0();
    fn_801145CC();
    lbl_801FF7B0 = 0;
}

s32 fn_800BBD78(void) {
    s32 fn_80114328(s32, M2C_UNK, void (*)(s32));
    M2C_UNK fn_801145CC();
    M2C_UNK fn_801146EC();
    s32 fn_801157F4(s32, M2C_UNK, M2C_UNK);
    M2C_UNK fn_801158B0();
    extern s32 lbl_801B1DE0[];
    extern s32 lbl_801FF79C;
    extern s32 lbl_801FF7A0;
    extern s32 lbl_801FF7A4;
    extern s32 lbl_801FF7A8;
    extern s32 lbl_801FF7AC;
    extern s32 lbl_801FF7B0;
    extern s32 lbl_801FF7B8;
    s32 cmd;
    s32 pos;
    while (lbl_801FF7A0 != 0) {
        pos = lbl_801FF7A4;
        cmd = lbl_801B1DE0[pos];
        lbl_801FF7A0 -= 1;
        lbl_801FF7A4 = (pos + 1) % 256;
        switch (cmd) {
        case 2:
            if (lbl_801FF7B0 != 0 && fn_801157F4(lbl_801FF79C, 1, 10) != 0) {
                lbl_801FF7AC = 1;
                lbl_801FF7B8 = 0;
            }
            break;
        case 1:
            if (lbl_801FF7B8 != 0) {
                lbl_801FF7AC = 0;
                lbl_801FF7A0 = 0;
                lbl_801FF7A4 = 0;
                fn_801158B0();
                fn_801145CC();
                lbl_801FF7B0 = 0;
                if (fn_80114328(lbl_801FF79C, 0, fn_800BBB58) == 0) {
                    fn_801146EC();
                    return 0;
                }
                lbl_801FF7B0 = 1;
            } else {
                lbl_801FF7B8 = 1;
            }
            break;
        case 3:
            lbl_801FF7B8 = 1;
            break;
        case 4:
            lbl_801FF7B8 = 1;
            break;
        case 5:
            lbl_801FF7A8 = 0;
            lbl_801FF7B8 = 1;
            break;
        case 0:
            lbl_801FF7B8 = 1;
            break;
        }
    }
    return 1;
}

s32 fn_800BBF08(char *arg0, void **arg1, u32 *arg2) {
    extern s32 lbl_801FF7AC;
    extern char lbl_801A8760[];
    extern s32 OSGetTick();
    extern void fn_800077F8(void *, void *);
    extern void *fn_80007870(void *, s32);
    extern void fn_800BBB58(s32);
    extern s32 fn_8011591C();
    extern s32 fn_80115A3C(char *, s32);
    extern void fn_80115B44(s32);
    extern u32 fn_80115BF8(s32, void *, u32);
    extern s32 fn_80115DA8(s32, void *);
    s32 start = 0;
    s32 fd;
    u32 size;
    struct { u8 pad[0x1C]; u32 f1c; u32 f20; struct { u32 hi; u32 lo; } d[3]; } info;
    s32 bad;
    void *p;
    *arg1 = (void *)start;
    if (lbl_801FF7AC == 0) {
        start = 1;
    } else if (fn_8011591C() == 0) {
        start = 3;
    }
    if (start != 0) {
        if (start != 1) {
            fn_800BBB58(1);
        }
        bad = 1;
    } else {
        bad = 0;
    }
    if (bad != 0) {
        return -5;
    }
    if (*arg0 == 0x2F) {
        arg0++;
    }
    start = OSGetTick();
    fd = fn_80115A3C(arg0, 1);
    if ((u32)(fd + 0x10000) == 0xFFFF) {
        return -1;
    }
    if (fn_80115DA8(fd, &info) == 0) {
        return -4;
    }
    if (info.f1c != 0) {
        return -5;
    }
    size = info.f20;
    p = fn_80007870(lbl_801A8760, (size + 0x1FFF) & ~0x1FFF);
    *arg1 = p;
    if (*arg1 == 0) {
        fn_80115B44(fd);
        return -2;
    }
    if (size != fn_80115BF8(fd, *arg1, size)) {
        fn_80115B44(fd);
        fn_800077F8(lbl_801A8760, *arg1);
        *arg1 = 0;
        return -3;
    }
    fn_80115B44(fd);
    {
        u32 t = OSGetTick() - start;
        u32 m = *(u32 *)0x800000F8 >> 2;
        info.d[0].lo = size;
        info.d[2].lo = t;
        info.d[1].lo = m;
        info.d[1].hi = 0x43300000;
        info.d[2].hi = 0x43300000;
        info.d[0].hi = 0x43300000;
    }
    if (arg2 != 0) {
        *arg2 = size;
    }
    return 0;
}

s32 fn_800BC0C0(u8 *arg0, s32 arg1, u32 arg2, s32 arg3) {
    extern s32 lbl_801FED68;
    extern s32 lbl_801FF7AC;
    extern s32 fn_8011591C();
    extern void fn_800BBB58(s32);
    extern s32 fn_80115A3C(u8 *, s32);
    extern void fn_80115B44(s32);
    extern u32 fn_80115CD0(s32, s32, u32);
    extern u32 fn_80116078();
    extern s32 fn_8011609C(s32, s32, u32);
    extern s32 fn_80116178(u32 *);
    extern void fn_800BBD78();
    u32 sp18;
    u32 i;
    s32 v, r;

    if (lbl_801FF7AC == 0) {
        v = 1;
    } else if (fn_8011591C() == 0) {
        v = 3;
    } else {
        v = 0;
    }
    if (v != 0) {
        if (v != 1) {
            fn_800BBB58(1);
        }
        r = 1;
    } else {
        r = 0;
    }
    if (r != 0) {
        return -5;
    }
    switch (arg3) {
    case 0:
        if ((s32)*arg0 == 0x2F) {
            arg0++;
        }
        lbl_801FED68 = fn_80115A3C(arg0, 0x203);
        if ((u32)(lbl_801FED68 + 0x10000) == 0xFFFF) {
            return -1;
        }
        break;
    case 1:
    case 2:
        if ((u32)(lbl_801FED68 + 0x10000) == 0xFFFF) {
            return -1;
        }
        if (arg2 != fn_80115CD0(lbl_801FED68, arg1, arg2)) {
            fn_80115B44(lbl_801FED68);
            lbl_801FED68 = -1;
            return -3;
        }
        break;
    case 3:
        if ((u32)(lbl_801FED68 + 0x10000) == 0xFFFF) {
            return -1;
        }
        if (arg2 > fn_80116078()) {
            return -3;
        }
        if (fn_8011609C(lbl_801FED68, arg1, arg2) == 1) {
            for (i = 0; fn_80116178(&sp18) == 0; ) {
                fn_800BBD78();
                i++;
                if (i > 0x10000000) break;
            }
            if (sp18 != arg2) {
                fn_80115B44(lbl_801FED68);
                lbl_801FED68 = -1;
                return -3;
            }
        } else {
            fn_80115B44(lbl_801FED68);
            lbl_801FED68 = -1;
            return -3;
        }
        break;
    case 4:
        if ((u32)(lbl_801FED68 + 0x10000) == 0xFFFF) {
            return -1;
        }
        fn_80115B44(lbl_801FED68);
        break;
    }
    return 0;
}

s32 fn_800BC2DC(char *arg0, s32 arg1, s32 arg2) {
    extern BcNode *lbl_801FF790;
    extern char lbl_801FED6C, lbl_801FED70, lbl_801FED74, lbl_801FED78, lbl_801FED7C;
    extern char lbl_80197A40[], lbl_80197A5C[];
    extern f32 lbl_802012E8;
    extern BcNode *fn_800BC648(char *, s32, s32);
    extern void fn_800B3764(void);
    extern void fn_800BCBA0(BcNode *);
    extern void fn_800BCB94(void);
    extern char *strrchr(char *, s32);
    extern s32 strcmp(const char *, const char *);
    extern void strcat(char *, const char *);
    extern void strcpy(char *, const char *);
    typedef struct {
        u32 flags;
        char pad[0x20];
        char name[0x100];
    } BcEntry;
    BcNode *node;
    BcEntry *entries;
    BcNode *t;
    s32 y, i;
    char *c;
    char buf[0x100];
    if (lbl_801FF790 == NULL && !(arg2 & 1)) {
        lbl_801FF790 = fn_800BC648(&lbl_801FED6C, arg1, 0);
    }
    node = lbl_801FF790;
    y = 0x1C;
    while (lbl_801FF790 != NULL) {
        fn_800072EC();
        fn_800B3764();
        fn_80009DF8();
        entries = (BcEntry *)node->entries;
        fn_800A83C0(0, 0, 0, 0x80, 0x280, 0x1E0, 0);
        fn_8000885C(0x10, 0x10, 0);
        if (lbl_801FF790 == node) {
            fn_80008924(lbl_80197A40);
        } else {
            fn_80008924(lbl_80197A5C);
        }
        fn_80008828(y);
        for (i = 0; i < node->count; i++) {
            if (i == node->sel) {
                fn_80008D70(-0xFF01, &lbl_801FED70, lbl_802012E8, lbl_802012E8, entries[i].name);
            } else {
                fn_80008924(&lbl_801FED70, entries[i].name);
            }
        }
        fn_8000885C(0, 0, 1);
        if (lbl_801A8C34[8] & 8) {
            node->sel--;
            if (node->sel < 0) node->sel = node->count - 1;
        } else if (lbl_801A8C34[8] & 4) {
            node->sel++;
            if (node->sel >= node->count) node->sel = 0;
        } else if (lbl_801A8C34[8] & 1) {
            y += 4;
        } else if (lbl_801A8C34[8] & 2) {
            y -= 4;
        } else if (lbl_801A8C34[10] & 0x100) {
            if (entries[node->sel].flags & 1) {
                if (strcmp(entries[node->sel].name, &lbl_801FED74) != 0) {
                    if (strcmp(entries[node->sel].name, &lbl_801FED78) == 0) {
                        if (node != lbl_801FF790) {
                        up:
                            strcpy(buf, node->name);
                            c = strrchr(buf, 0x2F);
                            *c = 0;
                            c = strrchr(buf, 0x2F);
                            if (c != NULL) {
                                c[1] = 0;
                                t = lbl_801FF790;
                                while (strcmp(t->name, buf) != 0) t = t->next;
                                node = t;
                            } else {
                                node = lbl_801FF790;
                            }
                        }
                    } else {
                        strcpy(buf, node->name);
                        strcat(buf, entries[node->sel].name);
                        strcat(buf, &lbl_801FED7C);
                        t = lbl_801FF790;
                        while (strcmp(t->name, buf) != 0) t = t->next;
                        node = t;
                    }
                }
            } else {
                strcpy(arg0, node->name);
                strcat(arg0, entries[node->sel].name);
                if (!(arg2 & 0x10)) {
                    fn_800BCBA0(lbl_801FF790);
                    fn_800BCB94();
                }
                return 1;
            }
        } else if (lbl_801A8C34[10] & 0x200) {
            if (node == lbl_801FF790) return 0;
            goto up;
        }
    }
    return 0;
}

BcNode *fn_800BC648(char *arg0, char *arg1, s32 arg2) {
    typedef struct { char d[0x124]; } Ent;
    extern char lbl_801A8760[];
    extern char lbl_801FED74, lbl_801FED78, lbl_801FED7C, lbl_801FED80;
    extern Ent *lbl_801FF794;
    extern s32 lbl_801FF7AC;
    extern BcNode *lbl_801FF7BC;
    extern s32 fn_8011591C(void);
    extern void fn_800BBB58(s32);
    extern char *strrchr(void *, s32);
    extern s32 strcmp(const char *, const char *);
    extern void strcat(void *, const char *);
    extern void strcpy(void *, const char *);
    extern s32 fn_80115EA8(void *, void *);
    extern s32 fn_80115FA0(void *);
    extern void *fn_80007870(void *, s32);
    extern void fn_800077F8(void *, void *);
    char sp18[0x80];
    BcNode *r30 = NULL;
    s32 n = 0;
    Ent *ents;
    char *dot;
    s32 st;
    s32 off;
    s32 i;
    s32 k;

    if (lbl_801FF7AC == 0) {
        st = 1;
    } else if (fn_8011591C() == 0) {
        st = 3;
    } else {
        st = 0;
    }
    if (st != 0) {
        if (st != 1) {
            fn_800BBB58(1);
        }
        st = 1;
    } else {
        st = 0;
    }
    if (st != 0) {
        return NULL;
    }
    if (arg2 == 0) {
        lbl_801FF7BC = NULL;
        if (lbl_801FF794 == NULL) {
            lbl_801FF794 = fn_80007870(lbl_801A8760, 0x12400);
        }
    }
    strcpy(sp18, arg0);
    strcat(sp18, &lbl_801FED80);
    off = n * 0x124;
    if (fn_80115EA8(sp18, (char *)lbl_801FF794 + off) == 1) {
        if (arg1 != NULL && !(*(u32 *)lbl_801FF794 & 1)) {
            dot = strrchr((char *)lbl_801FF794 + (off + 0x24), 0x2E);
            if (dot != NULL && strcmp(dot + 1, arg1) == 0) {
                n = 1;
            }
        } else {
            n = 1;
        }
        off = n * 0x124;
        while (fn_80115FA0((char *)lbl_801FF794 + off) == 1) {
            char *e = (char *)lbl_801FF794 + off;
            if (arg1 != NULL && !(*(u32 *)e & 1)) {
                dot = strrchr(e + 0x24, 0x2E);
                if (dot != NULL && strcmp(dot + 1, arg1) == 0) {
                    n++;
                    off += 0x124;
                }
            } else {
                n++;
                off += 0x124;
            }
            if (n >= 0x100) break;
        }
        r30 = fn_80007870(lbl_801A8760, 0x80);
        ents = fn_80007870(lbl_801A8760, n * 0x124);
        if (ents != NULL && r30 != NULL) {
            r30->next = NULL;
            r30->entries = (char *)ents;
            r30->count = n;
            r30->sel = 0;
            strcpy(r30->name, arg0);
            for (i = 0; i < n; i++) {
                ents[i] = lbl_801FF794[i];
            }
            if (lbl_801FF7BC == NULL) {
                lbl_801FF7BC = r30;
            }
            for (k = 0; k < n; k++) {
                if ((*(u32 *)ents & 1) && strcmp((char *)ents + 0x24, &lbl_801FED74) != 0
                    && strcmp((char *)ents + 0x24, &lbl_801FED78) != 0) {
                    BcNode *t;
                    strcpy(sp18, arg0);
                    strcat(sp18, (char *)ents + 0x24);
                    strcat(sp18, &lbl_801FED7C);
                    t = fn_800BC648(sp18, arg1, 1);
                    lbl_801FF7BC->next = t;
                    lbl_801FF7BC = t;
                }
                ents++;
            }
        } else {
            if (ents != NULL) {
                fn_800077F8(lbl_801A8760, ents);
            }
            if (r30 != NULL) {
                fn_800077F8(lbl_801A8760, r30);
            }
            r30 = NULL;
        }
    }
    return r30;
}

void fn_800BCB94(void) {
    extern s32 lbl_801FF790;
    lbl_801FF790 = 0;
}

void fn_800BCBA0(FNode *arg0) {
    extern char lbl_801A8760[];
    extern void fn_800077F8(void *, void *);
    extern u32 lbl_801FF794;
    FNode *n;
    if (lbl_801FF794 != 0) {
        fn_800077F8(lbl_801A8760, (void *)lbl_801FF794);
        lbl_801FF794 = 0;
    }
    while (arg0 != NULL) {
        n = arg0;
        arg0 = arg0->next;
        if (n->data != NULL) {
            fn_800077F8(lbl_801A8760, n->data);
        }
        fn_800077F8(lbl_801A8760, n);
    }
}

s32 fn_800BCC34(char *out, s32 unused, u32 flags) {
    extern void fn_800072EC(void);
    extern void fn_80008828(s32);
    extern void fn_8000885C(s32, s32, s32);
    extern void fn_80009DF8(void);
    extern void fn_800A83C0(s32, s32, s32, s32, s32, s32, s32);
    extern void fn_800B3764(void);
    extern MenuNode *fn_800BCFA0(const char *, s32, s32);
    extern void fn_800BD64C(void);
    extern void fn_800BD658(MenuNode *);
    extern char *strrchr(char *, s32);
    extern s32 strcmp(const char *, const char *);
    extern char lbl_80197A78[];
    extern char lbl_80197A88[];
    extern u32 lbl_801A8C34[];
    extern char lbl_801FED6C[4];
    extern char lbl_801FED70[4];
    extern char lbl_801FED74[4];
    extern char lbl_801FED78[4];
    extern char lbl_801FED7C[4];
    extern MenuNode *lbl_801FF788;
    extern f32 lbl_802012E8;
    typedef struct {
        s32 unk0;
        s32 type;
        char name[0x24];
    } MenuEntry;
    MenuNode *node;
    MenuEntry *entries;
    MenuNode *t;
    s32 y, i;
    char *c;
    char buf[0x100];

    if (lbl_801FF788 == NULL && !(flags & 1)) {
        lbl_801FF788 = fn_800BCFA0(lbl_801FED6C, unused, 0);
    }
    node = lbl_801FF788;
    y = 0x1c;
    while (lbl_801FF788 != NULL) {
        fn_800072EC();
        fn_800B3764();
        fn_80009DF8();
        entries = (MenuEntry *)node->entries;
        fn_800A83C0(0, 0, 0, 0x80, 0x280, 0x1e0, 0);
        fn_8000885C(0x10, 0x10, 0);
        if (lbl_801FF788 == node) {
            fn_80008924(lbl_80197A78);
        } else {
            fn_80008924(lbl_80197A88);
        }
        fn_80008828(y);
        for (i = 0; i < node->count; i++) {
            if (i == node->sel) {
                fn_80008D70(0xFFFF00FF, lbl_801FED70, lbl_802012E8, lbl_802012E8, entries[i].name);
            } else {
                fn_80008924(lbl_801FED70, entries[i].name);
            }
        }
        fn_8000885C(0, 0, 1);
        if (lbl_801A8C34[8] & 8) {
            node->sel--;
            if (node->sel < 0) node->sel = node->count - 1;
        } else if (lbl_801A8C34[8] & 4) {
            node->sel++;
            if (node->sel >= node->count) node->sel = 0;
        } else if (lbl_801A8C34[8] & 1) {
            y += 4;
        } else if (lbl_801A8C34[8] & 2) {
            y -= 4;
        } else if (lbl_801A8C34[10] & 0x100) {
            if (entries[node->sel].type == 1) {
                if (strcmp(entries[node->sel].name, lbl_801FED74) != 0) {
                    if (strcmp(entries[node->sel].name, lbl_801FED78) == 0) {
                        if (node != lbl_801FF788) {
                        up:
                            strcpy(buf, (u32 *)node->path);
                            c = strrchr(buf, 0x2f);
                            *c = 0;
                            c = strrchr(buf, 0x2f);
                            if (c != NULL) {
                                c[1] = 0;
                                t = lbl_801FF788;
                                while (strcmp(t->path, buf) != 0) t = t->next;
                                node = t;
                            } else {
                                node = lbl_801FF788;
                            }
                        }
                    } else {
                        strcpy(buf, (u32 *)node->path);
                        strcat(buf, entries[node->sel].name);
                        strcat(buf, lbl_801FED7C);
                        t = lbl_801FF788;
                        while (strcmp(t->path, buf) != 0) t = t->next;
                        node = t;
                    }
                }
            } else {
                strcpy(out, (u32 *)node->path);
                strcat(out, entries[node->sel].name);
                if (!(flags & 0x10)) {
                    fn_800BD658(lbl_801FF788);
                    fn_800BD64C();
                }
                return 1;
            }
        } else if (lbl_801A8C34[10] & 0x200) {
            if (node == lbl_801FF788) return 0;
            goto up;
        }
    }
    return 0;
}

MenuNode *fn_800BCFA0(char *arg0, char *arg1, s32 arg2) {
    typedef struct { s32 a; s32 b; char name[0x24]; } Ent;
    typedef struct { char d[0x2c]; } Raw;
    typedef struct { s32 a; s32 b; char *name; } Dirent;
    extern char lbl_801A8760[];
    extern char lbl_801FED74, lbl_801FED78, lbl_801FED7C;
    extern Ent *lbl_801FF78C;
    extern MenuNode *lbl_801FF7C0;
    extern s32 DVDOpenDir(void *, void *);
    extern s32 DVDReadDir(void *, void *);
    extern char *strrchr(void *, s32);
    extern s32 strcmp(const char *, const char *);
    extern void strcat(void *, const char *);
    extern void strcpy(void *, const char *);
    extern void *fn_80007870(void *, s32);
    extern void fn_800077F8(void *, void *);
    char spA4[0xc];
    Dirent d;
    char sp18[0x80];
    MenuNode *r30 = NULL;
    Ent *ents;
    char *dot;
    s32 i;
    s32 n = 0;

    if (arg2 == 0) {
        lbl_801FF7C0 = NULL;
        if (lbl_801FF78C == NULL) {
            lbl_801FF78C = fn_80007870(lbl_801A8760, 0x2C00);
        }
    }
    strcpy(sp18, arg0);
    strcat(sp18, &lbl_801FED74);
    if (DVDOpenDir(sp18, spA4) == 1) {
        *(s32 *)lbl_801FF78C = -1;
        n++;
        *(s32 *)((char *)lbl_801FF78C + 4) = n;
        strcpy((char *)lbl_801FF78C + (n - 1) * 0x2c + 8, &lbl_801FED74);
        *(s32 *)((char *)lbl_801FF78C + 0x2c) = -2;
        *(s32 *)((char *)lbl_801FF78C + 0x30) = n;
        strcpy((char *)lbl_801FF78C + n * 0x2c + 8, &lbl_801FED78);
        n++;
        while (DVDReadDir(spA4, &d) == 1) {
            if (d.b != 1 && arg1 != NULL) {
                dot = strrchr(d.name, 0x2E);
                if (dot == NULL || strcmp(dot + 1, arg1) != 0) {
                    continue;
                }
            }
            *(s32 *)((char *)lbl_801FF78C + n * 0x2c) = d.a;
            *(s32 *)((char *)lbl_801FF78C + n * 0x2c + 4) = d.b;
            strcpy((char *)lbl_801FF78C + n * 0x2c + 8, d.name);
            n++;
            if (n >= 0x100) break;
        }
        if (n != 0) {
            r30 = fn_80007870(lbl_801A8760, 0x80);
            ents = fn_80007870(lbl_801A8760, n * 0x2c);
            if (ents != NULL && r30 != NULL) {
                r30->next = NULL;
                r30->entries = (u8 *)ents;
                r30->count = n;
                r30->sel = 0;
                strcpy(r30->path, arg0);
                for (i = 0; i < n; i++) {
                    ((Raw *)ents)[i] = ((Raw *)lbl_801FF78C)[i];
                }
                if (lbl_801FF7C0 == NULL) {
                    lbl_801FF7C0 = r30;
                }
                for (i = 0; i < n; i++) {
                    if (ents->b == 1 && strcmp(ents->name, &lbl_801FED74) != 0
                        && strcmp(ents->name, &lbl_801FED78) != 0) {
                        MenuNode *t;
                        strcpy(sp18, arg0);
                        strcat(sp18, ents->name);
                        strcat(sp18, &lbl_801FED7C);
                        t = fn_800BCFA0(sp18, arg1, 1);
                        lbl_801FF7C0->next = t;
                        lbl_801FF7C0 = t;
                    }
                    ents++;
                }
            } else {
                if (ents != NULL) {
                    fn_800077F8(lbl_801A8760, ents);
                }
                if (r30 != NULL) {
                    fn_800077F8(lbl_801A8760, r30);
                }
                r30 = NULL;
            }
        }
    }
    return r30;
}

void fn_800BD64C(void) {
    extern s32 lbl_801FF788;
    lbl_801FF788 = 0;
}

void fn_800BD658(FNode *arg0) {
    extern char lbl_801A8760[];
    extern void fn_800077F8(void *, void *);
    extern u32 lbl_801FF78C;
    FNode *n;
    if (lbl_801FF78C != 0) {
        fn_800077F8(lbl_801A8760, (void *)lbl_801FF78C);
        lbl_801FF78C = 0;
    }
    while (arg0 != NULL) {
        n = arg0;
        arg0 = arg0->next;
        if (n->data != NULL) {
            fn_800077F8(lbl_801A8760, n->data);
        }
        fn_800077F8(lbl_801A8760, n);
    }
}

void fn_800BD6EC(void) {
    extern char lbl_801A8760[];
    extern void fn_800077F8(void *, void *);
    extern FNode *lbl_801FF788;
    extern u32 lbl_801FF78C;
    extern FNode *lbl_801FF790;
    extern u32 lbl_801FF794;
    FNode *a = lbl_801FF788;
    FNode *n;
    if (lbl_801FF78C != 0) {
        fn_800077F8(lbl_801A8760, (void *)lbl_801FF78C);
        lbl_801FF78C = 0;
    }
    while (a != NULL) {
        n = a;
        a = a->next;
        if (n->data != NULL) {
            fn_800077F8(lbl_801A8760, n->data);
        }
        fn_800077F8(lbl_801A8760, n);
    }
    lbl_801FF788 = NULL;
    a = lbl_801FF790;
    if (lbl_801FF794 != 0) {
        fn_800077F8(lbl_801A8760, (void *)lbl_801FF794);
        lbl_801FF794 = 0;
    }
    while (a != NULL) {
        n = a;
        a = a->next;
        if (n->data != NULL) {
            fn_800077F8(lbl_801A8760, n->data);
        }
        fn_800077F8(lbl_801A8760, n);
    }
    lbl_801FF790 = NULL;
}
