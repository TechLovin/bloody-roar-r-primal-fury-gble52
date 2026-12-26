#ifndef MSL_FLOAT_TABLES_H
#define MSL_FLOAT_TABLES_H

/* Tables of the float functions (MSL/float_tables.c). */

struct PowTables {
    float log2[129]; /* log2(1 + i / 128) - 0.375 */
    float exp2[9];   /* 2^x - 1 = exp2[0] * x + exp2[1] * x^2 + ... */
    float exp[8];    /* e^x - 1 = exp[0] * x + exp[1] * x^2 + ... */
};

extern const float lnTable[129];
extern const float expTable[178];
extern const float recipTable[129];
extern const float __sincos_on_quadrant[8];
extern const float __sincos_poly[10];
extern const struct PowTables powTables;

#endif
