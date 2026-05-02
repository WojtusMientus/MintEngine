
#include "Core/Assets/Shaders/Management/ShaderRegistry.h"
#include "Core/Assets/Shaders/Management/ShaderLoader.h"
#include "Core/Assets/Shaders/Management/ShaderHandle.h"


namespace Mint::Core
{
    void ShaderRegistry::Init()
    {
        RegisterDefaultEngineShaders();
        MT_LOG_INFO("Init");
    }

    const ShaderMetaData& ShaderRegistry::GetShaderMetaData(const ShaderHandle& InShaderHandle)
    {
        CHECK_MESSAGE(Get().m_ShaderRegistry.contains(InShaderHandle.GetID()), "Cannot Find Shader!");
        return Get().m_ShaderRegistry[InShaderHandle.GetID()];
    }

    const TArray<ShaderPropertyTypeMetaData>& ShaderRegistry::GetShaderPropertiesMetaData(
        const ShaderHandle &InShaderHandle)
    {
        CHECK_MESSAGE(Get().m_ShaderRegistry.contains(InShaderHandle.GetID()), "Cannot Find Shader!");
        return Get().m_ShaderRegistry[InShaderHandle.GetID()].Properties;
    }

    TArray<const ShaderMetaData *> ShaderRegistry::GetAllShadersMetaData()
    {
        TArray<const ShaderMetaData*> ShadersMetaData;
        ShadersMetaData.Reserve(Get().m_ShaderRegistry.size());

        for (const auto& Element: Get().m_ShaderRegistry)
        {
            ShadersMetaData.Add(&Element.second);
        }

        return ShadersMetaData;
    }

    void ShaderRegistry::RegisterDefaultEngineShaders()
    {
        AddShaderToRegistry(ShaderMetaData::Default);
        ShaderHandle::Default = ShaderHandle::CreateHandleFromMetaData(ShaderMetaData::Default);

        AddShaderToRegistry(ShaderMetaData::Unlit);
        ShaderHandle::Unlit = ShaderHandle::CreateHandleFromMetaData(ShaderMetaData::Unlit);

        AddShaderToRegistry(ShaderMetaData::Normal);
        ShaderHandle::Normal = ShaderHandle::CreateHandleFromMetaData(ShaderMetaData::Normal);

        AddShaderToRegistry(ShaderMetaData::UV);
        ShaderHandle::UV = ShaderHandle::CreateHandleFromMetaData(ShaderMetaData::UV);
    }

    void ShaderRegistry::AddShaderToRegistry(const ShaderMetaData& InShaderMetaData)
    {
        auto Success = m_ShaderRegistry.try_emplace(InShaderMetaData.ID, InShaderMetaData);
        ASSERT(Success.second);
    }
}
