#pragma once


#include "ObjectUtils.h"
#include "Core/Interfaces/LifecycleState.h"
#include "Core/Interfaces/Nameable.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class Scene;

    class IObject : public ITrackedObject, public IObjectLifecycle, public IGameLifecycle, public ILifecycleState, public INameable
    {
        public:

            IObject() { m_ObjectID = StartingValidID++; };

            void Init(Scene* InOwningScene) override;
            virtual void Destroy() = 0;

            NO_DISCARD FORCEINLINE virtual const char* GetObjectTypeName() const { return "IObject"; }

            NO_DISCARD FORCEINLINE Transform& GetTransform() { return m_Transform; }
            NO_DISCARD FORCEINLINE const Transform& GetTransform() const { return m_Transform; }

            void SetTransform(const Transform& InTransform);
            void SetWorldLocation(const Vector3& InWorldLocation);

            void SetWorldRotation(const Vector3& InWorldDegreesRotation);
            void SetWorldRotation(const Quat& InWorldQuatRotation);
            void SetWorldScale(const Vector3& InWorldScale);

            void AddWorldOffset(const Vector3& InWorldOffset);
            void AddLocalOffset(const Vector3& InLocalOffset);

            void AddWorldRotation(const Vector3& InWorldDegreesRotationOffset);


            NO_DISCARD FORCEINLINE Matrix4 GetWorldMatrix() const { return m_Transform.GetModelMatrix(); }
            NO_DISCARD FORCEINLINE Matrix3 GetNormalMatrix() const { return m_Transform.GetNormalMatrix(); }

            NO_DISCARD FORCEINLINE const Vector3& GetWorldLocation() const { return m_Transform.GetLocation(); }
            NO_DISCARD FORCEINLINE const Quat& GetWorldRotationQuat() const { return m_Transform.GetRotationQuat(); }
            NO_DISCARD FORCEINLINE const Vector3& GetWorldRotationDegrees() const { return m_Transform.GetRotationDegrees(); }
            NO_DISCARD FORCEINLINE const Vector3& GetWorldScale() const { return m_Transform.GetScale(); }

            NO_DISCARD FORCEINLINE bool IsValidParentScene() const { return IsValidRaw(m_OwningScene); }
            NO_DISCARD FORCEINLINE Scene* GetParentSceneRaw() const { return m_OwningScene; }

            NO_DISCARD FORCEINLINE uint64 GetID() const { return m_ObjectID; }

        private:

            void SetParentScene(Scene* InParentScene);
            void SetState(LifecycleState InObjectState) { SetStateInternal(InObjectState); }

            void SetID(uint64 InObjectID) { m_ObjectID = InObjectID; }


            uint64 m_ObjectID = InvalidValidID;

            Transform m_Transform;
            Scene* m_OwningScene = nullptr;

            inline static uint64 StartingValidID = 1;
            inline static uint64 InvalidValidID = 0;

            friend class Scene;
            friend class ObjectSerializer;
    };

#define DECLARE_OBJECT(InObjectType)\
    public: \
        NO_DISCARD const char* GetObjectTypeName() const override  \
        { \
        return #InObjectType; \
        } \
    private: \
        DEFINE_LOG_CATEGORY(InObjectType);

}
