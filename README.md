# win32-multithreading-sync — Кіраванне патокамі і сінхранізацыя ў Win32 API

*[Беларуская](#беларуская) | [English](#english)*

---

## Беларуская

Навучальны дэсктопны праект на мове **C++** з выкарыстаннем **Win32 API** (Visual Studio, практычная работа № 2–2.2–3), прысвечаны стварэнню патокаў, кіраванню іх жыццёвым цыклам, сінхранізацыі доступу да агульных рэсурсаў праз м'ютэкс і працы з сістэмнымі таймерамі.

### Функцыянал праграмы

#### 1. Кіраванне патокамі (`CreateThread` / `TerminateThread`)
* **Стварэнне актыўных патокаў (`IDM_THR1_CREATE`, `IDM_THR2_CREATE`):** запуск першага і другога працоўных патокаў, якія выводзяць бягучыя радкі з персанальнымі данымі і ідэнтыфікатарам патоку ў кліенцкую вобласць акна (`TextOut`).
* **Стварэнне прыпыненага патоку (`IDM_THR1_CREATE_SUSP`):** запуск патоку 1 у замарожаным стане са сцягам `CREATE_SUSPENDED`.
* **Прыпыненне і аднаўленне (`IDM_THR1_SUSP`, `IDM_THR1_RESUME`):** кіраванне выкананнем патоку праз `SuspendThread` і `ResumeThread`.
* **Прымусовае завяршэнне (`IDM_THREAD1_KILL`):** спыненне працы патоку 1 праз `TerminateThread`, вызваленне дэскрыптара (`CloseHandle`) і ачыстка вобласці адмалёўкі (`InvalidateRect`).
* **Змяненне прыярытэтаў (`IDM_THREAD1_INCR_PR`, `IDM_THREAD1_DECR_PR`):** дынамічнае павышэнне і паніжэнне адноснага прыярытэту патоку 1 (`GetThreadPriority`, `SetThreadPriority`).
* **Паток анімацыі (`IDM_ANIMATION_START`):** запуск асобнага трэцяга патоку для фонавай графічнай анімацыі ў акне.

#### 2. Сінхранізацыя патокаў (`Mutex`)
* **Узаемнае выключэнне (`CreateMutex` / `WaitForSingleObject` / `ReleaseMutex`):** выкарыстанне аб'екта ядра `Mutex` для сінхранізацыі серыйнага вываду радкоў рознымі патокамі ў адзіны кантэкст прылады (`HDC`).
* **Кіраванне рэжымам сінхранізацыі (`IDM_SYNC_ON`, `IDM_SYNC_OFF`):** магчымасць уключаць і адключаць сінхранізацыю ў рэальным часе для нагляднага параўнання ўпарадкаванага і канкурэнтнага вываду.

#### 3. Дыялог інфармацыі пра патокі (`Info`)
Мадальнае дыялогавае акно (`DialogBox`), якое адлюстроўвае параметры абранага патоку (першаснага патоку, патоку 1 або патоку 2):
* дэскрыптар (`HANDLE`) і ідэнтыфікатар патоку (`TID`);
* бягучы стан патоку і прыярытэт выканання;
* лічыльнік выкананых цыклаў («прабегаў») радка.

#### 4. Сістэмны таймер і хук перахопу вокнаў (модуль `T3`)
Асобны кансольны модуль, які дэманструе сінхранізацыю па часе і аўтаматызацыю інтэрфейсу:
* **Таймер чакання (`CreateWaitableTimer`, `SetWaitableTimer`):** перыядычны выклік дыялогавага акна па заканчэнні зададзенага інтэрвалу часу (15 секунд).
* **Паток-назіральнік (`WatchdogThread`) і CBT-хук (`SetWindowsHookEx`):** перахоп моманту актывацыі `MessageBox` (`WH_CBT`) і аўтаматычнае націсканне кнопкі `RETRY` (`PostMessage` з `WM_COMMAND`), калі карыстальнік не адказвае на працягу 15 секунд.

### Структура рашэння
* **`SpPr2-2.2-3/`** — галоўнае Win32 GUI-прыкладанне для кіравання патокамі, іх прыярытэтамі і м'ютэкс-сінхранізацыяй.
* **`TimerT3/`** — кансольны модуль працы з `WaitableTimer`, патокам-назіральнікам і хукам `WH_CBT`.

### Тэхналогіі і патрабаванні
* **Мова:** C++
* **API:** Windows API (Multithreading, Synchronization Objects, GDI, Hooks, Waitable Timers)
* **Асяроддзе распрацоўкі:** Microsoft Visual Studio (Windows SDK 10.0)
* **Платформы зборкі:** `x64`, `Win32` (`Debug` / `Release`)

### Зборка і запуск
1. Клануйце рэпазіторый або спампуйце архіў з кодам.
2. Адкрыйце файл рашэння (`.sln`) у **Visual Studio**.
3. Абярыце патрэбную канфігурацыю (`Debug` / `Release`) і платформу (`x64` або `Win32`).
4. Націсніце `Ctrl + F5` для зборкі і запуску прыкладання.

---

## English

An educational **C++** desktop project built with the **Win32 API** in Visual Studio (Lab Work #2–2.2–3), demonstrating thread creation, lifecycle management, mutex-based resource synchronization, and waitable timers in Windows.

### Features Overview

#### 1. Thread Management (`CreateThread` / `TerminateThread`)
* **Active Worker Threads (`IDM_THR1_CREATE`, `IDM_THR2_CREATE`):** spawns the first and second worker threads that render scrolling text strings with custom metadata and thread IDs to the client area (`TextOut`).
* **Suspended Thread Creation (`IDM_THR1_CREATE_SUSP`):** creates Thread 1 in a suspended state using the `CREATE_SUSPENDED` flag.
* **Execution Control (`IDM_THR1_SUSP`, `IDM_THR1_RESUME`):** pauses and resumes thread execution via `SuspendThread` and `ResumeThread`.
* **Thread Termination (`IDM_THREAD1_KILL`):** terminates Thread 1 via `TerminateThread`, closes its handle (`CloseHandle`), and clears the drawing region (`InvalidateRect`).
* **Priority Adjustment (`IDM_THREAD1_INCR_PR`, `IDM_THREAD1_DECR_PR`):** dynamically increases or decreases Thread 1 priority (`GetThreadPriority`, `SetThreadPriority`).
* **Animation Thread (`IDM_ANIMATION_START`):** launches a dedicated third worker thread for background graphical animation.

#### 2. Thread Synchronization (`Mutex`)
* **Mutual Exclusion (`CreateMutex` / `WaitForSingleObject` / `ReleaseMutex`):** uses a kernel `Mutex` object to synchronize batched string rendering across multiple threads sharing a single device context (`HDC`).
* **Live Synchronization Toggle (`IDM_SYNC_ON`, `IDM_SYNC_OFF`):** enables or disables mutex locking at runtime to compare synchronized vs. concurrent rendering behavior.

#### 3. Thread Inspection Dialog (`Info`)
A modal dialog box (`DialogBox`) displaying runtime details for the primary thread, Thread 1, or Thread 2:
* thread handle (`HANDLE`) and thread identifier (`TID`);
* current execution state and priority level;
* completed string iteration counter.

#### 4. Waitable Timer & CBT Hook (`T3` Module)
A companion console module demonstrating time-based synchronization and UI automation:
* **Waitable Timer (`CreateWaitableTimer`, `SetWaitableTimer`):** triggers a prompt dialog after a fixed 15-second interval.
* **Watchdog Thread & CBT Hook (`SetWindowsHookEx`):** intercepts `MessageBox` activation (`WH_CBT`) and automatically posts an `IDRETRY` command (`PostMessage` / `WM_COMMAND`) if no user input is received within 15 seconds.

### Solution Structure
* **`SpPr2-2.2-3/`** — Main Win32 GUI application for multithreading, priority control, and mutex synchronization.
* **`TimerT3/`** — Console module implementing `WaitableTimer`, a watchdog thread, and a `WH_CBT` hook.

### Tech Stack & Requirements
* **Language:** C++
* **API:** Windows API (Multithreading, Synchronization Objects, GDI, Hooks, Waitable Timers)
* **IDE:** Microsoft Visual Studio (Windows SDK 10.0)
* **Build Platforms:** `x64`, `Win32` (`Debug` / `Release`)

### Build & Run
1. Clone the repository or download the source archive.
2. Open the `.sln` solution file in **Visual Studio**.
3. Select the desired configuration (`Debug` / `Release`) and platform (`x64` or `Win32`).
4. Press `Ctrl + F5` to build and run the application.
