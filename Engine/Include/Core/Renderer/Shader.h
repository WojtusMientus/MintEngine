#pragma once

#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class Shader
    {
        DEFINE_LOG_CATEGORY(Shader)

        public:
            Shader();
            Shader(const char* InVertexShaderPath, const char* InFragmentShaderPath);
            ~Shader();

            void InitShader(const char* InVertexShaderPath, const char* InFragmentShaderPath);
            void Use();

            void SetUniformMatrix4f(const String& InUniformName, const Matrix4& InMatrix);

        private:

            String LoadShaderCode(const char* InShaderPath);
            uint32 CreateShader(uint32 /* GLenum */ InShaderType, const String& InShaderCode);
            void CreateProgram(uint32 InVertexShaderID, uint32 InFragmentShaderID);

            void HandleShaderCompilationErrors(uint32 /* GLenum */ InShaderType, unsigned int InShaderID);
            void HandleProgramCompilationErrors();

            const char *GetShaderName(uint32 /* GLenum */ InShaderType);

            uint32 m_ShaderID;

    };
}
