#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#define _DECL_DLLMAIN
#include <process.h>
#include <stdlib.h>
#include "../include/sect_attribs.h"

typedef int(__cdecl* record_fn)(const char*);

static int record(const char* event)
{
  record_fn callback = (record_fn)(void (*)(void))GetProcAddress(GetModuleHandleA(NULL), "record_event");
  return callback && callback(event);
}

static BOOL WINAPI raw_dll_main(HANDLE module, DWORD reason, LPVOID reserved)
{
  if (reason == DLL_PROCESS_ATTACH)
    return record("raw+");
  if (reason == DLL_PROCESS_DETACH)
    record("raw-");
  return TRUE;
}

BOOL(WINAPI* const _pRawDllMain)(HANDLE, DWORD, LPVOID) = raw_dll_main;

static void on_exit(void)
{
  record("atexit");
}

static int early_init(void)
{
  record("early");
  return atexit(on_exit);
}

static int late_init(void)
{
  return !record("late");
}

static void pre_terminate(void)
{
  record("XP");
}

_CRTALLOC(".CRT$XIB")
static int (*const early_initializer)(void) = early_init;
_CRTALLOC(".CRT$XIY")
static int (*const late_initializer)(void) = late_init;
_CRTALLOC(".CRT$XPY")
static void (*const terminator)(void) = pre_terminate;

__attribute__((constructor)) static void ctor(void)
{
  record("ctor");
}

__attribute__((destructor)) static void dtor(void)
{
  record("dtor");
}

BOOL WINAPI DllMain(HANDLE module, DWORD reason, LPVOID reserved)
{
  if (reason == DLL_PROCESS_ATTACH)
    return record("main+");
  if (reason == DLL_PROCESS_DETACH)
    record("main-");
  return TRUE;
}
