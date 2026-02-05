#include "NotificationSystem.h"
#include <mmsystem.h>

void NotificationSystem::showNotification(HWND hwnd, const Alarm& alarm) {
    std::wstring message = L"Alarm: " + alarm.label + L"\n" + alarm.getTimeString();
    
    MessageBoxW(hwnd, message.c_str(), L"\xD83D\xDD14 Alarm!", 
                MB_OK | MB_ICONINFORMATION | MB_TOPMOST | MB_SETFOREGROUND);
}

void NotificationSystem::playAlarmSound() {
    // Try to play custom alarm sound
    PlaySoundW(L"resources\\alarm.wav", NULL, SND_FILENAME | SND_ASYNC | SND_LOOP);
    
    // If custom sound fails, use system sound
    if (!PlaySoundW(L"resources\\alarm.wav", NULL, SND_FILENAME | SND_ASYNC | SND_LOOP)) {
        // Use Windows default alarm sound
        PlaySoundW((LPCWSTR)SND_ALIAS_SYSTEMHAND, NULL, SND_ALIAS_ID | SND_ASYNC | SND_LOOP);
    }
}

void NotificationSystem::stopAlarmSound() {
    PlaySoundW(NULL, NULL, 0);
}
