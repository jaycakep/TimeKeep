#pragma once
#include <string>
#include <json.hpp>

using json = nlohmann::json;

class Alarm {
public:
    int id;
    int hour;
    int minute;
    std::wstring label;
    bool enabled;
    bool monday;
    bool tuesday;
    bool wednesday;
    bool thursday;
    bool friday;
    bool saturday;
    bool sunday;

    Alarm();
    Alarm(int id, int h, int m, const std::wstring& lbl);

    // Check if alarm should trigger at current time
    bool shouldTrigger(int currentHour, int currentMinute, int currentDayOfWeek) const;
    
    // Check if any day is selected for repeat
    bool hasRepeatDays() const;

    // JSON serialization
    json toJson() const;
    static Alarm fromJson(const json& j);
    
    // Get display time string
    std::wstring getTimeString() const;
};
