#include "AlarmWindow.h"
#include <windowsx.h>
#include <sstream>
#include <iomanip>

// Icon resource ID
#define IDI_ICON1 101

AlarmWindow::AlarmWindow() 
    : hwnd(nullptr), hListView(nullptr), hFont(nullptr), hFontTime(nullptr), 
      lastCheckedMinute(-1) {
}

AlarmWindow::~AlarmWindow() {
    if (hFont) DeleteObject(hFont);
    if (hFontTime) DeleteObject(hFontTime);
}

bool AlarmWindow::Create(HINSTANCE hInstance) {
    const wchar_t CLASS_NAME[] = L"AlarmWindowClass";
    
    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(WNDCLASSEXW);
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    // Load custom icon from resource (for window and taskbar)
    wc.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_ICON1));
    // Load small icon (for task manager and title bar)
    wc.hIconSm = (HICON)LoadImage(hInstance, MAKEINTRESOURCE(IDI_ICON1), 
                                  IMAGE_ICON, 16, 16, LR_DEFAULTCOLOR);
    
    RegisterClassExW(&wc);
    
    hwnd = CreateWindowExW(
        0,
        CLASS_NAME,
        L"TimeKeep - Smart Alarm & Timer Manager",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 800, 750,
        nullptr, nullptr, hInstance, this
    );
    
    if (!hwnd) return false;
    
    // Create fonts
    hFont = CreateFontW(18, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
    
    hFontTime = CreateFontW(32, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                           DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                           CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
    
    CreateControls();
    RefreshList();
    
    // Start timer to check alarms and update UI every 100ms for smoother countdown
    SetTimer(hwnd, ID_TIMER_CHECK, 100, nullptr);
    
    return true;
}

void AlarmWindow::Show(int nCmdShow) {
    // Center window on screen
    RECT rect;
    GetWindowRect(hwnd, &rect);
    int windowWidth = rect.right - rect.left;
    int windowHeight = rect.bottom - rect.top;
    
    int screenWidth = GetSystemMetrics(SM_CXSCREEN);
    int screenHeight = GetSystemMetrics(SM_CYSCREEN);
    
    int x = (screenWidth - windowWidth) / 2;
    int y = (screenHeight - windowHeight) / 2;
    
    SetWindowPos(hwnd, nullptr, x, y, 0, 0, SWP_NOSIZE | SWP_NOZORDER);
    
    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);
}

