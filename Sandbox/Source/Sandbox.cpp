
#include <fstream>
#include <iostream>

#include "Core/Engine/MintEngine.h"
#include "Core/Window.h"
#include "Core/Renderer/IndexBuffer.h"
#include "Core/Renderer/Shader.h"
#include "Core/Renderer/VertexArray.h"
#include "Core/Renderer/VertexBuffer.h"
#include "glad/glad.h"

using namespace Mint::Core;

int main()
{
    Mint::Core::MintEngine MintEngine = ::MintEngine();
    MintEngine.Run();

    // std::cin.get();
}
