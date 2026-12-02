#include <stdio.h>
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "libtest.h"

int main(void)
{
  mingw_test_init();

  HMODULE module = LoadLibraryA("libcrtreattach.dll");
  if (!module) {
    printf("libcrtreattach.dll failed to load: %lu\n", GetLastError());
    return 1;
  }

  return !FreeLibrary(module);
}
