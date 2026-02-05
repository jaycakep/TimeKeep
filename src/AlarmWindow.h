#pragma once
#include "AlarmManager.h"
#include "TimerManager.h"
#include "NotificationSystem.h"
#include <Windows.h>
#include <CommCtrl.h>
#include <map>

#define ID_LISTVIEW 1001
#define ID_BTN_ADD 1002
#define ID_BTN_EDIT 1003
#define ID_BTN_DELETE 1004
#define ID_BTN_TOGGLE 1005
#define ID_TIMER_CHECK 1006
#define ID_EDIT_HOUR 1007
#define ID_EDIT_MINUTE 1008
#define ID_EDIT_LABEL 1009
#define ID_CHECK_MON 1010
#define ID_CHECK_TUE 1011
#define ID_CHECK_WED 1012
#define ID_CHECK_THU 1013
#define ID_CHECK_FRI 1014
#define ID_CHECK_SAT 1015
#define ID_CHECK_SUN 1016
#define ID_STATIC_TIME 1017
#define ID_BTN_ADD_TIMER 1018
#define ID_BTN_START_TIMER 1019
#define ID_BTN_STOP_TIMER 1020
#define ID_EDIT_TIMER_MIN 1021
#define ID_EDIT_TIMER_SEC 1022

class AlarmWindow {
private:
    HWND hwnd;
    HWND hListView;
    HWND hBtnAdd;
    HWND hBtnEdit;
    HWND hBtnDelete;
    HWND hBtnToggle;
    HWND hEditHour;
    HWND hEditMinute;
    HWND hEditLabel;
    HWND hCheckDays[7]; // Mon-Sun
    HWND hStaticTime;
    
    // Timer controls
    HWND hBtnAddTimer;
    HWND hBtnStartTimer;
    HWND hBtnStopTimer;
    HWND hEditTimerMin;
    HWND hEditTimerSec;
    
    AlarmManager alarmManager;
    TimerManager timerManager;
    HFONT hFont;
    HFONT hFontTime;
    
    int lastCheckedMinute;
    std::map<int, bool> triggeredAlarms;

public:
    AlarmWindow();
    ~AlarmWindow();
    
    bool Create(HINSTANCE hInstance);
    void Show(int nCmdShow);
    
    static LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
    
private:
    void CreateControls();
    void InitListView();
    void RefreshList();
    void UpdateCurrentTime();
    void CheckAlarms();
    void UpdateTimers();
    
    void OnAddAlarm();
    void OnEditAlarm();
    void OnDeleteAlarm();
    void OnToggleAlarm();
    
    void OnAddTimer();
    void OnStartTimer();
    void OnStopTimer();
    
    int GetSelectedId();
    bool IsSelectedItemTimer();
    void AddListViewItem(const Alarm& alarm);
    void AddTimerListViewItem(const Timer& timer);
    std::wstring GetDaysString(const Alarm& alarm) const;
};
