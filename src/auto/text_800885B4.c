/* 0x800885B4-0x8008B190. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80007778.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000C85C.h"
#include "auto/text_8000DDBC.h"
#include "auto/text_80017E34.h"
#include "auto/text_80022F58.h"
#include "auto/text_800885B4.h"
#include "auto/text_8008DFB4.h"
#include "game/d_put.h"
#include "game/mc_main.h"
#include "string.h"

static char lbl_801876AC[22] = "fpack/chr/yug1000.fpk";
static char lbl_801876C4[19] = "fpack/game0003.fpk";
static char lbl_801876D8[2776] = {
    103, 97, 109, 101, 47, 48, 49, 54, 48, 46, 116, 120, 103, 0, 0, 0, -126, 102, -126, 96, -126,
    109, -126, 100, -126, 114, -126, 103, -126, 96, -126, -59, -125, 118, -125, -116, -125, 67,
    -126, -59, -126, -85, -126, -23, -126, -26, -126, -92, -126, -55, -126, -56, -126, -24, -126,
    -36, -126, -75, -126, -67, -127, 66, 10, 0, 89, 111, 117, 39, 118, 101, 32, 117, 110, 108, 111,
    99, 107, 101, 100, 32, 71, 65, 78, 69, 83, 72, 65, 32, 97, 110, 100, 10, 116, 104, 101, 32, 73,
    78, 68, 73, 65, 78, 32, 80, 65, 76, 65, 67, 69, 32, 115, 116, 97, 103, 101, 33, 10, 0, 0, 0,
    -126, 98, -126, 113, -126, 110, -126, 109, -126, 110, -126, 114, -126, -59, -125, 118, -125,
    -116, -125, 67, -126, -59, -126, -85, -126, -23, -126, -26, -126, -92, -126, -55, -126, -56,
    -126, -24, -126, -36, -126, -75, -126, -67, -127, 66, 10, 0, 0, 0, 89, 111, 117, 39, 118, 101,
    32, 117, 110, 108, 111, 99, 107, 101, 100, 32, 67, 82, 79, 78, 79, 83, 32, 97, 110, 100, 10,
    116, 104, 101, 32, 69, 86, 73, 76, 32, 76, 65, 66, 79, 82, 65, 84, 79, 82, 89, 32, 115, 116,
    97, 103, 101, 33, 10, 0, 0, -126, 106, -126, 110, -126, 103, -126, 113, -126, 120, -126, 116,
    -126, -59, -125, 118, -125, -116, -125, 67, -126, -59, -126, -85, -126, -23, -126, -26, -126,
    -92, -126, -55, -126, -56, -126, -24, -126, -36, -126, -75, -126, -67, -127, 66, 10, 0, 0, 0,
    89, 111, 117, 39, 118, 101, 32, 117, 110, 108, 111, 99, 107, 101, 100, 32, 75, 79, 72, 82, 89,
    85, 33, 10, 0, 0, 0, 0, -126, 116, -126, 113, -126, 96, -126, 109, -126, 116, -126, 114, -126,
    -59, -125, 118, -125, -116, -125, 67, -126, -59, -126, -85, -126, -23, -126, -26, -126, -92,
    -126, -55, -126, -56, -126, -24, -126, -36, -126, -75, -126, -67, -127, 66, 10, 0, 0, 0, 89,
    111, 117, 39, 118, 101, 32, 117, 110, 108, 111, 99, 107, 101, 100, 32, 85, 82, 65, 78, 85, 83,
    32, 97, 110, 100, 10, 116, 104, 101, 32, 67, 72, 65, 79, 83, 32, 76, 65, 66, 79, 82, 65, 84,
    79, 82, 89, 32, 115, 116, 97, 103, 101, 33, 10, 0, -126, 101, -126, 96, -126, 109, -126, 102,
    -126, -59, -125, 118, -125, -116, -125, 67, -126, -59, -126, -85, -126, -23, -126, -26, -126,
    -92, -126, -55, -126, -56, -126, -24, -126, -36, -126, -75, -126, -67, -127, 66, 10, -126, 120,
    -126, 116, -126, 102, -126, 110, -126, -52, -125, 82, -125, 88, -125, 96, -125, -123, -127, 91,
    -125, -128, -125, 96, -125, 70, -125, -109, -125, 87, -126, -59, -116, -69, -126, -22, -126,
    -36, -126, -73, -127, 66, 0, -126, 108, -126, 110, -126, 117, -126, 104, -126, 100, -127, 64,
    -126, 111, -126, 107, -126, 96, -126, 120, -126, 100, -126, 113, -125, -127, -125, 106, -125,
    -123, -127, 91, -126, -86, -113, 111, -116, -69, -126, -75, -126, -36, -126, -75, -126, -67,
    -127, 66, 10, 0, 0, 0, 89, 111, 117, 39, 118, 101, 32, 117, 110, 108, 111, 99, 107, 101, 100,
    32, 116, 104, 101, 32, 77, 79, 86, 73, 69, 32, 80, 76, 65, 89, 69, 82, 33, 10, 0, 0, -126, 118,
    -126, 96, -126, 115, -126, 98, -126, 103, -125, -127, -125, 106, -125, -123, -127, 91, -126,
    -86, -113, 111, -116, -69, -126, -75, -126, -36, -126, -75, -126, -67, -127, 66, 10, 0, 89,
    111, 117, 39, 118, 101, 32, 117, 110, 108, 111, 99, 107, 101, 100, 32, 67, 79, 77, 32, 66, 65,
    84, 84, 76, 69, 32, 109, 111, 100, 101, 33, 10, 0, 0, 0, -126, 100, -126, 119, -126, 115, -126,
    113, -126, 96, 32, -126, 110, -126, 111, -126, 115, -126, 104, -126, 110, -126, 109, -126, 114,
    -126, -86, -113, 111, -116, -69, -126, -75, -126, -36, -126, -75, -126, -67, -127, 66, 10,
    -126, -69, -126, -52, -110, -122, -126, -55, -126, 106, -126, 104, -126, 99, -126, 114, 32,
    -126, 108, -126, 110, -126, 99, -126, 100, -125, -127, -125, 106, -125, -123, -127, 91, -126,
    -86, -113, 111, -116, -69, -126, -75, -126, -36, -126, -75, -126, -67, -127, 66, 10, 0, 0, 0,
    0, 89, 111, 117, 39, 118, 101, 32, 117, 110, 108, 111, 99, 107, 101, 100, 32, 97, 32, 67, 72,
    69, 65, 84, 33, 10, 80, 108, 97, 121, 32, 97, 115, 32, 97, 32, 107, 105, 100, 32, 105, 110, 32,
    75, 73, 68, 83, 32, 77, 79, 68, 69, 33, 10, 0, 0, 0, -126, 100, -126, 119, -126, 115, -126,
    113, -126, 96, 32, -126, 110, -126, 111, -126, 115, -126, 104, -126, 110, -126, 109, -126, 114,
    -126, -52, -110, -122, -126, -59, -127, 65, 10, -126, 97, -126, 104, -126, 102, 32, -126, 103,
    -126, 100, -126, 96, -126, 99, -126, -86, -111, 73, -126, -41, -126, -23, -126, -26, -126, -92,
    -126, -55, -126, -56, -126, -24, -126, -36, -126, -75, -126, -67, -127, 66, 10, 0, 0, 0, 0, 89,
    111, 117, 39, 118, 101, 32, 117, 110, 108, 111, 99, 107, 101, 100, 32, 97, 32, 67, 72, 69, 65,
    84, 33, 10, 71, 101, 116, 32, 97, 32, 98, 105, 103, 32, 104, 101, 97, 100, 32, 105, 110, 32,
    75, 73, 68, 83, 32, 77, 79, 68, 69, 33, 10, 0, 0, -126, 100, -126, 119, -126, 115, -126, 113,
    -126, 96, 32, -126, 110, -126, 111, -126, 115, -126, 104, -126, 110, -126, 109, -126, 114,
    -126, -52, -110, -122, -126, -59, -127, 65, 10, -126, 97, -126, 104, -126, 102, 32, -126, 96,
    -126, 113, -126, 108, -126, -86, -111, 73, -126, -41, -126, -23, -126, -26, -126, -92, -126,
    -55, -126, -56, -126, -24, -126, -36, -126, -75, -126, -67, -127, 66, 10, 0, 0, 89, 111, 117,
    39, 118, 101, 32, 117, 110, 108, 111, 99, 107, 101, 100, 32, 97, 32, 67, 72, 69, 65, 84, 33,
    10, 71, 101, 116, 32, 115, 117, 112, 101, 114, 32, 98, 117, 102, 102, 32, 105, 110, 32, 75, 73,
    68, 83, 32, 77, 79, 68, 69, 33, 10, 0, 0, -126, 100, -126, 119, -126, 115, -126, 113, -126, 96,
    32, -126, 110, -126, 111, -126, 115, -126, 104, -126, 110, -126, 109, -126, 114, -126, -52,
    -110, -122, -126, -59, -127, 65, 10, -126, 98, -126, 103, -126, 96, -126, 109, -126, 102, -126,
    100, 32, -126, 118, -126, 96, -126, 107, -126, 107, -126, 114, -125, -127, -125, 106, -125,
    -123, -127, 91, -126, -86, -113, 111, -116, -69, -126, -75, -126, -36, -126, -75, -126, -67,
    -127, 66, 10, 0, 0, 89, 111, 117, 39, 118, 101, 32, 117, 110, 108, 111, 99, 107, 101, 100, 32,
    97, 32, 67, 72, 69, 65, 84, 33, 10, 69, 108, 105, 109, 105, 110, 97, 116, 101, 32, 97, 108,
    108, 32, 119, 97, 108, 108, 115, 32, 111, 110, 32, 116, 104, 101, 32, 67, 72, 69, 65, 84, 83,
    32, 109, 101, 110, 117, 33, 10, 0, 0, 0, -126, 100, -126, 119, -126, 115, -126, 113, -126, 96,
    32, -126, 110, -126, 111, -126, 115, -126, 104, -126, 110, -126, 109, -126, 114, -126, -52,
    -110, -122, -126, -59, -127, 65, 10, -126, 108, -126, 104, -126, 109, 32, -126, 118, -126, 96,
    -126, 107, -126, 107, -126, 114, -126, -86, -111, 73, -126, -41, -126, -23, -126, -26, -126,
    -92, -126, -55, -126, -56, -126, -24, -126, -36, -126, -75, -126, -67, -127, 66, 10, 0, 0, 89,
    111, 117, 39, 118, 101, 32, 117, 110, 108, 111, 99, 107, 101, 100, 32, 97, 32, 67, 72, 69, 65,
    84, 33, 10, 87, 101, 97, 107, 101, 110, 32, 97, 108, 108, 32, 119, 97, 108, 108, 115, 32, 111,
    110, 32, 116, 104, 101, 32, 67, 72, 69, 65, 84, 83, 32, 109, 101, 110, 117, 33, 0, 0, 0, -126,
    100, -126, 119, -126, 115, -126, 113, -126, 96, 32, -126, 110, -126, 111, -126, 115, -126, 104,
    -126, 110, -126, 109, -126, 114, -126, -52, -110, -122, -126, -59, -127, 65, 10, -126, 101,
    -126, 104, -126, 109, -126, 96, -126, 107, 32, -126, 118, -126, 96, -126, 107, -126, 107, -126,
    114, -126, -86, -111, 73, -126, -41, -126, -23, -126, -26, -126, -92, -126, -55, -126, -56,
    -126, -24, -126, -36, -126, -75, -126, -67, -127, 66, 10, 0, 0, 89, 111, 117, 39, 118, 101, 32,
    117, 110, 108, 111, 99, 107, 101, 100, 32, 97, 32, 67, 72, 69, 65, 84, 33, 10, 66, 114, 101,
    97, 107, 32, 119, 97, 108, 108, 115, 32, 111, 110, 108, 121, 32, 105, 110, 32, 116, 104, 101,
    32, 70, 73, 78, 65, 76, 32, 82, 79, 85, 78, 68, 33, 10, 0, 0, -126, 100, -126, 119, -126, 115,
    -126, 113, -126, 96, 32, -126, 110, -126, 111, -126, 115, -126, 104, -126, 110, -126, 109,
    -126, 114, -126, -52, -110, -122, -126, -59, -127, 65, 10, -126, 98, -126, 103, -126, 96, -126,
    109, -126, 102, -126, 100, 32, -126, 102, -126, 96, -126, 108, -126, 100, 32, -126, 114, -126,
    111, -126, 100, -126, 100, -126, 99, -125, -127, -125, 106, -125, -123, -127, 91, -126, -86,
    -113, 111, -116, -69, -126, -75, -126, -36, -126, -75, -126, -67, -127, 66, 10, 0, 89, 111,
    117, 39, 118, 101, 32, 117, 110, 108, 111, 99, 107, 101, 100, 32, 97, 32, 67, 72, 69, 65, 84,
    33, 10, 83, 108, 111, 119, 32, 100, 111, 119, 110, 32, 116, 104, 101, 32, 97, 99, 116, 105,
    111, 110, 32, 111, 110, 32, 116, 104, 101, 32, 67, 72, 69, 65, 84, 83, 32, 109, 101, 110, 117,
    33, 10, 0, 0, -126, 100, -126, 119, -126, 115, -126, 113, -126, 96, 32, -126, 110, -126, 111,
    -126, 115, -126, 104, -126, 110, -126, 109, -126, 114, -126, -52, -110, -122, -126, -59, -127,
    65, 10, -126, 103, -126, 104, -126, 102, -126, 103, 32, -126, 114, -126, 111, -126, 100, -126,
    100, -126, 99, -126, -86, -111, 73, -126, -41, -126, -23, -126, -26, -126, -92, -126, -55,
    -126, -56, -126, -24, -126, -36, -126, -75, -126, -67, -127, 66, 10, 0, 0, 0, 0, 89, 111, 117,
    39, 118, 101, 32, 117, 110, 108, 111, 99, 107, 101, 100, 32, 97, 32, 67, 72, 69, 65, 84, 33,
    10, 83, 112, 101, 101, 100, 32, 116, 104, 105, 110, 103, 115, 32, 117, 112, 32, 111, 110, 32,
    116, 104, 101, 32, 67, 72, 69, 65, 84, 83, 32, 109, 101, 110, 117, 33, 10, 0, 0, 0, -126, 100,
    -126, 119, -126, 115, -126, 113, -126, 96, 32, -126, 110, -126, 111, -126, 115, -126, 104,
    -126, 110, -126, 109, -126, 114, -126, -52, -110, -122, -126, -59, -127, 65, 10, -126, 109,
    -126, 110, 32, -126, 102, -126, 116, -126, 113, -126, 96, -126, 99, -125, -127, -125, 106,
    -125, -123, -127, 91, -126, -86, -113, 111, -116, -69, -126, -75, -126, -36, -126, -75, -126,
    -67, -127, 66, 10, 0, 0, 89, 111, 117, 39, 118, 101, 32, 117, 110, 108, 111, 99, 107, 101, 100,
    32, 97, 32, 67, 72, 69, 65, 84, 33, 10, 66, 101, 116, 116, 101, 114, 32, 112, 108, 97, 121, 32,
    102, 97, 115, 116, 32, 105, 110, 32, 78, 79, 32, 66, 76, 79, 67, 75, 73, 78, 71, 32, 77, 79,
    68, 69, 33, 10, 0, -126, 100, -126, 119, -126, 115, -126, 113, -126, 96, 32, -126, 110, -126,
    111, -126, 115, -126, 104, -126, 110, -126, 109, -126, 114, -126, -52, -110, -122, -126, -59,
    -127, 65, 10, -126, 108, -126, 96, -126, 119, 32, -126, 99, -126, 100, -126, 101, -126, 101,
    -126, 104, -126, 98, -126, 116, -126, 107, -126, 115, -126, 120, -125, -127, -125, 106, -125,
    -123, -127, 91, -126, -86, -113, 111, -116, -69, -126, -75, -126, -36, -126, -75, -126, -67,
    -127, 66, 10, 0, 0, 89, 111, 117, 39, 118, 101, 32, 117, 110, 108, 111, 99, 107, 101, 100, 32,
    97, 32, 67, 72, 69, 65, 84, 33, 10, 65, 114, 101, 32, 121, 111, 117, 32, 114, 101, 97, 100,
    121, 32, 116, 111, 32, 112, 108, 97, 121, 32, 97, 116, 32, 77, 65, 88, 32, 68, 73, 70, 70, 73,
    67, 85, 76, 84, 89, 33, 10, 0, 0, -126, 100, -126, 119, -126, 115, -126, 113, -126, 96, 32,
    -126, 110, -126, 111, -126, 115, -126, 104, -126, 110, -126, 109, -126, 114, -126, -52, -110,
    -122, -126, -59, -127, 65, 10, -126, 106, -126, 109, -126, 110, -126, 98, -126, 106, -126, 99,
    -126, 110, -126, 118, -126, 109, 32, -126, 96, -126, 115, -126, 115, -126, 96, -126, 98, -126,
    106, -125, -127, -125, 106, -125, -123, -127, 91, -126, -86, -113, 111, -116, -69, -126, -75,
    -126, -36, -126, -75, -126, -67, -127, 66, 10, 0, 0, 89, 111, 117, 39, 118, 101, 32, 117, 110,
    108, 111, 99, 107, 101, 100, 32, 97, 32, 67, 72, 69, 65, 84, 33, 10, 79, 110, 101, 32, 104,
    105, 116, 32, 119, 105, 108, 108, 32, 107, 110, 111, 99, 107, 32, 121, 111, 117, 32, 100, 111,
    119, 110, 10, 105, 110, 32, 75, 78, 79, 67, 75, 32, 68, 79, 87, 78, 32, 66, 65, 84, 84, 76, 69,
    32, 77, 79, 68, 69, 33, 10, 0, 0, 0, 0, -126, 100, -126, 119, -126, 115, -126, 113, -126, 96,
    32, -126, 110, -126, 111, -126, 115, -126, 104, -126, 110, -126, 109, -126, 114, -126, -52,
    -110, -122, -126, -59, -127, 65, 10, -126, 110, -126, 109, -126, 100, 32, -126, 101, -126, 110,
    -126, 113, -126, 108, 32, -126, 110, -126, 109, -126, 107, -126, 120, -125, -127, -125, 106,
    -125, -123, -127, 91, -126, -86, -113, 111, -116, -69, -126, -75, -126, -36, -126, -75, -126,
    -67, -127, 66, 10, 0, 89, 111, 117, 39, 118, 101, 32, 117, 110, 108, 111, 99, 107, 101, 100,
    32, 97, 32, 67, 72, 69, 65, 84, 33, 10, 66, 101, 32, 104, 117, 109, 97, 110, 101, 44, 32, 112,
    108, 97, 121, 32, 97, 115, 32, 97, 32, 72, 85, 77, 65, 78, 32, 79, 78, 76, 89, 33, 10, 0, 0,
    -126, 100, -126, 119, -126, 115, -126, 113, -126, 96, 32, -126, 110, -126, 111, -126, 115,
    -126, 104, -126, 110, -126, 109, -126, 114, -126, -52, -110, -122, -126, -59, -127, 65, 10,
    -126, 97, -126, 100, -126, 96, -126, 114, -126, 115, 32, -126, 110, -126, 109, -126, 107, -126,
    120, -126, -86, -111, 73, -126, -41, -126, -23, -126, -26, -126, -92, -126, -55, -126, -56,
    -126, -24, -126, -36, -126, -75, -126, -67, -127, 66, 10, 0, 0, 0, 0, 89, 111, 117, 39, 118,
    101, 32, 117, 110, 108, 111, 99, 107, 101, 100, 32, 97, 32, 67, 72, 69, 65, 84, 33, 10, 70,
    105, 103, 104, 116, 32, 108, 105, 107, 101, 32, 97, 32, 66, 69, 65, 83, 84, 32, 79, 78, 76, 89,
    33, 10, 0, 0, -126, 100, -126, 119, -126, 115, -126, 113, -126, 96, 32, -126, 110, -126, 111,
    -126, 115, -126, 104, -126, 110, -126, 109, -126, 114, -126, -52, -110, -122, -126, -59, -127,
    65, 10, -126, 103, -126, 120, -126, 111, -126, 100, -126, 113, 32, -126, 110, -126, 109, -126,
    107, -126, 120, -126, -86, -111, 73, -126, -41, -126, -23, -126, -26, -126, -92, -126, -55,
    -126, -56, -126, -24, -126, -36, -126, -75, -126, -67, -127, 66, 10, 0, 0, 0, 0, 89, 111, 117,
    39, 118, 101, 32, 117, 110, 108, 111, 99, 107, 101, 100, 32, 97, 32, 67, 72, 69, 65, 84, 33,
    10, 76, 101, 116, 32, 105, 116, 32, 97, 108, 108, 32, 108, 111, 111, 115, 101, 32, 97, 110,
    100, 32, 102, 105, 103, 104, 116, 32, 72, 89, 80, 69, 82, 32, 79, 78, 76, 89, 33, 10, 0, 0, 0,
    0, -126, 96, -125, 123, -125, 94, -125, -109, -126, -16, -119, -97, -126, -75, -126, -60, -126,
    -83, -126, -66, -126, -77, -126, -94, -127, 66, 10, 0, 80, 114, 101, 115, 115, 32, 116, 104,
    101, 32, 65, 32, 66, 117, 116, 116, 111, 110, 46, 10, 0, 0, 0, 0,
};

static inline void cp8003F018(u32 n, void *src, void *dst) {
    memcpy(dst, src, n);
}

#define memcpy(d, s, n) cp8003F018(n, s, d)

#undef memcpy

s32 sndTestCreate(void) {
    s32 *p = taskCreate(5, sndTestTask, 0x10);
    *p = 0;
    return 0;
}

s32 sndTestTask(s32 *arg0, u32 arg1) {
    if (arg1 != 0) {
        return 0;
    }
    switch (arg0[0]) {
    case 0:
        arg0[2] = 0;
        arg0[1] = 0;
        arg0[3] = 0;
        arg0[0] = 1;
        break;
    case 1:
        arg0[3] = packLoad(lbl_801876AC, 0);
        if (arg0[3] >= 0) {
            arg0[1] = sndBankLoad(0x11, 2, 0);
            arg0[2] = arg0[2] + 1;
            packClose(arg0[3]);
            arg0[0] = 2;
        }
        break;
    case 2:
        if (padAll.pressed & 0x100) {
            sndRequest(0x300, 0x225, 0x7F00, 0);
        } else if (padAll.pressed & 0x200) {
            arg0[0] = 0xF0;
        }
        break;
    case 0xF0:
        while (arg0[2] != 0) {
            sndBankUnload();
            arg0[2] = arg0[2] - 1;
        }
        arg0[0] = 0xF1;
        break;
    case 0xF1:
        arg0[0] = -1;
        taskDelete(arg0);
        break;
    }
    return 0;
}

s32 messageTestCreate(s32 arg0) {
    s32 t;
    s32 *p;

    switch (arg0) {
    case 0:
        p = taskCreate(5, messageTestUnlockTask, 0x10);
        aramFileSetCacheFlags(0x2000);
        t = packOpen(lbl_801876C4, 0);
        texIdSet(txgLoad((s32)lbl_801876D8, 0x800), 0x69);
        packClose(t);
        aramFileSetCacheFlags(0);
        break;
    case 1:
        p = taskCreate(5, messageTestCardTask, 0x10);
        break;
    }
    p[0] = 0;
    p[1] = arg0;
    return 0;
}

extern u8 lbl_80187508[];
s32 messageTestUnlockTask(s32 *arg0, u32 arg1) {
    u8 *base = lbl_80187508;
    u8 *str = NULL;
    if (arg1 != 0) {
        arg0[0] = 0xF0;
    }
    switch (arg0[0]) {
    case 0:
        arg0[2] = 0;
        arg0[0] = 1;
        break;
    case 1:
        if (padAll.pressed & 0x100) {
            arg0[2] = arg0[2] >= 0x28 ? 0 : arg0[2] + 1;
        }
        if (padAll.pressed & 0x200) {
            arg0[2] = arg0[2] <= 0 ? 0x28 : arg0[2] - 1;
        }
        switch ((u32)arg0[2]) {
        case 0: arg0[3] = 0; str = base + 0x1e0; break;
        case 1: arg0[3] = 1; str = base + 0x210; break;
        case 2: arg0[3] = 0; str = base + 0x248; break;
        case 3: arg0[3] = 1; str = base + 0x278; break;
        case 4: arg0[3] = 0; str = base + 0x2b0; break;
        case 5: arg0[3] = 1; str = base + 0x2e0; break;
        case 6: arg0[3] = 0; str = base + 0x2fc; break;
        case 7: arg0[3] = 1; str = base + 0x32c; break;
        case 8: arg0[3] = 0; str = base + 0x364; break;
        case 9: arg0[3] = 0; str = base + 0x3b8; break;
        case 10: arg0[3] = 1; str = base + 0x3ec; break;
        case 11: arg0[3] = 0; str = base + 0x410; break;
        case 12: arg0[3] = 1; str = base + 0x434; break;
        case 13: arg0[3] = 0; str = base + 0x458; break;
        case 14: arg0[3] = 1; str = base + 0x4b8; break;
        case 15: arg0[3] = 0; str = base + 0x4f0; break;
        case 16: arg0[3] = 1; str = base + 0x540; break;
        case 17: arg0[3] = 0; str = base + 0x578; break;
        case 18: arg0[3] = 1; str = base + 0x5c4; break;
        case 19: arg0[3] = 0; str = base + 0x5fc; break;
        case 20: arg0[3] = 1; str = base + 0x650; break;
        case 21: arg0[3] = 0; str = base + 0x694; break;
        case 22: arg0[3] = 1; str = base + 0x6e4; break;
        case 23: arg0[3] = 0; str = base + 0x724; break;
        case 24: arg0[3] = 1; str = base + 0x778; break;
        case 25: arg0[3] = 0; str = base + 0x7b8; break;
        case 26: arg0[3] = 1; str = base + 0x814; break;
        case 27: arg0[3] = 0; str = base + 0x858; break;
        case 28: arg0[3] = 1; str = base + 0x8ac; break;
        case 29: arg0[3] = 0; str = base + 0x8ec; break;
        case 30: arg0[3] = 1; str = base + 0x938; break;
        case 31: arg0[3] = 0; str = base + 0x978; break;
        case 32: arg0[3] = 1; str = base + 0x9d0; break;
        case 33: arg0[3] = 0; str = base + 0xa14; break;
        case 34: arg0[3] = 1; str = base + 0xa70; break;
        case 35: arg0[3] = 0; str = base + 0xac4; break;
        case 36: arg0[3] = 1; str = base + 0xb18; break;
        case 37: arg0[3] = 0; str = base + 0xb54; break;
        case 38: arg0[3] = 1; str = base + 0xba8; break;
        case 39: arg0[3] = 0; str = base + 0xbdc; break;
        case 40: arg0[3] = 1; str = base + 0xc30; break;
        }
        textPutColor(-1);
        textPutFlagsOr(0x13);
        textPutSize(0x18, 0x18);
        textPutPos(0x10, 0x96);
        if (str != NULL) {
            textPutString((const char *) str);
        }
        if (arg0[3] == 0) {
            textPutSize(0x18, 0x18);
            textPutPos(0x10, 0x12C);
            textPutString((const char *) (base + 0xc74));
            textPutFlagsAnd(-4);
            textPutFlagsAnd(-0x31);
        } else {
            textPutSize(0x18, 0x18);
            textPutPos(0x10, 0x12C);
            textPutString((const char *) (base + 0xc90));
            textPutFlagsAnd(-4);
            textPutFlagsAnd(-0x31);
        }
        spriteBeginCentered(0x69, 4);
        spriteCurSetTex(0, 0, 0);
        spriteCurSetPos(0x140, 0xF0);
        spriteCurSetColor(0x841F00FF);
        spriteCurSetSize(0x280, 0x1E0);
        spriteCurClear();
        break;
    case 0xF0:
        arg0[0] = 0xF1;
        break;
    case 0xF1:
        arg0[0] = -1;
        taskDelete(arg0);
        break;
    }
    return 0;
}

s32 messageTestCardTask(s32 *arg0, u32 arg1) {
    s32 saved;
    s32 pad[2];
    if (arg1 != 0) {
        *arg0 = 0xF0;
    }
    switch (*arg0) {
    case 0:
        arg0[2] = 0;
        *arg0 = 1;
        break;
    case 1:
        if (padAll.pressed & 0x100) {
            arg0[2] = (arg0[2] >= 0x7D) ? 0 : arg0[2] + 1;
        }
        if (padAll.pressed & 0x200) {
            arg0[2] = (arg0[2] <= 0) ? 0x7D : arg0[2] - 1;
        }
        if ((arg0[2] & 1) == 0) {
            saved = sysWork.language;
            sysWork.language = 0;
        } else {
            saved = sysWork.language;
            sysWork.language = 1;
        }
        switch ((u32)arg0[2]) {
        case 0x0: case 0x1: mcDrawMessage(0, 0, 8); break;
        case 0x2: case 0x3: mcDrawMessage(0, 1, 8); break;
        case 0x4: case 0x5: mcDrawMessage(0, 2, 8); break;
        case 0x6: case 0x7: mcDrawMessage(0, 3, 8); break;
        case 0x8: case 0x9: mcDrawMessage(0, 4, 8); break;
        case 0xC: case 0xD: mcDrawMessage(0, 6, 8); break;
        case 0xE: case 0xF: mcDrawMessage(0, 7, 8); break;
        case 0x10: case 0x11: mcDrawMessage(0, 0xE, 8); break;
        case 0x12: case 0x13: mcDrawMessage(0, 0xF, 8); break;
        case 0x14: case 0x15: mcDrawMessage(0, 0x10, 8); break;
        case 0x16: case 0x17: mcDrawMessage(0, 0x11, 8); break;
        case 0x18: case 0x19: mcDrawMessage(0, 0x12, 8); break;
        case 0x1A: case 0x1B: mcDrawMessage(0, 0x13, 8); break;
        case 0x1C: case 0x1D: mcDrawMessage(0, 0x14, 8); break;
        case 0x1E: case 0x1F: mcDrawMessage(0, 0x15, 8); break;
        case 0x20: case 0x21: mcDrawMessage(0, 0x16, 8); break;
        case 0x22: case 0x23: mcDrawMessage(0, 0x17, 8); break;
        case 0x24: case 0x25: mcDrawMessage(0, 0x18, 8); break;
        case 0x26: case 0x27: mcDrawMessage(0, 0x19, 8); break;
        case 0x28: case 0x29: mcDrawMessage(0, 0x1A, 8); break;
        case 0x2A: case 0x2B: mcDrawMessage(0, 0x1B, 8); break;
        case 0x2C: case 0x2D: mcDrawMessage(0, 0x1C, 8); break;
        case 0x2E: case 0x2F: mcDrawMessage(0, 0x1D, 8); break;
        case 0x30: case 0x31: mcDrawMessage(0, 0x1E, 8); break;
        case 0x32: case 0x33: mcDrawMessage(0, 0x1F, 8); break;
        case 0x34: case 0x35: mcDrawMessage(0, 0x20, 8); break;
        case 0x36: case 0x37: mcDrawMessage(0, 0x21, 8); break;
        case 0x38: case 0x39: mcDrawMessage(0, 0x22, 8); break;
        case 0x3A: case 0x3B: mcDrawMessage(0, 0x23, 8); break;
        case 0x3C: case 0x3D: mcDrawMessage(0, 0x24, 8); break;
        case 0x3E: case 0x3F: mcDrawMessage(0, 0x25, 8); break;
        case 0x40: case 0x41: mcDrawMessage(0, 0x26, 8); break;
        case 0x42: case 0x43: mcDrawMessage(0, 0x27, 8); break;
        case 0x44: case 0x45: mcDrawMessage(0, 0x28, 8); break;
        case 0x46: case 0x47: mcDrawMessage(0, 0x29, 8); break;
        case 0x48: case 0x49: mcDrawMessage(0, 0x2A, 8); break;
        case 0x4A: case 0x4B: mcDrawMessage(0, 0x2B, 8); break;
        case 0x4C: case 0x4D: mcDrawMessage(0, 0x2C, 8); break;
        case 0x4E: case 0x4F: mcDrawMessage(0, 0x2D, 8); break;
        case 0x50: case 0x51: mcDrawMessage(0, 0x2F, 8); break;
        case 0x52: case 0x53: mcDrawMessage(0, 0x30, 8); break;
        case 0x54: case 0x55: mcDrawMessage(0, 0x31, 8); break;
        case 0x56: case 0x57: mcDrawMessage(0, 0x32, 8); break;
        case 0x58: case 0x59: mcDrawMessage(0, 0x33, 8); break;
        case 0x5A: case 0x5B: mcDrawMessage(0, 0x34, 8); break;
        case 0x5C: case 0x5D: mcDrawMessage(0, 0x36, 8); break;
        case 0x5E: case 0x5F: mcDrawMessage(0, 0x38, 8); break;
        case 0x60: case 0x61: mcDrawMessage(0, 0x39, 8); break;
        case 0x62: case 0x63: mcDrawMessage(0, 0x3A, 8); break;
        case 0x64: case 0x65: mcDrawMessage(0, 0x3B, 8); break;
        case 0x66: case 0x67: mcDrawMessage(0, 0x3C, 8); break;
        case 0x68: case 0x69: mcDrawMessage(0, 0x3D, 8); break;
        case 0x6A: case 0x6B: mcDrawMessage(0, 0x3E, 8); break;
        case 0x6C: case 0x6D: mcDrawMessage(0, 0x3F, 8); break;
        case 0x6E: case 0x6F: mcDrawMessage(0, 0x40, 8); break;
        case 0x70: case 0x71: mcDrawMessage(0, 0x41, 8); break;
        case 0x72: case 0x73: mcDrawMessage(0, 0x42, 8); break;
        case 0x74: case 0x75: mcDrawMessage(0, 0x43, 8); break;
        case 0x76: case 0x77: mcDrawMessage(0, 0x44, 8); break;
        case 0x78: case 0x79: mcDrawMessage(0, 0x45, 8); break;
        case 0x7A: case 0x7B: mcDrawMessage(0, 0x46, 8); break;
        case 0x7C: case 0x7D: mcDrawMessage(0, 0x48, 8); break;
        }
        sysWork.language = saved;
        break;
    case 0xF0:
        *arg0 = 0xF1;
        break;
    case 0xF1:
        *arg0 = -1;
        taskDelete();
        break;
    }
    return 0;
}

Obj2d *obj2dCreate(s32 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    Obj2d *d;
    f32 *sf = (f32 *)arg0;
    if (arg3 == 0) {
        d = (Obj2d *) taskCreate(0x14, obj2dTask, sizeof(Obj2d));
    } else {
        d = (Obj2d *) taskCreateFirst(0x14, obj2dTask, sizeof(Obj2d));
    }
    if (d != NULL) {
        memset(d, 0, sizeof(Obj2d));
        d->script = (Script *) arg1;
        d->flags = arg0[0] | arg0[1];
        d->handle = (s32 *) arg2;
        switch (d->flags & 0x7F) {
        case 1:
        case 4:
            d->x = arg0[2];
            d->y = arg0[3];
            d->w = (u8)arg0[4];
            d->h = (u8)arg0[5];
            d->depth = (u8)arg0[6];
            d->color = arg0[7];
            d->drawFlags = arg0[8];
            d->text = (char *) (arg0 + 9);
            break;
        case 2:
        case 8:
            d->x = arg0[2];
            d->y = arg0[3];
            d->w = (u8)arg0[4];
            d->h = (u8)arg0[5];
            d->depth = (u8)arg0[6];
            d->color = arg0[7];
            d->drawFlags = arg0[8];
            d->number = arg0[9];
            d->digits = arg0[10];
            break;
        case 0x10:
        case 0x20:
            d->texId = arg0[2];
            d->layer = arg0[3];
            *((u8 *)d + 0xE8) = arg0[4];
            *((u8 *)d + 0xE9) = arg0[5];
            *((u8 *)d + 0xEA) = arg0[6];
            d->x = arg0[7];
            d->y = arg0[8];
            d->w = (s16)arg0[9];
            d->h = (s16)arg0[10];
            d->color = arg0[11];
            d->scale = sf[12];
            d->rotX = sf[13];
            d->rotY = sf[14];
            d->rotZ = sf[15];
            d->drawFlags = arg0[16];
            if (d->drawFlags & 0x1000) {
                memcpy(d->uv, arg0 + 0x11, 0x20);
            }
            break;
        case 0x40:
            d->primFlags = arg0[2];
            d->pos3d[0] = sf[3];
            d->pos3d[1] = sf[4];
            d->pos3d[2] = sf[5];
            d->size3d[0] = sf[6];
            d->size3d[1] = sf[7];
            d->color = arg0[8];
            d->primTex = arg0[9];
            d->primImage = arg0[10];
            d->rotZ = sf[11];
            d->drawFlags = (u16)arg0[12];
            if (d->primFlags & 0x10) {
                memcpy(d->uv, arg0 + 0xD, 0x20);
            }
            break;
        case 0x80:
            d->number = arg0[2];
            d->values[0] = sf[3];
            d->values[1] = sf[4];
            d->values[2] = sf[5];
            d->values[3] = sf[6];
            break;
        }
        return d;
    }
    return NULL;
}

/* Debug report, compiled out in the release build: only the arguments are evaluated. */
#define STATE_REPORT (void)

