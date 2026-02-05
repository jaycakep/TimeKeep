cmake_minimum_required(VERSION 3.15)
project(TimeKeep VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add source files
set(SOURCES
    src/main.cpp
    src/AlarmWindow.cpp
    src/AlarmManager.cpp
    src/NotificationSystem.cpp
    src/Alarm.cpp
    src/Timer.cpp
    src/TimerManager.cpp
)

set(HEADERS
    src/AlarmWindow.h
    src/AlarmManager.h
    src/NotificationSystem.h
    src/Alarm.h
    src/Timer.h
    src/TimerManager.h
)

# Add resource file
set(RESOURCES
    resources/app.rc
)

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/external)
include_directories(${CMAKE_SOURCE_DIR}/src)

# Create executable
add_executable(${PROJECT_NAME} WIN32 ${SOURCES} ${HEADERS} ${RESOURCES})

# Link Windows libraries
target_link_libraries(${PROJECT_NAME}
    user32      # Windows User Interface
    gdi32       # Graphics Device Interface
    comctl32    # Common Controls
    winmm       # Multimedia (for sound)
    comdlg32    # Common Dialogs
)

# Set Windows subsystem
set_target_properties(${PROJECT_NAME} PROPERTIES
    WIN32_EXECUTABLE TRUE
)

# Copy resources to build directory
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/resources
    $<TARGET_FILE_DIR:${PROJECT_NAME}>/resources
)
