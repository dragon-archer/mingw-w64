/**
 * This file has no copyright assigned and is placed in the Public Domain.
 * This file is part of the mingw-w64 runtime package.
 * No warranty is given; refer to the file DISCLAIMER.PD within this package.
 */

#include <stdio.h>
#include <internal.h>

void __cdecl __mingw_init_stderr(void)
{
  /* Before the UCRT stderr could be opened in full buffering
   * mode, for example when output goes to a pipe.
   *
   * The C standard disallows full buffering on stderr. Note
   * that line buffering is the same as full buffering in the
   * Windows CRT, so we have to disable buffering altogether.
   */
  setvbuf(stderr, NULL, _IONBF, 0);
}
