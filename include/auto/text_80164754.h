#ifndef AUTO_TEXT_80164754_H
#define AUTO_TEXT_80164754_H

#include "common.h"
#include "auto/text_80163B40.h"

/* Fills in the bars and texts of a graph and returns the first of them. */
typedef StatNode *(*PerfGraphFunc)(); /* called with its PerfGraph; perfGetGraph takes no argument */

/* An entry of the list of graphs, sorted by order. */
typedef struct PerfGraph {
    /* 0x0 */ PerfGraphFunc func;
    /* 0x4 */ s32 order;
} PerfGraph;

void perfGraphAddSorted(PerfGraphFunc func, s32 order);
void perfGraphAdd(PerfGraphFunc func);
void perfGraphRemove(PerfGraphFunc func);
void perfGraphDraw(void);

#endif
