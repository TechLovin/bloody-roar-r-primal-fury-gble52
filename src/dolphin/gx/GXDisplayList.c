/* dolphin/gx/GXDisplayList.c: 0x8011D708-0x8011D914. Dolphin SDK; file and function names from the SDK source in doldecomp/melee, whose compiled code matches (docs/library_functions.tsv). */
#include <string.h>
#include <dolphin/os.h>
#include <dolphin/gx.h>

#include <__gx.h>

static struct __GXFifoObj DisplayListFifo;
static struct __GXFifoObj* volatile OldCPUFifo;
static struct __GXData_struct __savedGXdata;

void GXBeginDisplayList(void* list, u32 size)
{
    struct __GXFifoObj* cpuFifo = (struct __GXFifoObj*)GXGetCPUFifo();

    if (gx->dirtyState != 0) {
        __GXSetDirtyState();
    }
    if (gx->dlSaveContext != 0) {
        memcpy(&__savedGXdata, gx, sizeof(__savedGXdata));
    }
    DisplayListFifo.base = (u8*)list;
    DisplayListFifo.top = (u8*)list + size - 4;
    DisplayListFifo.size = size;
    DisplayListFifo.count = 0;
    DisplayListFifo.rdPtr = list;
    DisplayListFifo.wrPtr = list;
    gx->inDispList = 1;
    GXSaveCPUFifo((GXFifoObj*)cpuFifo);
    OldCPUFifo = cpuFifo;
    GXSetCPUFifo((GXFifoObj*)&DisplayListFifo);
}

u32 GXEndDisplayList(void)
{
    u32 overflow;
    BOOL enabled;
    u32 cpEnable;
    u32 reg;

    if (gx->dirtyState != 0) {
        __GXSetDirtyState();
    }
    reg = __piReg[5];
    overflow = GET_REG_FIELD(reg, 1, 26);
    __GXSaveCPUFifoAux(&DisplayListFifo);
    GXSetCPUFifo((GXFifoObj*)OldCPUFifo);
    if (gx->dlSaveContext != 0) {
        enabled = OSDisableInterrupts();
        cpEnable = gx->cpEnable;
        memcpy(gx, &__savedGXdata, sizeof(*gx));
        gx->cpEnable = cpEnable;
        OSRestoreInterrupts(enabled);
    }
    gx->inDispList = 0;
    if (overflow == 0) {
        return DisplayListFifo.count;
    }
    return 0;
}

void GXCallDisplayList(void* list, u32 nbytes)
{
    if (gx->dirtyState != 0) {
        __GXSetDirtyState();
    }
    if (*(u32*)gx == 0) {
        __GXSendFlushPrim();
    }
    GX_WRITE_U8(0x40);
    GX_WRITE_U32(list);
    GX_WRITE_U32(nbytes);
}