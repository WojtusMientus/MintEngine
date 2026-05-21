#pragma once

#define DEBUG_BREAK()\
    if (::IsDebuggerPresent()) \
    { \
        __debugbreak(); \
    }

#define NO_DISCARD [[nodiscard]]
#define FORCEINLINE __forceinline
#define BIT(x) (1u << (x))

#define STRINGIFY(x) #x

#define INVALID_INDEX (-1)

#define INVALID_ID 0

#define MT_ABORT() std::abort()

#define CHECK(Expression)\
    if (!(Expression))\
    {\
        MT_LOG_ERROR_RAW("Check failed: '{}' at {}:{}", #Expression, __FILE__, __LINE__); \
        DEBUG_BREAK(); \
        MT_ABORT();\
    }

#define CHECK_MESSAGE(Expression, ...)\
    if (!(Expression))\
    {\
        MT_LOG_ERROR_RAW("Check failed: '{}' at {}:{} - {}", #Expression, __FILE__, __LINE__, fmt::format(__VA_ARGS__));\
        DEBUG_BREAK();\
        MT_ABORT();\
    }

#define ASSERT(Expression)\
    if (!(Expression))\
    {\
        DEBUG_BREAK();\
    }

#define ASSERT_MESSAGE(Expression, Format, ...)\
    if (!(Expression))\
    {\
        MT_LOG_ERROR_RAW(Format, __VA_ARGS__);\
        DEBUG_BREAK();\
    }

#define ASSERT_RETURN(Expression)\
    if (!(Expression))\
    {\
        DEBUG_BREAK();\
        return;\
    }

#define ASSERT_MESSAGE_RETURN(Expression, Format, ...)\
    if (!(Expression))\
    {\
        MT_LOG_ERROR_RAW(Format, __VA_ARGS__);\
        DEBUG_BREAK();\
        return;\
    }


#ifndef ENGINE_ROOT
    #define ENGINE_ROOT "" // For IDE errors - defined in Cmake
#endif