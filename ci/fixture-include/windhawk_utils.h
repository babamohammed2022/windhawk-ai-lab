#pragma once
#include <windows.h>
#include <cstddef>
#define Wh_Log(...) ((void)0)
struct WH_GET_URL_CONTENT_OPTIONS { size_t size; const wchar_t* targetFilePath; };
struct WH_URL_CONTENT { int statusCode; };
extern const WH_URL_CONTENT* Wh_GetUrlContent(const wchar_t*,const WH_GET_URL_CONTENT_OPTIONS*);
extern void Wh_FreeUrlContent(const WH_URL_CONTENT*);
extern int Wh_GetIntSetting(const wchar_t*);
extern const wchar_t* Wh_GetStringSetting(const wchar_t*);
extern void Wh_FreeStringSetting(const wchar_t*);
extern size_t Wh_GetModStoragePath(wchar_t*,size_t);
namespace WindhawkUtils { template<class A,class B,class C> bool SetFunctionHook(A,B,C) {return true;} }

namespace WindhawkUtils { using WH_SUBCLASSPROC=LRESULT(CALLBACK*)(HWND,UINT,WPARAM,LPARAM,DWORD_PTR); inline BOOL SetWindowSubclassFromAnyThread(HWND,WH_SUBCLASSPROC,DWORD_PTR){return FALSE;} inline void RemoveWindowSubclassFromAnyThread(HWND,WH_SUBCLASSPROC){} }