void AlarmWindow::CreateControls() {
    HINSTANCE hInstance = (HINSTANCE)GetWindowLongPtr(hwnd, GWLP_HINSTANCE);
    
    // Initialize Common Controls
    INITCOMMONCONTROLSEX icex;
    icex.dwSize = sizeof(INITCOMMONCONTROLSEX);
    icex.dwICC = ICC_LISTVIEW_CLASSES;
    InitCommonControlsEx(&icex);
    
    // Current time display
    hStaticTime = CreateWindowW(L"STATIC", L"00:00",
                                WS_CHILD | WS_VISIBLE | SS_CENTER,
                                20, 20, 740, 50,
                                hwnd, (HMENU)ID_STATIC_TIME, hInstance, nullptr);
    SendMessage(hStaticTime, WM_SETFONT, (WPARAM)hFontTime, TRUE);
    
    // List View for alarms
    hListView = CreateWindowExW(WS_EX_CLIENTEDGE, WC_LISTVIEWW, L"",
                                 WS_CHILD | WS_VISIBLE | WS_BORDER | LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS,
                                 20, 90, 745, 200,
                                 hwnd, (HMENU)ID_LISTVIEW, hInstance, nullptr);
    SendMessage(hListView, WM_SETFONT, (WPARAM)hFont, TRUE);
    ListView_SetExtendedListViewStyle(hListView, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
    
    InitListView();
    
    // Input controls
    int yPos = 410;
    
    CreateWindowW(L"STATIC", L"Jam:",
                  WS_CHILD | WS_VISIBLE,
                  20, yPos + 5, 50, 20,
                  hwnd, nullptr, hInstance, nullptr);
    
    hEditHour = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"07",
                                WS_CHILD | WS_VISIBLE | ES_NUMBER | ES_CENTER,
                                70, yPos, 50, 30,
                                hwnd, (HMENU)ID_EDIT_HOUR, hInstance, nullptr);
    SendMessage(hEditHour, WM_SETFONT, (WPARAM)hFont, TRUE);
    
    CreateWindowW(L"STATIC", L":",
                  WS_CHILD | WS_VISIBLE | SS_CENTER,
                  125, yPos + 5, 10, 20,
                  hwnd, nullptr, hInstance, nullptr);
    
    CreateWindowW(L"STATIC", L"Menit:",
                  WS_CHILD | WS_VISIBLE,
                  140, yPos + 5, 50, 20,
                  hwnd, nullptr, hInstance, nullptr);
    
    hEditMinute = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"00",
                                  WS_CHILD | WS_VISIBLE | ES_NUMBER | ES_CENTER,
                                  195, yPos, 50, 30,
                                  hwnd, (HMENU)ID_EDIT_MINUTE, hInstance, nullptr);
    SendMessage(hEditMinute, WM_SETFONT, (WPARAM)hFont, TRUE);
    
    CreateWindowW(L"STATIC", L"Label:",
                  WS_CHILD | WS_VISIBLE,
                  270, yPos + 5, 50, 20,
                  hwnd, nullptr, hInstance, nullptr);
    
    hEditLabel = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"Alarm Baru",
                                 WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL,
                                 325, yPos, 250, 30,
                                 hwnd, (HMENU)ID_EDIT_LABEL, hInstance, nullptr);
    SendMessage(hEditLabel, WM_SETFONT, (WPARAM)hFont, TRUE);
    
    // Day checkboxes
    yPos += 45;
    const wchar_t* days[] = {L"Sen", L"Sel", L"Rab", L"Kam", L"Jum", L"Sab", L"Min"};
    int xPos = 20;
    
    for (int i = 0; i < 7; i++) {
        hCheckDays[i] = CreateWindowW(L"BUTTON", days[i],
                                      WS_CHILD | WS_VISIBLE | BS_AUTOCHECKBOX,
                                      xPos, yPos, 70, 25,
                                      hwnd, (HMENU)(ID_CHECK_MON + i), hInstance, nullptr);
        SendMessage(hCheckDays[i], WM_SETFONT, (WPARAM)hFont, TRUE);
        xPos += 75;
    }
    
    // Buttons
    yPos += 40;
    
    hBtnAdd = CreateWindowW(L"BUTTON", L"\u2795 Tambah",
                            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                            20, yPos, 120, 40,
                            hwnd, (HMENU)ID_BTN_ADD, hInstance, nullptr);
    SendMessage(hBtnAdd, WM_SETFONT, (WPARAM)hFont, TRUE);
    
    hBtnEdit = CreateWindowW(L"BUTTON", L"\u270F Edit",
                             WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                             150, yPos, 120, 40,
                             hwnd, (HMENU)ID_BTN_EDIT, hInstance, nullptr);
    SendMessage(hBtnEdit, WM_SETFONT, (WPARAM)hFont, TRUE);
    
    hBtnDelete = CreateWindowW(L"BUTTON", L"\xD83D\xDDD1 Hapus",
                               WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                               280, yPos, 120, 40,
                               hwnd, (HMENU)ID_BTN_DELETE, hInstance, nullptr);
    SendMessage(hBtnDelete, WM_SETFONT, (WPARAM)hFont, TRUE);
    
    hBtnToggle = CreateWindowW(L"BUTTON", L"\xD83D\xDD14 On/Off",
                               WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                               410, yPos, 120, 40,
                               hwnd, (HMENU)ID_BTN_TOGGLE, hInstance, nullptr);
    SendMessage(hBtnToggle, WM_SETFONT, (WPARAM)hFont, TRUE);
    
    // Timer section
    yPos += 50;
    CreateWindowW(L"STATIC", L"--- TIMER ---",
                  WS_CHILD | WS_VISIBLE | SS_CENTER,
                  20, yPos, 760, 20,
                  hwnd, nullptr, hInstance, nullptr);
    
    yPos += 30;
    CreateWindowW(L"STATIC", L"Menit:",
                  WS_CHILD | WS_VISIBLE,
                  20, yPos + 5, 50, 20,
                  hwnd, nullptr, hInstance, nullptr);
    
    hEditTimerMin = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"5",
                                    WS_CHILD | WS_VISIBLE | ES_NUMBER | ES_CENTER,
                                    70, yPos, 50, 30,
                                    hwnd, (HMENU)ID_EDIT_TIMER_MIN, hInstance, nullptr);
    SendMessage(hEditTimerMin, WM_SETFONT, (WPARAM)hFont, TRUE);
    
    CreateWindowW(L"STATIC", L"Detik:",
                  WS_CHILD | WS_VISIBLE,
                  140, yPos + 5, 50, 20,
                  hwnd, nullptr, hInstance, nullptr);
    
    hEditTimerSec = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"0",
                                    WS_CHILD | WS_VISIBLE | ES_NUMBER | ES_CENTER,
                                    195, yPos, 50, 30,
                                    hwnd, (HMENU)ID_EDIT_TIMER_SEC, hInstance, nullptr);
    SendMessage(hEditTimerSec, WM_SETFONT, (WPARAM)hFont, TRUE);
    
    hBtnAddTimer = CreateWindowW(L"BUTTON", L"+ Timer",
                                 WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                                 270, yPos, 100, 30,
                                 hwnd, (HMENU)ID_BTN_ADD_TIMER, hInstance, nullptr);
    SendMessage(hBtnAddTimer, WM_SETFONT, (WPARAM)hFont, TRUE);
    
    hBtnStartTimer = CreateWindowW(L"BUTTON", L"Start",
                                   WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                                   380, yPos, 100, 30,
                                   hwnd, (HMENU)ID_BTN_START_TIMER, hInstance, nullptr);
    SendMessage(hBtnStartTimer, WM_SETFONT, (WPARAM)hFont, TRUE);
    
    hBtnStopTimer = CreateWindowW(L"BUTTON", L"Stop",
                                  WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                                  490, yPos, 100, 30,
                                  hwnd, (HMENU)ID_BTN_STOP_TIMER, hInstance, nullptr);
    SendMessage(hBtnStopTimer, WM_SETFONT, (WPARAM)hFont, TRUE);
}

