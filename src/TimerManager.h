#pragma once
#include "Timer.h"
#include <vector>
#include <string>

class TimerManager {
private:
    std::vector<Timer> timers;
    std::wstring dataFilePath;
    int nextId;

public:
    TimerManager();
    
    // CRUD operations
    void addTimer(const Timer& timer);
    void updateTimer(int id, const Timer& timer);
    void deleteTimer(int id);
    Timer* getTimer(int id);
    const std::vector<Timer>& getAllTimers() const;
    
    // Timer control
    void startTimer(int id);
    void pauseTimer(int id);
    void resumeTimer(int id);
    void stopTimer(int id);
    
    // Update all running timers
    void updateAllTimers();
    
    // Check for finished timers
    std::vector<Timer> checkFinishedTimers();
    
    // Persistence
    bool saveToFile();
    bool loadFromFile();
    
    // Get next available ID
    int getNextId();
};