s32 obj2dTask(s32 *arg0, u32 arg1) {
    Obj2d *obj = (Obj2d *)arg0;
    if (arg1 != 0) {
        if (arg1 & 1) {
            obj->state = 0xF0;
            return 1;
        }
        if (arg1 & 0x40000000) {
            obj->state = 0xF8;
            return 1;
        }
        if (arg1 & 0x80000000) {
            obj->state = 1;
            return 1;
        }
        return 0;
    }
    switch (obj->state) {
    case 0xF2:
    case 0xF3:
    case 0xF4:
    case 0xF5:
    case 0xF6:
    case 0xF7:
        /* GUESS: needs a statement that compiles to nothing, probably a debug report:
           without it this case's own branch to the exit goes. The argument is unknown. */
        STATE_REPORT(obj->state);
        break;
    case 0:
        obj->state = 1;
        break;
    case 1:
        if (obj->cmd == NULL) {
            return 0;
        }
        if (pauseState[0] == 0 || (obj->flags & 0x100)) {
            obj2dUpdate((Obj2d *) arg0);
        }
        if (obj->flags & 0x10) {
            if (!(*(u32 *)((u8 *)dbgOptions + 4) & 4)) {
                return 0;
            }
        } else if (obj->flags & 0x20) {
            if (!(*(u32 *)((u8 *)dbgOptions + 4) & 0x10)) {
                return 0;
            }
        }
        if (obj->flags & 0x10000) {
            return 0;
        }
        if (obj->w == 0 || obj->h == 0) {
            if (0.0f == obj->size3d[0] || 0.0f == obj->size3d[1]) {
                return 0;
            }
        }
        obj2dDraw(arg0);
        break;
    case 0xF0:
        obj->state = 0xF1;
    case 0xF1:
        *obj->handle = 0;
        obj->state = -1;
        taskDelete(arg0);
        break;
    }
    return 0;
}

