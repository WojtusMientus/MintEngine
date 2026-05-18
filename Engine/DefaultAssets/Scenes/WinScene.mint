Scene: Win Scene
ID: 2
GameObjects:
  - Object: 2
    Name: TestName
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
        Model ID: 2
        CanCastShadows: true
        Shader ID: 2
        MaterialProperties:
          - Type: Vec3
            Name: u_Material.BaseColor
            Value: [1, 1, 1]
          - Type: Texture
            Name: u_Material.AlbedoTexture
            Value: 1
  - Object: 3
    Name: DefaultObjectName
    Transform:
      Translation: [0, 0, 0]
      Rotation: [0, 0, 0, 1]
      Scale: [1, 1, 1]
    Components:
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
        IsEnabled: false
      - Type: MeshComponent
        Name: CylindrComponent
        Transform:
          Translation: [9, 0, 0]
          Rotation: [0, 0, 0, 1]
          Scale: [1, 1, 1]
        Model ID: 5
        CanCastShadows: true
        Shader ID: 3
        MaterialProperties:
          []
  - Object: 12
    Name: DefaultObjectName
    Transform:
      Translation: [0, 0, 16.8]
      Rotation: [0, 0, 0, 1]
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