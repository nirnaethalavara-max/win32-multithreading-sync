#include <windows.h>
#include <stdio.h>

// Глябальныя зменныя для сувязі паміж патокамі
HWND g_hMsgBox = NULL;
BOOL g_bWaitExceeded = FALSE;

// Хук для перахопу моманту стварэння MessageBox
LRESULT CALLBACK CBTProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HCBT_ACTIVATE) { // Акно стала актыўным (з'явілася)
        g_hMsgBox = (HWND)wParam;
    }
    return CallNextHookEx(NULL, nCode, wParam, lParam);
}

// Паток-назіральнік: чакае 15 секунд і закрывае акно, калі карыстальнік маўчыць
DWORD WINAPI WatchdogThread(LPVOID lpParam) {
    DWORD startTime = GetTickCount();

    // Чакаем, пакуль MessageBox з'явіцца (max 1 сек)
    while (g_hMsgBox == NULL && (GetTickCount() - startTime < 1000)) Sleep(10);

    if (g_hMsgBox != NULL) {
        // Чакаем 15 секунд адказу карыстальніка
        Sleep(15000);

        // Калі акно ўсё яшчэ існуе — закрываем яго як RETRY
        if (IsWindow(g_hMsgBox)) {
            printf("[Watchdog] Час вычарпаны. Аўтаматычны RETRY...\n");
            PostMessage(g_hMsgBox, WM_COMMAND, IDRETRY, 0);
        }
    }
    return 0;
}

int main() {
    SetConsoleOutputCP(1251);

    // 1. Ствараем таймер
    HANDLE hTimer = CreateWaitableTimer(NULL, FALSE, NULL);
    if (!hTimer) return 1;

    // 2. Ініцыялізуем час (ТОЛЬКІ ПАСЛЯ стварэння зменнай)
    LARGE_INTEGER liDueTime;
    liDueTime.QuadPart = -150000000LL; // 15 секунд (адмоўнае = адноснае)

    int iCallCount = 1;
    printf("Праграма запушчана. Чаканне...\n");

    while (TRUE) {
        // 3. Усталёўваем таймер як АДНАРАЗОВЫ (трэці параметр = 0)
        // Гэта гарантуе, што адлік пачнецца менавіта зараз
        if (!SetWaitableTimer(hTimer, &liDueTime, 0, NULL, NULL, 0)) break;

        // Чакаем сігналу таймера (паток засынае тут на 15 сек)
        WaitForSingleObject(hTimer, INFINITE);

        wchar_t msg[256];
        swprintf_s(msg, L"Выклік нумар %d.\nПрацягнуць – RETRY.\nЗавершыць работу - ABORT.", iCallCount);

        g_hMsgBox = NULL;
        HANDLE hWatchThread = CreateThread(NULL, 0, WatchdogThread, NULL, 0, NULL);
        HHOOK hHook = SetWindowsHookEx(WH_CBT, CBTProc, NULL, GetCurrentThreadId());

        // MessageBox блакуе паток да націску кнопкі або спрацоўкі назіральніка
        int result = MessageBoxW(NULL, msg, L"Таймер T3", MB_ABORTRETRYIGNORE | MB_ICONQUESTION);

        UnhookWindowsHookEx(hHook);
        if (hWatchThread) {
            // Калі карыстальнік націснуў сам, паток-назіральнік трэба прымусова спыніць, 
            // каб ён не закрыў наступнае акно пазней.
            TerminateThread(hWatchThread, 0);
            CloseHandle(hWatchThread);
        }

        if (result == IDABORT) {
            printf("Атрымана каманда ABORT. Выхад...\n");
            break;
        }

        printf("Крок %d пройдзены (RETRY).\n", iCallCount);
        iCallCount++;

        // Пасля гэтага цыкл вернецца ў пачатак і зноў завядзе таймер на 15 сек
    }

    CloseHandle(hTimer);
    return 0;
}

