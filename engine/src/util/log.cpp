#include "util/log.hpp"

#include <ctime>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <ios>
#include <iostream>
#include <sstream>

namespace
{
std::string logFilePath = "";
std::ofstream logFile;

std::string getTypeString(dauigi::log::LogType type)
{
    switch (type)
    {
        case dauigi::log::LogType::Debug:   return "Debug";
        case dauigi::log::LogType::Info:    return "Info";
        case dauigi::log::LogType::Warning: return "Warning";
        case dauigi::log::LogType::Error:   return "Error";
    }
    return "UNKNOWN";
}

std::string timestamp(const char *format)
{
    std::time_t now = std::time(nullptr);
    std::ostringstream out;
    out << std::put_time(std::localtime(&now), format);
    return out.str();
}

void setup()
{
    std::error_code ec;
    std::filesystem::create_directories("logs", ec);
    if (ec) std::cout << ec.message() << "\n";

    logFilePath = "logs/" + timestamp("%Y-%m-%d_%H-%M-%S") + ".txt";
}
}  // namespace

void dauigi::log::Log(LogType type, std::string string)
{
    if (logFilePath.empty()) setup();

    logFile.open(logFilePath, std::ios::app);

    std::string logEntry =
        "[" + timestamp("%H:%M:%S") + "] " + getTypeString(type) + ": " + string + "\n";
    logFile << logEntry;
    std::cout << logEntry;

    logFile.close();
}