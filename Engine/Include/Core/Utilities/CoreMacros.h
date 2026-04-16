#pragma once

#define DEBUG_BREAK() __debugbreak()
#define NO_DISCARD [[nodiscard]]
#define BIT(x) (1u << (x))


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

#define ASSERT_RETURN(Expression)\
    if (!(Expression))\
    {\
        DEBUG_BREAK();\
        return;\
    }