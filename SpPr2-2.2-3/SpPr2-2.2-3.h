#pragma once
#include "framework.h"
#include "resource.h"

#define MAX_LOADSTRING 100


struct THREAD_PARAM
{
	int Num; //Номер потока (1,2)
	UINT XPos; //Позиция X области вывода
	UINT YPos; //Позиция Y области вывода
	HWND hWnd; //Дескриптор окна вывода
};

// Глобальные переменные:
extern HINSTANCE hInst;                                // текущий экземпляр
extern WCHAR szTitle[MAX_LOADSTRING];                  // Текст строки заголовка
extern WCHAR szWindowClass[MAX_LOADSTRING];            // имя класса главного окна
extern UINT g_uXPos, g_uYPos;
extern THREAD_PARAM ThrParam1;
extern THREAD_PARAM ThrParam2;
extern DWORD dwThreadId[4];
extern HANDLE hMute;
extern int g_uThCount;
extern HANDLE hThreads[4];
extern int g_SelectedThread;

// Отправить объявления функций, включенных в этот модуль кода:
ATOM                MyRegisterClass(HINSTANCE);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);
DWORD WINAPI		ThreadFunc1(PVOID);
INT_PTR CALLBACK	Info(HWND, UINT, WPARAM, LPARAM);
DWORD WINAPI		ThreadFuncAnim(PVOID);