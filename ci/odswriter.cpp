/*
 * Sorgente gemello di dbgcapture.exe. Il runner non ha sempre una console (pythonw), e in
 * quel caso OutputDebugStringW dal processo di test puo' non raggiungere il listener:
 * scrivendo da un eseguibile console separato si prova la stessa strada dei veri writer.
 */

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

int wmain(int argc, wchar_t* argv[]) {
    OutputDebugStringW(argc > 1 ? argv[1] : L"LAB-ODS-WRITER");
    return 0;
}
