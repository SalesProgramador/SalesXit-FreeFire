#pragma once
#include <fstream>
#include <mutex>
#include <string>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <iostream>

class Logger {
public:
    static Logger& instance() {
        static Logger inst;
        return inst;
    }

    void open(const std::string& path) {
        std::lock_guard<std::mutex> lock(mu_);
        if (file_.is_open()) file_.close();
        file_.open(path, std::ios::out | std::ios::app);
    }

    void log(const std::string& level, const std::string& msg) {
        std::lock_guard<std::mutex> lock(mu_);
        std::string line = "[" + timestamp() + "] [" + level + "] " + msg;
        if (file_.is_open()) { file_ << line << std::endl; file_.flush(); }
        std::cout << line << std::endl;
    }

    void info(const std::string& msg)  { log("INFO", msg); }
    void warn(const std::string& msg)  { log("WARN", msg); }
    void error(const std::string& msg) { log("ERROR", msg); }
    void ok(const std::string& msg)    { log("OK", msg); }

private:
    Logger() = default;
    std::string timestamp() {
        using namespace std::chrono;
        auto now = system_clock::now();
        auto t = system_clock::to_time_t(now);
        std::tm tm{};
#ifdef _WIN32
        localtime_s(&tm, &t);
#else
        localtime_r(&t, &tm);
#endif
        std::ostringstream ss;
        ss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
        return ss.str();
    }
    std::ofstream file_;
    std::mutex mu_;
};

#define LOG_INFO(msg)  Logger::instance().info(msg)
#define LOG_WARN(msg)  Logger::instance().warn(msg)
#define LOG_ERROR(msg) Logger::instance().error(msg)
#define LOG_OK(msg)    Logger::instance().ok(msg)
