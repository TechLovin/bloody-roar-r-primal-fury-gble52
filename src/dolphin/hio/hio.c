/* dolphin/hio/hio.c: 0x801125C4-0x801132A4. Dolphin SDK; file and function names from the SDK source in doldecomp/melee, whose compiled code matches (docs/library_functions.tsv). */
#include <dolphin/exi.h>
#include <dolphin/hio/hio.h>
#include <dolphin/hw_regs.h>
#include <dolphin/os.h>
#include <__os.h>

/* first word sent to the adapter: the command, for reads and writes with the address in bits 10-24 */
#define HIO_CMD_READ 0x20000000
#define HIO_CMD_STATUS 0x40000000
#define HIO_CMD_READ_MAILBOX 0x60000000
#define HIO_CMD_WRITE 0xA0000000
#define HIO_CMD_WRITE_MAILBOX 0xC0000000

static s32 hioChannel = -1;
static u32 hioDevice;
static HIOCallback hioExiCallback;
static HIOCallback hioTxCallback;
static HIOCallback hioRxCallback;

void ExtHandler(s32 chan, OSContext *context) {
    hioChannel = -1;
    hioDevice = 0;
    if (chan < 2) {
        EXISetExiCallback(chan, NULL);
    }
}

void ExiHandler(s32 chan, OSContext *context) {
    if (hioExiCallback != NULL) {
        hioExiCallback();
    }
}

void DbgHandler(__OSInterrupt interrupt, OSContext *context) {
    OSContext exceptionContext;

    __PIRegs[0] = 0x1000;
    if (hioExiCallback != NULL) {
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);
        hioExiCallback();
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
    }
}

void TxHandler(s32 chan, OSContext *context) {
    EXIDeselect(hioChannel);
    EXIUnlock(hioChannel);
    if (hioTxCallback != NULL) {
        hioTxCallback();
    }
}

void RxHandler(s32 chan, OSContext *context) {
    EXIDeselect(hioChannel);
    EXIUnlock(hioChannel);
    if (hioRxCallback != NULL) {
        hioRxCallback();
    }
}

BOOL HIOEnumDevices(HIOEnumCallback callback) {
    u32 id;
    s32 chan;

    if (hioChannel != -1 || callback == NULL) {
        return FALSE;
    }
    hioDevice = 0;
    for (chan = 0; chan <= 2; chan++) {
        if (chan < 2) {
            while (EXIProbeEx(chan) == 0) {
            }
        }
        if (EXIGetID(chan, hioDevice, &id) != 0 && id == EXI_USB_ADAPTER && callback(chan) == FALSE) {
            return TRUE;
        }
    }
    return TRUE;
}

BOOL HIOInit(s32 chan, HIOCallback callback) {
    u32 cmd;
    u32 id;
    BOOL err;

    if (__OSGetDIConfig() == 0xFF) {
        hioChannel = -1;
        hioDevice = 0;
        return FALSE;
    }
    if (hioChannel != -1) {
        return TRUE;
    }
    hioChannel = chan;
    hioExiCallback = callback;
    hioTxCallback = NULL;
    hioRxCallback = NULL;
    if (chan < 2 && hioDevice == 0) {
        while (EXIProbeEx(hioChannel) == 0) {
        }
        if (!EXIAttach(hioChannel, ExtHandler)) {
            hioChannel = -1;
            hioDevice = 0;
            return FALSE;
        }
    }
    if (!EXILock(hioChannel, hioDevice, NULL)) {
        EXIDetach(hioChannel);
        hioChannel = -1;
        hioDevice = 0;
        return FALSE;
    }
    if (!EXISelect(hioChannel, hioDevice, EXI_FREQ_1M)) {
        EXIUnlock(hioChannel);
        EXIDetach(hioChannel);
        hioChannel = -1;
        hioDevice = 0;
        return FALSE;
    }
    cmd = 0;
    err = !EXIImm(hioChannel, &cmd, 2, EXI_WRITE, NULL);
    err |= !EXISync(hioChannel);
    err |= !EXIImm(hioChannel, &id, 4, EXI_READ, NULL);
    err |= !EXISync(hioChannel);
    err |= !EXIDeselect(hioChannel);
    EXIUnlock(hioChannel);
    if (err || id != EXI_USB_ADAPTER) {
        if (chan < 2 && hioDevice == 0) {
            EXIDetach(hioChannel);
        }
        EXIUnlock(hioChannel);
        hioChannel = -1;
        hioDevice = 0;
        return FALSE;
    }
    if (hioExiCallback != NULL) {
        if (chan < 2) {
            if (hioDevice == 0) {
                EXISetExiCallback(hioChannel, ExiHandler);
            } else {
                EXISetExiCallback(2, ExiHandler);
            }
        } else {
            __OSSetInterruptHandler(__OS_INTERRUPT_PI_DEBUG, DbgHandler);
            __OSUnmaskInterrupts(OS_INTERRUPTMASK_PI_DEBUG);
        }
    }
    return TRUE;
}

BOOL HIOReadMailbox(u32 *word) {
    u32 cmd;
    BOOL err;

    if (hioChannel == -1 || __OSGetDIConfig() == 0xFF) {
        return FALSE;
    }
    if (!EXILock(hioChannel, hioDevice, NULL)) {
        return FALSE;
    }
    if (!EXISelect(hioChannel, hioDevice, EXI_FREQ_16M)) {
        EXIUnlock(hioChannel);
        return FALSE;
    }
    cmd = HIO_CMD_READ_MAILBOX;
    err = !EXIImm(hioChannel, &cmd, 2, EXI_WRITE, NULL);
    err |= !EXISync(hioChannel);
    err |= !EXIImm(hioChannel, word, 4, EXI_READ, NULL);
    err |= !EXISync(hioChannel);
    err |= !EXIDeselect(hioChannel);
    EXIUnlock(hioChannel);
    return !err;
}

