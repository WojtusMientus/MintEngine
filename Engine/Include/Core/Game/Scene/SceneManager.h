#pragma once

#include "Core/Interfaces/ISubsystem.h"
#include "Core/Utilities/Core.h"
#include "Core/Game/Scene/Scene.h"


namespace Mint::Core
{
    struct SceneMetaData;


    class SceneManager: public ISubsystem<SceneManager>
    {
        DEFINE_LOG_CATEGORY_OVERRIDE(SceneManager)

        public:

            DEFINE_MULTICAST_DELEGATE(OnSceneLoaded);
            DEFINE_MULTICAST_DELEGATE(OnSceneDeletionEnd);
            DEFINE_MULTICAST_DELEGATE(OnSceneDeletionStart);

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
                { return IsValidRaw(m_CurrentScene.get()) ? m_CurrentScene.get()->IsValidSceneID() : false; }
            NO_DISCARD FORCEINLINE SceneState GetCurrentSceneState() const
                { return IsCurrentSceneValid() ? m_CurrentScene.get()->GetCurrentSceneState() : SceneState::None; }

            void BindCallbacks();

            void SaveScene();
            void LoadScene(const SceneMetaData& InMetaData);


        private:

            void HandleOnGamePreInit();
            void HandleOnGamePreEndPlay();


            TUniquePtr<Scene> m_CurrentScene;
            uint32 m_StartingSceneID = 0;
    };
}