/**
 * This file has no copyright assigned and is placed in the Public Domain.
 * This file is part of the mingw-w64 runtime package.
 * No warranty is given; refer to the file DISCLAIMER.PD within this package.
 */

/*
 * This source file defines the `_load_config_used` structure, which is
 * purely data. The main purpose is to include the metadata necessary for enabling
 * Control Flow Guard (CFGuard), ARM64EC and the GS security cookie.
 *
 * Many of the symbols referenced here are supplied by the linker. This file has
 * been constructed with LLVM/LLD in mind.
 */

#define WIN32_LEAN_AND_MEAN
#include <corecrt.h>
#include <sect_attribs.h>
#include <windows.h>

#ifdef _WIN64
#  define DEFAULT_SECURITY_COOKIE 0x00002b992ddfa232ULL
#else
#  define DEFAULT_SECURITY_COOKIE 0xbb40e64eUL
#endif

/*
 * The GS security cookie. The loader requires it to be writable, pointer-aligned
 * and to hold the default value, which it replaces with a random one.
 * Windows 8.1 and later refuse to load images whose subsystem version is 6.3 or
 * higher unless they contain a load config with a usable GS security cookie.
 */
static uintptr_t __security_cookie = DEFAULT_SECURITY_COOKIE;

#ifdef HAS_CFGUARD
extern void* __guard_check_icall_fptr;
extern ULONG_PTR __guard_fids_table[];
extern ULONG __guard_fids_count;
extern ULONG __guard_flags;
extern ULONG_PTR __guard_iat_table[];
extern ULONG __guard_iat_count;
extern ULONG_PTR __guard_longjmp_table[];
extern ULONG __guard_longjmp_count;
extern ULONG_PTR __guard_eh_cont_table[];
extern ULONG __guard_eh_cont_count;
#  define CFGUARD_POINTER(sym) ((ULONG_PTR)&(sym))
/*
 * GuardCFCheckDispatch is only used on x86_64. For other platforms it should be 0.
 * Ref: https://docs.microsoft.com/en-us/windows/win32/secbp/pe-metadata
 */
#  ifdef __x86_64__
extern void* __guard_dispatch_icall_fptr;
#    define CFGUARD_DISPATCH_PTR ((ULONG_PTR)&(__guard_dispatch_icall_fptr))
#  else
#    define CFGUARD_DISPATCH_PTR 0
#  endif
#else
#  define CFGUARD_POINTER(sym) 0
#  define CFGUARD_DISPATCH_PTR 0
#endif

#ifdef INCLUDE_MSVC_FEATURES
extern ULONG_PTR __enclave_config;
#  define ENCLAVE_POINTER ((ULONG_PTR)&__enclave_config)
#else
#  define ENCLAVE_POINTER 0
#endif

#if defined(INCLUDE_MSVC_FEATURES) && defined(__i386__)
extern ULONG_PTR __safe_se_handler_table[];
extern ULONG_PTR __safe_se_handler_count;
#    define SEHANDLER_TABLE ((ULONG_PTR)__safe_se_handler_table)
#    define SEHANDLER_COUNT ((ULONG_PTR)&__safe_se_handler_count)
#else
#  define SEHANDLER_TABLE 0
#  define SEHANDLER_COUNT 0
#endif

#ifdef __arm64ec__
extern ULONG_PTR __chpe_metadata;
#  define CHPE_POINTER ((ULONG_PTR)&__chpe_metadata)
#else
#  define CHPE_POINTER 0
#endif

