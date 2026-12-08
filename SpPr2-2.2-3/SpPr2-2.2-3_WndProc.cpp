
#include "SpPr2-2.2-3.h"

UINT g_uXPos = 10;
UINT g_uYPos = 50;

int g_uThCount = 0;
int g_SelectedThread = 0; // 0 - асноўны, 1 - паток 1, 2 - паток 2
bool g_bUseSync = true; // Па змаўчанні сінхранізацыя ўключана



THREAD_PARAM ThrParam1 = { 1, g_uXPos, g_uYPos, nullptr };
THREAD_PARAM ThrParam2 = { 2, g_uXPos, g_uYPos + 24, nullptr };
THREAD_PARAM AnimParam = { 3, 0, 0, nullptr }; // Індэкс 3 для анімацыі
DWORD dwThreadId[4];
HANDLE hThreads[4];


void for_delay(int param)
{
    double x, y, z; x = 2.0; y = 3.0;
    for (int i = 0; i < param; i++)
    {
        z = x * y - 1; z = z + 1;
    }
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_COMMAND:
    {
        int wmId = LOWORD(wParam);
        // Разобрать выбор в меню:
        switch (wmId)
        {
        case IDM_THR1_CREATE:
        {
            ThrParam1.hWnd = hWnd;
            if (dwThreadId[1] == 0)
            {
                hThreads[1] = CreateThread(NULL, 0, ThreadFunc1, (LPVOID)&ThrParam1, 0, &dwThreadId[1]);
                g_uThCount++;
            }
            else (MessageBox(hWnd, L"Паток 1 ўжо створаны!", L"", MB_OK));
        }
            break;
        case IDM_THR2_CREATE:
        {
            ThrParam2.hWnd = hWnd;
            hThreads[2] = CreateThread(NULL, 0, ThreadFunc1, (LPVOID)&ThrParam2, 0, &dwThreadId[2]);
            g_uThCount++;
        }
        break;
        case IDM_THR1_CREATE_SUSP:
        {
            ThrParam1.hWnd = hWnd;
            if (dwThreadId[1] == 0)
            {
                hThreads[1] = CreateThread(NULL, 0, ThreadFunc1, (LPVOID)&ThrParam1, CREATE_SUSPENDED, &dwThreadId[1]);
                g_uThCount++;
            }
            else (MessageBox(hWnd, L"Паток 1 ўжо створаны!", L"", MB_OK));
        }
            break;
        case IDM_THR1_SUSP:
            if (hThreads[1] != NULL)
            {
                SuspendThread(hThreads[1]);
            }
            break;
        case IDM_THR1_RESUME:
            if (hThreads[1] != NULL)
            {
                ResumeThread(hThreads[1]);
            }
            break;
        case IDM_THREAD1_KILL:
        {
            if (hThreads[1] != NULL)
            {
                TerminateThread(hThreads[1], 0); // Прымусова забіваем
                CloseHandle(hThreads[1]);        // Вызваляем рэсурс хэндла
                hThreads[1] = NULL;
                dwThreadId[1] = 0;              // Цяпер IF (dwThreadId == 0) прапусціць стварэнне новага
                g_uThCount--;
                InvalidateRect(hWnd, NULL, TRUE); // Ачысціць экран ад рэшткаў радка
            }
        }
        break;
        case IDM_THREAD1_INCR_PR:
        {
            if (hThreads[1] != NULL)
            {
                int priority = GetThreadPriority(hThreads[1]);
                if (priority < THREAD_PRIORITY_HIGHEST) // Калі яшчэ ёсць куды павышаць
                    SetThreadPriority(hThreads[1], priority + 1);
            }
        }
        break;
        case IDM_THREAD1_DECR_PR:
        {
            if (hThreads[1] != NULL)
            {
                int priority = GetThreadPriority(hThreads[1]);
                if (priority > THREAD_PRIORITY_LOWEST) // Калі яшчэ ёсць куды паніжаць
                    SetThreadPriority(hThreads[1], priority - 1);
            }
        }
        break;
        case IDM_PRIMARY_THREAD:
        {
            g_SelectedThread = 0;
            DialogBox(hInst, MAKEINTRESOURCE(IDD_DIALOG1), hWnd, Info);
        }
        break;
        case IDM_THREAD1:
        {
            g_SelectedThread = 1;
            DialogBox(hInst, MAKEINTRESOURCE(IDD_DIALOG1), hWnd, Info);
        }
        break;
        case IDM_THREAD2:
        {
            g_SelectedThread = 2;
            DialogBox(hInst, MAKEINTRESOURCE(IDD_DIALOG1), hWnd, Info);
        }
        break;
        case IDM_ANIMATION_START:
        {
            AnimParam.hWnd = hWnd;
            if (hThreads[3] == NULL)
            {
                hThreads[3] = CreateThread(NULL, 0, ThreadFuncAnim, (LPVOID)&AnimParam, 0, &dwThreadId[3]);
                g_uThCount++;
            }
            break;
        }
        case IDM_SYNC_ON:
            g_bUseSync = true;
            break;

        case IDM_SYNC_OFF:
            g_bUseSync = false;
            break;

        case IDM_ABOUT:
            DialogBox(hInst, MAKEINTRESOURCE(IDD_DIALOG1), hWnd, About);
            break;
        case IDM_EXIT:
            DestroyWindow(hWnd);
            break;
        default:
            return DefWindowProc(hWnd, message, wParam, lParam);
        }
       
    }
    break;
    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);
        // TODO: Добавьте сюда любой код прорисовки, использующий HDC...
        EndPaint(hWnd, &ps);
    }
    break;
    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

