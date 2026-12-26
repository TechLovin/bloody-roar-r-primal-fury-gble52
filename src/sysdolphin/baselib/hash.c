/* 0x8015B374-0x8015B534. File name from an assert. */
#include "common.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/hash.h"

HSD_HashEntry *HashSearchEntry(HSD_Hash *hash, u32 idx, void *key, HSD_HashEntry ***link) {
    HSD_HashEntry **p;
    HSD_HashEntry **q;
    HSD_HashEntry *entry;
    HSD_HashEntry *first;
    p = &hash->table[idx];
    first = *p;
    if (first == NULL) {
        return NULL;
    }
    if (link != NULL) {
        q = p;
        while (*q != NULL) {
            if (hash->info->compare(hash, (*q)->key, key) == 0) {
                *link = q;
                return *q;
            }
            q = &(*q)->next;
        }
    } else {
        entry = first;
        while (entry != NULL) {
            if (hash->info->compare(hash, entry->key, key) == 0) {
                return entry;
            }
            entry = entry->next;
        }
    }
    return NULL;
}

void *HSD_HashSearch(HSD_Hash *hash, void *key, s32 *found) {
    u32 idx;
    HSD_HashEntry *entry;
    idx = hash->info->hash(hash, key);
    HSD_ASSERT("hash.c", 0x71, idx < hash->table_size);
    entry = HashSearchEntry(hash, idx, key, NULL);
    if (found != NULL) {
        *found = entry != NULL;
    }
    if (entry != NULL) {
        return entry->data;
    }
    return NULL;
}
