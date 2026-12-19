// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct SortItem { char pad[0x1c]; unsigned int key; } SortItem;

void fn_8012F984(SortItem **a, int left, int right) {
    int last, i;
    SortItem *t;
    if (left < right) {
        t = a[left];
        a[left] = a[(left + right) / 2];
        a[(left + right) / 2] = t;
        last = left;
        for (i = left + 1; i <= right; i++) {
            if (a[i]->key < a[left]->key) {
                last++;
                t = a[last];
                a[last] = a[i];
                a[i] = t;
            }
        }
        t = a[left];
        a[left] = a[last];
        a[last] = t;
        fn_8012F984(a, left, last - 1);
        fn_8012F984(a, last + 1, right);
    }
}