BOOL HIOWriteMailbox(u32 word) {
    u32 cmd;
    BOOL err;

    if (hioChannel == -1 || __OSGetDIConfig() == 0xFF) {
        return FALSE;
    }
    if (!EXILock(hioChannel, hioDevice, NULL)) {
        return FALSE;
    }
    if (!EXISelect(hioChannel, hioDevice, EXI_FREQ_16M)) {
        EXIUnlock(hioChannel);
        return FALSE;
    }
    cmd = (word & 0x1FFFFFFF) | HIO_CMD_WRITE_MAILBOX;
    err = !EXIImm(hioChannel, &cmd, 4, EXI_WRITE, NULL);
    err |= !EXISync(hioChannel);
    err |= !EXIDeselect(hioChannel);
    EXIUnlock(hioChannel);
    return !err;
}

BOOL HIORead(u32 addr, void *buffer, s32 size) {
    u32 cmd;
    BOOL err;

    if (hioChannel == -1 || __OSGetDIConfig() == 0xFF) {
        return FALSE;
    }
    if (!EXILock(hioChannel, hioDevice, NULL)) {
        return FALSE;
    }
    if (!EXISelect(hioChannel, hioDevice, EXI_FREQ_16M)) {
        EXIUnlock(hioChannel);
        return FALSE;
    }
    cmd = ((addr << 8) & 0x01FFFC00) | HIO_CMD_READ;
    err = 0;
    err |= !EXIImm(hioChannel, &cmd, 4, EXI_WRITE, NULL);
    err |= !EXISync(hioChannel);
    err |= !EXIDma(hioChannel, buffer, size, EXI_READ, NULL);
    err |= !EXISync(hioChannel);
    err |= !EXIDeselect(hioChannel);
    EXIUnlock(hioChannel);
    return !err;
}

BOOL HIOWrite(u32 addr, void *buffer, s32 size) {
    u32 cmd;
    BOOL err;

    if (hioChannel == -1 || __OSGetDIConfig() == 0xFF) {
        return FALSE;
    }
    if (!EXILock(hioChannel, hioDevice, NULL)) {
        return FALSE;
    }
    if (!EXISelect(hioChannel, hioDevice, EXI_FREQ_16M)) {
        EXIUnlock(hioChannel);
        return FALSE;
    }
    cmd = ((addr << 8) & 0x01FFFC00) | HIO_CMD_WRITE;
    err = !EXIImm(hioChannel, &cmd, 4, EXI_WRITE, NULL);
    err |= !EXISync(hioChannel);
    err |= !EXIDma(hioChannel, buffer, size, EXI_WRITE, NULL);
    err |= !EXISync(hioChannel);
    err |= !EXIDeselect(hioChannel);
    EXIUnlock(hioChannel);
    return !err;
}

BOOL HIOReadAsync(u32 addr, void *buffer, s32 size, HIOCallback callback) {
    u32 cmd;
    BOOL err;

    if (hioChannel == -1 || __OSGetDIConfig() == 0xFF) {
        return FALSE;
    }
    hioRxCallback = callback;
    if (!EXILock(hioChannel, hioDevice, NULL)) {
        return FALSE;
    }
    if (!EXISelect(hioChannel, hioDevice, EXI_FREQ_16M)) {
        EXIUnlock(hioChannel);
        return FALSE;
    }
    cmd = ((addr << 8) & 0x01FFFC00) | HIO_CMD_READ;
    err = !EXIImm(hioChannel, &cmd, 4, EXI_WRITE, NULL);
    err |= !EXISync(hioChannel);
    err |= !EXIDma(hioChannel, buffer, size, EXI_READ, RxHandler);
    return !err;
}

BOOL HIOWriteAsync(u32 addr, void *buffer, s32 size, HIOCallback callback) {
    u32 cmd;
    BOOL err;

    if (hioChannel == -1 || __OSGetDIConfig() == 0xFF) {
        return FALSE;
    }
    hioTxCallback = callback;
    if (!EXILock(hioChannel, hioDevice, NULL)) {
        return FALSE;
    }
    if (!EXISelect(hioChannel, hioDevice, EXI_FREQ_16M)) {
        EXIUnlock(hioChannel);
        return FALSE;
    }
    cmd = ((addr << 8) & 0x01FFFC00) | HIO_CMD_WRITE;
    err = !EXIImm(hioChannel, &cmd, 4, EXI_WRITE, NULL);
    err |= !EXISync(hioChannel);
    err |= !EXIDma(hioChannel, buffer, size, EXI_WRITE, TxHandler);
    return !err;
}

BOOL HIOReadStatus(u32 *status) {
    u32 cmd;
    BOOL err;

    if (hioChannel == -1 || __OSGetDIConfig() == 0xFF) {
        return FALSE;
    }
    if (!EXILock(hioChannel, hioDevice, NULL)) {
        return FALSE;
    }
    if (!EXISelect(hioChannel, hioDevice, EXI_FREQ_16M)) {
        EXIUnlock(hioChannel);
        return FALSE;
    }
    cmd = HIO_CMD_STATUS;
    err = !EXIImm(hioChannel, &cmd, 2, EXI_WRITE, NULL);
    err |= !EXISync(hioChannel);
    err |= !EXIImm(hioChannel, status, 4, EXI_READ, NULL);
    err |= !EXISync(hioChannel);
    err |= !EXIDeselect(hioChannel);
    EXIUnlock(hioChannel);
    return !err;
}
