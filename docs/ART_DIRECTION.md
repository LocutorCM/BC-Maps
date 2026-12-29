# Art direction — realistic mobile military FPS

## Visual principles
Aim for grounded, photorealistic military environments and believable weapon presentation. The look must come from actual 3D geometry, physically based materials, lighting, animation and effects—not flat backgrounds or oversized fake detail.

## Material and texture requirements
- PBR material sets with albedo/base color, normal, roughness and ambient-occlusion maps as appropriate.
- Correct real-world material response for concrete, asphalt, painted metal, bare metal, glass, fabric, rubber, wood, sand and foliage.
- Controlled texel density; avoid stretched UVs, obvious tiling and low-resolution hero assets.
- Layered dirt, edge wear, chipped paint, water stains, dust and impact decals used with restraint.
- Mipmaps and platform-appropriate texture compression; high-resolution source textures retained for scalable builds.
- Unique high-detail materials for first-person weapons and hands.

## Environment target
A fictional coastal Baja California district: weathered waterfront, port/industrial structures, mixed commercial and residential streets, alleys, interiors, roads, utility infrastructure and coastal atmosphere. Use believable proportions, dense but readable set dressing, original signage and fictional locations.

## Lighting and effects
Physically coherent sun/sky and interior lighting, contact grounding, carefully tuned shadows, atmospheric haze, dust, smoke, muzzle flashes, sparks and impact particles. Avoid excessive bloom, oversaturated colors and effects that obscure targets.

## Weapon presentation
First-person weapon models must have readable silhouettes, detailed materials, correct scale, animated hands, stable viewmodel motion, recoil, reload, inspect, aiming and muzzle/impact effects. Each weapon needs original models, sounds and animations or properly licensed assets.

## Mobile scalability
Maintain one art direction across Low, Medium and High presets. Scale texture resolution, render resolution, shadow distance, particle density, view distance and post-processing without replacing the world with crude placeholders. Profile memory, GPU cost, CPU cost, thermals and frame pacing on the actual Android device.
