#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#define _DECL_DLLMAIN
#include <process.h>

extern int __mingw_cxa_atexit(void (__thiscall *dtor)(void *), void *obj, void *dso);

static void __thiscall run_dtor(void *object)
{
  *(int *)object = 1;
}

WINBOOL WINAPI DllMain(HANDLE module, DWORD reason, LPVOID reserved)
{
  static int dtor_ran;

  if (reason == DLL_PROCESS_ATTACH) {
    if (__mingw_cxa_atexit(run_dtor, &dtor_ran, NULL) != 0)
      return FALSE;
    return !_CRT_INIT(module, reason, reserved) && !dtor_ran;
  }

  return TRUE;
}