void AlarmWindow::InitListView() {
    LVCOLUMNW lvc = {};
    lvc.mask = LVCF_TEXT | LVCF_WIDTH | LVCF_SUBITEM;
    
    static wchar_t colStatus[] = L"Status";
    lvc.cx = 90;
    lvc.pszText = colStatus;
    lvc.iSubItem = 0;
    SendMessageW(hListView, LVM_INSERTCOLUMNW, 0, (LPARAM)&lvc);
    
    static wchar_t colWaktu[] = L"Waktu";
    lvc.cx = 100;
    lvc.pszText = colWaktu;
    lvc.iSubItem = 1;
    SendMessageW(hListView, LVM_INSERTCOLUMNW, 1, (LPARAM)&lvc);
    
    static wchar_t colLabel[] = L"Label";
    lvc.cx = 330;
    lvc.pszText = colLabel;
    lvc.iSubItem = 2;
    SendMessageW(hListView, LVM_INSERTCOLUMNW, 2, (LPARAM)&lvc);
    
    static wchar_t colUlangi[] = L"Ulangi";
    lvc.cx = 220;
    lvc.pszText = colUlangi;
    lvc.iSubItem = 3;
    SendMessageW(hListView, LVM_INSERTCOLUMNW, 3, (LPARAM)&lvc);
}

void AlarmWindow::RefreshList() {
    ListView_DeleteAllItems(hListView);
    
    // Add all alarms
    const auto& alarms = alarmManager.getAllAlarms();
    for (const auto& alarm : alarms) {
        AddListViewItem(alarm);
    }
    
    // Add all timers
    const auto& timers = timerManager.getAllTimers();
    for (const auto& timer : timers) {
        AddTimerListViewItem(timer);
    }
}


