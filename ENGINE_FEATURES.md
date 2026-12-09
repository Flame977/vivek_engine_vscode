# Vivek Engine: Current Features

Vivek Engine is a Windows C++20 game-engine prototype built on Vulkan 1.3. The current executable starts a sample scene and includes a small in-engine scene editor.

## Rendering and runtime

- Creates a resizable GLFW window and a Vulkan instance, device, swapchain, depth buffer, render passes, command buffers, and frame synchronization. Two frames can be in flight.
- Selects a suitable graphics and presentation device, handles window resizing, and reports Vulkan validation warnings and errors through a debug callback.
- Loads static meshes through Assimp, generating normals and triangulating faces, then uploads indexed vertex data to GPU buffers. The importer currently uses the first mesh in an imported scene.
- Loads image textures with `stb_image`. Materials contain an albedo texture, shininess, and specular strength.
- Implements ambient, diffuse, and Blinn-Phong specular lighting. The shader supports up to 16 directional, point, and spot lights; cascaded shadows are implemented for directional lights.
- Renders four cascaded directional shadow maps at 2048 x 2048, with percentage-closer filtering (PCF).
- Supports a cubemap skybox assembled from six images. It can be toggled from the Scene menu and is off by default in the startup scene.
- Compiles GLSL shaders to SPIR-V at startup using `glslangValidator`.

## Scene and editor

- Uses a lightweight ECS-style scene model with entity IDs and separate maps for names, transforms, mesh renderers, materials, and lights.
- Provides entity creation and deletion, plus cube, sphere, cylinder, cone, and plane primitives.
- Includes an ImGui menu bar, a Hierarchy panel for selecting entities, and an Inspector for editing names, transforms, and light parameters.
- Provides ImGuizmo world-space translate, rotate, and scale tools for selected entities.
- Supports perspective and orthographic camera projections. Hold the right mouse button to look around and move with **W/A/S/D/Q/E**; hold **Shift** for faster movement.
- Tracks frame time, FPS, and frame count; the main loop caps the frame rate at 240 FPS. A Stats panel can display runtime measurements.

## Current scope

The application loads its sample scene directly in code. Scene save/load, physics, audio, animation, and scripting systems are not implemented. Point and spot lighting are represented and shaded, but the current editor menu only creates directional lights.