static inline void setVec4_800897FC(f32 *v, f32 x, f32 y, f32 z, f32 w) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = w;
}

static inline void send_800897FC(Obj2d *arg0) {
    gameWork.fight->msg = 0xE;
    gameWork.fight->msgArg = arg0->number;
    setVec4_800897FC(gameWork.fight->unk48, arg0->values[0], arg0->values[1], arg0->values[2], arg0->values[3]);
    taskSendAll(0x100);
}

/* Where the current jump command leads: its operand is an offset into the script data. */
static inline s32 *jumpTarget_800897FC(Obj2d *arg0) {
    return (s32 *)(SCR_MAIN(arg0->script)->script.code + arg0->cmd[1]);
}

/* Half the remaining frames. */
static inline s32 halfFrames_800897FC(s32 frames) {
    s32 n = frames / 2;
    if (n < 0) {
        return 1;
    }
    return n;
}

/* Same step as STEP_800897FC in half the frames, without passing *dst. */
static inline void stepHalf_800897FC(s32 *cur, s32 *dst, s32 frames) {
    s32 n = halfFrames_800897FC(frames);
    if (*cur > *dst) {
        *cur -= (*cur - *dst) / n;
        if (*cur < *dst) {
            *cur = *dst;
        }
    } else if (*cur < *dst) {
        *cur += (*dst - *cur) / n;
        if (*cur > *dst) {
            *cur = *dst;
        }
    }
}

