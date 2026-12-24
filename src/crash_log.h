#ifndef SDIO_CRASH_LOG_H
#define SDIO_CRASH_LOG_H
// Local crash evidence: logs\crash-<UTC time>.txt and .dmp beside the EXE. Never uploaded.
#ifdef _WIN32
#include <windows.h>
#include <exception>
#include "app_version.h"
namespace CrashLog {
typedef BOOL (WINAPI *DumpWriter)(HANDLE,DWORD,HANDLE,int,void*,void*,void*);
#include <pshpack4.h>
struct PackedDumpException {DWORD thread;EXCEPTION_POINTERS *pointers;BOOL client;};
#include <poppack.h>
struct State {wchar_t folder[MAX_PATH];DumpWriter writer;LONG entered;};
inline State &state(){static State value={};return value;}
inline void put(HANDLE file,const char *text){DWORD done=0;WriteFile(file,text,lstrlenA(text),&done,0);}
inline HANDLE create(const wchar_t *extension){
    SYSTEMTIME now;GetSystemTime(&now);wchar_t path[MAX_PATH+64];
    wsprintfW(path,L"%s\\crash-%04u%02u%02u-%02u%02u%02u-%lu%s",state().folder,now.wYear,now.wMonth,now.wDay,now.wHour,now.wMinute,now.wSecond,GetCurrentProcessId(),extension);
    return CreateFileW(path,GENERIC_WRITE,FILE_SHARE_READ,0,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,0);
}
inline LONG WINAPI handle(EXCEPTION_POINTERS *info){
    // The process state is damaged here: fixed buffers and Win32 calls only.
    if(InterlockedExchange(&state().entered,1))return EXCEPTION_CONTINUE_SEARCH;
    CreateDirectoryW(state().folder,0);
    HANDLE text=create(L".txt");
    if(text!=INVALID_HANDLE_VALUE){
        char line[1024];const EXCEPTION_RECORD *record=info->ExceptionRecord;
        OSVERSIONINFOW os={};os.dwOSVersionInfoSize=sizeof(os);
        typedef LONG (WINAPI *VersionReader)(OSVERSIONINFOW*);
        VersionReader reader=reinterpret_cast<VersionReader>(reinterpret_cast<void*>(GetProcAddress(GetModuleHandleW(L"ntdll.dll"),"RtlGetVersion")));
        if(reader)reader(&os);
        MEMORY_BASIC_INFORMATION memory={};char module[MAX_PATH]="unknown";ULONG_PTR base=0;
        if(VirtualQuery(record->ExceptionAddress,&memory,sizeof(memory)) && memory.AllocationBase){
            base=reinterpret_cast<ULONG_PTR>(memory.AllocationBase);char full[MAX_PATH]={};
            const DWORD size=GetModuleFileNameA(static_cast<HMODULE>(memory.AllocationBase),full,MAX_PATH-1);
            if(size){const char *name=full;for(const char *p=full;*p;++p)if(*p=='\\')name=p+1;lstrcpynA(module,name,MAX_PATH);}
        }
        wsprintfA(line,"Snappy Driver Installer Modern " SDIO_APP_VERSION "\r\nWindows %lu.%lu.%lu\r\nException 0x%08lX\r\nModule %s + 0x%08lX\r\nThread %lu\r\n",
            os.dwMajorVersion,os.dwMinorVersion,os.dwBuildNumber,record->ExceptionCode,module,
            static_cast<DWORD>(reinterpret_cast<ULONG_PTR>(record->ExceptionAddress)-base),GetCurrentThreadId());
        put(text,line);
        if(record->ExceptionCode==EXCEPTION_ACCESS_VIOLATION && record->NumberParameters>=2){
            wsprintfA(line,"Access %s 0x%08lX\r\n",record->ExceptionInformation[0]==0?"read":record->ExceptionInformation[0]==1?"write":"execute",static_cast<DWORD>(record->ExceptionInformation[1]));put(text,line);
        }
        CloseHandle(text);
    }
    if(state().writer){
        HANDLE dump=create(L".dmp");
        if(dump!=INVALID_HANDLE_VALUE){
            PackedDumpException details={GetCurrentThreadId(),info,FALSE};
            state().writer(GetCurrentProcess(),GetCurrentProcessId(),dump,0,&details,0,0);CloseHandle(dump);
        }
    }
    return EXCEPTION_CONTINUE_SEARCH; // Windows still shows its own error report.
}
// An escaped C++ exception ends in abort(), which bypasses the filter below.
inline void terminated(){RaiseException(0xE0534449,EXCEPTION_NONCONTINUABLE,0,0);for(;;)ExitProcess(3);}
inline void install(){
    wchar_t *folder=state().folder;const DWORD size=GetModuleFileNameW(0,folder,MAX_PATH);
    if(!size || size>=MAX_PATH-8)return;
    DWORD end=size;while(end && folder[end-1]!=L'\\')--end;
    lstrcpyW(folder+end,L"logs");
    // System directory only: a dbghelp.dll beside a portable EXE must not be loaded.
    wchar_t library[MAX_PATH+16];const UINT length=GetSystemDirectoryW(library,MAX_PATH);
    if(length && length<MAX_PATH){lstrcatW(library,L"\\dbghelp.dll");
        if(HMODULE module=LoadLibraryW(library))state().writer=reinterpret_cast<DumpWriter>(reinterpret_cast<void*>(GetProcAddress(module,"MiniDumpWriteDump")));}
    SetUnhandledExceptionFilter(handle);std::set_terminate(terminated);
}
}
#else
namespace CrashLog {inline void install(){}}
#endif
#endif
