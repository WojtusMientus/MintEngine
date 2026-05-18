#pragma once

#include "Constants.h"
#include "Core/Aliases/Memory.h"
#include "spdlog/spdlog.h"


#define DEFINE_LOG_CATEGORY(CategoryName) \
    const char* GetLogCategory() const { return #CategoryName; }

#define DEFINE_VIRTUAL_LOG_CATEGORY(CategoryName) \
    virtual const char* GetLogCategory() const { return #CategoryName; }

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

            template<typename... Args>
            static void Write(LogSeverity InSeverity, const char* InCategory,
                fmt::format_string<Args...> InFormat, Args&&... InArgs)
            {
                GetConsoleLogger()->log(LogSeverityToSpdlogLevel(InSeverity), "[{}] {}", InCategory,
                    fmt::format(InFormat, std::forward<Args>(InArgs)...));
            }

            template<typename... Args>
            static void WriteRaw(LogSeverity InSeverity, fmt::format_string<Args...> InFormat, Args&&... InArgs)
            {
                GetConsoleLogger()->log(LogSeverityToSpdlogLevel(InSeverity), InFormat, std::forward<Args>(InArgs)...);
            }

        private:
            static TSharedPtr<spdlog::logger> s_ConsoleLogger;

    };
}


#define MT_LOG(Severity, Format, ...) \
    Mint::Core::Log::Write( \
    Mint::Core::LogSeverity::Severity, \
    GetLogCategory(), \
    Format, \
    ##__VA_ARGS__)

#define MT_LOG_STATIC(Severity, Format, ...) \
    Mint::Core::Log::Write( \
    Mint::Core::LogSeverity::Severity, \
    GetStaticLogCategory(), \
    Format, \
    ##__VA_ARGS__)

#define MT_LOG_RAW(Severity, Format, ...) \
    Mint::Core::Log::WriteRaw( \
    Mint::Core::LogSeverity::Severity, \
    Format, \
    ##__VA_ARGS__)

#define MT_LOG_INFO(Format, ...) MT_LOG(Info, Format, __VA_ARGS__)
#define MT_LOG_INFO_RAW(Format, ...) MT_LOG_RAW(Info, Format, __VA_ARGS__)

#define MT_LOG_WARNING(Format, ...) MT_LOG(Warning, Format, __VA_ARGS__)
#define MT_LOG_WARNING_RAW(Format, ...) MT_LOG_RAW(Warning, Format, __VA_ARGS__)

#define MT_LOG_ERROR(Format, ...) MT_LOG(Error, Format, __VA_ARGS__)
#define MT_LOG_ERROR_RAW(Format, ...) MT_LOG_RAW(Error, Format, __VA_ARGS__)

#define MT_LOG_CRITICAL(Format, ...) MT_LOG(Critical, Format, __VA_ARGS__)
#define MT_LOG_CRITICAL_RAW(Format, ...) MT_LOG_RAW(Critical, Format, __VA_ARGS__)