typedef struct TexCoord800897FC {
    f32 u;
    f32 v;
} TexCoord800897FC;

/* Move *cur towards *dst so that it arrives in n frames. */
#define STEP_800897FC(cur, dst, n) \
    if (*(cur) > *(dst)) { \
        *(cur) -= (*(cur) - *(dst)) / (n); \
    } else if (*(cur) < *(dst)) { \
        *(cur) += (*(dst) - *(cur)) / (n); \
    }

#define STEP_TO(type, a, b, n) \
    { \
        type *c = (a); \
        type *d = (b); \
        if (*c > *d) { \
            *c -= (*c - *d) / (n); \
        } else if (*c < *d) { \
            *c += (*d - *c) / (n); \
        } \
    }

void obj2dUpdate(Obj2d *arg0) {
    s32 done = 0;

    if (!(arg0->flags & 0x8000)) {
        if (arg0->wait == 0) {
            while (done == 0) {
                switch (arg0->cmd[0]) {
                case 1:
                    arg0->wait = arg0->cmd[1];
                    arg0->cmd += 2;
                    done = 1;
                    break;
                case 8:
                    arg0->z = arg0->cmd[1];
                    arg0->cmd += 2;
                    break;
                case 2:
                    arg0->posTime = arg0->cmd[1];
                    arg0->destX = arg0->cmd[2];
                    arg0->destY = arg0->cmd[3];
                    if (arg0->posTime == 0) {
                        arg0->x = arg0->destX;
                        arg0->y = arg0->destY;
                    } else {
                        arg0->animFlags |= 2;
                    }
                    arg0->cmd += 4;
                    break;
                case 0x2000000:
                    arg0->posTime = arg0->cmd[1];
                    arg0->destX = arg0->cmd[2];
                    arg0->destY = arg0->cmd[3];
                    if (arg0->posTime == 0) {
                        arg0->x = arg0->destX;
                        arg0->y = arg0->destY;
                    } else {
                        arg0->animFlags |= 0x2000000;
                    }
                    arg0->cmd += 4;
                    break;
                case 0x1000:
                    arg0->posTime = arg0->cmd[1];
                    arg0->destPos3d[0] = ((f32 *)arg0->cmd)[2];
                    arg0->destPos3d[1] = ((f32 *)arg0->cmd)[3];
                    arg0->destPos3d[2] = ((f32 *)arg0->cmd)[4];
                    if (arg0->posTime == 0) {
                        arg0->pos3d[0] = arg0->destPos3d[0];
                        arg0->pos3d[1] = arg0->destPos3d[1];
                        arg0->pos3d[2] = arg0->destPos3d[2];
                    } else {
                        arg0->animFlags |= 0x1000;
                    }
                    arg0->cmd += 5;
                    break;
                case 0x4000:
                    arg0->posTime = arg0->cmd[1];
                    arg0->destValues[0] = ((f32 *)arg0->cmd)[2];
                    arg0->destValues[1] = ((f32 *)arg0->cmd)[3];
                    arg0->destValues[2] = ((f32 *)arg0->cmd)[4];
                    arg0->destValues[3] = ((f32 *)arg0->cmd)[5];
                    if (arg0->posTime == 0) {
                        setVec4_800897FC(arg0->values, arg0->destValues[0], arg0->destValues[1], arg0->destValues[2], arg0->destValues[3]);
                        send_800897FC(arg0);
                    } else {
                        arg0->animFlags |= 0x4000;
                    }
                    arg0->cmd += 6;
                    break;
                case 4:
                    arg0->colorTime = arg0->cmd[1];
                    arg0->destColor = arg0->cmd[2];
                    if (arg0->colorTime == 0) {
                        arg0->color = arg0->destColor;
                    } else {
                        arg0->animFlags |= 4;
                    }
                    arg0->cmd += 3;
                    break;
                case 0x8000:
                    arg0->colorTime = arg0->cmd[1];
                    arg0->destColor = (arg0->color & ~0xFF) + (arg0->cmd[2] & 0xFF);
                    if (arg0->colorTime == 0) {
                        arg0->color = arg0->destColor;
                    } else {
                        arg0->animFlags |= 4;
                    }
                    arg0->cmd += 3;
                    break;
                case 0x400000:
                    arg0->rotXTime = arg0->cmd[1];
                    arg0->destRotX = ((f32 *)arg0->cmd)[2];
                    if (arg0->rotXTime == 0) {
                        arg0->rotX = arg0->destRotX;
                    } else {
                        arg0->animFlags |= 0x400000;
                    }
                    arg0->cmd += 3;
                    break;
                case 0x800000:
                    arg0->rotYTime = arg0->cmd[1];
                    arg0->destRotY = ((f32 *)arg0->cmd)[2];
                    if (arg0->rotYTime == 0) {
                        arg0->rotY = arg0->destRotY;
                    } else {
                        arg0->animFlags |= 0x800000;
                    }
                    arg0->cmd += 3;
                    break;
                case 0x1000000:
                    arg0->rotZTime = arg0->cmd[1];
                    arg0->destRotZ = ((f32 *)arg0->cmd)[2];
                    if (arg0->rotZTime == 0) {
                        arg0->rotZ = arg0->destRotZ;
                    } else {
                        arg0->animFlags |= 0x1000000;
                    }
                    arg0->cmd += 3;
                    break;
                case 0x10:
                    arg0->scaleTime = arg0->cmd[1];
                    arg0->destScale = ((f32 *)arg0->cmd)[2];
                    if (arg0->scaleTime == 0) {
                        arg0->scale = arg0->destScale;
                    } else {
                        arg0->animFlags |= 0x10;
                    }
                    arg0->cmd += 3;
                    break;
                case 0x20:
                    arg0->sizeTime = arg0->cmd[1];
                    arg0->destW = arg0->cmd[2];
                    arg0->destH = arg0->cmd[3];
                    arg0->destDepth = arg0->cmd[4];
                    if (arg0->sizeTime == 0) {
                        arg0->w = arg0->destW;
                        arg0->h = arg0->destH;
                        arg0->depth = arg0->destDepth;
                    } else {
                        arg0->animFlags |= 0x20;
                    }
                    arg0->cmd += 5;
                    break;
                case 0x2000:
                    arg0->sizeTime = arg0->cmd[1];
                    arg0->destSize3d[0] = ((f32 *)arg0->cmd)[2];
                    arg0->destSize3d[1] = ((f32 *)arg0->cmd)[3];
                    if (arg0->sizeTime == 0) {
                        arg0->size3d[0] = arg0->destSize3d[0];
                        arg0->size3d[1] = arg0->destSize3d[1];
                    } else {
                        arg0->animFlags |= 0x2000;
                    }
                    arg0->cmd += 4;
                    break;
                case 0x40:
                    arg0->uvTime = arg0->cmd[1];
                    arg0->destUv[0] = ((f32 *)arg0->cmd)[2];
                    arg0->destUv[1] = ((f32 *)arg0->cmd)[3];
                    arg0->destUv[2] = ((f32 *)arg0->cmd)[4];
                    arg0->destUv[3] = ((f32 *)arg0->cmd)[5];
                    arg0->destUv[4] = ((f32 *)arg0->cmd)[6];
                    arg0->destUv[5] = ((f32 *)arg0->cmd)[7];
                    arg0->destUv[6] = ((f32 *)arg0->cmd)[8];
                    arg0->destUv[7] = ((f32 *)arg0->cmd)[9];
                    if (arg0->uvTime == 0) {
                        arg0->uv[0] = arg0->destUv[0];
                        arg0->uv[1] = arg0->destUv[1];
                        arg0->uv[2] = arg0->destUv[2];
                        arg0->uv[3] = arg0->destUv[3];
                        arg0->uv[4] = arg0->destUv[4];
                        arg0->uv[5] = arg0->destUv[5];
                        arg0->uv[6] = arg0->destUv[6];
                        arg0->uv[7] = arg0->destUv[7];
                    } else {
                        arg0->animFlags |= 0x40;
                    }
                    arg0->drawFlags |= 0x1000;
                    arg0->cmd += 10;
                    break;
                case 0x80:
                    arg0->cmd++;
                    arg0->text = (char *) arg0->cmd;
                    while (1) {
                        if (!(*arg0->cmd & 0xFF) || !(*arg0->cmd & 0xFF00) || !(*arg0->cmd & 0xFF0000) || !(*arg0->cmd & 0xFF000000)) {
                            break;
                        }
                        arg0->cmd++;
                    }
                    arg0->cmd++;
                    break;
                case 0x100:
                    if (--arg0->loopCount <= 0) {
                        arg0->cmd += 2;
                    } else {
                        arg0->cmd = jumpTarget_800897FC(arg0);
                    }
                    break;
                case 0x200:
                    arg0->layer = arg0->cmd[1];
                    arg0->cmd += 2;
                    break;
                case 0x400:
                    arg0->tex = arg0->cmd[1];
                    arg0->image = arg0->cmd[2];
                    arg0->palette = arg0->cmd[3];
                    arg0->cmd += 4;
                    break;
                case 0x800:
                    arg0->texFlags = arg0->cmd[1];
                    arg0->cmd += 2;
                    break;
                case 0x10000:
                    arg0->flags |= arg0->cmd[1];
                    arg0->cmd += 2;
                    break;
                case 0x20000:
                    arg0->flags &= ~(u32) arg0->cmd[1];
                    arg0->cmd += 2;
                    break;
                case 0x40000:
                    arg0->drawFlags |= arg0->cmd[1];
                    arg0->cmd += 2;
                    break;
                case 0x80000:
                    arg0->drawFlags &= ~arg0->cmd[1];
                    arg0->cmd += 2;
                    break;
                case 0x100000:
                    arg0->loopCount = arg0->cmd[1];
                    arg0->cmd += 2;
                    break;
                case 0x200000:
                    arg0->cmd = jumpTarget_800897FC(arg0);
                    break;
                case 0x4000000:
                    sndRequest(0x300, arg0->cmd[1], 0x7F00, arg0->cmd[2]);
                    arg0->cmd += 3;
                    break;
                case 0x40000000:
                    arg0->flags |= 0x8000;
                    arg0->cmd++;
                    done = 1;
                    break;
                case 0x80000000:
                    arg0->state = 0xF0;
                    done = 1;
                    break;
                default:
                    done = 1;
                    break;
                }
            }
        } else {
            arg0->wait--;
        }
    }

    if (arg0->animFlags == 0) {
        return;
    }
    if (arg0->animDelay != 0) {
        arg0->animDelay--;
        return;
    }
    if (arg0->animFlags & 2) {
        s32 i;
        s32 *v = &arg0->x;
        for (i = 0; i < 2; i++) {
            s32 *cur = v;
            s32 *dst = v + 1;
            STEP_800897FC(cur, dst, arg0->posTime);
            v += 2;
        }
        arg0->posTime--;
        if (arg0->posTime <= 0) {
            arg0->x = arg0->destX;
            arg0->y = arg0->destY;
            arg0->animFlags &= ~2;
        }
    }
    if (arg0->animFlags & 0x2000000) {
        s32 i;
        s32 *v = &arg0->x;
        for (i = 0; i < 2; i++) {
            s32 *cur = v;
            s32 *dst = v + 1;
            stepHalf_800897FC(cur, dst, arg0->posTime);
            v += 2;
        }
        arg0->posTime--;
        if (arg0->posTime <= 0) {
            arg0->x = arg0->destX;
            arg0->y = arg0->destY;
            arg0->animFlags &= ~0x2000000;
        }
    }
    if (arg0->animFlags & 0x1000) {
        s32 i;
        f32 *v = arg0->pos3d;
        for (i = 0; i < 3; i++) {
            f32 *cur = v;
            f32 *dst = v + 3;
            cur += i;
            dst += i;
            STEP_TO(f32, cur, dst, arg0->posTime);
        }
        arg0->posTime--;
        if (arg0->posTime <= 0) {
            arg0->pos3d[0] = arg0->destPos3d[0];
            arg0->pos3d[1] = arg0->destPos3d[1];
            arg0->pos3d[2] = arg0->destPos3d[2];
            arg0->animFlags &= ~0x1000;
        }
    }
    if (arg0->animFlags & 0x4000) {
        f32 *v = arg0->values;
        f32 *cur;
        f32 *dst;
        s32 i;
        for (i = 0; i < 4; i++) {
            cur = v;
            dst = v + 4;
            cur += i;
            dst += i;
            STEP_TO(f32, cur, dst, arg0->posTime);
        }
        arg0->posTime--;
        if (arg0->posTime <= 0) {
            setVec4_800897FC(arg0->values, arg0->destValues[0], arg0->destValues[1], arg0->destValues[2], arg0->destValues[3]);
            arg0->animFlags &= ~0x4000;
        }
        send_800897FC(arg0);
    }
    if (arg0->animFlags & 4) {
        s32 i;
        u8 *cur = (u8 *)&arg0->color;
        u8 *dst = (u8 *)&arg0->destColor;
        for (i = 0; i < 4; i++) {
            STEP_800897FC(&cur[i], &dst[i], arg0->colorTime);
        }
        arg0->colorTime--;
        if (arg0->colorTime <= 0) {
            arg0->color = arg0->destColor;
            arg0->animFlags &= ~4;
        }
    }
    if (arg0->animFlags & 0x400000) {
        f32 *cur = &arg0->rotX;
        f32 *dst = &arg0->destRotX;
        STEP_800897FC(cur, dst, arg0->rotXTime);
        arg0->rotXTime--;
        if (arg0->rotXTime <= 0) {
            arg0->rotX = arg0->destRotX;
            arg0->animFlags &= ~0x400000;
        }
    }
    if (arg0->animFlags & 0x800000) {
        f32 *cur = &arg0->rotY;
        f32 *dst = &arg0->destRotY;
        STEP_800897FC(cur, dst, arg0->rotYTime);
        arg0->rotYTime--;
        if (arg0->rotYTime <= 0) {
            arg0->rotY = arg0->destRotY;
            arg0->animFlags &= ~0x800000;
        }
    }
    if (arg0->animFlags & 0x1000000) {
        f32 *cur = &arg0->rotZ;
        f32 *dst = &arg0->destRotZ;
        STEP_800897FC(cur, dst, arg0->rotZTime);
        arg0->rotZTime--;
        if (arg0->rotZTime <= 0) {
            arg0->rotZ = arg0->destRotZ;
            arg0->animFlags &= ~0x1000000;
        }
    }
    if (arg0->animFlags & 0x10) {
        f32 *cur = &arg0->scale;
        f32 *dst = &arg0->destScale;
        STEP_800897FC(cur, dst, arg0->scaleTime);
        arg0->scaleTime--;
        if (arg0->scaleTime <= 0) {
            arg0->scale = arg0->destScale;
            arg0->animFlags &= ~0x10;
        }
    }
    if (arg0->animFlags & 0x20) {
        s32 i;
        s32 *v = &arg0->w;
        for (i = 0; i < 3; i++) {
            s32 *cur = v;
            s32 *dst = v + 1;
            STEP_800897FC(cur, dst, arg0->sizeTime);
            v += 2;
        }
        arg0->sizeTime--;
        if (arg0->sizeTime <= 0) {
            arg0->w = arg0->destW;
            arg0->h = arg0->destH;
            arg0->depth = arg0->destDepth;
            arg0->animFlags &= ~0x20;
        }
    }
    if (arg0->animFlags & 0x2000) {
        s32 i;
        f32 *v = arg0->size3d;
        for (i = 0; i < 2; i++) {
            f32 *cur = v;
            f32 *dst = v + 2;
            cur += i;
            dst += i;
            STEP_TO(f32, cur, dst, arg0->sizeTime);
        }
        arg0->sizeTime--;
        if (arg0->sizeTime <= 0) {
            arg0->size3d[0] = arg0->destSize3d[0];
            arg0->size3d[1] = arg0->destSize3d[1];
            arg0->animFlags &= ~0x2000;
        }
    }
    if (arg0->animFlags & 0x40) {
        s32 i;
        TexCoord800897FC *cur = (TexCoord800897FC *)arg0->uv;
        TexCoord800897FC *dst = (TexCoord800897FC *)arg0->destUv;
        for (i = 0; i < 4; i++) {
            STEP_800897FC(&cur->u, &dst->u, arg0->uvTime);
            STEP_800897FC(&cur->v, &dst->v, arg0->uvTime);
            cur++;
            dst++;
        }
        arg0->uvTime--;
        if (arg0->uvTime <= 0) {
            arg0->uv[0] = arg0->destUv[0];
            arg0->uv[1] = arg0->destUv[1];
            arg0->uv[2] = arg0->destUv[2];
            arg0->uv[3] = arg0->destUv[3];
            arg0->uv[4] = arg0->destUv[4];
            arg0->uv[5] = arg0->destUv[5];
            arg0->uv[6] = arg0->destUv[6];
            arg0->uv[7] = arg0->destUv[7];
            arg0->animFlags &= ~0x40;
        }
    }
}

