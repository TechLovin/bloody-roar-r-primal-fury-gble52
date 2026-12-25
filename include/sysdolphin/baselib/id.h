#ifndef SYSDOLPHIN_BASELIB_ID_H
#define SYSDOLPHIN_BASELIB_ID_H

#include "common.h"

typedef struct N155 { struct N155 *next; unsigned key; int val; } N155;

void *HSD_IDGetAllocData(void);
void HSD_IDInitAllocData(void);
void HSD_IDSetup(void);
void HSD_IDInsertToTable(N155 **tab, unsigned key, int val);
void HSD_IDRemoveByIDFromTable(int tabi, void *keyp);
void *HSD_IDGetDataFromTable(int tabi, void *keyp, int found_);

#endif
