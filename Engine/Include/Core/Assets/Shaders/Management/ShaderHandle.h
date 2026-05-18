#pragma once

#include "Core/Utilities/Core.h"
#include "ShaderMetaData.h"


namespace Mint::Core
{
    struct ShaderHandle
    {
        static constexpr uint32 InvalidShaderHandle = 0;

        public:

            ShaderHandle() = default;
            ~ShaderHandle() = default;

            static ShaderHandle CreateHandleFromMetaData(const ShaderMetaData& InMetadata)
                { return ShaderHandle(InMetadata.ID); }

            static ShaderHandle CreateHandleFromID(uint32 InShaderHandleID)
                { return ShaderHandle(InShaderHandleID); }

            NO_DISCARD bool operator==(const ShaderHandle& OtherHandle) const
                { return m_ShaderHandleID == OtherHandle.m_ShaderHandleID; }

            NO_DISCARD FORCEINLINE uint32 GetID() { return m_ShaderHandleID; }
            NO_DISCARD FORCEINLINE uint32 GetID() const { return m_ShaderHandleID; }


            static ShaderHandle Lit;
            static ShaderHandle Unlit;
            static ShaderHandle Normal;
            static ShaderHandle UV;

        private:

            ShaderHandle(uint32 InShaderHandleID): m_ShaderHandleID(InShaderHandleID) {}

            uint32 m_ShaderHandleID = InvalidShaderHandle;
    };

    inline ShaderHandle ShaderHandle::Lit = ShaderHandle(InvalidShaderHandle);
    inline ShaderHandle ShaderHandle::Unlit = ShaderHandle(InvalidShaderHandle);
    inline ShaderHandle ShaderHandle::Normal = ShaderHandle(InvalidShaderHandle);
    inline ShaderHandle ShaderHandle::UV = ShaderHandle(InvalidShaderHandle);
}