//Функция, выполняемая в каждом
// отдельном потоке (функция потока)
//Обеспечивает вывод бегущей строки
DWORD WINAPI ThreadFunc1(PVOID pvParam)
{
    THREAD_PARAM* pThrParam; //Локальная переменная для параметра
    pThrParam = (THREAD_PARAM*)pvParam;
#define MAXCHAR 100
    TCHAR CreepStr[MAXCHAR]; //Буфер для символов строки
    TCHAR buf[MAXCHAR] = { 0 }; //Рабочий буфер для циклического сдвига
    int begIndex; // индекс начала выводимой последовательности
    int SLen = 0; //Длина строки
    RECT rc;
    HDC hDC;
    int cRun = 0; //Счетчик «пробегов» строки
    int N = 5; // Размер серии из «пробегов»
    //Формирование текста бегущей строки
    wsprintf(CreepStr, TEXT("#### 50321, Каханоўская, № %d, ідэнтыфікатар - 0x%08X. >>>>>"),
        pThrParam->Num, dwThreadId[pThrParam->Num]);
    // Длинна строки
    SLen = begIndex = lstrlen(CreepStr);
    lstrcpy(buf, CreepStr);
    // Задание прямоугольной области вывода
    GetClientRect(pThrParam->hWnd, &rc);
    rc.top = pThrParam->YPos;
    rc.left = pThrParam->XPos;
    rc.right = rc.right - pThrParam->XPos;
    // Получение контекста для вывода строки
    hDC = GetDC(pThrParam->hWnd);
    TCHAR c;
    // Бесконечный цикл вывода строк сериями по N строк
    while (TRUE)
    {
        if (g_bUseSync)
        {//Взаимное исключение одновременного вывода
        //серии строк более чем одним потоком
            WaitForSingleObject(hMute, INFINITE);
        }
        ////////////////////////////////////////////////////
        //InvalidateRect(pThrParam->hWnd, &rc, TRUE);
        //
        //Cдвиг символов в рабочем буфере на одну позицию
        for (int j = 0; j < SLen; j++)
        {
            for (int i = 0; i <= j; i++)//Цикл сдвига
            {
                buf[j - i] = CreepStr[SLen - i];
                TextOut(hDC, rc.left, rc.top, &buf[0], j);
            }
            Sleep(200);
        }
        //Конец цикла полного первого «пробега» строки
        ///////////////////////////////////////////////////
        cRun = 1;
        TCHAR buf1[100];
        wsprintf(buf1, TEXT("№ %d Прабегаў %d"), pThrParam->Num, cRun);
        TextOut(hDC, rc.left, rc.bottom - 70 + 20 * pThrParam->Num, buf1, 15);
        while (cRun < N)//Цикл вывода серии из N-1 строк
        {
            //Цикл продвижения строки на символ слева направо
            for (int j = 0; j < SLen; j++)
            {
                //Cдвиг символов в рабочем буфере на одну позицию
                c = buf[SLen - 1];
                for (int i = SLen; i > 0; i--)//Цикл сдвига
                    buf[i] = buf[i - 1];
                buf[0] = c;
                //Ввывод строки
                TextOut(hDC, rc.left, rc.top, buf, SLen);
                Sleep(200); //приостановка потока на 200 мсек -
                // замедление "вращения" цикла
                // Альтернативный" подход - замедление "вращения" цикла
                // без отказа от остатка кванта путем выполнения
                // for_delay(10000000);
                // Позволяет наблюдать эффект от изменения приоритета потока.
                // Здесь for_delay(mywait) - любая работа, занимающая
                // процессор на некоторое время
            } //Конец цикла полного однократного «пробега» строки
            wsprintf(buf1, TEXT("№ %d Прабегаў %d"), pThrParam->Num, cRun);
            TextOut(hDC, rc.left, rc.bottom - 70 + 20 * pThrParam->Num, buf1, 16);
            cRun++;
        }//Конец цикла вывода серии строк
        //конец критического участка кода – вывод серии строк
        if (g_bUseSync)
        {
            ReleaseMutex(hMute); // Аддаем ключ толькі калі мы яго бралі
        }
    }
    return 0;
}

