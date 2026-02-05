#include "Alarm.h"
#include <sstream>
#include <iomanip>
#include <codecvt>

Alarm::Alarm() 
    : id(0), hour(0), minute(0), label(L""), enabled(true),
      monday(false), tuesday(false), wednesday(false), thursday(false),
      friday(false), saturday(false), sunday(false) {
}

Alarm::Alarm(int id, int h, int m, const std::wstring& lbl)
    : id(id), hour(h), minute(m), label(lbl), enabled(true),
      monday(false), tuesday(false), wednesday(false), thursday(false),
      friday(false), saturday(false), sunday(false) {
}

bool Alarm::shouldTrigger(int currentHour, int currentMinute, int currentDayOfWeek) const {
    if (!enabled) return false;
    if (hour != currentHour || minute != currentMinute) return false;

    // If no repeat days are set, trigger once
    if (!hasRepeatDays()) return true;

    // Check day of week (0 = Sunday, 1 = Monday, etc.)
    switch (currentDayOfWeek) {
        case 0: return sunday;
        case 1: return monday;
        case 2: return tuesday;
        case 3: return wednesday;
        case 4: return thursday;
        case 5: return friday;
        case 6: return saturday;
        default: return false;
    }
}

bool Alarm::hasRepeatDays() const {
    return monday || tuesday || wednesday || thursday || friday || saturday || sunday;
}

json Alarm::toJson() const {
    // Convert wstring to UTF-8 string for JSON
    std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;
    std::string labelUtf8 = converter.to_bytes(label);

    return json{
        {"id", id},
        {"hour", hour},
        {"minute", minute},
        {"label", labelUtf8},
        {"enabled", enabled},
        {"monday", monday},
        {"tuesday", tuesday},
        {"wednesday", wednesday},
        {"thursday", thursday},
        {"friday", friday},
        {"saturday", saturday},
        {"sunday", sunday}
    };
}

Alarm Alarm::fromJson(const json& j) {
    Alarm alarm;
    alarm.id = j["id"];
    alarm.hour = j["hour"];
    alarm.minute = j["minute"];
    
    // Convert UTF-8 string from JSON to wstring
    std::string labelUtf8 = j["label"];
    std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;
    alarm.label = converter.from_bytes(labelUtf8);
    
    alarm.enabled = j["enabled"];
    alarm.monday = j.value("monday", false);
    alarm.tuesday = j.value("tuesday", false);
    alarm.wednesday = j.value("wednesday", false);
    alarm.thursday = j.value("thursday", false);
    alarm.friday = j.value("friday", false);
    alarm.saturday = j.value("saturday", false);
    alarm.sunday = j.value("sunday", false);
    
    return alarm;
}

std::wstring Alarm::getTimeString() const {
    std::wstringstream ss;
    ss << std::setfill(L'0') << std::setw(2) << hour << L":"
       << std::setfill(L'0') << std::setw(2) << minute;
    return ss.str();
}
