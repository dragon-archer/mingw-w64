#include <stdio.h>
#include <string.h>
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "libtest.h"

/* Keep the trace in the host so it survives a failed LoadLibrary.  */
static char trace[256];
static const char* fail_at;

__declspec(dllexport) int __cdecl record_event(const char* event)
{
  size_t used = strlen(trace);
  snprintf(trace + used, sizeof(trace) - used, "%s%s", used ? " " : "", event);
  return strcmp(event, fail_at) != 0;
}

static int check(const char* failure, const char* expected)
{
  fail_at = failure;
  trace[0] = '\0';
  HMODULE module = LoadLibraryA("libdllstartup.dll");
  DWORD error = module ? ERROR_SUCCESS : GetLastError();
  if (module && !FreeLibrary(module)) {
    printf("FreeLibrary failed: %lu\n", GetLastError());
    return 1;
  }
  if (error != (*failure ? ERROR_DLL_INIT_FAILED : ERROR_SUCCESS) || strcmp(trace, expected) != 0) {
    printf("Failure at '%s', LoadLibrary error %lu\nExpected: %s\nActual:   %s\n", failure, error, expected, trace);
    return 1;
  }
  return 0;
}

int main(void)
{
  mingw_test_init();

  const char* full = "raw+ early late ctor main+ main- atexit dtor XP raw-";
  int failed = check("raw+", "raw+");
  failed |= check("late", "raw+ early late atexit XP");
  failed |= check("main+", full);
  failed |= check("", full);
  return failed;
}
