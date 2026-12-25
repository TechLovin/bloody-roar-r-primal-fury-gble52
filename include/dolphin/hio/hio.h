#ifndef DOLPHIN_HIO_HIO_H
#define DOLPHIN_HIO_HIO_H

#include <dolphin/types.h>

/* Host I/O: the USB adapter between the console and a development PC, on the EXI bus. */

/* bits of the word HIOReadStatus gives */
#define HIO_STATUS_RX 1 /* the host has written the mailbox */
#define HIO_STATUS_TX 2 /* the host has not read the last mail yet */

typedef BOOL (*HIOEnumCallback)(s32 chan);
typedef void (*HIOCallback)(void);

BOOL HIOEnumDevices(HIOEnumCallback callback);
BOOL HIOInit(s32 chan, HIOCallback callback);
BOOL HIOReadMailbox(u32 *word);
BOOL HIOWriteMailbox(u32 word);
BOOL HIORead(u32 addr, void *buffer, s32 size);
BOOL HIOWrite(u32 addr, void *buffer, s32 size);
BOOL HIOReadAsync(u32 addr, void *buffer, s32 size, HIOCallback callback);
BOOL HIOWriteAsync(u32 addr, void *buffer, s32 size, HIOCallback callback);
BOOL HIOReadStatus(u32 *status);

#endif
