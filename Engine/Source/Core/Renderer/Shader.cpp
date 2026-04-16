
#include "Core/Renderer/Shader.h"
#include "glad/glad.h"
#include <fstream>
#include "glm/gtc/type_ptr.hpp"


namespace Mint::Core
{
    Shader::Shader()
    {
    }

    Shader::Shader(const char *InVertexShaderPath, const char *InFragmentShaderPath)
    {
        InitShader(InVertexShaderPath, InFragmentShaderPath);
    }

    Shader::~Shader()
    {
        glDeleteProgram(m_ShaderID);
    }

    void Shader::InitShader(const char *InVertexShaderPath, const char *InFragmentShaderPath)
    {
        String LoadedVertexShaderCode = LoadShaderCode(InVertexShaderPath);
        String LoadedFragmentShaderCode = LoadShaderCode(InFragmentShaderPath);

        uint32 VertexShaderID = CreateShader(GL_VERTEX_SHADER, LoadedVertexShaderCode);
        uint32 FragmentShaderID = CreateShader(GL_FRAGMENT_SHADER, LoadedFragmentShaderCode);

        CreateProgram(VertexShaderID, FragmentShaderID);
    }

    void Shader::Use()
    {
        glUseProgram(m_ShaderID);
    }

    void Shader::SetUniformMatrix4f(const String& InUniformName, const Matrix4& InMatrix)
    {
        uint32 UniformLocation = glGetUniformLocation(m_ShaderID, InUniformName.c_str());
        glUniformMatrix4fv(UniformLocation, 1, GL_FALSE, glm::value_ptr(InMatrix));
    }

    String Shader::LoadShaderCode(const char *InShaderPath)
    {
        std::ifstream ShaderFileStream;
        std::stringstream ShaderStream;

        ShaderFileStream.open(InShaderPath);
        if(ShaderFileStream.is_open())
        {
            ShaderStream << ShaderFileStream.rdbuf();
            ShaderFileStream.close();
        }

        return ShaderStream.str();
    }

    uint32 Shader::CreateShader(GLenum InShaderType, const String &InShaderCode)
    {
        const char* ShaderSourceCString = InShaderCode.c_str();

        uint32 CreatedShaderID = glCreateShader(InShaderType);
        glShaderSource(CreatedShaderID, 1, &ShaderSourceCString, nullptr);
        glCompileShader(CreatedShaderID);
        HandleShaderCompilationErrors(InShaderType, CreatedShaderID);

        return CreatedShaderID;
    }

    void Shader::CreateProgram(uint32 InVertexShaderID, uint32 InFragmentShaderID)
    {
        m_ShaderID = glCreateProgram();
        glAttachShader(m_ShaderID, InVertexShaderID);
        glAttachShader(m_ShaderID, InFragmentShaderID);

        glLinkProgram(m_ShaderID);
        HandleProgramCompilationErrors();

        glDeleteShader(InVertexShaderID);
        glDeleteShader(InFragmentShaderID);
    }

    void Shader::HandleShaderCompilationErrors(GLenum InShaderType, unsigned int InShaderID)
    {
        int Success = 0;
        glGetShaderiv(InShaderID, GL_COMPILE_STATUS, &Success);

        if (!Success)
        {
            char InfoLog[512];
            glGetShaderInfoLog(InShaderID, 512, nullptr, InfoLog);
            MT_LOG_ERROR("Compilation Error {} {} - ", GetShaderName(InShaderType), InfoLog)
        }
    }

    void Shader::HandleProgramCompilationErrors()
    {
        int Success = 0;
        glGetProgramiv(m_ShaderID, GL_LINK_STATUS, &Success);

        if (!Success)
        {
            char InfoLog[512];
            glGetProgramInfoLog(m_ShaderID, 512, nullptr, InfoLog);
            MT_LOG_ERROR("Program Compilation Error - {}", InfoLog)
        }
    }

    const char* Shader::GetShaderName(GLenum ShaderType)
    {
        switch (ShaderType)
        {
            case GL_VERTEX_SHADER:   return "Vertex Shader";
            case GL_FRAGMENT_SHADER: return "Fragment Shader";
            default: return "Unknown Shader Type";
        }
    }
}
