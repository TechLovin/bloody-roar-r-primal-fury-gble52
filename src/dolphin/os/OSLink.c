/* dolphin/os/OSLink.c: 0x800FA714-0x800FA72C. Imported from Gauntlet Dark Legacy, source by sabishii-bit's decomp (dolphin/os/OSLink.c), names as in this project. */
#include <__os.h>

typedef struct OSModuleQueue {
    void* head;
    void* tail;
} OSModuleQueue;

OSModuleQueue __OSModuleInfoList : 0x800030C8;
const void* __OSStringTable : 0x800030D0;

void __OSModuleInit(void) {
    __OSModuleInfoList.head = __OSModuleInfoList.tail = 0;
    __OSStringTable = 0;
}
