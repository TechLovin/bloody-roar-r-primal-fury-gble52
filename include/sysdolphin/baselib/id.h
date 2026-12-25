#ifndef SYSDOLPHIN_BASELIB_ID_H
#define SYSDOLPHIN_BASELIB_ID_H

#include "common.h"

void *HSD_IDGetAllocData(void);
void HSD_IDInitAllocData(void);
void HSD_IDSetup(void);
void HSD_IDRemoveByIDFromTable(int tabi, void *keyp);
void *HSD_IDGetDataFromTable(int tabi, void *keyp, int found_);

#endif
