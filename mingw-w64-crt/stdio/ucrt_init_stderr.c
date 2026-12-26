/**
 * This file has no copyright assigned and is placed in the Public Domain.
 * This file is part of the mingw-w64 runtime package.
 * No warranty is given; refer to the file DISCLAIMER.PD within this package.
 */

#include <internal.h>

/* UCRT stderr is flushed after each library call, which is already C standard
 * compliant, so nothing needed here.
 *
 * See https://learn.microsoft.com/en-us/cpp/c-runtime-library/stream-i-o
 */
void __cdecl __mingw_init_stderr(void)
{
}
