#include <iostream>
#include "Core/Mint.h"


class EditorEngine: public Mint::MintEngine
{
public:

    EditorEngine()
    {

    }

    ~EditorEngine()
    {

    }
};

int main()
{
    EditorEngine* sandbox = new EditorEngine();
    sandbox->Run();
    delete sandbox;
}