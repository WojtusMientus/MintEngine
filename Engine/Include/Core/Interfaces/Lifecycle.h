#pragma once


namespace Mint::Core
{
    class ILifecycle
    {
        public:
            virtual void Init() {};
            virtual void PostInit() {};
            virtual void PreUpdate() {};
            virtual void Update() {};
            virtual void PostUpdate() {};
            virtual void Shutdown() {};
    };
}