INT_PTR CALLBACK Info(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
    {
        HANDLE hTarget;
        DWORD dwTargetId;
        TCHAR info[256];

        // Вызначаем аб'ект апытання
        if (g_SelectedThread == 0) {
            hTarget = GetCurrentProcess(); // Для першаснага патоку ў межах працэсу
            DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(), &hTarget, 0, FALSE, DUPLICATE_SAME_ACCESS);
            dwTargetId = GetCurrentThreadId();
        }
        else {
            hTarget = hThreads[g_SelectedThread];
            dwTargetId = dwThreadId[g_SelectedThread];
        }

        if (hTarget == NULL) {
            wsprintf(info, L"Паток № %d не створаны", g_SelectedThread);
            SendDlgItemMessage(hDlg, IDC_LIST1, LB_ADDSTRING, 0, (LPARAM)info);
        }
        else {
            // 3.8.1 Ідэнтыфікатар і 3.8.2 Дэскрыптар
            wsprintf(info, L"ID: %u | Handle: 0x%X", dwTargetId, hTarget);
            SendDlgItemMessage(hDlg, IDC_LIST1, LB_ADDSTRING, 0, (LPARAM)info);

            // 3.8.3 Стан (Актыўны / Завершаны / Чаканне)
            DWORD exitCode;
            GetExitCodeThread(hTarget, &exitCode);
            DWORD waitResult = WaitForSingleObject(hTarget, 0);

            const wchar_t* status = L"Актыўны";
            if (exitCode != STILL_ACTIVE) status = L"Завершаны";
            else if (waitResult == WAIT_TIMEOUT) status = L"Актыўны (выконваецца)";
            // Заўвага: Дакладны стан "Чаканне" (Suspended) праз WinAPI без Kernel-функцый вызначыць складана, 
            // але звычайна лічыцца Active, калі не завершаны.

            wsprintf(info, L"Стан: %s (Код: %d)", status, exitCode);
            SendDlgItemMessage(hDlg, IDC_LIST1, LB_ADDSTRING, 0, (LPARAM)info);

            // 3.8.4 Прыярытэт
            wsprintf(info, L"Прыярытэт: %d", GetThreadPriority(hTarget));
            SendDlgItemMessage(hDlg, IDC_LIST1, LB_ADDSTRING, 0, (LPARAM)info);

            // 3.8.5 Час працы (Разлік)
           // 3.8.5 Разлік часу працы з моманту стварэння
            FILETIME ct, et, kt, ut, ftNow;
            GetThreadTimes(hTarget, &ct, &et, &kt, &ut); // Атрымліваем час стварэння (ct)
            GetSystemTimeAsFileTime(&ftNow);             // Атрымліваем бягучы час

            // Пераводзім FILETIME у 64-бітныя лікі для матэматыкі
            ULARGE_INTEGER start, now;
            start.LowPart = ct.dwLowDateTime;
            start.HighPart = ct.dwHighDateTime;
            now.LowPart = ftNow.dwLowDateTime;
            now.HighPart = ftNow.dwHighDateTime;

            // Разлічваем розніцу ў секундах
            // 10 000 000 інтэрвалаў па 100 нс = 1 секунда
            ULONGLONG diffSeconds = (now.QuadPart - start.QuadPart) / 10000000;

            // Калі паток ужо завершаны, трэба лічыць час да моманту завяршэння (et)
            if (exitCode != STILL_ACTIVE) {
                ULARGE_INTEGER end;
                end.LowPart = et.dwLowDateTime;
                end.HighPart = et.dwHighDateTime;
                diffSeconds = (end.QuadPart - start.QuadPart) / 10000000;
            }

            wsprintf(info, L"Час працы: %I64u сек.", diffSeconds);
            SendDlgItemMessage(hDlg, IDC_LIST1, LB_ADDSTRING, 0, (LPARAM)info);

        }
        // Калі дублявалі хэндл для асноўнага патоку - яго трэба закрыць
        if (g_SelectedThread == 0 && hTarget != NULL) CloseHandle(hTarget);

        return (INT_PTR)TRUE;
    }



    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}