void AlarmWindow::AddListViewItem(const Alarm& alarm) {
    LVITEMW lvi = {};
    lvi.mask = LVIF_TEXT | LVIF_PARAM;
    lvi.iItem = ListView_GetItemCount(hListView);
    lvi.lParam = alarm.id;
    lvi.pszText = LPSTR_TEXTCALLBACKW;  // Use callback initially
    int index = ListView_InsertItem(hListView, &lvi);
    
    // Set status text
    wchar_t statusText[20];
    wcscpy_s(statusText, alarm.enabled ? L"[ON]" : L"[OFF]");
    LVITEMW lvStatus = {};
    lvStatus.iSubItem = 0;
    lvStatus.pszText = statusText;
    SendMessageW(hListView, LVM_SETITEMTEXTW, index, (LPARAM)&lvStatus);
    
    // Set waktu (time)
    std::wstring timeStr = alarm.getTimeString();
    wchar_t timeText[20];
    wcscpy_s(timeText, timeStr.c_str());
    LVITEMW lvTime = {};
    lvTime.iSubItem = 1;
    lvTime.pszText = timeText;
    SendMessageW(hListView, LVM_SETITEMTEXTW, index, (LPARAM)&lvTime);
    
    // Set label
    wchar_t labelText[256];
    wcscpy_s(labelText, alarm.label.c_str());
    LVITEMW lvLabel = {};
    lvLabel.iSubItem = 2;
    lvLabel.pszText = labelText;
    SendMessageW(hListView, LVM_SETITEMTEXTW, index, (LPARAM)&lvLabel);
    
    // Set days
    std::wstring daysStr = GetDaysString(alarm);
    wchar_t daysText[256];
    wcscpy_s(daysText, daysStr.c_str());
    LVITEMW lvDays = {};
    lvDays.iSubItem = 3;
    lvDays.pszText = daysText;
    SendMessageW(hListView, LVM_SETITEMTEXTW, index, (LPARAM)&lvDays);
}

std::wstring AlarmWindow::GetDaysString(const Alarm& alarm) const {
    if (!alarm.hasRepeatDays()) {
        return L"Sekali saja";
    }
    
    std::wstring result;
    if (alarm.monday) result += L"Sen, ";
    if (alarm.tuesday) result += L"Sel, ";
    if (alarm.wednesday) result += L"Rab, ";
    if (alarm.thursday) result += L"Kam, ";
    if (alarm.friday) result += L"Jum, ";
    if (alarm.saturday) result += L"Sab, ";
    if (alarm.sunday) result += L"Min, ";
    
    if (!result.empty()) {
        result = result.substr(0, result.length() - 2); // Remove trailing comma
    }
    
    return result;
}

void AlarmWindow::AddTimerListViewItem(const Timer& timer) {
    LVITEMW lvi = {};
    lvi.mask = LVIF_TEXT | LVIF_PARAM;
    lvi.iItem = ListView_GetItemCount(hListView);
    lvi.lParam = -timer.id;  // Negative ID to distinguish from alarms
    lvi.pszText = LPSTR_TEXTCALLBACKW;
    int index = ListView_InsertItem(hListView, &lvi);
    
    // Set status text based on timer state
    wchar_t statusText[20];
    if (timer.state == TimerState::RUNNING) {
        wcscpy_s(statusText, L"[RUN]");
    } else if (timer.state == TimerState::PAUSED) {
        wcscpy_s(statusText, L"[PAUSE]");
    } else {
        wcscpy_s(statusText, L"[STOP]");
    }
    LVITEMW lvStatus = {};
    lvStatus.iSubItem = 0;
    lvStatus.pszText = statusText;
    SendMessageW(hListView, LVM_SETITEMTEXTW, index, (LPARAM)&lvStatus);
    
    // Set countdown time
    std::wstring timeStr = timer.getTimeString();
    wchar_t timeText[20];
    wcscpy_s(timeText, timeStr.c_str());
    LVITEMW lvTime = {};
    lvTime.iSubItem = 1;
    lvTime.pszText = timeText;
    SendMessageW(hListView, LVM_SETITEMTEXTW, index, (LPARAM)&lvTime);
    
    // Set label
    wchar_t labelText[256];
    wcscpy_s(labelText, timer.label.c_str());
    LVITEMW lvLabel = {};
    lvLabel.iSubItem = 2;
    lvLabel.pszText = labelText;
    SendMessageW(hListView, LVM_SETITEMTEXTW, index, (LPARAM)&lvLabel);
    
    // Set repeat column to empty for timers
    wchar_t emptyText[2] = L"";
    LVITEMW lvDays = {};
    lvDays.iSubItem = 3;
    lvDays.pszText = emptyText;
    SendMessageW(hListView, LVM_SETITEMTEXTW, index, (LPARAM)&lvDays);
}

