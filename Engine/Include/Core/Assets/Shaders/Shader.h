#pragma once

#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    struct ShaderInitData
    {
        String VertexShaderCode;
        String FragmentShaderCode;
    };

    class Shader
    {
        DEFINE_LOG_CATEGORY(Shader)

        public:
            Shader() = default;
            ~Shader();

            void InitShader(const ShaderInitData& InShaderInitData);

            void Use() const;

            void SetUniformInt(const String& InUniformName, int32 InValue) const;
            void SetUniformInt(int32 InUniformLocation, int32 InValue) const;

            void SetUniformFloat(const String& InUniformName, float32 InValue) const;
            void SetUniformFloat(int32 InUniformLocation, float32 InValue) const;

            void SetUniformVector2f(const String& InUniformName, const Vector2& InVector) const;
            void SetUniformVector2f(int32 InUniformLocation, const Vector2& InVector) const;

            void SetUniformVector3f(const String& InUniformName, const Vector3& InVector) const;
            void SetUniformVector3f(int32 InUniformLocation, const Vector3& InVector) const;

            void SetUniformVector4f(const String& InUniformName, const Vector4& InVector) const;
            void SetUniformVector4f(int32 InUniformLocation, const Vector4& InVector) const;

            void SetUniformMatrix3f(const String& InUniformName, const Matrix3& InMatrix) const;
            void SetUniformMatrix3f(int32 InUniformLocation, const Matrix3& InMatrix) const;

            void SetUniformMatrix4f(const String& InUniformName, const Matrix4& InMatrix) const;
            void SetUniformMatrix4f(int32 InUniformLocation, const Matrix4& InMatrix) const;


        private:

            uint32 CreateShader(uint32 /* GLenum */ InShaderType, const String& InShaderCode);
            void CreateProgram(uint32 InVertexShaderID, uint32 InFragmentShaderID);

            void HandleShaderCompilationErrors(uint32 /* GLenum */ InShaderType, unsigned int InShaderID) const;
            void HandleProgramCompilationErrors() const;

            NO_DISCARD const char* GetShaderName(uint32 /* GLenum */ InShaderType) const;

            NO_DISCARD int32 GetUniformLocation(const String& InUniformName) const;

            uint32 m_ShaderID = 0;


            friend class IShaderProperty;
    };
}
