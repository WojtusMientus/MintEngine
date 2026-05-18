#pragma once

#include "Core/Assets/Shaders/Management/ShaderMetaData.h"
#include "Core/Assets/Textures/Management/TextureHandle.h"
#include "Core/Interfaces/Nameable.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class Texture;
    class Shader;

#define DECLARE_MATERIAL_PROPERTY(InPropertyType)\
    public: \
        NO_DISCARD static constexpr MaterialPropertyType StaticType()\
            { \
            return Mint::Core::MaterialPropertyType::InPropertyType; \
            } \
        \
        NO_DISCARD MaterialPropertyType GetPropertyType() const override \
            { \
            return StaticType(); \
            } \
        NO_DISCARD static const char* StaticTypeName()\
            { \
            return #InPropertyType; \
            } \
        NO_DISCARD const char* GetPropertyTypeName() const override  \
            { \
            return StaticTypeName(); \
            } \
    private:

    class IMaterialProperty: public INameable
    {
        public:
            IMaterialProperty() = default;
            ~IMaterialProperty() override = default;

            IMaterialProperty(const String& InName): INameable(InName) {}

            virtual void Init(const Shader* InShader);
            virtual void UploadProperty(const Shader* InShader) = 0;


            NO_DISCARD virtual MaterialPropertyType GetPropertyType() const { return MaterialPropertyType::None; }
            NO_DISCARD virtual const char* GetPropertyTypeName() const { return "None"; }

            NO_DISCARD static TArray<TUniquePtr<IMaterialProperty>> CreateShaderProperties(
                const TArray<ShaderPropertyTypeMetaData>& InShaderPropertiesMetaData);

        protected:

            int32 m_UniformLocation = 0;
            inline static int32 m_CurrentTextureSlot = 0;

        private:

            NO_DISCARD static TUniquePtr<IMaterialProperty> CreateShaderProperty(const ShaderPropertyTypeMetaData& InMetaData);
    };




    class BoolShaderProperty: public IMaterialProperty
    {
        DECLARE_MATERIAL_PROPERTY(Bool);

        public:
            BoolShaderProperty() = default;
            ~BoolShaderProperty() override = default;

            BoolShaderProperty(const String& InName): IMaterialProperty(InName) {}

            void UploadProperty(const Shader* InShader) override;

            void SetPropertyValue(bool InValue) { m_Value = InValue; }
            NO_DISCARD FORCEINLINE bool GetPropertyValue() const { return m_Value; }

        private:
            bool m_Value = false;
    };

    class IntShaderProperty: public IMaterialProperty
    {
        DECLARE_MATERIAL_PROPERTY(Int);

        public:
            IntShaderProperty() = default;
            ~IntShaderProperty() override = default;

            IntShaderProperty(const String& InName): IMaterialProperty(InName) {}

            void UploadProperty(const Shader* InShader) override;

            void SetPropertyValue(int32 InValue) { m_Value = InValue; }
            NO_DISCARD FORCEINLINE int32 GetPropertyValue() const { return m_Value; }

        private:
            int32 m_Value = 0;
    };

    class FloatShaderProperty: public IMaterialProperty
    {
        DECLARE_MATERIAL_PROPERTY(Float);

        public:
            FloatShaderProperty() = default;
            ~FloatShaderProperty() override = default;

            FloatShaderProperty(const String& InName): IMaterialProperty(InName) {}

            void UploadProperty(const Shader* InShader) override;

            void SetPropertyValue(float32 InValue) { m_Value = InValue; }
            NO_DISCARD FORCEINLINE float32 GetPropertyValue() const { return m_Value; }


        private:
            float32 m_Value = 0.0f;
    };

    class Vector2ShaderProperty: public IMaterialProperty
    {
        DECLARE_MATERIAL_PROPERTY(Vec2);

        public:
            Vector2ShaderProperty() = default;
            ~Vector2ShaderProperty() override = default;

            Vector2ShaderProperty(const String& InName): IMaterialProperty(InName) {}

            void UploadProperty(const Shader* InShader) override;

            void SetPropertyValue(const Vector2& InValue) { m_Value = InValue; }
            NO_DISCARD FORCEINLINE Vector2 GetPropertyValue() const { return m_Value; }


        private:
            Vector2 m_Value = Vec2::One;
    };

    class Vector3ShaderProperty: public IMaterialProperty
    {
        DECLARE_MATERIAL_PROPERTY(Vec3);

        public:
            Vector3ShaderProperty() = default;
            ~Vector3ShaderProperty() override = default;

            Vector3ShaderProperty(const String& InName): IMaterialProperty(InName){}

            void UploadProperty(const Shader* InShader) override;

            void SetPropertyValue(const Vector3& InValue) { m_Value = InValue; }
            NO_DISCARD FORCEINLINE Vector3 GetPropertyValue() const { return m_Value; }


        private:
            Vector3 m_Value = Vec3::One;
    };

    class Vector4ShaderProperty: public IMaterialProperty
    {
        DECLARE_MATERIAL_PROPERTY(Vec4);

        public:
            Vector4ShaderProperty() = default;
            ~Vector4ShaderProperty() override = default;

            Vector4ShaderProperty(const String& InName): IMaterialProperty(InName) {}

            void UploadProperty(const Shader* InShader) override;

            void SetPropertyValue(const Vector4& InValue) { m_Value = InValue; }
            NO_DISCARD FORCEINLINE Vector4 GetPropertyValue() const { return m_Value; }


        private:
            Vector4 m_Value = Vec4::One;
    };

    class Matrix3ShaderProperty: public IMaterialProperty
    {
        DECLARE_MATERIAL_PROPERTY(Mat3);


        public:
            Matrix3ShaderProperty() = default;
            ~Matrix3ShaderProperty() override = default;

            Matrix3ShaderProperty(const String& InName): IMaterialProperty(InName) {}

            void UploadProperty(const Shader* InShader) override;

            void SetPropertyValue(const Matrix3& InValue) { m_Value = InValue; }
            NO_DISCARD FORCEINLINE Matrix3 GetPropertyValue() const { return m_Value; }


        private:
            Matrix3 m_Value = Matrix3(1.0f);
    };

    class Matrix4ShaderProperty: public IMaterialProperty
    {
        DECLARE_MATERIAL_PROPERTY(Mat4);

        public:
            Matrix4ShaderProperty() = default;
            ~Matrix4ShaderProperty() override = default;

            Matrix4ShaderProperty(const String& InName): IMaterialProperty(InName) {}

            void UploadProperty(const Shader* InShader) override;

            void SetPropertyValue(const Matrix4& InValue) { m_Value = InValue; }
            NO_DISCARD FORCEINLINE Matrix4 GetPropertyValue() const { return m_Value; }


        private:
            Matrix4 m_Value = Matrix4(1.0f);
    };

    class TextureShaderProperty: public IMaterialProperty
    {
        DECLARE_MATERIAL_PROPERTY(Texture);

        public:
            TextureShaderProperty() = default;
            ~TextureShaderProperty() override = default;

            TextureShaderProperty(const String& InName);

            void Init(const Shader* InShader) override;

            void UploadProperty(const Shader* InShader) override;

            void SetPropertyValue(uint32 InHandleID);
            NO_DISCARD FORCEINLINE uint32 GetPropertyValue() const { return m_Handle.GetID(); }

            void SetPropertyHandle(const TextureHandle& InHandle);
            NO_DISCARD FORCEINLINE TextureHandle GetPropertyHandle() const { return m_Handle; }


        private:

            void SetDefaultValue();

            TextureHandle m_Handle = TextureHandle::DefaultAlbedo;
            int32 m_TextureSlot = 0;
    };
}
