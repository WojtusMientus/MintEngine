
#include "Core/Window.h"
#include "../../Engine/Include/Core/Assets/Shaders/Management/ShaderLoader.h"
#include "../../Engine/Include/Core/Assets/Shaders/Management/ShaderMetaData.h"
#include "Core/Utilities/Log.h"
#include "Core/Engine/MintEngine.h"


using namespace Mint::Core;

int main()
{
    // Log::Init();
    //
    // TUniquePtr<Window> MainWindow = std::make_unique<Window>();
    // MainWindow->Init();
    //
    // ShaderLoader shaderLoader;
    // ShaderLoader::Test(ShaderMetaData::Default());



    Mint::Core::MintEngine MintEngine = ::MintEngine();
    MintEngine.Run();
}
