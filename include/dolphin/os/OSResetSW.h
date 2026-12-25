#ifndef DOLPHIN_OS_OSRESETSW_H
#define DOLPHIN_OS_OSRESETSW_H

#include <dolphin/types.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef void (*OSResetCallback)(void);

BOOL OSGetResetButtonState(void);
BOOL OSGetResetSwitchState(void);

#ifdef __cplusplus
}
#endif

#endif /* DOLPHIN_OS_OSRESETSW_H */
