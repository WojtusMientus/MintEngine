Scene: Main Scene
ID: 1
GameObjects:
  - Object: 2
    Name: DefaultObjectName
    Transform:
      Translation: [0, 0, 0]
      Rotation: [0.41441628, 0.126375, -0.45263907, 0.7793628]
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
        Shader ID: 3
        MaterialProperties:
          []
      - Type: MeshComponent
        Name: DefaultComponentName
        Transform:
          Translation: [3, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [1, 1, 1]
        Model ID: 2
        CanCastShadows: true
        Shader ID: 3
        MaterialProperties:
          []
      - Type: MeshComponent
        Name: DefaultComponentName
        Transform:
          Translation: [-3, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [1, 1, 1]
        Model ID: 5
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
      - Type: RotatingComponent
        Name: DefaultComponentName
        RotationAxis: [1, 1, 1]
        Speed: 45
  - Object: 3
    Name: SomeNameTest
    Transform:
      Translation: [7, 0, 0]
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
        Shader ID: 3
        MaterialProperties:
          []
  - Object: 4
    Name: DefaultObjectName
    Transform:
      Translation: [-8.8, 0, 0]
      Rotation: [0, 0, 0, 1]
      Scale: [1, 1, 1]
    Components:
      - Type: MeshComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0.2308989, 0, 0, 0.97297776]
          Scale: [1, 1, 1]
        Model ID: 4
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
  - Object: 5
    Name: AnotherSomeName
    Transform:
      Translation: [0, 4.1, 0]
      Rotation: [0, 0, 0, 1]
      Scale: [1, 1, 1]
    Components:
      - Type: MeshComponent
        Name: anotherNameForTEsts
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
  - Object: 21
    Name: DefaultObjectName
    Transform:
      Translation: [0, 0, 0]
      Rotation: [0, 0, 0, 1]
      Scale: [1, 1, 1]
    Components:
      []
  - Object: 18
    Name: DefaultObjectName
    Transform:
      Translation: [0, 0, 14.3]
      Rotation: [0, -4.371139e-08, 0, 1]
      Scale: [1, 1, 1]
    Components:
      - Type: MeshComponent
        Name: DefaultComponentName
        Transform:
          Translation: [0, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [1, 1, 1]
        Model ID: 2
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
        Priority: 19
        IsEnabled: true