typedef struct {
  DWORD Size;
  DWORD TimeDateStamp;
  WORD MajorVersion;
  WORD MinorVersion;
  DWORD GlobalFlagsClear;
  DWORD GlobalFlagsSet;
  DWORD CriticalSectionDefaultTimeout;
  ULONG_PTR DeCommitFreeBlockThreshold;
  ULONG_PTR DeCommitTotalFreeThreshold;
  ULONG_PTR LockPrefixTable;
  ULONG_PTR MaximumAllocationSize;
  ULONG_PTR VirtualMemoryThreshold;
#ifdef _WIN64
  ULONG_PTR ProcessAffinityMask;
  DWORD ProcessHeapFlags;
#else
  DWORD ProcessHeapFlags;
  DWORD ProcessAffinityMask;
#endif
  WORD CSDVersion;
  WORD DependentLoadFlags;
  ULONG_PTR EditList;
  ULONG_PTR SecurityCookie;
  ULONG_PTR SEHandlerTable;
  ULONG_PTR SEHandlerCount;
  ULONG_PTR GuardCFCheckFunctionPointer;
  ULONG_PTR GuardCFDispatchFunctionPointer;
  ULONG_PTR GuardCFFunctionTable;
  ULONG_PTR GuardCFFunctionCount;
  /*
   * __guard_flags is an absolute linker symbol whose value is the GuardFlags
   * bit mask, not a pointer to an object. On Win64, GCC and Clang reject
   * truncating &__guard_flags to a DWORD in a static initializer. Use a
   * pointer-sized member to emit a 64-bit relocation, as MSVC does. The
   * upper 32 bits are zero and cover CodeIntegrity.Flags and
   * CodeIntegrity.Catalog, both of which must remain zero here.
   */
  union {
    struct {
      DWORD GuardFlags;
      IMAGE_LOAD_CONFIG_CODE_INTEGRITY CodeIntegrity;
    };
    struct {
      ULONG_PTR __GuardFlags;
#ifndef _WIN64
      WORD __CodeIntegrity_Flags;
      WORD __CodeIntegrity_Catalog;
#endif
      DWORD __CodeIntegrity_CatalogOffset;
      DWORD __CodeIntegrity_Reserved;
    };
  };
  ULONG_PTR GuardAddressTakenIatEntryTable;
  ULONG_PTR GuardAddressTakenIatEntryCount;
  ULONG_PTR GuardLongJumpTargetTable;
  ULONG_PTR GuardLongJumpTargetCount;
  ULONG_PTR DynamicValueRelocTable;
  ULONG_PTR CHPEMetadataPointer;
  ULONG_PTR GuardRFFailureRoutine;
  ULONG_PTR GuardRFFailureRoutineFunctionPointer;
  DWORD DynamicValueRelocTableOffset;
  WORD DynamicValueRelocTableSection;
  WORD Reserved2;
  ULONG_PTR GuardRFVerifyStackPointerFunctionPointer;
  DWORD HotPatchTableOffset;
  DWORD Reserved3;
  ULONG_PTR EnclaveConfigurationPointer;
  ULONG_PTR VolatileMetadataPointer;
  ULONG_PTR GuardEHContinuationTable;
  ULONG_PTR GuardEHContinuationCount;
  ULONG_PTR GuardXFGCheckFunctionPointer;
  ULONG_PTR GuardXFGDispatchFunctionPointer;
  ULONG_PTR GuardXFGTableDispatchFunctionPointer;
  ULONG_PTR CastGuardOsDeterminedFailureMode;
  ULONG_PTR GuardMemcpyFunctionPointer;
} __IMAGE_LOAD_CONFIG_DIRECTORY;

_STATIC_ASSERT(sizeof(__IMAGE_LOAD_CONFIG_DIRECTORY) == sizeof(IMAGE_LOAD_CONFIG_DIRECTORY));

_CRT_DONT_GC _CRT_ALIGN(sizeof(void*))
const __IMAGE_LOAD_CONFIG_DIRECTORY _load_config_used = {
  .Size = sizeof(__IMAGE_LOAD_CONFIG_DIRECTORY),
  /* ... (unused zero fields omitted) */
  .SecurityCookie = (ULONG_PTR)&__security_cookie,
  .SEHandlerTable = SEHANDLER_TABLE,
  .SEHandlerCount = SEHANDLER_COUNT,
  .GuardCFCheckFunctionPointer = CFGUARD_POINTER(__guard_check_icall_fptr),
  .GuardCFDispatchFunctionPointer = CFGUARD_DISPATCH_PTR,
  .GuardCFFunctionTable = CFGUARD_POINTER(__guard_fids_table),
  .GuardCFFunctionCount = CFGUARD_POINTER(__guard_fids_count),
  .__GuardFlags = CFGUARD_POINTER(__guard_flags),
  /* ... */
  .GuardAddressTakenIatEntryTable = CFGUARD_POINTER(__guard_iat_table),
  .GuardAddressTakenIatEntryCount = CFGUARD_POINTER(__guard_iat_count),
  .GuardLongJumpTargetTable = CFGUARD_POINTER(__guard_longjmp_table),
  .GuardLongJumpTargetCount = CFGUARD_POINTER(__guard_longjmp_count),
  /* ... */
  .CHPEMetadataPointer = CHPE_POINTER,
  /* ... */
  .EnclaveConfigurationPointer = ENCLAVE_POINTER,
  /* ... */
  .GuardEHContinuationTable = CFGUARD_POINTER(__guard_eh_cont_table),
  .GuardEHContinuationCount = CFGUARD_POINTER(__guard_eh_cont_count),
  /* ... */
};
