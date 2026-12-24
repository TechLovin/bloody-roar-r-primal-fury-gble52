#ifndef _FLOAT_H
#define _FLOAT_H

#include <math.h>

/* math.h defines a different FLT_EPSILON for the game. */
#undef FLT_EPSILON
#define FLT_EPSILON 1.1920928955078125e-07f
#define FLT_MAX 3.40282346638528860e+38f
#define FLT_MIN 1.17549435e-38f

#endif
