#pragma once

#include <chrono>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <string>
#include <string_view>

// Ordered from least to most serious
enum class Level { Debug, Info, Warning, Error };

struct Config {
    std::string outputDir;
    Level minLevel;
};

// Base for all loggers, both methods return false on failure
struct ILogger {
    virtual ~ILogger() = default;
    // Copy module and message if you need them after the call
    virtual bool log(Level level, std::string_view module,
                     std::string_view message) = 0;
    virtual bool flush() = 0;
};

inline std::string_view toString(Level level) {
    switch (level) {
        case Level::Debug:   return "DEBUG";
        case Level::Info:    return "INFO";
        case Level::Warning: return "WARNING";
        case Level::Error:   return "ERROR";
    }
    return "UNKNOWN";
}

// A: Event Logger

// Prints events to the terminal
class ConsoleLogger : public ILogger {
public:
    bool log(Level level, std::string_view module,
             std::string_view message) override;
    bool flush() override;

private:
    std::mutex mutex_;
};

// Writes events to a file, one JSON object per line
class FileLogger : public ILogger {
public:
    // Throws if the file can't be opened
    explicit FileLogger(const std::filesystem::path& file);
    bool log(Level level, std::string_view module,
             std::string_view message) override;
    bool flush() override;

private:
    std::ofstream out_;
    std::mutex mutex_;
};

// B: Session Recorder

// Makes the next free folder (logs/session_001) and returns its path, throws on failure
std::filesystem::path createUniqueFolder(const std::string& outputDir);

// Records one run into outputDir/id
class SessionRecorder {
public:
    // The logger must outlive the recorder
    explicit SessionRecorder(ILogger& logger);

    // Saves the config and opens the session, false if one is already active or setup fails
    bool start(const std::string& id, const Config& config);

    // True if saved or below minLevel, false if the write fails or no session is active
    bool record(Level level, std::string_view module,
                std::string_view message);

    // Writes the summary and ends the session, true only if everything was saved
    bool finish();

private:
    ILogger& logger_;
    Config config_{};
    std::string id_;
    std::chrono::system_clock::time_point startTime_;
    int totalEvents_ = 0;
    int warnings_ = 0;
    int errors_ = 0;
    bool active_ = false;
    bool writeFailed_ = false;
};

// C: Configuration Manager

// Loads settings from a JSON file, throws if anything is missing or invalid
Config loadConfig(const std::string& path);