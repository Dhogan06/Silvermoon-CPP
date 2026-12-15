#pragma once

#include <string>

namespace dauigi::log
{
/// The type of log.
enum class LogType
{
    Debug,
    Info,
    Warning,
    Error,
};

/// Use to log.
///
/// @param type The type of log.
/// @param string The string that you want to log.
void Log(LogType type, std::string string);
}  // namespace dauigi::log