void AlarmWindow::UpdateCurrentTime() {
    SYSTEMTIME st;
    GetLocalTime(&st);
    
    std::wstringstream ss;
    ss << std::setfill(L'0') << std::setw(2) << st.wHour << L":"
       << std::setfill(L'0') << std::setw(2) << st.wMinute << L":"
       << std::setfill(L'0') << std::setw(2) << st.wSecond;
    
    SetWindowTextW(hStaticTime, ss.str().c_str());
}

void AlarmWindow::CheckAlarms() {
    SYSTEMTIME st;
    GetLocalTime(&st);
    
    // Only check once per minute
    if (lastCheckedMinute == st.wMinute) {
        return;
    }
    lastCheckedMinute = st.wMinute;
    
    // Reset triggered alarms map at the start of a new minute
    triggeredAlarms.clear();
    
    auto triggered = alarmManager.checkTriggeredAlarms(st.wHour, st.wMinute, st.wDayOfWeek);
    
    for (const auto& alarm : triggered) {
        // Check if this alarm was already triggered this minute
        if (triggeredAlarms[alarm.id]) {
            continue;
        }
        triggeredAlarms[alarm.id] = true;
        
        NotificationSystem::playAlarmSound();
        NotificationSystem::showNotification(hwnd, alarm);
        NotificationSystem::stopAlarmSound();
    }
}

void AlarmWindow::UpdateTimers() {
    // Update all running timers
    timerManager.updateAllTimers();
    
    // Update display for running timers without rebuilding list
    const auto& timers = timerManager.getAllTimers();
    int itemCount = ListView_GetItemCount(hListView);
    
    for (int i = 0; i < itemCount; i++) {
        LVITEMW lvi = {};
        lvi.mask = LVIF_PARAM;
        lvi.iItem = i;
        ListView_GetItem(hListView, &lvi);
        
        // Check if this is a timer (negative ID)
        if (lvi.lParam < 0) {
            int timerId = -(int)lvi.lParam;
            
            // Find the timer
            for (const auto& timer : timers) {
                if (timer.id == timerId) {
                    // Update countdown time text
                    std::wstring timeStr = timer.getTimeString();
                    wchar_t timeText[20];
                    wcscpy_s(timeText, timeStr.c_str());
                    LVITEMW lvTime = {};
                    lvTime.iSubItem = 1;
                    lvTime.pszText = timeText;
                    SendMessageW(hListView, LVM_SETITEMTEXTW, i, (LPARAM)&lvTime);
                    
                    // Update status text
                    wchar_t statusText[20];
                    if (timer.state == TimerState::RUNNING) {
                        wcscpy_s(statusText, L"[RUN]");
                    } else if (timer.state == TimerState::PAUSED) {
                        wcscpy_s(statusText, L"[PAUSE]");
                    } else {
                        wcscpy_s(statusText, L"[STOP]");
                    }
                    LVITEMW lvStatus = {};
                    lvStatus.iSubItem = 0;
                    lvStatus.pszText = statusText;
                    SendMessageW(hListView, LVM_SETITEMTEXTW, i, (LPARAM)&lvStatus);
                    break;
                }
            }
        }
    }
    
    // Check for finished timers
    auto finished = timerManager.checkFinishedTimers();
    for (const auto& timer : finished) {
        NotificationSystem::playAlarmSound();
        std::wstring message = L"Timer selesai: " + timer.label;
        MessageBoxW(hwnd, message.c_str(), L"Timer Finished!", 
                    MB_OK | MB_ICONINFORMATION | MB_TOPMOST | MB_SETFOREGROUND);
        NotificationSystem::stopAlarmSound();
    }
    
    // Only refresh list if there are finished timers (to remove them)
    if (!finished.empty()) {
        RefreshList();
    }
}


