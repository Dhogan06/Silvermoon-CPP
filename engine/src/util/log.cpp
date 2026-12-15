#include "util/log.hpp"

#include <chrono>
#include <filesystem>
#include <format>
#include <fstream>
#include <ios>
#include <iostream>

namespace
{
std::string logFilePath = "";
std::ofstream logFile;

std::string getTypeString(dauigi::log::LogType type)
{
    switch (type)
    {
        case dauigi::log::LogType::Debug:
            return "Debug";
        case dauigi::log::LogType::Info:
            return "Info";
        case dauigi::log::LogType::Warning:
            return "Warning";
        case dauigi::log::LogType::Error:
            return "Error";
    }
    return "UNKNOW";
}

void setup()
{
    auto now = std::chrono::floor<std::chrono::seconds>(
        std::chrono::current_zone()->to_local(std::chrono::system_clock::now()));

    std::error_code ec;
    std::filesystem::create_directories("logs", ec);
    if (ec)
    {
        std::cout << ec.message() << "\n";
    }

    logFilePath = std::format("logs/{:%Y-%m-%d_%H-%M-%S}.txt", now);
}
}  // namespace

void dauigi::log::Log(LogType type, std::string string)
{
    auto now = std::chrono::floor<std::chrono::seconds>(
        std::chrono::current_zone()->to_local(std::chrono::system_clock::now()));
        
    if (logFilePath.empty())
        setup();

    logFile.open(logFilePath, std::ios::app);

    std::string logEntry = std::format("[{:%H:%M:%S}] {}: {}\n", now, getTypeString(type), string);
    logFile << logEntry;
    std::cout << logEntry;

    logFile.close();
}