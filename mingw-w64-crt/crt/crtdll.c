/**
 * This file has no copyright assigned and is placed in the Public Domain.
 * This file is part of the mingw-w64 runtime package.
 * No warranty is given; refer to the file DISCLAIMER.PD within this package.
 */

#include <internal.h>
#include <stdlib.h>
#include <windows.h>
#define _DECL_DLLMAIN
#include <process.h>
#include <crtdbg.h>

#ifndef _CRTIMP
#define _CRTIMP __declspec(dllimport)
#endif
#include <sect_attribs.h>
#include <locale.h>

extern void __cdecl __mingw_dll_do_global_ctors (void);
extern void __cdecl __mingw_dll_do_global_dtors (void);
extern void _pei386_runtime_relocator (void);
extern _PIFV __xi_a[];
extern _PIFV __xi_z[];
extern _PVFV __xc_a[];
extern _PVFV __xc_z[];
extern _PVFV __xp_a[];
extern _PVFV __xp_z[];


/* TLS initialization hook.  */
extern const PIMAGE_TLS_CALLBACK __dyn_tls_init_callback;
__MINGW_TENTATIVE_DEF(__dyn_tls_init_callback);

extern void (WINAPI *const __w64_mingwthr_callback_ptr)(HANDLE,DWORD,LPVOID);
__MINGW_TENTATIVE_DEF(__w64_mingwthr_callback_ptr);
const int __w64_mingwthr_callback_caller_provider = 1; /* crtdll.c calls __w64_mingwthr_callback_ptr */

extern WINBOOL (WINAPI *const __mingw_cxa_tls_callback_ptr)(HANDLE,DWORD,LPVOID);
__MINGW_TENTATIVE_DEF(__mingw_cxa_tls_callback_ptr);
const int __mingw_cxa_tls_callback_caller_provider = 1; /* crtdll.c calls __mingw_cxa_tls_callback_ptr */

extern int (__cdecl *const __mingw_dll_atexit_table_func_ptr)(int);
__MINGW_TENTATIVE_DEF(__mingw_dll_atexit_table_func_ptr);

__MINGW_TENTATIVE_DEF(_pRawDllMain);

static int __crt_initialized = 0;

WINBOOL WINAPI _CRT_INIT (HANDLE hDllHandle, DWORD dwReason, LPVOID lpreserved)
{
  if (dwReason == DLL_PROCESS_ATTACH)
    {
      _pei386_runtime_relocator();
      if (__w64_mingwthr_callback_ptr != NULL)
	__w64_mingwthr_callback_ptr(hDllHandle, dwReason, lpreserved);
      if (__mingw_dll_atexit_table_func_ptr != NULL
	  && __mingw_dll_atexit_table_func_ptr(0 /*init*/) != 0)
	goto cleanup_mingwthr;
      if (__mingw_cxa_tls_callback_ptr != NULL
	  && !__mingw_cxa_tls_callback_ptr(hDllHandle, dwReason, lpreserved))
	goto cleanup_mingwthr;
      if (_initterm_e(__xi_a, __xi_z) != 0)
	goto cleanup_c_initializers;
      _initterm(__xc_a, __xc_z);
      __mingw_dll_do_global_ctors();
      if (__dyn_tls_init_callback != NULL)
	__dyn_tls_init_callback (hDllHandle, DLL_THREAD_ATTACH, lpreserved);
      __crt_initialized = 1;
    }
  else if (dwReason == DLL_PROCESS_DETACH)
    {
      if (!__crt_initialized)
	return FALSE;

      __crt_initialized = 0;
      if (__w64_mingwthr_callback_ptr != NULL)
	__w64_mingwthr_callback_ptr(hDllHandle, dwReason, lpreserved);
      if (__mingw_cxa_tls_callback_ptr != NULL)
	__mingw_cxa_tls_callback_ptr(hDllHandle, dwReason, lpreserved);
      if (__mingw_dll_atexit_table_func_ptr != NULL)
	__mingw_dll_atexit_table_func_ptr(1 /*execute*/);
      __mingw_dll_do_global_dtors();
      _initterm (__xp_a, __xp_z);
    }
  else if (dwReason == DLL_THREAD_DETACH)
    {
      if (__w64_mingwthr_callback_ptr != NULL)
	__w64_mingwthr_callback_ptr(hDllHandle, dwReason, lpreserved);
      if (__mingw_cxa_tls_callback_ptr != NULL
	  && !__mingw_cxa_tls_callback_ptr(hDllHandle, dwReason, lpreserved))
	return FALSE;
    }
  return TRUE;

cleanup_c_initializers:
  if (__mingw_cxa_tls_callback_ptr != NULL)
    __mingw_cxa_tls_callback_ptr(hDllHandle, DLL_PROCESS_DETACH, lpreserved);
  if (__mingw_dll_atexit_table_func_ptr != NULL)
    __mingw_dll_atexit_table_func_ptr(1 /*execute*/);
  /* Earlier XI callbacks may have acquired resources (e.g. winpthreads TLS).
     XP callbacks must tolerate partial C initialization.  */
  _initterm(__xp_a, __xp_z);
cleanup_mingwthr:
  if (__w64_mingwthr_callback_ptr != NULL)
    __w64_mingwthr_callback_ptr(hDllHandle, DLL_PROCESS_DETACH, lpreserved);
  return FALSE;
}

