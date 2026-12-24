#include "musyx/assert.h"
#include "musyx/hardware.h"
#include "musyx/aramdma.h"
#include "musyx/musyx.h"
#include "musyx/platform.h"
#include "musyx/sal.h"
#include "musyx/synthdata.h"

// TODO: Platform specific rewrites

typedef struct STREAM_BUFFER {
  // total size: 0x10
  struct STREAM_BUFFER* next; // offset 0x0, size 0x4
  unsigned long aram;         // offset 0x4, size 0x4
  unsigned long length;       // offset 0x8, size 0x4
  unsigned long allocLength;  // offset 0xC, size 0x4
} STREAM_BUFFER;

#include <dolphin/ar.h>
#include <dolphin/arq.h>
#include <dolphin/os.h>

// One queue with a callback per transfer: between Patch 1 (no callbacks) and Patch 3 (a queue per
// priority). The public source has neither; written for this game, see docs/musyx.md.
typedef struct ARAMTransferJob {
  // total size: 0x28
  ARQRequest arq;        // offset 0x0, size 0x20
  void (*callback)(u32); // offset 0x20, size 0x4
  unsigned long user;    // offset 0x24, size 0x4
} ARAMTransferJob;

static u32 aramTop; // size: 0x4
static u32 aramWrite; // size: 0x4
#define ARAM_WRITE aramWrite
static u32 aramStream;                        // size: 0x4
static ARAMTransferJob aramQueue[16];
static vu8 aramQueueWrite;
static vu8 aramQueueValid;

static STREAM_BUFFER aramStreamBuffers[HW_MAX_STREAM_BUFFERS];
static STREAM_BUFFER* aramUsedStreamBuffers;
static STREAM_BUFFER* aramFreeStreamBuffers;
static STREAM_BUFFER* aramIdleStreamBuffers;

static void InitStreamBuffers();

static void aramQueueInit() { aramQueueWrite = aramQueueValid = 0; }

static void aramQueueCallback(unsigned long ptr) {
  u32 i;           // r30
  ARQRequest* arq; // r29

  arq = (ARQRequest*)ptr;

  for (i = 0; i < 16; ++i) {
    if (arq == &aramQueue[i].arq && aramQueue[i].callback) {
      aramQueue[i].callback(aramQueue[i].user);
    }
  }

  --aramQueueValid;
}

void aramUploadData(void* mram, u32 aram, u32 len, u32 highPrio, void (*callback)(size_t),
                    u32 user) {
  int old; // r30

  while (aramQueueValid >= 16) {
  }

  old = OSDisableInterrupts();
  aramQueue[aramQueueWrite].arq.owner = 42;
  aramQueue[aramQueueWrite].arq.type = 0;
  aramQueue[aramQueueWrite].arq.priority = highPrio != 0 ? 1 : 0;
  aramQueue[aramQueueWrite].arq.source = (u32)mram;
  aramQueue[aramQueueWrite].arq.destination = aram;
  aramQueue[aramQueueWrite].arq.length = len;
  aramQueue[aramQueueWrite].arq.callback = aramQueueCallback;
  aramQueue[aramQueueWrite].callback = callback;
  aramQueue[aramQueueWrite].user = user;
  ARQPostRequest(&aramQueue[aramQueueWrite].arq, aramQueue[aramQueueWrite].arq.owner,
                 aramQueue[aramQueueWrite].arq.type, aramQueue[aramQueueWrite].arq.priority,
                 aramQueue[aramQueueWrite].arq.source, aramQueue[aramQueueWrite].arq.destination,
                 aramQueue[aramQueueWrite].arq.length, aramQueue[aramQueueWrite].arq.callback);
  ++aramQueueValid;
  aramQueueWrite = (aramQueueWrite + 1) % 16;
  OSRestoreInterrupts(old);
}

void aramSyncTransferQueue() {
  while (aramQueueValid != 0) {
  }
}

void aramInit(unsigned long length) {
  signed short* tmpMem;   // r30
  unsigned long i;        // r29
  unsigned long aramBase; // r28
#line 173
  MUSY_ASSERT_MSG(length > sizeof(s16) * 640, "ARAM size is too small");

  aramBase = ARGetBaseAddress();

  tmpMem = (s16*)salMalloc(sizeof(s16) * 640);
#line 182
  MUSY_ASSERT_MSG(tmpMem != NULL, "Could not allocate temporary storage");

  for (i = 0; i < 640; ++i) {
    tmpMem[i] = 0;
  }

  DCFlushRange(tmpMem, sizeof(s16) * 640);
  aramQueueInit();
  aramUploadData(tmpMem, aramBase, sizeof(s16) * 640, 0, NULL, 0);
  aramSyncTransferQueue();
  salFree(tmpMem);
  aramTop = aramBase + length;
  if (aramTop > ARGetSize()) {
    aramTop = ARGetSize();
  }

  aramWrite = aramBase + sizeof(s16) * 640;
  InitStreamBuffers();
  MUSY_DEBUG("MusyX ARAM handler initialized\n");
}

void aramExit() {}

unsigned long aramGetZeroBuffer() { return ARGetBaseAddress(); }

