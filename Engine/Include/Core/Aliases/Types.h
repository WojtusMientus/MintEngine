#pragma once

#include <cstdint>
#include <string>
#include "glm/glm.hpp"
#include "glm/fwd.hpp"


namespace Mint::Core
{
    using int8 = std::int8_t;
    using uint8 = std::uint8_t;

    using int16 = std::int16_t;
    using uint16 = std::uint16_t;

    using int32 = std::int32_t;
    using uint32 = std::uint32_t;

    using int64 = std::int64_t;
    using uint64 = std::uint64_t;

    using float32 = float;
    using float64 = double;

    using uchar = unsigned char;

    using String = std::string;

    using Vector2 = glm::vec2;
    using Vector3 = glm::vec3;
    using Vector4 = glm::vec4;

    using Matrix3 = glm::mat3;
    using Matrix4 = glm::mat4;

    using Quat = glm::quat;

    template<typename Signature>
    using Function = std::function<Signature>;
}
