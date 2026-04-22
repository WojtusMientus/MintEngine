#pragma once

#include "Core/Assets/Shaders/Management/ShaderMetaData.h"
#include "Core/Assets/Textures/Management/TextureHandle.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class Texture;
    class Shader;

    // enum class ShaderPropertyType: uint8
    // {
    //     None,
    //     Bool, Int, Float,
    //     Vec2, Vec3, Vec4,
    //     Mat3, Mat4,
    //     Texture
    // };

    class IShaderProperty
    {
        public:
            IShaderProperty() = default;
            virtual ~IShaderProperty() = default;

            IShaderProperty(const String& InName, ShaderPropertyType InPropertyType):
                m_Name(InName), m_Type(InPropertyType) {}

            virtual void Init(const Shader* InShader);

            virtual void UploadProperty(const Shader* InShader) = 0;

            void SetPropertyName(const String& InName) { m_Name = InName; }
            FORCEINLINE NO_DISCARD const String& GetName() const { return m_Name; }
            FORCEINLINE NO_DISCARD ShaderPropertyType GetPropertyType() const { return m_Type; }

            NO_DISCARD static TArray<TUniquePtr<IShaderProperty>> CreateShaderProperties(
                const TArray<ShaderPropertyTypeMetaData>& InShaderPropertiesMetaData);

        protected:

            String m_Name = "";
            ShaderPropertyType m_Type = ShaderPropertyType::None;
            int32 m_UniformLocation = 0;

            inline static int32 m_CurrentTextureSlot = 0;

        private:

            NO_DISCARD static TUniquePtr<IShaderProperty> CreateShaderProperty(const ShaderPropertyTypeMetaData& InMetaData);
    };

    class BoolShaderProperty: public IShaderProperty
    {
        public:
            BoolShaderProperty() = default;
            ~BoolShaderProperty() override = default;

            BoolShaderProperty(const String& InName):
                IShaderProperty(InName, ShaderPropertyType::Bool) {}

            virtual void UploadProperty(const Shader* InShader) override;
            void SetPropertyValue(bool InValue) { m_Value = InValue; }

        private:
            bool m_Value = false;
    };

    class IntShaderProperty: public IShaderProperty
    {
        public:
            IntShaderProperty() = default;
            ~IntShaderProperty() override = default;

            IntShaderProperty(const String& InName):
                IShaderProperty(InName, ShaderPropertyType::Int) {}

            virtual void UploadProperty(const Shader* InShader) override;
            void SetPropertyValue(int32 InValue) { m_Value = InValue; }

        private:
            int32 m_Value = 0;
    };

    class FloatShaderProperty: public IShaderProperty
    {
        public:
            FloatShaderProperty() = default;
            ~FloatShaderProperty() override = default;

            FloatShaderProperty(const String& InName):
                IShaderProperty(InName, ShaderPropertyType::Float) {}

            virtual void UploadProperty(const Shader* InShader) override;
            void SetPropertyValue(float32 InValue) { m_Value = InValue; }

        private:
            float32 m_Value = 0.0f;
    };

    class Vector2ShaderProperty: public IShaderProperty
    {
        public:
            Vector2ShaderProperty() = default;
            ~Vector2ShaderProperty() override = default;

            Vector2ShaderProperty(const String& InName):
                IShaderProperty(InName, ShaderPropertyType::Vec2) {}

            virtual void UploadProperty(const Shader* InShader) override;
            void SetPropertyValue(const Vector2& InValue) { m_Value = InValue; }

        private:
            Vector2 m_Value = Vector2(1.0f);
    };

    class Vector3ShaderProperty: public IShaderProperty
    {
        public:
            Vector3ShaderProperty() = default;
            ~Vector3ShaderProperty() override = default;

            Vector3ShaderProperty(const String& InName):
                IShaderProperty(InName, ShaderPropertyType::Vec3){}

            virtual void UploadProperty(const Shader* InShader) override;
            void SetPropertyValue(const Vector3& InValue) { m_Value = InValue; }

        private:
            Vector3 m_Value = Vector3(0.0f);
    };

    class Vector4ShaderProperty: public IShaderProperty
    {
        public:
            Vector4ShaderProperty() = default;
            ~Vector4ShaderProperty() override = default;

            Vector4ShaderProperty(const String& InName):
                IShaderProperty(InName, ShaderPropertyType::Vec4) {}

            virtual void UploadProperty(const Shader* InShader) override;
            void SetPropertyValue(const Vector4& InValue) { m_Value = InValue; }

        private:
            Vector4 m_Value = Vector4(0.0f);
    };

    class Matrix3ShaderProperty: public IShaderProperty
    {
        public:
            Matrix3ShaderProperty() = default;
            ~Matrix3ShaderProperty() override = default;

            Matrix3ShaderProperty(const String& InName):
                IShaderProperty(InName, ShaderPropertyType::Mat3) {}

            virtual void UploadProperty(const Shader* InShader) override;
            void SetPropertyValue(const Matrix3& InValue) { m_Value = InValue; }

        private:
            Matrix3 m_Value = Matrix3(1.0f);
    };

    class Matrix4ShaderProperty: public IShaderProperty
    {
        public:
            Matrix4ShaderProperty() = default;
            ~Matrix4ShaderProperty() override = default;

            Matrix4ShaderProperty(const String& InName):
                IShaderProperty(InName, ShaderPropertyType::Mat4) {}

            virtual void UploadProperty(const Shader* InShader) override;
            void SetPropertyValue(const Matrix4& InValue) { m_Value = InValue; }

        private:
            Matrix4 m_Value = Matrix4(1.0f);
    };

    class TextureShaderProperty: public IShaderProperty
    {
        public:
            TextureShaderProperty() = default;
            ~TextureShaderProperty() override = default;

            TextureShaderProperty(const String& InName);

            void Init(const Shader* InShader) override;

            virtual void UploadProperty(const Shader* InShader) override;

            void SetPropertyValue(const TextureHandle& InHandle);

        private:

            void SetDefaultValue();

            TextureHandle m_Handle;
            Texture* m_Texture = nullptr;
            int32 m_TextureSlot = 0;
    };
}
