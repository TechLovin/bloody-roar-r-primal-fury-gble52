/* MSL/ansi_files.c: no code, .data 0x8019E2C0-0x8019E398. Metrowerks C library. */
#include <stdio.h>

int __read_console(__file_handle handle, unsigned char* buffer, size_t* count, __idle_proc idle_proc);
int __write_console(__file_handle handle, unsigned char* buffer, size_t* count, __idle_proc idle_proc);
int __close_console(__file_handle handle);

#define CONSOLE_FILE(n, ioMode)                                                        \
    {                                                                                  \
        0,                                                                             \
        { __must_exist, ioMode, _IONBF, __console_file, __unoriented, 0 },             \
        { __neutral, 0, 0, 0 },                                                        \
        0, 0, { 0, 0 }, { 0, 0 }, 0,                                                   \
        &__files[n].char_buffer, 1, &__files[n].char_buffer,                           \
        0, 0, 0, 0,                                                                    \
        0, __read_console, __write_console, __close_console, 0                         \
    }

/* stdin, stdout, stderr */
FILE __files[3] = {
    CONSOLE_FILE(0, __read),
    CONSOLE_FILE(1, __write),
    CONSOLE_FILE(2, __write),
};
