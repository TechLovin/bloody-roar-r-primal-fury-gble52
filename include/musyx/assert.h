#ifndef _ASSERT
#define _ASSERT
#include "musyx/platform.h"
#include "musyx/version.h"

extern void OSPanic(const char* file, int line, const char* msg, ...);
extern void OSReport(const char* msg, ...);

#ifndef MUSY_PANIC
#define MUSY_PANIC OSPanic
#endif
#ifndef MUSY_REPORT
#define MUSY_REPORT OSReport
#endif

#ifndef MUSY_FILE
#define MUSY_FILE __FILE__
#endif

#ifndef MUSY_ASSERT
#ifdef MUSY_BUILD_DEBUG
#define MUSY_ASSERT(cond) ((cond) || (MUSY_PANIC(MUSY_FILE, __LINE__, "Failed assertion " #cond), 0))
#else
#define MUSY_ASSERT(cond)
#endif
#endif

#ifndef MUSY_ASSERT_MSG
#ifdef MUSY_BUILD_DEBUG
#define MUSY_ASSERT_MSG(cond, msg) ((cond) || (MUSY_PANIC(MUSY_FILE, __LINE__, msg), 0))
#else
#define MUSY_ASSERT_MSG(cond, msg)
#endif
#endif

#ifndef MUSY_DEBUG
#ifdef MUSY_BUILD_DEBUG
#define MUSY_DEBUG MUSY_REPORT
#else
#define MUSY_DEBUG
#endif
#endif

#ifndef MUSY_FATAL
#ifdef MUSY_BUILD_DEBUG
#define MUSY_FATAL(msg) MUSY_ASSERT_MSG(FALSE, msg)
#else
#define MUSY_FATAL
#endif
#endif

// Code that might trigger the warning
#endif // _ASSERT
