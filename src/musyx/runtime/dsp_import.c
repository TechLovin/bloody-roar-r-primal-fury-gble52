/* musyx/runtime/dsp_import.c: the microcode of the DSP mixer. It is binary data, so it is not in
   the source: config.yml has it taken from the DOL into build/GBLE52/include/assets. */
#include "musyx/platform.h"
#include "musyx/dsp_import.h"

char dspSlave[0x19E0] ATTRIBUTE_ALIGN(32) = {
#include "assets/dspSlave.inc"
};
u16 dspSlaveLength = sizeof(dspSlave);
