#include "Timer.h"
#include <sstream>
#include <iomanip>
#include <codecvt>

Timer::Timer()
    : id(0), label(L""), totalSeconds(0), remainingSeconds(0), state(TimerState::STOPPED) {
}

Timer::Timer(int id, int seconds, const std::wstring& lbl)
    : id(id), label(lbl), totalSeconds(seconds), remainingSeconds(seconds), state(TimerState::STOPPED) {
}

void Timer::start() {
    state = TimerState::RUNNING;
    lastUpdateTime = std::chrono::steady_clock::now();
}

void Timer::pause() {
    if (state == TimerState::RUNNING) {
        update();  // Update before pausing
        state = TimerState::PAUSED;
    }
}

void Timer::resume() {
    if (state == TimerState::PAUSED) {
        state = TimerState::RUNNING;
        lastUpdateTime = std::chrono::steady_clock::now();
    }
}

void Timer::stop() {
    state = TimerState::STOPPED;
    remainingSeconds = totalSeconds;
}

void Timer::reset() {
    remainingSeconds = totalSeconds;
    state = TimerState::STOPPED;
}

void Timer::update() {
    if (state != TimerState::RUNNING) return;
    
    auto now = std::chrono::steady_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - lastUpdateTime);
    
    // Update every 100ms or more for better accuracy
    if (elapsed.count() >= 100) {
        int secondsElapsed = static_cast<int>(elapsed.count() / 1000);
        if (secondsElapsed > 0) {
            remainingSeconds -= secondsElapsed;
            if (remainingSeconds < 0) {
                remainingSeconds = 0;
            }
            // Only update lastUpdateTime by the actual seconds counted
            lastUpdateTime += std::chrono::seconds(secondsElapsed);
        }
    }
}

bool Timer::isFinished() const {
    return remainingSeconds <= 0 && state == TimerState::RUNNING;
}

std::wstring Timer::getTimeString() const {
    int hours = remainingSeconds / 3600;
    int minutes = (remainingSeconds % 3600) / 60;
    int seconds = remainingSeconds % 60;
    
    std::wstringstream ss;
    if (hours > 0) {
        ss << std::setfill(L'0') << std::setw(2) << hours << L":"
           << std::setfill(L'0') << std::setw(2) << minutes << L":"
           << std::setfill(L'0') << std::setw(2) << seconds;
    } else {
        ss << std::setfill(L'0') << std::setw(2) << minutes << L":"
           << std::setfill(L'0') << std::setw(2) << seconds;
    }
    return ss.str();
}

json Timer::toJson() const {
    std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;
    std::string labelUtf8 = converter.to_bytes(label);
    
    return json{
        {"id", id},
        {"label", labelUtf8},
        {"totalSeconds", totalSeconds},
        {"remainingSeconds", remainingSeconds},
        {"state", static_cast<int>(state)}
    };
}

Timer Timer::fromJson(const json& j) {
    Timer timer;
    timer.id = j["id"];
    timer.totalSeconds = j["totalSeconds"];
    timer.remainingSeconds = j["remainingSeconds"];
    timer.state = static_cast<TimerState>(j["state"].get<int>());
    
    std::string labelUtf8 = j["label"];
    std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;
    timer.label = converter.from_bytes(labelUtf8);
    
    return timer;
}