DWORD WINAPI ThreadFuncAnim(PVOID pvParam)
{
    THREAD_PARAM* pParam = (THREAD_PARAM*)pvParam;
    HDC hDC = GetDC(pParam->hWnd);
    RECT rc;

    int x = 50, y = 150;      // Пачатковыя каардынаты фігуры
    int dx = 5, dy = 5;       // Крок руху (хуткасць)
    int radius = 20;          // Памер фігуры

    HBRUSH hBrush = CreateSolidBrush(RGB(255, 0, 0)); // Чырвоны колер
    SelectObject(hDC, hBrush);

    while (TRUE)
    {
        GetClientRect(pParam->hWnd, &rc);

        // Сціраем старую фігуру (замалёўваем фонам)
        // Можна выкарыстаць InvalidateRect для ўсяго акна, але гэта выкліча мільгаценне
        RECT eraseRect = { x - radius, y - radius, x + radius + 5, y + radius + 5 };
        FillRect(hDC, &eraseRect, (HBRUSH)GetClassLongPtr(pParam->hWnd, GCLP_HBRBACKGROUND));

        // Разлік новых каардынат
        x += dx;
        y += dy;

        // Адбіццё ад межаў акна
        if (x + radius >= rc.right || x - radius <= 0) dx = -dx;
        if (y + radius >= rc.bottom || y - radius <= 0) dy = -dy;

        // Малюем фігуру
        Ellipse(hDC, x - radius, y - radius, x + radius, y + radius);

        Sleep(30); // Затрымка для плыўнасці анімацыі (прыкладна 30 кадраў у сек)
    }

    DeleteObject(hBrush);
    ReleaseDC(pParam->hWnd, hDC);
    return 0;
}