void AlarmWindow::OnAddAlarm() {
    wchar_t hourText[10], minuteText[10], labelText[256];
    GetWindowTextW(hEditHour, hourText, 10);
    GetWindowTextW(hEditMinute, minuteText, 10);
    GetWindowTextW(hEditLabel, labelText, 256);
    
    int hour = _wtoi(hourText);
    int minute = _wtoi(minuteText);
    
    if (hour < 0 || hour > 23 || minute < 0 || minute > 59) {
        MessageBoxW(hwnd, L"Jam harus 0-23 dan menit harus 0-59!", L"Error", MB_OK | MB_ICONERROR);
        return;
    }
    
    Alarm alarm(0, hour, minute, labelText);
    alarm.monday = (IsDlgButtonChecked(hwnd, ID_CHECK_MON) == BST_CHECKED);
    alarm.tuesday = (IsDlgButtonChecked(hwnd, ID_CHECK_TUE) == BST_CHECKED);
    alarm.wednesday = (IsDlgButtonChecked(hwnd, ID_CHECK_WED) == BST_CHECKED);
    alarm.thursday = (IsDlgButtonChecked(hwnd, ID_CHECK_THU) == BST_CHECKED);
    alarm.friday = (IsDlgButtonChecked(hwnd, ID_CHECK_FRI) == BST_CHECKED);
    alarm.saturday = (IsDlgButtonChecked(hwnd, ID_CHECK_SAT) == BST_CHECKED);
    alarm.sunday = (IsDlgButtonChecked(hwnd, ID_CHECK_SUN) == BST_CHECKED);
    
    alarmManager.addAlarm(alarm);
    RefreshList();
}

void AlarmWindow::OnEditAlarm() {
    int id = GetSelectedId();
    
    if (id == 0) {
        MessageBoxW(hwnd, L"Pilih item yang akan diedit!", L"Info", MB_OK | MB_ICONINFORMATION);
        return;
    }
    
    // Only allow editing alarms, not timers
    if (id < 0) {
        MessageBoxW(hwnd, L"Timer tidak bisa diedit, hanya alarm!", L"Info", MB_OK | MB_ICONINFORMATION);
        return;
    }
    
    int alarmId = id;
    
    wchar_t hourText[10], minuteText[10], labelText[256];
    GetWindowTextW(hEditHour, hourText, 10);
    GetWindowTextW(hEditMinute, minuteText, 10);
    GetWindowTextW(hEditLabel, labelText, 256);
    
    int hour = _wtoi(hourText);
    int minute = _wtoi(minuteText);
    
    if (hour < 0 || hour > 23 || minute < 0 || minute > 59) {
        MessageBoxW(hwnd, L"Jam harus 0-23 dan menit harus 0-59!", L"Error", MB_OK | MB_ICONERROR);
        return;
    }
    
    Alarm* existingAlarm = alarmManager.getAlarm(alarmId);
    if (existingAlarm) {
        existingAlarm->hour = hour;
        existingAlarm->minute = minute;
        existingAlarm->label = labelText;
        existingAlarm->monday = (IsDlgButtonChecked(hwnd, ID_CHECK_MON) == BST_CHECKED);
        existingAlarm->tuesday = (IsDlgButtonChecked(hwnd, ID_CHECK_TUE) == BST_CHECKED);
        existingAlarm->wednesday = (IsDlgButtonChecked(hwnd, ID_CHECK_WED) == BST_CHECKED);
        existingAlarm->thursday = (IsDlgButtonChecked(hwnd, ID_CHECK_THU) == BST_CHECKED);
        existingAlarm->friday = (IsDlgButtonChecked(hwnd, ID_CHECK_FRI) == BST_CHECKED);
        existingAlarm->saturday = (IsDlgButtonChecked(hwnd, ID_CHECK_SAT) == BST_CHECKED);
        existingAlarm->sunday = (IsDlgButtonChecked(hwnd, ID_CHECK_SUN) == BST_CHECKED);
        
        alarmManager.updateAlarm(alarmId, *existingAlarm);
        RefreshList();
    }
}

