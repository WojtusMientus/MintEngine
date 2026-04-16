#pragma once

#include "Core/Aliases/Memory.h"
#include "spdlog/spdlog.h"


#define DEFINE_LOG_CATEGORY(CategoryName) \
    const char* GetLogCategory() const { return #CategoryName; }

#define DEFINE_LOG_CATEGORY_OVERRIDE(CategoryName) \
    const char* GetLogCategory() const override { return #CategoryName; }

#define DEFINE_STATIC_LOG_CATEGORY(CategoryName) \
    static constexpr const char* GetStaticLogCategory() { return #CategoryName; }

namespace Mint::Core
{
    enum LogSeverity : int
    {
        Trace = SPDLOG_LEVEL_TRACE,         // White
        Debug = SPDLOG_LEVEL_DEBUG,         // Cyan
        Info = SPDLOG_LEVEL_INFO,           // Green
        Warning = SPDLOG_LEVEL_WARN,        // Yellow
        Error = SPDLOG_LEVEL_ERROR,         // Red
        Critical = SPDLOG_LEVEL_CRITICAL,   // CRITICAL
    };

    class Log
    {
        DEFINE_STATIC_LOG_CATEGORY(Logger)

        public:

            static void Init();
            static void SetSeverityLevel(LogSeverity InNewSeverityLevel);

            inline static TSharedPtr<spdlog::logger>& GetConsoleLogger() { return s_ConsoleLogger; };

            inline static spdlog::level::level_enum LogSeverityToSpdlogLevel(LogSeverity InSeverity)
            {
                return static_cast<spdlog::level::level_enum>(InSeverity);
            }

        private:
            static TSharedPtr<spdlog::logger> s_ConsoleLogger;

    };
}


#define MT_LOG(Severity, ...) \
    Mint::Core::Log::GetConsoleLogger()->log( \
    Mint::Core::Log::LogSeverityToSpdlogLevel(Mint::Core::LogSeverity::Severity), \
    "[{}] {}", \
    GetLogCategory(), \
    fmt::format(__VA_ARGS__));

#define MT_LOG_STATIC(Severity, ...) \
    Mint::Core::Log::GetConsoleLogger()->log( \
    Mint::Core::Log::LogSeverityToSpdlogLevel(Mint::Core::LogSeverity::Severity), \
    "[{}] {}", \
    GetStaticLogCategory(), \
    fmt::format(__VA_ARGS__));

#define MT_LOG_RAW(Severity, ...) \
    Mint::Core::Log::GetConsoleLogger()->log( \
    Mint::Core::Log::LogSeverityToSpdlogLevel(Mint::Core::LogSeverity::Severity), \
    "{}", \
    fmt::format(__VA_ARGS__));

#define MT_LOG_INFO(...) MT_LOG(Info, __VA_ARGS__)
#define MT_LOG_INFO_RAW(...) MT_LOG_RAW(Info, __VA_ARGS__)

#define MT_LOG_WARNING(...) MT_LOG(Warning, __VA_ARGS__)
#define MT_LOG_WARNING_RAW(...) MT_LOG_RAW(Warning, __VA_ARGS__)

#define MT_LOG_ERROR(...) MT_LOG(Error, __VA_ARGS__)
#define MT_LOG_ERROR_RAW(...) MT_LOG_RAW(Error, __VA_ARGS__)

#define MT_LOG_CRITICAL(...) MT_LOG(Critical, __VA_ARGS__)
#define MT_LOG_CRITICAL_RAW(...) MT_LOG_RAW(Critical, __VA_ARGS__)