void* aramStoreData(void* src, unsigned long len
) {
  unsigned long addr;    // r26
  len = (len + 31) & ~31;
#line 266
  MUSY_ASSERT_MSG(aramWrite + len <= aramStream, "Data will not fit in remaining ARAM space");
#ifdef MUSY_BUILD_DEBUG
  MUSY_DEBUG("Uploading %d bytes to ARAM from %08x to %08x...\n", len, src, aramWrite);
#endif
  MUSY_ASSERT_MSG(!((u32)src & 31), "MRAM address is not aligned properly");
  DCFlushRange(src, len);
  aramUploadData(src, aramWrite, len, 0, NULL, 0);
  addr = aramWrite;
  aramWrite += len;
  return (void*)addr;
}

void aramRemoveData(void* aram, unsigned long len
) {
  len = (len + 31) & ~31;
  ARAM_WRITE -= len;
#line 328
  MUSY_ASSERT_MSG((u32)aram == ARAM_WRITE,
                  "Current ARAM address does not match originally allocated one");
}

static void InitStreamBuffers() {
  unsigned long i; // r31
  aramUsedStreamBuffers = NULL;
  aramFreeStreamBuffers = NULL;
  aramIdleStreamBuffers = aramStreamBuffers;
  for (i = 1; i < HW_MAX_STREAM_BUFFERS; ++i) {
    aramStreamBuffers[i - 1].next = &aramStreamBuffers[i];
  }
  aramStreamBuffers[i - 1].next = NULL;
  aramStream = aramTop;
}

unsigned char aramAllocateStreamBuffer(unsigned long len) {
  STREAM_BUFFER* sb;     // r30
  STREAM_BUFFER* oSb;    // r31
  STREAM_BUFFER* lastSb; // r28
  u32 minLen;            // r27

  len = (len + 31) & ~31;
  lastSb = oSb = NULL;
  minLen = -1;

  for (sb = aramFreeStreamBuffers; sb != NULL; lastSb = sb, sb = sb->next) {
    if (sb->allocLength == len) {
      oSb = sb;
      break;
    }

    if (sb->allocLength > len && minLen > sb->allocLength) {
      oSb = sb;
      minLen = sb->allocLength;
    }
  }

  if (oSb == NULL) {
    if (aramIdleStreamBuffers != NULL && aramStream - len >=
                                             aramWrite
    ) {
      oSb = aramIdleStreamBuffers;
      aramIdleStreamBuffers = oSb->next;
      oSb->allocLength = len;
      oSb->length = len;
      aramStream -= len;
      oSb->aram = aramStream;
      oSb->next = aramUsedStreamBuffers;
      aramUsedStreamBuffers = oSb;
    }
  } else {
    if (lastSb != NULL) {
      lastSb->next = oSb->next;
    } else {
      aramFreeStreamBuffers = oSb->next;
    }

    oSb->length = len;
    oSb->next = aramUsedStreamBuffers;
    aramUsedStreamBuffers = oSb;
  }

  if (oSb == NULL) {
    MUSY_DEBUG("No stream buffer slots available or ARAM.\n\n");
    return HW_STREAM_BUFFER_INVALID;
  }

  return (oSb - aramStreamBuffers);
}

unsigned long aramGetStreamBufferAddress(unsigned char id, unsigned long* len) {
#line 467
  MUSY_ASSERT_MSG(id != HW_STREAM_BUFFER_INVALID, "Stream buffer ID is invalid");

  if (len != NULL) {
    *len = aramStreamBuffers[id].length;
  }

  return aramStreamBuffers[id].aram;
}

void aramFreeStreamBuffer(unsigned char id) {
  struct STREAM_BUFFER* fSb;    // r30
  struct STREAM_BUFFER* sb;     // r31
  struct STREAM_BUFFER* lastSb; // r29
  struct STREAM_BUFFER* nextSb; // r27
  unsigned long minAddr;        // r28

  MUSY_ASSERT_MSG(id != HW_STREAM_BUFFER_INVALID, "Stream buffer ID is invalid");
  fSb = &aramStreamBuffers[id];
  lastSb = NULL;
  sb = aramUsedStreamBuffers;

  while (sb != NULL) {
    if (sb == fSb) {
      if (lastSb != NULL) {
        lastSb->next = fSb->next;
      } else {
        aramUsedStreamBuffers = fSb->next;
      }
      break;
    } else {
      lastSb = sb;
      sb = sb->next;
    }
  }

  if (fSb->aram == aramStream) {
    fSb->next = aramIdleStreamBuffers;
    aramIdleStreamBuffers = fSb;
    minAddr = -1;
    sb = aramUsedStreamBuffers;
    while (sb != NULL) {
      if (sb->aram <= minAddr) {
        minAddr = sb->aram;
      }
      sb = sb->next;
    }

    lastSb = NULL;
    sb = aramFreeStreamBuffers;
    while (sb != NULL) {
      nextSb = sb->next;
      if (sb->aram < minAddr) {
        if (lastSb != NULL) {
          lastSb->next = sb->next;
        } else {
          aramFreeStreamBuffers = sb->next;
        }

        sb->next = aramIdleStreamBuffers;
        aramIdleStreamBuffers = sb;
      }
      sb = nextSb;
    }

    aramStream = minAddr != -1 ? minAddr : aramTop;
    return;
  }
  fSb->next = aramFreeStreamBuffers;
  aramFreeStreamBuffers = fSb;
}

