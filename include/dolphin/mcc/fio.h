#ifndef DOLPHIN_MCC_FIO_H
#define DOLPHIN_MCC_FIO_H

#include <dolphin/types.h>

/* FIO: files of the development PC, over a channel of MCC.
 * GUESS: the names of the constants and of the structs' fields describe what the code does with them. */

/* fioLastError: one of these, or a code from the PC */
enum {
    FIO_ERROR_NONE = 0,
    FIO_ERROR_REPLY = 0x81, /* reply to another command */
    FIO_ERROR_SERIAL = 0x82,
    FIO_ERROR_WRITE = 0x83,
    FIO_ERROR_READ = 0x84,
    FIO_ERROR_MCC = 0x87,
    FIO_ERROR_TIMEOUT = 0x88,
    FIO_ERROR_ASYNC_SIZE = 0xA0,
    FIO_ERROR_ASYNC_BUSY = 0xA1,
    FIO_ERROR_ARGUMENT = 0xB0
};

typedef struct FIOStat {
    /* 0x00 */ u32 flags; /* bit 0: a directory */
    /* 0x04 */ u8 unk4[0x18];
    /* 0x1C */ u32 sizeHigh; /* the game loads a file only if this is 0 */
    /* 0x20 */ u32 size;
} FIOStat; /* size: 0x24 */

typedef struct FIOFindData {
    /* 0x00 */ FIOStat stat;
    /* 0x24 */ char name[0x100];
} FIOFindData; /* size: 0x124 */

BOOL FIOInit(u32 exiChannel, s32 chID, u8 blockLength);
void FIOExit(void);
BOOL FIOQuery(void);
s32 FIOFopen(const char *path, u32 mode);
BOOL FIOFclose(s32 file);
s32 FIOFread(s32 file, void *data, u32 size);
s32 FIOFwrite(s32 file, void *data, u32 size);
BOOL FIOFstat(s32 file, FIOStat *stat);
BOOL FIOFindFirst(const char *path, FIOFindData *data);
BOOL FIOFindNext(FIOFindData *data);
u32 FIOGetAsyncBufferSize(void);
BOOL FIOFwriteAsync(s32 file, void *data, u32 size);
BOOL FIOCheckAsyncDone(s32 *result);

#endif
