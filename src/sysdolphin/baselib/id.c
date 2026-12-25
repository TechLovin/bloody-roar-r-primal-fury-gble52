/* 0x80155E18-0x801560B8. File name from an assert. */
#include "common.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/id.h"
#include "sysdolphin/baselib/objalloc.h"

extern HSD_ObjAllocData idAllocData;

HSD_ObjAllocData *HSD_IDGetAllocData(void) {
    return &idAllocData;
}

void HSD_IDInitAllocData(void) {
    HSD_ObjAllocInit(&idAllocData, sizeof(HSD_IDEntry), 4);
}

extern HSD_IDTable idDefaultTable;
extern M2C_UNK lbl_801FF288;
extern M2C_UNK lbl_801FF290;
void HSD_IDSetup(void) {
    memset(&idDefaultTable, 0, sizeof(HSD_IDTable));
}

static inline HSD_IDEntry *IDEntryAlloc(void) {
    HSD_IDEntry *entry = HSD_ObjAlloc(&idAllocData);
    if (entry == NULL) {
        __assert(&lbl_801FF288, 0x43, &lbl_801FF290);
    }
    memset(entry, 0, sizeof(HSD_IDEntry));
    return entry;
}

static inline u32 hash(u32 id) {
    return id % 101;
}

void HSD_IDInsertToTable(HSD_IDTable *table, u32 id, void *data) {
    HSD_IDEntry *entry;
    HSD_IDEntry *new;
    u32 index;
    if (table == NULL) {
        table = &idDefaultTable;
    }
    index = hash(id);
    for (entry = table->table[index]; entry != NULL; entry = entry->next) {
        if (entry->id == id) {
            break;
        }
    }
    if (entry != NULL) {
        entry->id = id;
        entry->data = data;
        return;
    }
    new = IDEntryAlloc();
    new->id = id;
    new->data = data;
    new->next = table->table[index];
    table->table[index] = new;
}

void HSD_IDRemoveByIDFromTable(HSD_IDTable *table, u32 id) {
    HSD_IDEntry **slot;
    HSD_IDEntry *entry;
    HSD_IDEntry *prev;
    if (table == NULL) {
        table = &idDefaultTable;
    }
    slot = &table->table[hash(id)];
    entry = *slot;
    prev = NULL;
    while (entry != NULL) {
        if (entry->id == id) {
            if (prev != NULL) {
                prev->next = entry->next;
            } else {
                *slot = entry->next;
            }
            HSD_ObjFree(&idAllocData, entry);
            return;
        }
        prev = entry;
        entry = entry->next;
    }
}

void *HSD_IDGetDataFromTable(HSD_IDTable *table, u32 id, BOOL *found) {
    HSD_IDEntry *entry;
    if (table == NULL) {
        table = &idDefaultTable;
    }
    for (entry = table->table[hash(id)]; entry != NULL; entry = entry->next) {
        if (entry->id == id) {
            if (found != NULL) {
                *found = TRUE;
            }
            return entry->data;
        }
    }
    if (found != NULL) {
        *found = FALSE;
    }
    return NULL;
}
