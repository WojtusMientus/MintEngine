Scene: Main Scene
ID: 1
GameObjects:
  - Object: 85
    Name: Floor
    Transform:
      Translation: [0, 2, 0]
      Rotation: [0, 0, 0, 1]
      Scale: [1, 1, 1]
    Components:
      - Type: MeshComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, -5, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [75, 75, 75]
        Model ID: 1
        CanCastShadows: true
        Shader ID: 1
        MaterialProperties:
          - Type: Vec3
            Name: u_Material.BaseColor
            Value: [1, 1, 1]
          - Type: Texture
            Name: u_Material.AlbedoTexture
            Value: 5
          - Type: Texture
            Name: u_Material.SpecularTexture
            Value: 6
          - Type: Float
            Name: u_Material.SpecularPower
            Value: 0
  - Object: 86
    Name: DirectionalLight
    Transform:
      Translation: [0, 0, 0]
      Rotation: [0, 0, 0, 1]
      Scale: [1, 1, 1]
    Components:
      - Type: DirectionalLightComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0.7945708, -0.20537439, 0.39875904, 0.40923086]
          Scale: [1, 1, 1]
        AmbientColor: [0.39215687, 0.39215687, 0.39215687]
        BaseColor: [0.39215687, 0.39215687, 0.39215687]
        CanCastShadows: true
        IsLightEnabled: true
  - Object: 87
    Name: Wall
    Transform:
      Translation: [0, 45, -70.2]
      Rotation: [0, 0, 0, 1]
      Scale: [1, 1, 1]
    Components:
      - Type: MeshComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [75, 75, 1]
        Model ID: 2
        CanCastShadows: true
        Shader ID: 1
        MaterialProperties:
          - Type: Vec3
            Name: u_Material.BaseColor
            Value: [1, 1, 1]
          - Type: Texture
            Name: u_Material.AlbedoTexture
            Value: 3
          - Type: Texture
            Name: u_Material.SpecularTexture
            Value: 4
          - Type: Float
            Name: u_Material.SpecularPower
            Value: 0
  - Object: 88
    Name: Wall2
    Transform:
      Translation: [-75, 45, 0]
      Rotation: [0, 0.7071068, 0, 0.7071068]
      Scale: [1, 1, 1]
    Components:
      - Type: MeshComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [75, 75, 1]
        Model ID: 2
        CanCastShadows: true
        Shader ID: 1
        MaterialProperties:
          - Type: Vec3
            Name: u_Material.BaseColor
            Value: [1, 1, 1]
          - Type: Texture
            Name: u_Material.AlbedoTexture
            Value: 3
          - Type: Texture
            Name: u_Material.SpecularTexture
            Value: 4
          - Type: Float
            Name: u_Material.SpecularPower
            Value: 0
  - Object: 89
    Name: Wall3
    Transform:
      Translation: [0, 0, 0]
      Rotation: [0, 0, 0, 1]
      Scale: [1, 1, 1]
    Components:
      - Type: MeshComponent
        Name: DefaultComponentName
        Transform:
          Translation: [75, 45, 0]
          Rotation: [0, -0.7071068, 0, 0.7071068]
          Scale: [75, 75, 1]
        Model ID: 2
        CanCastShadows: true
        Shader ID: 1
        MaterialProperties:
          - Type: Vec3
            Name: u_Material.BaseColor
            Value: [1, 1, 1]
          - Type: Texture
            Name: u_Material.AlbedoTexture
            Value: 3
          - Type: Texture
            Name: u_Material.SpecularTexture
            Value: 4
          - Type: Float
            Name: u_Material.SpecularPower
            Value: 0
  - Object: 90
    Name: Point1
    Transform:
      Translation: [-40, 0, 67.5]
      Rotation: [0, 0, 0, 1]
      Scale: [1, 1, 1]
    Components:
      - Type: MeshComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [0.5, 0.5, 0.5]
        Model ID: 3
        CanCastShadows: true
        Shader ID: 2
        MaterialProperties:
          - Type: Vec3
            Name: u_Material.BaseColor
            Value: [0, 0, 1]
          - Type: Texture
            Name: u_Material.AlbedoTexture
            Value: 1
      - Type: SplinePointComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [1, 1, 1]
        Priority: 50
        Previous Tangent: [0, 0, 1]
        Next Tangent: [0, 0, 0]
  - Object: 91
    Name: Point2
    Transform:
      Translation: [-40, 0, 45]
      Rotation: [0, 0, 0, 1]
      Scale: [1, 1, 1]
    Components:
      - Type: MeshComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [0.5, 0.5, 0.5]
        Model ID: 3
        CanCastShadows: true
        Shader ID: 2
        MaterialProperties:
          - Type: Vec3
            Name: u_Material.BaseColor
            Value: [0, 0, 1]
          - Type: Texture
            Name: u_Material.AlbedoTexture
            Value: 1
      - Type: SplinePointComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [1, 1, 1]
        Priority: 45
        Previous Tangent: [0, 0, 0]
        Next Tangent: [0, 0, -40]
  - Object: 92
    Name: Polint3
    Transform:
      Translation: [30, 0, 45]
      Rotation: [0, 0, 0, 1]
      Scale: [1, 1, 1]
    Components:
      - Type: MeshComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [0.5, 0.5, 0.5]
        Model ID: 3
        CanCastShadows: true
        Shader ID: 2
        MaterialProperties:
          - Type: Vec3
            Name: u_Material.BaseColor
            Value: [0, 0, 1]
          - Type: Texture
            Name: u_Material.AlbedoTexture
            Value: 1
      - Type: SplinePointComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [1, 1, 1]
        Priority: 40
        Previous Tangent: [0, 0, 40]
        Next Tangent: [40, 0, 0]
  - Object: 93
    Name: Point4
    Transform:
      Translation: [30, 0, 15]
      Rotation: [0, 0, 0, 1]
      Scale: [1, 1, 1]
    Components:
      - Type: MeshComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [0.5, 0.5, 0.5]
        Model ID: 3
        CanCastShadows: true
        Shader ID: 2
        MaterialProperties:
          - Type: Vec3
            Name: u_Material.BaseColor
            Value: [0, 0, 1]
          - Type: Texture
            Name: u_Material.AlbedoTexture
            Value: 1
      - Type: SplinePointComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [1, 1, 1]
        Priority: 35
        Previous Tangent: [40, 0, 0]
        Next Tangent: [0, 0, -40]
  - Object: 94
    Name: Point5
    Transform:
      Translation: [-30, 0, 15]
      Rotation: [0, 0, 0, 1]
      Scale: [1, 1, 1]
    Components:
      - Type: MeshComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [0.5, 0.5, 0.5]
        Model ID: 3
        CanCastShadows: true
        Shader ID: 2
        MaterialProperties:
          - Type: Vec3
            Name: u_Material.BaseColor
            Value: [0, 0, 1]
          - Type: Texture
            Name: u_Material.AlbedoTexture
            Value: 1
      - Type: SplinePointComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [1, 1, 1]
        Priority: 30
        Previous Tangent: [0, 0, 40]
        Next Tangent: [-40, 0, 0]
  - Object: 95
    Name: Point6
    Transform:
      Translation: [-30, 0, -15]
      Rotation: [0, 0, 0, 1]
      Scale: [1, 1, 1]
    Components:
      - Type: MeshComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [0.5, 0.5, 0.5]
        Model ID: 3
        CanCastShadows: true
        Shader ID: 2
        MaterialProperties:
          - Type: Vec3
            Name: u_Material.BaseColor
            Value: [0, 0, 1]
          - Type: Texture
            Name: u_Material.AlbedoTexture
            Value: 1
      - Type: SplinePointComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [1, 1, 1]
        Priority: 25
        Previous Tangent: [-40, 0, 0]
        Next Tangent: [30, 0, 0]
  - Object: 96
    Name: LastPoint
    Transform:
      Translation: [0, 0, -40]
      Rotation: [0, 0, 0, 1]
      Scale: [1, 1, 1]
    Components:
      - Type: MeshComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [0.5, 0.5, 0.5]
        Model ID: 3
        CanCastShadows: true
        Shader ID: 2
        MaterialProperties:
          - Type: Vec3
            Name: u_Material.BaseColor
            Value: [0, 0, 1]
          - Type: Texture
            Name: u_Material.AlbedoTexture
            Value: 1
      - Type: SplinePointComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [1, 1, 1]
        Priority: 20
        Previous Tangent: [0, 0, 20]
        Next Tangent: [0, 0, -1]
  - Object: 97
    Name: Player
    Transform:
      Translation: [0, 0, 0]
      Rotation: [0, 0, 0, 1]
      Scale: [1, 1, 1]
    Components:
      - Type: MeshComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [1, 1, 1]
        Model ID: 3
        CanCastShadows: true
        Shader ID: 1
        MaterialProperties:
          - Type: Vec3
            Name: u_Material.BaseColor
            Value: [1, 1, 1]
          - Type: Texture
            Name: u_Material.AlbedoTexture
            Value: 1
          - Type: Texture
            Name: u_Material.SpecularTexture
            Value: 1
          - Type: Float
            Name: u_Material.SpecularPower
            Value: 0
      - Type: SplineMovementComponent
        Name: DefaultComponentName
        Speed: 0.15
      - Type: SphereColliderComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [1, 1, 1]
        Radius: 0.5
        Channel: Player
      - Type: DestroySceneSwitchingComponent
        Name: DefaultComponentName
        Destroy Channel: None
        Switch Scene Channel: Enemy
        Scene ID: 4
      - Type: CameraComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [1, 1, 1]
        CameraProperties:
          Type: Perspective
          FOV: 75
          AspectRatio: [16, 9]
          Size: [20, 20]
          NearPlane: 0.1
          FarPlane: 1000
        Priority: 1
        IsEnabled: true
      - Type: PlayerBehaviorComponent
        Name: DefaultComponentName
        Projectile Speed: 50
  - Object: 98
    Name: Obstacle1
    Transform:
      Translation: [14.9, 0, 55.4]
      Rotation: [0, 0, 0, 1]
      Scale: [1, 1, 1]
    Components:
      - Type: MeshComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [1.5, 1.5, 1.5]
        Model ID: 3
        CanCastShadows: true
        Shader ID: 2
        MaterialProperties:
          - Type: Vec3
            Name: u_Material.BaseColor
            Value: [1, 0, 0]
          - Type: Texture
            Name: u_Material.AlbedoTexture
            Value: 1
      - Type: SphereColliderComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [1, 1, 1]
        Radius: 1.5
        Channel: Enemy
      - Type: DestroySceneSwitchingComponent
        Name: DefaultComponentName
        Destroy Channel: PlayerProjectile
        Switch Scene Channel: Player
        Scene ID: 4
  - Object: 99
    Name: Obstacle2
    Transform:
      Translation: [-13, 0, 42.1]
      Rotation: [0, 0, 0, 1]
      Scale: [1, 1, 1]
    Components:
      - Type: MeshComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [1.5, 1.5, 1.5]
        Model ID: 3
        CanCastShadows: true
        Shader ID: 2
        MaterialProperties:
          - Type: Vec3
            Name: u_Material.BaseColor
            Value: [1, 0, 0]
          - Type: Texture
            Name: u_Material.AlbedoTexture
            Value: 1
      - Type: SphereColliderComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [1, 1, 1]
        Radius: 1.5
        Channel: Enemy
      - Type: DestroySceneSwitchingComponent
        Name: DefaultComponentName
        Destroy Channel: PlayerProjectile
        Switch Scene Channel: Player
        Scene ID: 4
  - Object: 100
    Name: Obstacle3
    Transform:
      Translation: [52.1, 0, 40.8]
      Rotation: [0, 0, 0, 1]
      Scale: [1, 1, 1]
    Components:
      - Type: MeshComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [1.5, 1.5, 1.5]
        Model ID: 3
        CanCastShadows: true
        Shader ID: 2
        MaterialProperties:
          - Type: Vec3
            Name: u_Material.BaseColor
            Value: [1, 0, 0]
          - Type: Texture
            Name: u_Material.AlbedoTexture
            Value: 1
      - Type: SphereColliderComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [1, 1, 1]
        Radius: 1.5
        Channel: Enemy
      - Type: DestroySceneSwitchingComponent
        Name: DefaultComponentName
        Destroy Channel: PlayerProjectile
        Switch Scene Channel: Player
        Scene ID: 4
  - Object: 101
    Name: Obstacle4
    Transform:
      Translation: [33.9, 0, 14.8]
      Rotation: [0, 0, 0, 1]
      Scale: [1, 1, 1]
    Components:
      - Type: MeshComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [1.5, 1.5, 1.5]
        Model ID: 3
        CanCastShadows: true
        Shader ID: 2
        MaterialProperties:
          - Type: Vec3
            Name: u_Material.BaseColor
            Value: [1, 0, 0]
          - Type: Texture
            Name: u_Material.AlbedoTexture
            Value: 1
      - Type: SphereColliderComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [1, 1, 1]
        Radius: 1.5
        Channel: Enemy
      - Type: DestroySceneSwitchingComponent
        Name: DefaultComponentName
        Destroy Channel: PlayerProjectile
        Switch Scene Channel: Player
        Scene ID: 4
  - Object: 102
    Name: Obstacle5
    Transform:
      Translation: [-0.7, 0, 18.1]
      Rotation: [0, 0, 0, 1]
      Scale: [1, 1, 1]
    Components:
      - Type: MeshComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [1.5, 1.5, 1.5]
        Model ID: 3
        CanCastShadows: true
        Shader ID: 2
        MaterialProperties:
          - Type: Vec3
            Name: u_Material.BaseColor
            Value: [1, 0, 0]
          - Type: Texture
            Name: u_Material.AlbedoTexture
            Value: 1
      - Type: SphereColliderComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [1, 1, 1]
        Radius: 1.5
        Channel: Enemy
      - Type: DestroySceneSwitchingComponent
        Name: DefaultComponentName
        Destroy Channel: PlayerProjectile
        Switch Scene Channel: Player
        Scene ID: 4
  - Object: 103
    Name: Obstacle6
    Transform:
      Translation: [-36.7, 0, 14.5]
      Rotation: [0, 0, 0, 1]
      Scale: [1, 1, 1]
    Components:
      - Type: MeshComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [1.5, 1.5, 1.5]
        Model ID: 3
        CanCastShadows: true
        Shader ID: 2
        MaterialProperties:
          - Type: Vec3
            Name: u_Material.BaseColor
            Value: [1, 0, 0]
          - Type: Texture
            Name: u_Material.AlbedoTexture
            Value: 1
      - Type: SphereColliderComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [1, 1, 1]
        Radius: 1.5
        Channel: Enemy
      - Type: DestroySceneSwitchingComponent
        Name: DefaultComponentName
        Destroy Channel: PlayerProjectile
        Switch Scene Channel: Player
        Scene ID: 4
  - Object: 104
    Name: Obstacle7
    Transform:
      Translation: [-33.1, 0, -14]
      Rotation: [0, 0, 0, 1]
      Scale: [1, 1, 1]
    Components:
      - Type: MeshComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [1.5, 1.5, 1.5]
        Model ID: 3
        CanCastShadows: true
        Shader ID: 2
        MaterialProperties:
          - Type: Vec3
            Name: u_Material.BaseColor
            Value: [1, 0, 0]
          - Type: Texture
            Name: u_Material.AlbedoTexture
            Value: 1
      - Type: SphereColliderComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [1, 1, 1]
        Radius: 1.5
        Channel: Enemy
      - Type: DestroySceneSwitchingComponent
        Name: DefaultComponentName
        Destroy Channel: PlayerProjectile
        Switch Scene Channel: Player
        Scene ID: 4
  - Object: 105
    Name: Finish
    Transform:
      Translation: [0, 0, -39.8]
      Rotation: [0, 0, 0, 1]
      Scale: [1, 1, 1]
    Components:
      - Type: MeshComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [4, 4, 4]
        Model ID: 3
        CanCastShadows: true
        Shader ID: 2
        MaterialProperties:
          - Type: Vec3
            Name: u_Material.BaseColor
            Value: [0, 1, 0]
          - Type: Texture
            Name: u_Material.AlbedoTexture
            Value: 1
      - Type: SphereColliderComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [1, 1, 1]
        Radius: 4
        Channel: Finish
      - Type: DestroySceneSwitchingComponent
        Name: DefaultComponentName
        Destroy Channel: None
        Switch Scene Channel: Player
        Scene ID: 3
  - Object: 106
    Name: EnvCrate
    Transform:
      Translation: [-53.9, 17, -41.7]
      Rotation: [0, 0.13917312, 0, 0.9902682]
      Scale: [1, 1, 1]
    Components:
      - Type: MeshComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [20, 20, 20]
        Model ID: 2
        CanCastShadows: true
        Shader ID: 1
        MaterialProperties:
          - Type: Vec3
            Name: u_Material.BaseColor
            Value: [1, 1, 1]
          - Type: Texture
            Name: u_Material.AlbedoTexture
            Value: 7
          - Type: Texture
            Name: u_Material.SpecularTexture
            Value: 8
          - Type: Float
            Name: u_Material.SpecularPower
            Value: 0
  - Object: 107
    Name: DefaultObjectName
    Transform:
      Translation: [45.8, 12.5, -45.3]
      Rotation: [0, -0.27815297, 0, 0.9605368]
      Scale: [1, 1, 1]
    Components:
      - Type: MeshComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [15, 15, 15]
        Model ID: 2
        CanCastShadows: true
        Shader ID: 1
        MaterialProperties:
          - Type: Vec3
            Name: u_Material.BaseColor
            Value: [1, 1, 1]
          - Type: Texture
            Name: u_Material.AlbedoTexture
            Value: 7
          - Type: Texture
            Name: u_Material.SpecularTexture
            Value: 8
          - Type: Float
            Name: u_Material.SpecularPower
            Value: 0