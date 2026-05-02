#pragma once

#include "Core/Interfaces/ISubsystem.h"
#include "Core/Utilities/Core.h"
#include "Core/Game/Scene/Scene.h"


namespace Mint::Core
{

    class SceneManager: public ISubsystem<SceneManager>
    {
        DEFINE_LOG_CATEGORY_OVERRIDE(SceneManager)

        public:

            SceneManager() = default;
            ~SceneManager() override = default;

            void Init() override;
            void PostInit() override;
            void PreUpdate() override;
            void Update(float32 InDeltaTime)  override;
            void Shutdown() override;


            NO_DISCARD FORCEINLINE TWeakObjectPtr<Scene> GetWeakSceneRef() const
                { return TWeakObjectPtr<Scene>(m_CurrentScene.get()); }

            NO_DISCARD FORCEINLINE bool IsCurrentSceneValid() const
                { return IsValidRaw(m_CurrentScene.get()); }
            NO_DISCARD FORCEINLINE SceneState GetCurrentSceneState() const
                { return IsCurrentSceneValid() ? m_CurrentScene.get()->GetCurrentSceneState() : SceneState::None; }

        private:

            void HandleGameStart();
            void HandleGameEnd();

            void CreateTestScene();

            TUniquePtr<Scene> m_CurrentScene;

            TWeakObjectPtr<GameObject> m_TestWeakObject1;
            TWeakObjectPtr<GameObject> m_TestWeakObject2;
            TWeakObjectPtr<GameObject> m_TestWeakObject3;
            TWeakObjectPtr<GameObject> m_TestWeakObject4;
            float32 m_RotationDegreesY;
    };
}