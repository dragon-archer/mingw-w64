#define WIN32_LEAN_AND_MEAN
#include <stdio.h>
#include <windows.h>
#include "libtest.h"

int main(void)
{
  mingw_test_init();

  HMODULE module = LoadLibraryA("libcrtinitfail.dll");
  if (!module) {
    printf("libcrtinitfail.dll failed the CRT rollback check: %lu\n", GetLastError());
    return 1;
  }

  return !FreeLibrary(module);
}
