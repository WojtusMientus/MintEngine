#pragma once

#include "Core/Utilities/Core.h"
#include "ModelMetaData.h"

namespace Mint::Core
{
    struct ModelHandle
    {
        static constexpr uint32 InvalidModelHandle = 0;

        public:

            ModelHandle() = default;
            ~ModelHandle() = default;

            static ModelHandle CreateHandleFromMetaData(const ModelMetaData& InMetadata)
                { return ModelHandle(InMetadata.ID); }

            static ModelHandle CreateHandleFromID(uint32 InModelHandleID)
                { return ModelHandle(InModelHandleID); }

            NO_DISCARD bool operator==(const ModelHandle& OtherHandle) const
                { return m_ModelHandleID == OtherHandle.m_ModelHandleID; }

            NO_DISCARD FORCEINLINE uint32 GetID() { return m_ModelHandleID; }
            NO_DISCARD FORCEINLINE uint32 GetID() const { return m_ModelHandleID; }


            static ModelHandle Quad;
            static ModelHandle Cube;
            static ModelHandle Sphere;
            static ModelHandle Capsule;
            static ModelHandle Cylinder;

        private:

            ModelHandle(uint32 InModelHandleID): m_ModelHandleID(InModelHandleID) {}

            uint32 m_ModelHandleID = 0;
    };

    inline ModelHandle ModelHandle::Quad = ModelHandle(InvalidModelHandle);
    inline ModelHandle ModelHandle::Cube = ModelHandle(InvalidModelHandle);
    inline ModelHandle ModelHandle::Sphere = ModelHandle(InvalidModelHandle);
    inline ModelHandle ModelHandle::Capsule = ModelHandle(InvalidModelHandle);
    inline ModelHandle ModelHandle::Cylinder = ModelHandle(InvalidModelHandle);
}
