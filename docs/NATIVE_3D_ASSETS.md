# Native 3D asset pipeline

This repository targets **O3DE 26.10.0**, not a browser wrapper. The source generator in `Tools/Art/generate_coastal_scene.py` creates an original modular coastal-port environment and a first-person carbine prop in FBX format. It uses PBR material definitions and texture images and is intended for O3DE's FBX/SceneAPI asset pipeline.

## Generate locally
Install Blender 4.x, then run:

```bash
blender -b -P Tools/Art/generate_coastal_scene.py
```

Output: `Build/NativeAssets/BCFrontline_CoastalDistrict.fbx` plus generated texture images.

## Runtime integration still required
Import the FBX through the O3DE Asset Processor, create a runtime level prefab from the imported scene, attach the native player component to a character-controller entity, assign a camera and weapon viewmodel, and wire the LyShine/VirtualGamepad controls. The generated environment is source art, not a claim that a playable Android build already exists.

## Device target
Initial Moto G14 profile: 720p internal render, 30 FPS cap, baked/static environment lighting where possible, low-cost shadows, texture streaming and scalable Atom quality presets. The environment generator is a first art pass; hero weapons, character rigs, animations, audio, combat HUD, AI navigation and campaign scripting remain separate production tasks.
