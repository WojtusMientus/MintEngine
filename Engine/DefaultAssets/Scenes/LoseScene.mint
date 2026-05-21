Scene: Lose Scene
ID: 4
GameObjects:
  - Object: 306
    Name: Player
    Transform:
      Translation: [0, 0, 34.5]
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
        Shader ID: 2
        MaterialProperties:
          - Type: Vec3
            Name: u_Material.BaseColor
            Value: [1, 1, 1]
          - Type: Texture
            Name: u_Material.AlbedoTexture
            Value: 7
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
        Projectile Speed: 75
  - Object: 307
    Name: Floor
    Transform:
      Translation: [0, 0, 0]
      Rotation: [0, 0, 0, 1]
      Scale: [1, 1, 1]
    Components:
      - Type: MeshComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, -5, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [50, 1, 50]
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
  - Object: 308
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
        BaseColor: [1, 0.99215686, 0.95686275]
        CanCastShadows: true
        IsLightEnabled: true
  - Object: 309
    Name: Crate
    Transform:
      Translation: [-36.6, 3, 0]
      Rotation: [0, 0.26555613, 0, 0.9640954]
      Scale: [8, 8, 8]
    Components:
      - Type: MeshComponent
        Name: Crate
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [1, 1, 1]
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
  - Object: 310
    Name: Wall
    Transform:
      Translation: [0, 45, -50]
      Rotation: [0, 0, 0, 1]
      Scale: [1, 1, 1]
    Components:
      - Type: MeshComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [50, 50, 1]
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
  - Object: 311
    Name: WhiteBlob
    Transform:
      Translation: [0, -5.1, 0]
      Rotation: [0, 0, 0, 1]
      Scale: [1, 1, 1]
    Components:
      - Type: MeshComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0.7071068, 0.7071068, -3.0908623e-08, -3.0908623e-08]
          Scale: [5, 20, 5]
        Model ID: 4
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
  - Object: 312
    Name: Crate2
    Transform:
      Translation: [32.3, 2.8, 3.1]
      Rotation: [0, -0.28485194, 0, 0.95857155]
      Scale: [8, 8, 8]
    Components:
      - Type: MeshComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [1, 1, 1]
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
  - Object: 313
    Name: LoseImage
    Transform:
      Translation: [0, 25, -7.1]
      Rotation: [0, 0, 0, 1]
      Scale: [1.25, 1.25, 1.5]
    Components:
      - Type: MeshComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [18, 9, 1]
        Model ID: 2
        CanCastShadows: true
        Shader ID: 2
        MaterialProperties:
          - Type: Vec3
            Name: u_Material.BaseColor
            Value: [1, 1, 1]
          - Type: Texture
            Name: u_Material.AlbedoTexture
            Value: 11
  - Object: 314
    Name: RedButton
    Transform:
      Translation: [0, 10, 0]
      Rotation: [0, 0, 0, 1]
      Scale: [1, 1, 1]
    Components:
      - Type: MeshComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [5, 5, 5]
        Model ID: 3
        CanCastShadows: false
        Shader ID: 2
        MaterialProperties:
          - Type: Vec3
            Name: u_Material.BaseColor
            Value: [0.98039216, 0, 0.007843138]
          - Type: Texture
            Name: u_Material.AlbedoTexture
            Value: 1
      - Type: SphereColliderComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [1, 1, 1]
        Radius: 5
        Channel: Enemy
      - Type: DestroySceneSwitchingComponent
        Name: DefaultComponentName
        Destroy Channel: None
        Switch Scene Channel: PlayerProjectile
        Scene ID: 1
  - Object: 315
    Name: BlackOuterButton
    Transform:
      Translation: [0, 10, 0]
      Rotation: [0, 0, 0, 1]
      Scale: [1, 1, 1]
    Components:
      - Type: MeshComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [7, 7, 1]
        Model ID: 3
        CanCastShadows: false
        Shader ID: 2
        MaterialProperties:
          - Type: Vec3
            Name: u_Material.BaseColor
            Value: [0, 0.05882353, 0]
          - Type: Texture
            Name: u_Material.AlbedoTexture
            Value: 1
  - Object: 316
    Name: Wall2
    Transform:
      Translation: [-50, 45, 0]
      Rotation: [0, 0.7071068, 0, 0.7071068]
      Scale: [1, 1, 1]
    Components:
      - Type: MeshComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [50, 50, 1]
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
  - Object: 317
    Name: Wall3
    Transform:
      Translation: [0, 0, 0]
      Rotation: [0, 0, 0, 1]
      Scale: [1, 1, 1]
    Components:
      - Type: MeshComponent
        Name: DefaultComponentName
        Transform:
          Translation: [50, 45, 0]
          Rotation: [0, -0.7071068, 0, 0.7071068]
          Scale: [50, 50, 1]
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
  - Object: 318
    Name: BackWall
    Transform:
      Translation: [0, 0, 51]
      Rotation: [0, 0, 0, 1]
      Scale: [50, 10, 1]
    Components:
      - Type: MeshComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [1, 1, 1]
        Model ID: 2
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