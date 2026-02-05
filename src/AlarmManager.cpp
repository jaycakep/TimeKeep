#include "AlarmManager.h"
#include <fstream>
#include <Windows.h>

AlarmManager::AlarmManager() : nextId(1) {
    // Get executable directory for data file
    wchar_t exePath[MAX_PATH];
    GetModuleFileNameW(NULL, exePath, MAX_PATH);
    std::wstring exeDir = exePath;
    size_t pos = exeDir.find_last_of(L"\\/");
    exeDir = exeDir.substr(0, pos);
    dataFilePath = exeDir + L"\\alarms.json";
    
    loadFromFile();
}

void AlarmManager::addAlarm(const Alarm& alarm) {
    Alarm newAlarm = alarm;
    newAlarm.id = nextId++;
    alarms.push_back(newAlarm);
    saveToFile();
}

void AlarmManager::updateAlarm(int id, const Alarm& alarm) {
    for (auto& a : alarms) {
        if (a.id == id) {
            a = alarm;
            a.id = id; // Preserve ID
            saveToFile();
            return;
        }
    }
}

void AlarmManager::deleteAlarm(int id) {
    for (auto it = alarms.begin(); it != alarms.end(); ++it) {
        if (it->id == id) {
            alarms.erase(it);
            saveToFile();
            return;
        }
    }
}

Alarm* AlarmManager::getAlarm(int id) {
    for (auto& a : alarms) {
        if (a.id == id) {
            return &a;
        }
    }
    return nullptr;
}

const std::vector<Alarm>& AlarmManager::getAllAlarms() const {
    return alarms;
}

int AlarmManager::getNextId() {
    return nextId;
}

std::vector<Alarm> AlarmManager::checkTriggeredAlarms(int hour, int minute, int dayOfWeek) {
    std::vector<Alarm> triggered;
    for (const auto& alarm : alarms) {
        if (alarm.shouldTrigger(hour, minute, dayOfWeek)) {
            triggered.push_back(alarm);
        }
    }
    return triggered;
}

bool AlarmManager::saveToFile() {
    try {
        json j = json::array();
        for (const auto& alarm : alarms) {
            j.push_back(alarm.toJson());
        }
        
        // Convert wstring path to string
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

bool AlarmManager::loadFromFile() {
    try {
        // Convert wstring path to string
        int size = WideCharToMultiByte(CP_UTF8, 0, dataFilePath.c_str(), -1, nullptr, 0, nullptr, nullptr);
        std::string path(size, 0);
        WideCharToMultiByte(CP_UTF8, 0, dataFilePath.c_str(), -1, &path[0], size, nullptr, nullptr);
        
        std::ifstream file(path);
        if (!file.is_open()) return false;
        
        json j;
        file >> j;
        file.close();
        
        alarms.clear();
        nextId = 1;
        
        for (const auto& item : j) {
            Alarm alarm = Alarm::fromJson(item);
            alarms.push_back(alarm);
            if (alarm.id >= nextId) {
                nextId = alarm.id + 1;
            }
        }
        
        return true;
    }
    catch (...) {
        return false;
    }
}