void AlarmWindow::OnDeleteAlarm() {
    int id = GetSelectedId();
    if (id == 0) {
        MessageBoxW(hwnd, L"Pilih item yang akan dihapus!", L"Info", MB_OK | MB_ICONINFORMATION);
        return;
    }
    
    // Check if it's a timer or alarm
    if (id < 0) {
        // It's a timer
        int timerId = -id;
        int result = MessageBoxW(hwnd, L"Yakin ingin menghapus timer ini?", L"Konfirmasi", 
                                MB_YESNO | MB_ICONQUESTION);
        if (result == IDYES) {
            timerManager.deleteTimer(timerId);
            RefreshList();
        }
        return;
    }
    
    // It's an alarm
    int alarmId = id;
    
    int result = MessageBoxW(hwnd, L"Yakin ingin menghapus alarm ini?", L"Konfirmasi", 
                            MB_YESNO | MB_ICONQUESTION);
    if (result == IDYES) {
        alarmManager.deleteAlarm(alarmId);
        RefreshList();
    }
}

void AlarmWindow::OnToggleAlarm() {
    int alarmId = GetSelectedId();
    if (alarmId <= 0) {
        MessageBoxW(hwnd, L"Pilih alarm yang akan di-toggle!", L"Info", MB_OK | MB_ICONINFORMATION);
        return;
    }
    
    Alarm* alarm = alarmManager.getAlarm(alarmId);
    if (alarm) {
        alarm->enabled = !alarm->enabled;
        alarmManager.updateAlarm(alarmId, *alarm);
        RefreshList();
    }
}

void AlarmWindow::OnAddTimer() {
    wchar_t minText[10], secText[10], labelText[256];
    GetWindowTextW(hEditTimerMin, minText, 10);
    GetWindowTextW(hEditTimerSec, secText, 10);
    GetWindowTextW(hEditLabel, labelText, 256);
    
    int minutes = _wtoi(minText);
    int seconds = _wtoi(secText);
    int totalSeconds = minutes * 60 + seconds;
    
    if (totalSeconds <= 0) {
        MessageBoxW(hwnd, L"Masukkan waktu timer yang valid!", L"Error", MB_OK | MB_ICONERROR);
        return;
    }
    
    Timer timer(timerManager.getNextId(), totalSeconds, labelText);
    timerManager.addTimer(timer);
    RefreshList();
    
    // Clear input
    SetWindowTextW(hEditTimerMin, L"5");
    SetWindowTextW(hEditTimerSec, L"0");
}

void AlarmWindow::OnStartTimer() {
    int id = GetSelectedId();
    if (id >= 0) {
        MessageBoxW(hwnd, L"Pilih timer untuk di-start!", L"Info", MB_OK | MB_ICONINFORMATION);
        return;
    }
    
    int timerId = -id;  // Convert back from negative ID
    Timer* timer = timerManager.getTimer(timerId);
    if (timer) {
        if (timer->state == TimerState::STOPPED || timer->state == TimerState::PAUSED) {
            if (timer->state == TimerState::STOPPED) {
                timerManager.startTimer(timerId);
            } else {
                timerManager.resumeTimer(timerId);
            }
            RefreshList();
        }
    }
}

void AlarmWindow::OnStopTimer() {
    int id = GetSelectedId();
    if (id >= 0) {
        MessageBoxW(hwnd, L"Pilih timer untuk di-stop!", L"Info", MB_OK | MB_ICONINFORMATION);
        return;
    }
    
    int timerId = -id;  // Convert back from negative ID
    timerManager.stopTimer(timerId);
    RefreshList();
}

int AlarmWindow::GetSelectedId() {
    int selectedIndex = ListView_GetNextItem(hListView, -1, LVNI_SELECTED);
    if (selectedIndex == -1) {
        return 0;  // Return 0 for no selection instead of -1
    }
    
    LVITEMW lvi = {};
    lvi.mask = LVIF_PARAM;
    lvi.iItem = selectedIndex;
    ListView_GetItem(hListView, &lvi);
    
    return (int)lvi.lParam;
}

bool AlarmWindow::IsSelectedItemTimer() {
    int id = GetSelectedId();
    return id < 0;  // Negative IDs are timers
}

