#pragma once

#include "ShaderUniformBinding.h"
#include "Core/Utilities/Core.h"
#include "Management/ShaderMetaData.h"


namespace Mint::Core
{
    struct RenderContext;
    struct LightContext;

    struct ObjectContext;
    struct SceneContext;
    class Shader;

    class IShaderUniformBinding
    {
        public:
            IShaderUniformBinding() = default;
            virtual ~IShaderUniformBinding() = default;

            IShaderUniformBinding(const String& InName): m_Name(InName) {}

            virtual void Init(const Shader* InShader);

        protected:

            String m_Name = "";
            int32 m_UniformLocation = 0;
    };


    class IUniformBinding
    {
        public:
            IUniformBinding() = default;
            virtual ~IUniformBinding() = default;

            void Init(const Shader* InShader) { CacheUniformLocations(InShader); }
            virtual void UploadBinding(const Shader* InShader, const RenderContext& InRenderContext) = 0;


            NO_DISCARD static TArray<TUniquePtr<IUniformBinding>> CreateUniformBindings(
                const TArray<UniformBindingType>& InUniformBindingTypes);

        protected:
            virtual void CacheUniformLocations(const Shader* InShader) = 0;

        private:
            NO_DISCARD static TUniquePtr<IUniformBinding> CreateUniformBinding(UniformBindingType InBindingType);

    };

    class ISingleUniformBinding: public IUniformBinding
    {
        public:
            ISingleUniformBinding() = default;
            ~ISingleUniformBinding() override = default;

        protected:
            void CacheUniformLocations(const Shader* InShader) override;
            virtual const char* GetUniformName() const = 0;

            int32 m_UniformLocation = -1;
    };

    class ObjectModelMatrixBinding: public ISingleUniformBinding
    {
        public:
            ObjectModelMatrixBinding() = default;
            ~ObjectModelMatrixBinding() override = default;

            void UploadBinding(const Shader* InShader, const RenderContext& InRenderContext) override;

        protected:
            const char* GetUniformName() const override
                { return Names::ShaderUniformBindings::Object::ModelMatrix; }
    };

    class SceneViewProjectionMatrixBinding: public ISingleUniformBinding
    {
        public:
            SceneViewProjectionMatrixBinding() = default;
            ~SceneViewProjectionMatrixBinding() override = default;

            void UploadBinding(const Shader* InShader, const RenderContext& InRenderContext) override;

        protected:
            const char* GetUniformName() const override
            { return Names::ShaderUniformBindings::Scene::ViewProjectionMatrix; }
    };

    class ObjectContextUniformBinding: public IUniformBinding
    {
        public:
            ObjectContextUniformBinding() = default;
            ~ObjectContextUniformBinding() override = default;

            void UploadBinding(const Shader* InShader, const RenderContext& InRenderContext) override;

        protected:
            void CacheUniformLocations(const Shader* InShader) override;

        private:
            int32 m_ModelMatLocation = -1;
            int32 m_NormalMatLocation = -1;
    };

    class SceneContextUniformBinding: public IUniformBinding
    {
        public:
            SceneContextUniformBinding() = default;
            ~SceneContextUniformBinding() override = default;

            void UploadBinding(const Shader* InShader, const RenderContext& InRenderContext) override;

        protected:
            void CacheUniformLocations(const Shader* InShader) override;

        private:
            int32 m_ViewProjectionMatLocation = -1;
            int32 m_CameraPositionLocation = -1;
    };

    class DirectionalLightContextUniformBinding: public IUniformBinding
    {
        public:
            DirectionalLightContextUniformBinding() = default;
            ~DirectionalLightContextUniformBinding() override = default;

            void UploadBinding(const Shader* InShader, const RenderContext& InRenderContext) override;

        protected:
            void CacheUniformLocations(const Shader* InShader) override;

        private:

            int32 m_DirectionLocation = -1;
            int32 m_AmbientColorLocation = -1;
            int32 m_BaseColorLocation = -1;
    };


    struct PointLightUniformLocations
    {
        int32 PositionLocation;
        int32 BaseColorLocation;
        int32 RadiusLocation;
    };

    class PointLightsContextUniformBinding: public IUniformBinding
    {
        public:
            PointLightsContextUniformBinding() = default;
            ~PointLightsContextUniformBinding() override = default;

            void UploadBinding(const Shader* InShader, const RenderContext& InRenderContext) override;

        protected:
            void CacheUniformLocations(const Shader* InShader) override;

        private:

            int32 m_PointLightsCountLocation = -1;
            TArray<PointLightUniformLocations> m_PointLightUniformLocations;
    };

    class DirectionalLightShadowContextUniformBinding: public IUniformBinding
    {
        public:
            DirectionalLightShadowContextUniformBinding() = default;
            ~DirectionalLightShadowContextUniformBinding() override = default;

            void UploadBinding(const Shader* InShader, const RenderContext& InRenderContext) override;

        protected:
            void CacheUniformLocations(const Shader* InShader) override;

        private:

            int32 m_HasShadowMapLocation = -1;

            int32 m_LightViewProjectionMatrixLocation = -1;
            int32 m_ShadowBiasLocation = -1;
            int32 m_RadiusPCFLocation = -1;
            int32 m_RadiusSquaredLocation = -1;


            int32 m_ShadowMapTextureLocation = -1;
    };

    class FrameContextUniformBinding: public IUniformBinding
    {
        public:
            FrameContextUniformBinding() = default;
            ~FrameContextUniformBinding() override = default;

            void UploadBinding(const Shader* InShader, const RenderContext& InRenderContext) override;

        protected:
            void CacheUniformLocations(const Shader* InShader) override;

        private:

            int32 m_SceneColorMapTextureLocation = -1;
    };


}
