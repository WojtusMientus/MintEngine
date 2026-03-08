# MintEngine

MintEngine is a custom **C++ game engine** created to explore what it takes to design and implement one. The project focuses on understanding **engine architecture, low-level systems, and real-time rendering pipelines**.

This is primarily a **learning and research project** aimed at gaining deeper knowledge of graphics programming and system design, with the rendering pipeline currently being developed using **OpenGL**.

Further down the road, I would like to explore **Vulkan** and **navigation mesh generation**.

---

## Table of Contents

1. [Current Status](#current-status)
2. [Goals of the Project](#goals-of-the-project)
   - [Rendering Approach](#rendering-approach)
   - [Navigation and Movement Systems](#navigation-and-movement-systems)
3. [Planned Engine Architecture](#planned-engine-architecture)
4. [Early Development Roadmap](#early-development-roadmap)
5. [Learning and Research](#learning-and-research)

---

## Current Status

The project is in **very early development**. Most work so far has focused on researching engine architecture, exploring the OpenGL API, and planning initial systems.

The repository contains only:

* CMake project setup
* Initial repository structure

Next development steps include implementing the first rendering and engine abstractions:

* Base renderer class
* Window abstraction
* Basic buffer classes
* Camera class
* Prototype material and shader system

---

## Goals of the Project

The main goal of MintEngine is to explore **game engine architecture and rendering pipeline** by creating them from scratch.

My previous project - **[a Boid Simulation in Unreal Engine](https://github.com/WojtusMientus/Boids_Project)** - sparked interest in system design, performance considerations, and profiling tools. MintEngine continues that by focusing on how engines structure their internal systems, while prototyping and iterating on core systems to better understand their responsibilities.

---

### Rendering Approach

Rendering development will begin with **OpenGL**, mainly because of its accessibility and neatly structured learning resources. Since this is my first time working with a graphics API and learning about rendering in general, OpenGL feels like a good starting point.

Once the engine reaches a functional state with its core systems implemented, I would like to switch to **Vulkan**, a more modern and powerful graphics API, and further explore graphics programming.

---

### Navigation and Movement Systems

Another long-term goal of this project is to build **navigation and movement systems in 3D environments**. Initially I considered exploring this topic in Unreal Engine, but this project seems like a natural place to implement one directly within the engine. This includes understanding how **navigation meshes are constructed**, as well as building **movement components that utilize navigation data**.

An additional challenge will be supporting **navigation beyond standard ground surfaces**, such as traversal on **walls or ceilings**. This will definitely be harder than it initially seems, so the focus will first be on understanding basic ground traversal before attempting more advanced forms of movement.

---

## Planned Engine Architecture

The engine architecture will evolve over time, but the current concept is based on a central **engine core** that manages several core subsystems.

A main `BaseEngine` class will coordinate major system managers such as:

* `Renderer`
* `InputManager`
* `AssetManager`
* `SceneManager`

Additional global utilities and subsystems are planned, including:

* Serialization / Deserialization systems
* Editor GUI drawers for component editing
* Logging system
* Event systems for runtime and editor events

The scene structure will be based on **objects and components**. Later this may evolve into using a third-party ECS library or experimenting with implementing a custom ECS.

Objects will expose common functionality through a shared interface and will contain collections of components responsible for specific behavior. Planned components include:

* `TransformComponent`
* `MeshComponent`
* `SphereCollider`
* `CubeCollider`
* `CapsuleCollider`

Supporting systems such as **math utilities and container wrappers** will initially wrap common standard library and GLM types. Later I may experiment with implementing custom containers or pointer abstractions as part of the learning process.

---

## Early Development Roadmap

Early development will focus on establishing the core systems required for the engine to function. Initial areas of work include:

* Window system
* Renderer abstraction
* Buffer abstractions
* Shader and material systems
* Basic rendering pipeline
* Camera system

Once the rendering foundation is in place, development will gradually expand toward other engine systems such as:

* Logging system
* Input system
* Module management
* Scene, objects, and component architecture
* Serialization

The exact order of implementation will change during development.

---

## Learning and Research

The development of MintEngine is strongly guided by studying existing resources on engine architecture and rendering, such as:

#### Game Engine Architecture by Jason Gregory

This book has been recommended by multiple people I have talked to, as well as in various forums. So far it has mainly covered the broader context around hardware related topics, tooling, and mathematical foundations, before moving into the deeper engine system design sections, which I am approaching now.

#### LearnOpenGL.com

Since this is my first encounter with a graphics API, having a structured guide is extremely helpful. It clearly breaks down the rendering pipeline into concepts like shaders, buffers, and transformations, with lighting being the next topic.

#### The Cherno OpenGL Series

This series acts as a complementary resource, allowing me to revisit concepts from LearnOpenGL and reinforce my understanding. I treat it more as a second perspective than a primary source, which helps me compare explanations and check whether I actually understand the topic.

