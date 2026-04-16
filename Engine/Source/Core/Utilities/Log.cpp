
#include "Core/Utilities/Log.h"
#include "spdlog/sinks/stdout_color_sinks.h"


namespace Mint::Core
{
    std::shared_ptr<spdlog::logger> Log::s_ConsoleLogger;

    void Log::Init()
    {
        s_ConsoleLogger = spdlog::stdout_color_st("ConsoleLogger");
        SetSeverityLevel(LogSeverity::Trace);
        s_ConsoleLogger->set_pattern("%^ [%H:%M:%S:%e] %v %$");

        MT_LOG_STATIC(Info, "{}", "Init");
    }

    void Log::SetSeverityLevel(LogSeverity InNewSeverityLevel)
    {
        s_ConsoleLogger->set_level(LogSeverityToSpdlogLevel(InNewSeverityLevel));
    }
}
