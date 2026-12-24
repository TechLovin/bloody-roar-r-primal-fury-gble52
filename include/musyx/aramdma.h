#ifndef _MUSYX_ARAMDMA
#define _MUSYX_ARAMDMA

#include "musyx/hardware.h"
#include "musyx/musyx.h"

extern u32 aramSize;
extern u8* aramBase;
void aramInit(u32 length);
void aramExit();
size_t aramGetStreamBufferAddress(u8 id, size_t* len);
void aramUploadData(void* mram, u32 aram, u32 len, u32 highPrio, void (*callback)(size_t),
                    MUSY_HOST_USER user);
void aramFreeStreamBuffer(u8 id);
void* aramStoreData(void* src, u32 len
);
void aramRemoveData(void* aram, u32 len
);
u8 aramAllocateStreamBuffer(u32 len);
unsigned long aramGetZeroBuffer();
void aramSyncTransferQueue();

#endif // _MUSYX_ARAMDMA