LRESULT CALLBACK AlarmWindow::WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    AlarmWindow* pThis = nullptr;
    
    if (uMsg == WM_NCCREATE) {
        CREATESTRUCT* pCreate = (CREATESTRUCT*)lParam;
        pThis = (AlarmWindow*)pCreate->lpCreateParams;
        SetWindowLongPtr(hwnd, GWLP_USERDATA, (LONG_PTR)pThis);
        pThis->hwnd = hwnd;
    } else {
        pThis = (AlarmWindow*)GetWindowLongPtr(hwnd, GWLP_USERDATA);
    }
    
    if (pThis) {
        switch (uMsg) {
            case WM_COMMAND:
                switch (LOWORD(wParam)) {
                    case ID_BTN_ADD:
                        pThis->OnAddAlarm();
                        return 0;
                    case ID_BTN_EDIT:
                        pThis->OnEditAlarm();
                        return 0;
                    case ID_BTN_DELETE:
                        pThis->OnDeleteAlarm();
                        return 0;
                    case ID_BTN_TOGGLE:
                        pThis->OnToggleAlarm();
                        return 0;
                    case ID_BTN_ADD_TIMER:
                        pThis->OnAddTimer();
                        return 0;
                    case ID_BTN_START_TIMER:
                        pThis->OnStartTimer();
                        return 0;
                    case ID_BTN_STOP_TIMER:
                        pThis->OnStopTimer();
                        return 0;
                }
                break;
                
            case WM_TIMER:
                if (wParam == ID_TIMER_CHECK) {
                    pThis->UpdateCurrentTime();
                    pThis->CheckAlarms();
                    pThis->UpdateTimers();
                }
                return 0;
                
            case WM_NOTIFY:
                if (((LPNMHDR)lParam)->idFrom == ID_LISTVIEW) {
                    if (((LPNMHDR)lParam)->code == NM_DBLCLK) {
                        // Double-click to load alarm into edit fields
                        int alarmId = pThis->GetSelectedId();
                        if (alarmId > 0) {
                            Alarm* alarm = pThis->alarmManager.getAlarm(alarmId);
                            if (alarm) {
                                SetWindowTextW(pThis->hEditHour, std::to_wstring(alarm->hour).c_str());
                                SetWindowTextW(pThis->hEditMinute, std::to_wstring(alarm->minute).c_str());
                                SetWindowTextW(pThis->hEditLabel, alarm->label.c_str());
                                
                                CheckDlgButton(hwnd, ID_CHECK_MON, alarm->monday ? BST_CHECKED : BST_UNCHECKED);
                                CheckDlgButton(hwnd, ID_CHECK_TUE, alarm->tuesday ? BST_CHECKED : BST_UNCHECKED);
                                CheckDlgButton(hwnd, ID_CHECK_WED, alarm->wednesday ? BST_CHECKED : BST_UNCHECKED);
                                CheckDlgButton(hwnd, ID_CHECK_THU, alarm->thursday ? BST_CHECKED : BST_UNCHECKED);
                                CheckDlgButton(hwnd, ID_CHECK_FRI, alarm->friday ? BST_CHECKED : BST_UNCHECKED);
                                CheckDlgButton(hwnd, ID_CHECK_SAT, alarm->saturday ? BST_CHECKED : BST_UNCHECKED);
                                CheckDlgButton(hwnd, ID_CHECK_SUN, alarm->sunday ? BST_CHECKED : BST_UNCHECKED);
                            }
                        }
                    }
                }
                break;
                
            case WM_CTLCOLORSTATIC:
                // Make static labels transparent, except for the clock display
                if (GetDlgCtrlID((HWND)lParam) != ID_STATIC_TIME) {
                    SetBkMode((HDC)wParam, TRANSPARENT);
                    return (LRESULT)GetStockObject(NULL_BRUSH);
                }
                break;
                
            case WM_DESTROY:
                KillTimer(hwnd, ID_TIMER_CHECK);
                PostQuitMessage(0);
                return 0;
        }
    }
    
    return DefWindowProcW(hwnd, uMsg, wParam, lParam);
}
