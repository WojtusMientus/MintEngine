#pragma once

#include "Core/Utilities/Core.h"
#include "yaml-cpp/emitter.h"
#include "yaml-cpp/node/node.h"


namespace YAML
{
    template<>
    struct convert<Mint::Core::Vector2>
    {
        static Node encode(const Mint::Core::Vector2& InVector)
        {
            Node InNode;
            InNode.push_back(InVector.x);
            InNode.push_back(InVector.y);
            return InNode;
        }

        static bool decode(const Node& InNode, Mint::Core::Vector2& InVector)
        {

            if(!InNode.IsSequence() || InNode.size() != 2) {
                return false;
            }

            InVector.x = InNode[0].as<double>();
            InVector.y = InNode[1].as<double>();
            return true;
        }
    };

    template<>
    struct convert<Mint::Core::Vector3>
    {
        static Node encode(const Mint::Core::Vector3& InVector)
        {
            Node InNode;
            InNode.push_back(InVector.x);
            InNode.push_back(InVector.y);
            InNode.push_back(InVector.z);
            return InNode;
        }

        static bool decode(const Node& InNode, Mint::Core::Vector3& InVector)
        {

            if(!InNode.IsSequence() || InNode.size() != 3) {
                return false;
            }

            InVector.x = InNode[0].as<double>();
            InVector.y = InNode[1].as<double>();
            InVector.z = InNode[2].as<double>();
            return true;
        }
    };

    template<>
   struct convert<Mint::Core::Vector4>
    {
        static Node encode(const Mint::Core::Vector4& InVector)
        {
            Node InNode;
            InNode.push_back(InVector.x);
            InNode.push_back(InVector.y);
            InNode.push_back(InVector.z);
            InNode.push_back(InVector.w);
            return InNode;
        }

        static bool decode(const Node& InNode, Mint::Core::Vector4& InVector)
        {

            if(!InNode.IsSequence() || InNode.size() != 4) {
                return false;
            }

            InVector.x = InNode[0].as<double>();
            InVector.y = InNode[1].as<double>();
            InVector.z = InNode[2].as<double>();
            InVector.w = InNode[3].as<double>();
            return true;
        }
    };

    template<>
    struct convert<Mint::Core::Quat>
    {
        static Node encode(const Mint::Core::Quat& InQuat)
        {
            Node InNode;
            InNode.push_back(InQuat.x);
            InNode.push_back(InQuat.y);
            InNode.push_back(InQuat.z);
            InNode.push_back(InQuat.w);
            return InNode;
        }

        static bool decode(const Node& InNode, Mint::Core::Quat& InQuat)
        {

            if(!InNode.IsSequence() || InNode.size() != 4) {
                return false;
            }

            InQuat.x = InNode[0].as<double>();
            InQuat.y = InNode[1].as<double>();
            InQuat.z = InNode[2].as<double>();
            InQuat.w = InNode[3].as<double>();
            return true;
        }
    };
}

namespace Mint::Core
{
    inline YAML::Emitter& operator<< (YAML::Emitter& OutEmitter, const Vector2& InVector) {
        OutEmitter << YAML::Flow;
        OutEmitter << YAML::BeginSeq << InVector.x << InVector.y << YAML::EndSeq;
        return OutEmitter;
    }

    inline YAML::Emitter& operator<< (YAML::Emitter& OutEmitter, const Vector3& InVector) {
        OutEmitter << YAML::Flow;
        OutEmitter << YAML::BeginSeq << InVector.x << InVector.y << InVector.z << YAML::EndSeq;
        return OutEmitter;
    }

    inline YAML::Emitter& operator<< (YAML::Emitter& OutEmitter, const Vector4& InVector) {
        OutEmitter << YAML::Flow;
        OutEmitter << YAML::BeginSeq << InVector.x << InVector.y << InVector.z << InVector.w << YAML::EndSeq;
        return OutEmitter;
    }

    inline YAML::Emitter& operator<< (YAML::Emitter& OutEmitter, const Quat& InQuat) {
        OutEmitter << YAML::Flow;
        OutEmitter << YAML::BeginSeq << InQuat.x << InQuat.y << InQuat.z << InQuat.w << YAML::EndSeq;
        return OutEmitter;
    }
}
