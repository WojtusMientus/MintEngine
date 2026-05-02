
#include "Core/Game/Scene/SceneManager.h"

#include "Core/Game/Components/MeshComponent.h"
#include "../../../../Include/Core/Game/Components/Test/RotatingComponentTest.h"
#include "../../../../Include/Core/Game/Components/Test/SineMovementComponent.h"


namespace Mint::Core
{
    void SceneManager::Init()
    {
        ISubsystem<SceneManager>::Init();

        m_CurrentScene = std::make_unique<Scene>();
        CHECK(m_CurrentScene.get() != nullptr);

        m_CurrentScene->Init();
    }

    void SceneManager::PostInit()
    {
        ISubsystem<SceneManager>::PostInit();

        if (!IsCurrentSceneValid())
        {
            return;
        }

        Scene* CurrentScene = m_CurrentScene.get();

        CurrentScene->PostInit();
        CurrentScene->SetState(SceneState::Editing);

        CreateTestScene();
    }

    void SceneManager::PreUpdate()
    {
        ISubsystem<SceneManager>::PreUpdate();

        if (!IsCurrentSceneValid() || m_CurrentScene.get()->IsPlaying())
        {
            return;
        }

        m_CurrentScene.get()->PreUpdate();
    }

    void SceneManager::Update(float32 InDeltaTime)
    {
        ISubsystem<SceneManager>::Update(InDeltaTime);

        if (!IsCurrentSceneValid())
        {
            return;
        }

        Scene* CurrentScene = m_CurrentScene.get();


        if (CurrentScene->IsPlaying())
        {
            CurrentScene->Tick(InDeltaTime);
            CurrentScene->LateTick();
        }
        else if (CurrentScene->IsEditing())
        {
            CurrentScene->Update(InDeltaTime);
            CurrentScene->PostUpdate();
        }
    }

    void SceneManager::Shutdown()
    {
        ISubsystem<SceneManager>::Shutdown();

        if (!IsCurrentSceneValid())
        {
            return;
        }

        m_CurrentScene.get()->Shutdown();
    }

    void SceneManager::HandleGameStart()
    {
        if (!IsCurrentSceneValid())
        {
            return;
        }

        Scene* CurrentScene = m_CurrentScene.get();

        CurrentScene->SetState(SceneState::PendingInitPlay);
        CurrentScene->InitPlay();

        CurrentScene->SetState(SceneState::PendingStartPlay);
        CurrentScene->StartPlay();

        CurrentScene->SetState(SceneState::Playing);
    }

    void SceneManager::HandleGameEnd()
    {
        if (!IsCurrentSceneValid())
        {
            return;
        }

        Scene* CurrentScene = m_CurrentScene.get();

        CurrentScene->SetState(SceneState::ExitingPlay);
        CurrentScene->EndPlay();

        CurrentScene->SetState(SceneState::Editing);
    }

    void SceneManager::CreateTestScene()
    {
        if (!m_CurrentScene.get())
        {
            return;
        }

        m_TestWeakObject1 = m_CurrentScene.get()->AddGameObject();

        if (!m_TestWeakObject1.IsValid())
        {
            return;
        }

        TWeakObjectPtr<MeshComponent> NewMeshComponent = m_TestWeakObject1.Get()->AddComponent<MeshComponent>();

        if (!NewMeshComponent.IsValid())
        {
            return;
        }

        NewMeshComponent.Get()->SetModelHandle(ModelHandle::Sphere);
        NewMeshComponent.Get()->SetShaderHandle(ShaderHandle::Normal);

        TWeakObjectPtr<MeshComponent> OtherMeshComponent = m_TestWeakObject1.Get()->AddComponent<MeshComponent>();

        if (!OtherMeshComponent.IsValid())
        {
            return;
        }

        OtherMeshComponent.Get()->SetModelHandle(ModelHandle::Cube);
        OtherMeshComponent.Get()->SetShaderHandle(ShaderHandle::Normal);
        OtherMeshComponent.Get()->SetLocalLocation(Vector3(3.0f, 0.0f, 0.0f));

        TWeakObjectPtr<MeshComponent> AnotherMeshComponent = m_TestWeakObject1.Get()->AddComponent<MeshComponent>();

        if (!AnotherMeshComponent.IsValid())
        {
            return;
        }

        AnotherMeshComponent.Get()->SetModelHandle(ModelHandle::Cylinder);
        AnotherMeshComponent.Get()->SetShaderHandle(ShaderHandle::Default);
        AnotherMeshComponent.Get()->SetLocalLocation(Vector3(-3.0f, 0.0f, 0.0f));

        m_TestWeakObject1.Get()->AddComponent<RotatingComponentTest>();




        m_TestWeakObject2 = m_CurrentScene.get()->AddGameObject();

        if (!m_TestWeakObject2.IsValid())
        {
            return;
        }

        TWeakObjectPtr<MeshComponent> Mesh = m_TestWeakObject2.Get()->AddComponent<MeshComponent>();

        if (!Mesh.IsValid())
        {
            return;
        }

        Mesh.Get()->SetModelHandle(ModelHandle::Sphere);
        Mesh.Get()->SetShaderHandle(ShaderHandle::Normal);

        TWeakObjectPtr<SineMovementComponent> SinMOvement = m_TestWeakObject2.Get()->AddComponent<SineMovementComponent>();

        if (!SinMOvement.IsValid())
        {
            return;
        }

        SinMOvement.Get()->SetAmplitude(2);
        SinMOvement.Get()->SetSpeed(360);
        SinMOvement.Get()->SetStartingPosition(Vector3(7.0f, 0.0f, 0.0f));



        m_TestWeakObject3 = m_CurrentScene.get()->AddGameObject();

        if (!m_TestWeakObject3.IsValid())
        {
            return;
        }

        TWeakObjectPtr<MeshComponent> OtherMesh = m_TestWeakObject3.Get()->AddComponent<MeshComponent>();

        if (!OtherMesh.IsValid())
        {
            return;
        }

        OtherMesh.Get()->SetModelHandle(ModelHandle::Cube);
        OtherMesh.Get()->SetShaderHandle(ShaderHandle::Default);

        TWeakObjectPtr<SineMovementComponent> Sin = m_TestWeakObject3.Get()->AddComponent<SineMovementComponent>();

        if (!Sin.IsValid())
        {
            return;
        }

        Sin.Get()->SetAmplitude(3);
        Sin.Get()->SetSpeed(180);
        Sin.Get()->SetStartingPosition(Vector3(-7.0f, 0.0f, 0.0f));
        Sin.Get()->SetAxis(Vec3::Forward);


        m_TestWeakObject4 = m_CurrentScene.get()->AddGameObject();

        if (!m_TestWeakObject4.IsValid())
        {
            return;
        }

        m_TestWeakObject4.Get()->SetWorldLocation(Vector3(0.0f, 5.0f, 0.0f));
        TWeakObjectPtr<MeshComponent> LastMeshComponent = m_TestWeakObject4.Get()->AddComponent<MeshComponent>();

        if (!LastMeshComponent.IsValid())
        {
            return;
        }

        LastMeshComponent.Get()->SetModelHandle(ModelHandle::Sphere);
    }
}
