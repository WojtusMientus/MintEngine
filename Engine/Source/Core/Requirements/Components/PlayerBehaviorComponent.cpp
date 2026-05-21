
#include "Core/Requirements/Components/PlayerBehaviorComponent.h"

#include "Core/Game/Components/MeshComponent.h"
#include "Core/Game/Object/GameObject.h"
#include "Core/Game/Scene/SceneManager.h"
#include "Core/Input/InputManager.h"
#include "Core/Requirements/Components/DestroySceneSwitchingComponent.h"
#include "Core/Requirements/Components/MovementComponent.h"
#include "Core/Requirements/Components/ProjectileLifetimeComponent.h"
#include "Core/Requirements/Components/SphereColliderComponent.h"


namespace Mint::Core
{
    void PlayerBehaviorComponent::StartPlay()
    {
        IComponent::StartPlay();

        BindCallbacks();

        if (!IsValidParent())
        {
            return;
        }

        m_CachedCameraComponent = GetParentObjectRaw()->GetComponent<CameraComponent>();
    }

    void PlayerBehaviorComponent::Tick(float32 InDeltaTime)
    {
        IComponent::Tick(InDeltaTime);

        if (!m_CachedCameraComponent.IsValid() || !m_CanPerformInputAction)
        {
            return;
        }

        CameraComponent& CachedCameraReference = *m_CachedCameraComponent.Get();

        if (m_LookVectorInput != Vec2::Zero)
        {
            m_CameraPitch += -m_LookVectorInput.y * m_RotationSpeed * InDeltaTime;
            m_CameraYaw   += -m_LookVectorInput.x * m_RotationSpeed * InDeltaTime;

            m_CameraPitch = Math::ClampFloat(
                m_CameraPitch,
                -m_MaxPitchAngle,
                m_MaxPitchAngle
            );

            CachedCameraReference.SetWorldRotationDegrees(Vector3(m_CameraPitch,m_CameraYaw,0.0f));
        }

        m_LookVectorInput = Vec2::Zero;
    }

    void PlayerBehaviorComponent::EndPlay()
    {
        IComponent::EndPlay();

        UnBindCallbacks();
    }

    void PlayerBehaviorComponent::BindCallbacks()
    {
        BindSceneFocus();
        BindRotationMovement();
        BindProjectileSpawn();
    }

    void PlayerBehaviorComponent::UnBindCallbacks()
    {
        for (const InputBindingHandle& InputHandle: m_BoundInputBindings)
        {
            InputManager::Get().RemoveBinding(InputHandle);
        }
    }

    void PlayerBehaviorComponent::BindRotationMovement()
    {
        m_BoundInputBindings.Add(InputManager::Get().BindOnMouseMovementEvent(InputLayer::Runtime,
            this, &PlayerBehaviorComponent::OnRotationChangedTriggered));
    }

    void PlayerBehaviorComponent::BindSceneFocus()
    {
        m_BoundInputBindings.Add(InputManager::Get().BindOnMouseKeyEvent( {MouseInputKey::Right, KeyState::Started},
            InputLayer::Runtime, this, &PlayerBehaviorComponent::OnSceneFocusStarted));
        m_BoundInputBindings.Add(InputManager::Get().BindOnMouseKeyEvent( {MouseInputKey::Right, KeyState::Released},
            InputLayer::Runtime, this, &PlayerBehaviorComponent::OnSceneFocusEnded));
    }

    void PlayerBehaviorComponent::BindProjectileSpawn()
    {
        m_BoundInputBindings.Add(InputManager::Get().BindOnMouseKeyEvent( {MouseInputKey::Left, KeyState::Started},
            InputLayer::Runtime, this, &PlayerBehaviorComponent::OnProjectileSpawn));
    }

    void PlayerBehaviorComponent::OnRotationChangedTriggered(const Vector2& InMouseOffset)
    {
        m_LookVectorInput = InMouseOffset;
    }

    void PlayerBehaviorComponent::OnSceneFocusStarted()
    {
        m_CanPerformInputAction = true;
    }

    void PlayerBehaviorComponent::OnSceneFocusEnded()
    {
        m_CanPerformInputAction = false;
    }

    void PlayerBehaviorComponent::OnProjectileSpawn()
    {
        if (!m_CanPerformInputAction || !SceneManager::Get().IsCurrentSceneValid() || !IsValidParent())
        {
            return;
        }

        TWeakObjectPtr<GameObject> ProjectileWeakRef = SceneManager::Get().GetWeakSceneRef().Get()->AddGameObject();

        if (!ProjectileWeakRef.IsValid())
        {
            return;
        }

        GameObject& ProjectileRef = *ProjectileWeakRef.Get();
        ProjectileRef.SetWorldLocation(GetParentObjectRaw()->GetWorldLocation());

        float32 SizeModifier = 0.35f;

        TWeakObjectPtr<MeshComponent> MeshWeakRef = ProjectileRef.AddComponent<MeshComponent>();

        if (!MeshWeakRef.IsValid())
        {
            return;
        }

        MeshComponent& MeshRef = *MeshWeakRef.Get();

        MeshRef.SetModelHandle(ModelHandle::Sphere);
        MeshRef.SetWorldScale(Vector3(SizeModifier));
        MeshRef.SetShaderHandle(ShaderHandle::Unlit);

        Material* MeshMaterial = MeshRef.GetMaterial();

        if (!IsValidRaw(MeshMaterial))
        {
            return;
        }
        MeshMaterial->SetVector3Property(Names::MaterialProperties::BaseColor, Vector3(0.0f, 1.0f, 0.0f));

        TWeakObjectPtr<SphereColliderComponent> ColliderWeakRef = ProjectileRef.AddComponent<SphereColliderComponent>();

        if (!ColliderWeakRef.IsValid())
        {
            return;
        }

        SphereColliderComponent& ColliderRef = *ColliderWeakRef.Get();
        ColliderRef.SetCollisionChannel(CollisionChannel::PlayerProjectile);
        ColliderRef.SetRadius(ColliderRef.GetRadius() * SizeModifier);

        TWeakObjectPtr<DestroySceneSwitchingComponent> SwitchingComponentWeakRef =
            ProjectileRef.AddComponent<DestroySceneSwitchingComponent>();

        if (!SwitchingComponentWeakRef.IsValid())
        {
            return;
        }

        SwitchingComponentWeakRef.Get()->SetDestroyObjectCollisionChannel(CollisionChannel::Enemy);

        TWeakObjectPtr<MovementComponent> MovementWeakRef = ProjectileRef.AddComponent<MovementComponent>();

        if (!MovementWeakRef.IsValid())
        {
            return;
        }

        MovementComponent& MovementRef = *MovementWeakRef.Get();
        MovementRef.SetMovementSpeed(m_ProjectileSpeed);

        if (!m_CachedCameraComponent.IsValid())
        {
            return;
        }

        Vector3 MovementDirection = -m_CachedCameraComponent.Get()->GetWorldForwardVector();
        MovementRef.SetMovementDirection(MovementDirection);

        ProjectileRef.AddComponent<ProjectileLifetimeComponent>();
    }
}
