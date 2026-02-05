#include "TimerManager.h"
#include <fstream>
#include <Windows.h>

TimerManager::TimerManager() : nextId(1) {
    // Get executable directory for data file
    wchar_t exePath[MAX_PATH];
    GetModuleFileNameW(NULL, exePath, MAX_PATH);
    std::wstring exeDir = exePath;
    size_t pos = exeDir.find_last_of(L"\\/");
    exeDir = exeDir.substr(0, pos);
    dataFilePath = exeDir + L"\\timers.json";
    
    loadFromFile();
}

void TimerManager::addTimer(const Timer& timer) {
    Timer newTimer = timer;
    newTimer.id = nextId++;
    timers.push_back(newTimer);
    saveToFile();
}

void TimerManager::updateTimer(int id, const Timer& timer) {
    for (auto& t : timers) {
        if (t.id == id) {
            t = timer;
            t.id = id; // Preserve ID
            saveToFile();
            return;
        }
    }
}

void TimerManager::deleteTimer(int id) {
    for (auto it = timers.begin(); it != timers.end(); ++it) {
        if (it->id == id) {
            timers.erase(it);
            saveToFile();
            return;
        }
    }
}

Timer* TimerManager::getTimer(int id) {
    for (auto& t : timers) {
        if (t.id == id) {
            return &t;
        }
    }
    return nullptr;
}

const std::vector<Timer>& TimerManager::getAllTimers() const {
    return timers;
}

void TimerManager::startTimer(int id) {
    Timer* timer = getTimer(id);
    if (timer) {
        timer->start();
        saveToFile();
    }
}

void TimerManager::pauseTimer(int id) {
    Timer* timer = getTimer(id);
    if (timer) {
        timer->pause();
        saveToFile();
    }
}

void TimerManager::resumeTimer(int id) {
    Timer* timer = getTimer(id);
    if (timer) {
        timer->resume();
        saveToFile();
    }
}

void TimerManager::stopTimer(int id) {
    Timer* timer = getTimer(id);
    if (timer) {
        timer->stop();
        saveToFile();
    }
}

void TimerManager::updateAllTimers() {
    for (auto& timer : timers) {
        timer.update();
    }
}

std::vector<Timer> TimerManager::checkFinishedTimers() {
    std::vector<Timer> finished;
    for (auto& timer : timers) {
        if (timer.isFinished()) {
            finished.push_back(timer);
            timer.stop();  // Auto-stop finished timer
        }
    }
    if (!finished.empty()) {
        saveToFile();
    }
    return finished;
}

int TimerManager::getNextId() {
    return nextId;
}

bool TimerManager::saveToFile() {
    try {
        json j = json::array();
        for (const auto& timer : timers) {
            j.push_back(timer.toJson());
        }
        
        int size = WideCharToMultiByte(CP_UTF8, 0, dataFilePath.c_str(), -1, nullptr, 0, nullptr, nullptr);
        std::string path(size, 0);
        WideCharToMultiByte(CP_UTF8, 0, dataFilePath.c_str(), -1, &path[0], size, nullptr, nullptr);
        
        std::ofstream file(path);
        if (!file.is_open()) return false;
        
        file << j.dump(4);
        file.close();
        return true;
    }
    catch (...) {
        return false;
    }
}

bool TimerManager::loadFromFile() {
    try {
        int size = WideCharToMultiByte(CP_UTF8, 0, dataFilePath.c_str(), -1, nullptr, 0, nullptr, nullptr);
        std::string path(size, 0);
        WideCharToMultiByte(CP_UTF8, 0, dataFilePath.c_str(), -1, &path[0], size, nullptr, nullptr);
        
        std::ifstream file(path);
        if (!file.is_open()) return false;
        
        json j;
        file >> j;
        file.close();
        
        timers.clear();
        nextId = 1;
        
        for (const auto& item : j) {
            Timer timer = Timer::fromJson(item);
            timers.push_back(timer);
            if (timer.id >= nextId) {
                nextId = timer.id + 1;
            }
        }
        
        return true;
    }
    catch (...) {
        return false;
    }
}
