#pragma once
#include "Alarm.h"
#include <Windows.h>
#include <string>

class NotificationSystem {
public:
    static void showNotification(HWND hwnd, const Alarm& alarm);
    static void playAlarmSound();
    static void stopAlarmSound();
};
