
#include "Core/Assets/Shaders/Shader.h"
#include "glad/glad.h"
#include "glm/gtc/type_ptr.hpp"


namespace Mint::Core
{
    Shader::~Shader()
    {
        glDeleteProgram(m_ShaderID);
    }

    void Shader::InitShader(const ShaderInitData& InShaderInitData)
    {
        uint32 VertexShaderID = CreateShader(GL_VERTEX_SHADER, InShaderInitData.VertexShaderCode);
        uint32 FragmentShaderID = CreateShader(GL_FRAGMENT_SHADER, InShaderInitData.FragmentShaderCode);

        CreateProgram(VertexShaderID, FragmentShaderID);

        m_Handle = InShaderInitData.Handle;

        InitUniformBindings(InShaderInitData.UniformBindings);
    }

    void Shader::InitUniformBindings(const TArray<UniformBindingType>& InUniformBindingTypes)
    {
        m_UniformBindings = IUniformBinding::CreateUniformBindings(InUniformBindingTypes);

        for (const TUniquePtr<IUniformBinding>& CurrentBinding : m_UniformBindings)
        {
            CurrentBinding->Init(this);
        }
    }

    void Shader::Use() const
    {
        glUseProgram(m_ShaderID);
    }

    void Shader::UploadUniforms(const RenderContext& InRenderContext) const
    {
        for (const TUniquePtr<IUniformBinding>& CurrentBinding : m_UniformBindings)
        {
            CurrentBinding->UploadBinding(this, InRenderContext);
        }
    }

    void Shader::SetUniformInt(const String& InUniformName, int32 InValue) const
    {
        int32 UniformLocation = GetUniformLocation(InUniformName);
        SetUniformInt(UniformLocation, InValue);
    }

    void Shader::SetUniformInt(int32 InUniformLocation, int32 InValue) const
    {
        glUniform1i(InUniformLocation, InValue);
    }

    void Shader::SetUniformFloat(const String &InUniformName, float32 InValue) const
    {
        int32 UniformLocation = GetUniformLocation(InUniformName);
        SetUniformFloat(UniformLocation, InValue);
    }

    void Shader::SetUniformFloat(int32 InUniformLocation, float32 InValue) const
    {
        glUniform1f(InUniformLocation, InValue);
    }

    void Shader::SetUniformVector2f(const String &InUniformName, const Vector2 &InVector) const
    {
        int32 UniformLocation = GetUniformLocation(InUniformName);
        SetUniformVector2f(UniformLocation, InVector);
    }

    void Shader::SetUniformVector2f(int32 InUniformLocation, const Vector2& InVector) const
    {
        glUniform2fv(InUniformLocation, 1, glm::value_ptr(InVector));
    }

    void Shader::SetUniformVector3f(const String &InUniformName, const Vector3 &InVector) const
    {
        int32 UniformLocation = GetUniformLocation(InUniformName);
        SetUniformVector3f(UniformLocation, InVector);
    }

    void Shader::SetUniformVector3f(int32 InUniformLocation, const Vector3& InVector) const
    {
        glUniform3fv(InUniformLocation, 1, glm::value_ptr(InVector));
    }

    void Shader::SetUniformVector4f(const String &InUniformName, const Vector4 &InVector) const
    {
        int32 UniformLocation = GetUniformLocation(InUniformName);
        SetUniformVector4f(UniformLocation, InVector);
    }

    void Shader::SetUniformVector4f(int32 InUniformLocation, const Vector4& InVector) const
    {
        glUniform4fv(InUniformLocation, 1, glm::value_ptr(InVector));
    }

    void Shader::SetUniformMatrix3f(const String &InUniformName, const Matrix3 &InMatrix) const
    {
        int32 UniformLocation = GetUniformLocation(InUniformName);
        SetUniformMatrix3f(UniformLocation, InMatrix);
    }

    void Shader::SetUniformMatrix3f(int32 InUniformLocation, const Matrix3& InMatrix) const
    {
        glUniformMatrix3fv(InUniformLocation, 1, GL_FALSE, glm::value_ptr(InMatrix));
    }

    void Shader::SetUniformMatrix4f(const String &InUniformName, const Matrix4& InMatrix) const
    {
        int32 UniformLocation = GetUniformLocation(InUniformName);
        SetUniformMatrix4f(UniformLocation, InMatrix);
    }

    void Shader::SetUniformMatrix4f(int32 InUniformLocation, const Matrix4& InMatrix) const
    {
        glUniformMatrix4fv(InUniformLocation, 1, GL_FALSE, glm::value_ptr(InMatrix));
    }

    int32 Shader::GetUniformLocation(const String& InUniformName) const
    {
        return glGetUniformLocation(m_ShaderID, InUniformName.c_str());;
    }

    uint32 Shader::CreateShader(GLenum InShaderType, const String& InShaderCode)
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

    void Shader::HandleShaderCompilationErrors(GLenum InShaderType, unsigned int InShaderID) const
    {
        int Success = 0;
        glGetShaderiv(InShaderID, GL_COMPILE_STATUS, &Success);

        if (!Success)
        {
            char InfoLog[512];
            glGetShaderInfoLog(InShaderID, 512, nullptr, InfoLog);
            MT_LOG_ERROR("Compilation Error {} {} - ", GetShaderName(InShaderType), InfoLog);
        }
    }

    void Shader::HandleProgramCompilationErrors() const
    {
        int Success = 0;
        glGetProgramiv(m_ShaderID, GL_LINK_STATUS, &Success);

        if (!Success)
        {
            char InfoLog[512];
            glGetProgramInfoLog(m_ShaderID, 512, nullptr, InfoLog);
            MT_LOG_ERROR("Program Compilation Error - {}", InfoLog);
        }
    }

    const char* Shader::GetShaderName(GLenum ShaderType) const
    {
        switch (ShaderType)
        {
            case GL_VERTEX_SHADER:   return "Vertex Shader";
            case GL_FRAGMENT_SHADER: return "Fragment Shader";
            default: return "Unknown Shader Type";
        }
    }
}
