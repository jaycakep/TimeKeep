#pragma once
#include <string>
#include <chrono>
#include <json.hpp>

using json = nlohmann::json;

enum class TimerState {
    STOPPED,
    RUNNING,
    PAUSED
};

class Timer {
public:
    int id;
    std::wstring label;
    int totalSeconds;  // Total duration in seconds
    int remainingSeconds;  // Remaining time
    TimerState state;
    std::chrono::steady_clock::time_point lastUpdateTime;

    Timer();
    Timer(int id, int seconds, const std::wstring& lbl);

    // Timer control
    void start();
    void pause();
    void resume();
    void stop();
    void reset();
    
    // Update countdown
    void update();
    
    // Check if timer has finished
    bool isFinished() const;
    
    // Get formatted time string (MM:SS or HH:MM:SS)
    std::wstring getTimeString() const;
    
    // JSON serialization
    json toJson() const;
    static Timer fromJson(const json& j);
};
