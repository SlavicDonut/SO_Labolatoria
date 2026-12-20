#include <windows.h>
#include <wchar.h>
#include <Lmcons.h>

#define BUFF_SIZE 1024

int main(void) {
    //bufor dla wypisania tekstu
    wchar_t buffer[BUFF_SIZE];
    int currentBufferLine = 0;

    //zmienna do sprawdzania wyniku operacji
    long result = 0;

    //zmienne dla nazwy aktualnego katalogu
    wchar_t directoryName[MAX_PATH];
    DWORD directoryNameLen;

//----------------------------------------------------------------------

    //pobieranie informaci o katalogu
    directoryNameLen = GetCurrentDirectoryW(MAX_PATH, directoryName);
    if (directoryNameLen == 0 || directoryNameLen > MAX_PATH) {
        wprintf(L"Failed to read directory name %ld", GetLastError());
        return 1;
    }

    swprintf(buffer, BUFF_SIZE, L"Current directory: %ls", directoryName);
    MessageBoxW(NULL, buffer, L"Screen size", MB_OK | MB_ICONINFORMATION);

    return 0;
}