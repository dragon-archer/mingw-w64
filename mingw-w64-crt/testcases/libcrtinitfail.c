#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#define _DECL_DLLMAIN
#include <process.h>

extern int ___w64_mingwthr_add_key_dtor(DWORD key, void (*dtor)(void *));

static DWORD tls_key = TLS_OUT_OF_INDEXES;
static int dtor_ran;

static void run_key_dtor(void *value)
{
  *(int *)value = 1;
}

static int __cdecl fail_init(void)
{
  DWORD key = TlsAlloc();
  if (key != TLS_OUT_OF_INDEXES) {
    if (TlsSetValue(key, &dtor_ran) && ___w64_mingwthr_add_key_dtor(key, run_key_dtor) == 0)
      tls_key = key;
    else
      TlsFree(key);
  }
  return 1;
}

__attribute__((used, section(".CRT$XIU")))
static int (__cdecl *const fail_initializer)(void) = fail_init;

WINBOOL WINAPI test_entry(HANDLE module, DWORD reason, LPVOID reserved) __asm__("_test_entry");

#ifdef __i386__
__attribute__((force_align_arg_pointer))
#endif
WINBOOL WINAPI test_entry(HANDLE module, DWORD reason, LPVOID reserved)
{
  if (reason != DLL_PROCESS_ATTACH)
    return TRUE;

  WINBOOL initialized = _CRT_INIT(module, reason, reserved);
  if (tls_key == TLS_OUT_OF_INDEXES)
    return FALSE;

  _CRT_INIT(module, DLL_THREAD_DETACH, NULL);
  TlsFree(tls_key);
  return !initialized && !dtor_ran;
}