WINBOOL WINAPI DllMainCRTStartup (HANDLE, DWORD, LPVOID);

#if defined(__i386__) || defined(_X86_)
/* We need to make sure that we align the stack to 16 bytes for the sake of SSE
   opts in DllMain or in functions called from DllMain.  */
__attribute__((force_align_arg_pointer))
#endif
__attribute__((used)) /* required due to GNU LD bug: https://sourceware.org/bugzilla/show_bug.cgi?id=30300 */
WINBOOL WINAPI
DllMainCRTStartup (HANDLE hDllHandle, DWORD dwReason, LPVOID lpreserved)
{
  WINBOOL retcode = TRUE;

  if (dwReason == DLL_PROCESS_DETACH && !__crt_initialized)
    return FALSE;

  if (dwReason == DLL_PROCESS_ATTACH || dwReason == DLL_THREAD_ATTACH)
    {
      if (_pRawDllMain != NULL)
	{
	  /* Custom entry points still need the relocation in _CRT_INIT.  */
	  if (dwReason == DLL_PROCESS_ATTACH)
	    _pei386_runtime_relocator();
	  if (!_pRawDllMain(hDllHandle, dwReason, lpreserved))
	    return FALSE;
	}
      retcode = _CRT_INIT(hDllHandle, dwReason, lpreserved);
      if (!retcode)
	return retcode;
    }
  retcode = DllMain(hDllHandle, dwReason, lpreserved);
  if (dwReason == DLL_PROCESS_ATTACH && !retcode)
    {
      DllMain(hDllHandle, DLL_PROCESS_DETACH, lpreserved);
      _CRT_INIT(hDllHandle, DLL_PROCESS_DETACH, lpreserved);
      if (_pRawDllMain != NULL)
	_pRawDllMain(hDllHandle, DLL_PROCESS_DETACH, lpreserved);
    }
  if (dwReason == DLL_PROCESS_DETACH || dwReason == DLL_THREAD_DETACH)
    {
      retcode = _CRT_INIT(hDllHandle, dwReason, lpreserved);
      if (retcode && _pRawDllMain != NULL)
	retcode = _pRawDllMain(hDllHandle, dwReason, lpreserved);
    }
  return retcode;
}

/* not available for DLL builds, must be non-tentative to not be overridden */
void (__cdecl *const __mingw_register_thread_local_exe_atexit_callback_ptr)(void) = NULL;
extern const uintptr_t __mingw_register_thread_local_exe_atexit_callback_provider __attribute__((alias("__mingw_register_thread_local_exe_atexit_callback_ptr")));

const char __mingw_module_is_dll = 1;
