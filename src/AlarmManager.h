#pragma once
#include "Alarm.h"
#include <vector>
#include <string>

class AlarmManager {
private:
    std::vector<Alarm> alarms;
    std::wstring dataFilePath;
    int nextId;

public:
    AlarmManager();
    
    // CRUD operations
    void addAlarm(const Alarm& alarm);
    void updateAlarm(int id, const Alarm& alarm);
    void deleteAlarm(int id);
    Alarm* getAlarm(int id);
    const std::vector<Alarm>& getAllAlarms() const;
    
    // Persistence
    bool saveToFile();
    bool loadFromFile();
    
    // Get next available ID
    int getNextId();
    
    // Check for triggered alarms
    std::vector<Alarm> checkTriggeredAlarms(int hour, int minute, int dayOfWeek);
};