void obj2dDraw(void *p) {
    Obj2d *arg0 = p;
    extern void spriteCurSetRot(f32, s32);
    switch (arg0->flags & 0x7F) {
    case 1:
        textPutPos(arg0->x >> 16, arg0->y >> 16);
        textPutSizeDepth(arg0->w, arg0->h, arg0->depth);
        textPutColor(arg0->color);
        textPutFlagsOr(arg0->drawFlags);
        textPutStringPtr(arg0->text);
        textPutFlagsAnd(~arg0->drawFlags);
        break;
    case 2:
        textPutPos(arg0->x >> 16, arg0->y >> 16);
        textPutSizeDepth(arg0->w, arg0->h, arg0->depth);
        textPutColor(arg0->color);
        textPutFlagsOr(arg0->drawFlags);
        textPutNumber(arg0->number, arg0->digits);
        textPutFlagsAnd(~arg0->drawFlags);
        break;
    case 0x80:
        break;
    case 0x10:
    case 0x20:
        if (arg0->flags & 0x20000) {
            spriteBeginCentered(arg0->texId, arg0->layer);
        } else {
            spriteBegin(arg0->texId, arg0->layer);
        }
        spriteCurSetTex(arg0->tex, arg0->image, arg0->palette);
        spriteCurSetTexFlags(arg0->texFlags);
        spriteCurSetPos(arg0->x / 65536, arg0->y / 65536);
        spriteCurSetSize(arg0->w, arg0->h);
        spriteCurSetZ(arg0->z);
        spriteCurSetColor(arg0->color);
        spriteCurSetScale(arg0->scale);
        spriteCurSetRot(arg0->rotX, 0x200);
        spriteCurSetRot(arg0->rotY, 0x400);
        spriteCurSetRot(arg0->rotZ, 0x800);
        spriteCurSetUV(arg0->uv);
        spriteCurFlagsOr(arg0->drawFlags);
        spriteCurClear();
        break;
    case 0x40:
        primAddSprite(arg0->primFlags, arg0->pos3d, arg0->size3d, arg0->color, arg0->primTex, arg0->primImage, arg0->uv, arg0->drawFlags, arg0->rotZ);
        break;
    }
}
