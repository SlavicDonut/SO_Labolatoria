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

    //zmienne dla nazwy użytkowkika
    wchar_t username[UNLEN+1];
    DWORD usernameSize = sizeof(username) / sizeof(wchar_t);

    //zmienne dla informacji o procesorze
    HKEY key;
    DWORD processorInfoSize = MAX_PATH;
    DWORD processorSpeed = MAX_PATH;

    //zmienne dla pamieci
    MEMORYSTATUSEX memoryStatus = {0};
    memoryStatus.dwLength = sizeof(memoryStatus);

    //zmienne dla nazwy aktualnego katalogu
    wchar_t directoryName[MAX_PATH];
    DWORD directoryNameLen;

//----------------------------------------------------------------------

    //pobieranie nazwy uzytkownika
    result = GetUserNameW(username, &usernameSize);

    if (result == 0) {
        wprintf(L"Failed to get username");
        return 1;
    }

    //otwieranie uchwytu
    result = RegOpenKeyExW(HKEY_LOCAL_MACHINE,
        L"HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0", 0, KEY_READ, &key);

    if (result != ERROR_SUCCESS) {
        wprintf(L"RegOpenKeyExW() failed %ld", GetLastError());
        return 1;
    }

    //pobieranie predkosci procesora
    result = RegQueryValueExW(key, L"~MHz", NULL, NULL, (LPBYTE) &processorSpeed, &processorInfoSize);

    if (result != ERROR_SUCCESS) {
        wprintf(L"RegQueryValueExW() failed %ld", GetLastError());
        return 1;
    }

    //zamykanie uchwytu
    result = RegCloseKey(key);

    if (result != ERROR_SUCCESS) {
        wprintf(L"Failed to close registry handle %ld", GetLastError());
        return 1;
    }


    //pobieranie informacji o pamieci
    result = GlobalMemoryStatusEx(&memoryStatus);

    if (result == 0) {
        wprintf(L"Failed to read memory status %ld", GetLastError());
        return 1;
    }


    //pobieranie informaci o katalogu
    directoryNameLen = GetCurrentDirectoryW(MAX_PATH, directoryName);
    if (directoryNameLen == 0 || directoryNameLen > MAX_PATH) {
        wprintf(L"Failed to read directory name %ld", GetLastError());
        return 1;
    }

    swprintf(buffer, BUFF_SIZE, L"Username: %ls\nCPU Speed: %dMHz\nMemory in use: %ld percent\nCurrent directory: %ls", username, processorSpeed, memoryStatus.dwMemoryLoad, directoryName);
    MessageBoxW(NULL, buffer, L"Screen size", MB_OK | MB_ICONINFORMATION);

    return 0;
}