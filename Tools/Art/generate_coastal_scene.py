#!/usr/bin/env python3
"""Generate original BC Frontline coastal-port environment and rifle FBX assets.
Run with: blender -b -P Tools/Art/generate_coastal_scene.py
"""
import bpy, math, random
from mathutils import Vector
from pathlib import Path

random.seed(29)
OUT = Path("Build/NativeAssets")
OUT.mkdir(parents=True, exist_ok=True)
bpy.ops.object.select_all(action="SELECT")
bpy.ops.object.delete(use_global=False)
for block in bpy.data.materials:
    bpy.data.materials.remove(block)

def texture_image(name, base, roughness, seed):
    rng = random.Random(seed)
    img = bpy.data.images.new(name, width=256, height=256, alpha=False)
    pixels=[]
    for y in range(256):
        for x in range(256):
            n=(rng.random()-0.5)*0.10 + math.sin(x*0.11)*0.012 + math.sin(y*0.17)*0.009
            pixels.extend((max(0,min(1,base[0]+n)), max(0,min(1,base[1]+n)), max(0,min(1,base[2]+n)), 1))
    img.pixels=pixels
    img.filepath_raw=str(OUT/(name.lower().replace(" ","_")+"_albedo.png"))
    img.file_format="PNG"
    img.save()
    return img

def pbr(name, color, rough=0.8, metal=0.0, seed=1):
    mat=bpy.data.materials.new(name)
    mat.diffuse_color=(*color,1)
    mat.use_nodes=True
    nodes=mat.node_tree.nodes
    bs=nodes.get("Principled BSDF")
    bs.inputs["Roughness"].default_value=rough
    bs.inputs["Metallic"].default_value=metal
    img=texture_image(name,color,rough,seed)
    tex=nodes.new("ShaderNodeTexImage")
    tex.image=img
    mat.node_tree.links.new(tex.outputs["Color"],bs.inputs["Base Color"])
    return mat

concrete=pbr("PBR_Worn_Concrete",(0.39,0.40,0.37),.92,0,1)
asphalt=pbr("PBR_Asphalt",(0.075,0.085,0.082),.98,0,2)
paint=pbr("PBR_Faded_Coastal_Paint",(0.57,0.49,0.36),.84,0,3)
blue=pbr("PBR_Port_Industrial_Blue",(0.12,0.23,0.28),.72,.25,4)
rust=pbr("PBR_Rusted_Steel",(0.23,0.105,0.055),.88,.55,5)
glass=pbr("PBR_Dirty_Glass",(0.12,0.20,0.22),.22,.35,6)
sand=pbr("PBR_Dry_Sand",(0.48,0.39,0.26),.95,0,7)
foliage=pbr("PBR_Palm_Foliage",(0.12,0.22,0.095),.9,0,8)
rubber=pbr("PBR_Rubber",(0.025,0.03,0.03),.95,0,9)
gunmetal=pbr("PBR_Rifle_Gunmetal",(0.055,0.065,0.067),.38,.78,10)
polymer=pbr("PBR_Rifle_Polymer",(0.075,0.082,0.075),.72,.05,11)

def cube(name, loc, scale, mat, bevel=0.0):
    bpy.ops.mesh.primitive_cube_add(size=1, location=loc)
    o=bpy.context.object; o.name=name; o.dimensions=scale
    bpy.ops.object.transform_apply(location=False, rotation=False, scale=True)
    if mat: o.data.materials.append(mat)
    if bevel:
        mod=o.modifiers.new("Worn_Edges","BEVEL"); mod.width=bevel; mod.segments=2
        o.modifiers.new("Weighted_Normals","WEIGHTED_NORMAL")
    return o

def cyl(name, loc, radius, depth, mat, vertices=12, rotation=None):
    bpy.ops.mesh.primitive_cylinder_add(vertices=vertices, radius=radius, depth=depth, location=loc)
    o=bpy.context.object; o.name=name
    if rotation: o.rotation_euler=rotation
    if mat: o.data.materials.append(mat)
    return o

def uv_all():
    for o in [x for x in bpy.context.scene.objects if x.type=="MESH"]:
        bpy.context.view_layer.objects.active=o
        o.select_set(True)
        if not o.data.uv_layers:
            bpy.ops.object.mode_set(mode="EDIT"); bpy.ops.mesh.select_all(action="SELECT")
            bpy.ops.uv.smart_project(island_margin=.02); bpy.ops.object.mode_set(mode="OBJECT")
        o.select_set(False)

# Coastal industrial district: modular street, raised sidewalks, port apron and seawall.
cube("Terrain_Coastal_Base",(0,0,-.65),(110,90,1.2),sand)
cube("Main_Asphalt_Road",(0,-8,.02),(110,18,.18),asphalt)
for side in (-1,1):
    cube("Raised_Concrete_Sidewalk",(0,-8+side*10,.18),(110,3,.38),concrete,.08)
    for x in range(-48,50,8):
        cube("Road_Lane_Marking",(x,-8,.125),(3.5,.16,.018),paint,.01)
# Seawall and water edge.
cube("Harbor_Seawall",(0,37,1.3),(110,1.8,3.2),concrete,.12)
cube("Pacific_Water",(0,53,-.4),(110,32,.25),blue)
for x in range(-48,50,12):
    cube("Seawall_Bollard",(x,35.6,1.3),(.45,.45,1.2),rust,.08)

# Three believable weathered building masses with recessed-looking window bands.
for i,x in enumerate((-34,-12,13,36)):
    width=random.uniform(12,17); depth=random.uniform(12,18); height=random.uniform(9,17)
    y=random.choice((8,22))
    cube("Building_%02d_Shell"%i,(x,y,height/2),(width,depth,height),paint,.12)
    cube("Building_%02d_RoofParapet"%i,(x,y,height+.25),(width+.35,depth+.35,.5),concrete,.06)
    floors=max(2,int(height/3))
    for floor in range(floors):
        z=1.8+floor*2.8
        if z>height-1: continue
        for wx in (-.34,.34):
            cube("Window_Glass",(x+wx*width,y-depth/2-.095,z),(width*.23,.08,1.25),glass,.025)
            cube("Window_Sill",(x+wx*width,y-depth/2-.16,z-.68),(width*.25,.22,.12),concrete,.02)
    cube("Entry_Door",(x,y-depth/2-.12,1.2),(1.4,.1,2.4),blue,.025)
    # rooftop HVAC and water tanks
    cube("Rooftop_HVAC",(x+width*.25,y,height+.9),(2.2,1.8,1.4),blue,.08)
    cyl("Rooftop_WaterTank",(x-width*.22,y,height+1.1),.85,1.8,rust,16)

# Port cargo containers, concrete Jersey barriers and stacked pallets.
for row in range(2):
    for j in range(4):
        x=-40+j*8
        y=26+row*7
        cube("Shipping_Container",(x,y,1.35),(7.4,2.8,2.7),blue if (j+row)%2 else rust,.08)
        for k in range(1,9):
            cube("Container_Rib",(x-3.4+k*.85,y-1.43,1.35),(.07,.08,2.45),rust,.012)
for x in range(-25,28,7):
    cube("Jersey_Barrier",(x,-1,.72),(4.5,.8,1.25),concrete,.12)
# Street lamps and utility poles.
for x in range(-45,50,18):
    cyl("Street_Lamp_Pole",(x,-14,4.2),.10,8.4,rust,12)
    cube("Street_Lamp_Arm",(x,-12.9,8.25),(2.4,.12,.12),rust,.04)
    cube("Street_Lamp_Head",(x+1.05,-12.9,8.05),(.7,.45,.18),paint,.06)
# Palms with tapered trunks and simple fronds.
for x,y in [(-46,1),(-23,1),(3,1),(29,1),(46,1)]:
    cyl("Palm_Trunk",(x,y,4),.28,8,sand,10)
    for a in range(7):
        ang=a*math.tau/7
        start=Vector((x,y,7.4))
        end=Vector((x+math.cos(ang)*3.2,y+math.sin(ang)*2.2,8.0+math.sin(ang*2)*.35))
        mid=(start+end)/2
        direction=end-start
        bpy.ops.mesh.primitive_cone_add(vertices=5, radius1=.18, radius2=.035, depth=direction.length, location=mid)
        leaf=bpy.context.object; leaf.name="Palm_Frond"
        leaf.rotation_mode="QUATERNION"; leaf.rotation_quaternion=direction.to_track_quat("Z","Y")
        leaf.data.materials.append(foliage)

# Original first-person carbine prop, separate named meshes for future animation rigging.
cube("FPV_Rifle_Receiver",(0,-.4,1.0),(.22,.85,.24),gunmetal,.055)
cube("FPV_Rifle_Handguard",(0,-.98,1.02),(.18,.48,.19),polymer,.035)
cyl("FPV_Rifle_Barrel",(0,-1.55,1.04),.045,.72,gunmetal,16,(math.pi/2,0,0))
cube("FPV_Rifle_Stock",(0,.18,.98),(.18,.55,.18),polymer,.045)
cube("FPV_Rifle_Magazine",(0,-.42,.77),(.15,.25,.48),polymer,.035)
cube("FPV_Rifle_Optic",(0,-.52,1.22),(.13,.27,.13),gunmetal,.025)
cube("FPV_Rifle_Grip",(0,-.05,.72),(.14,.18,.4),polymer,.025)
# Small silhouette hands placeholders are separate mesh props for later skeletal replacement.
for x in (-.25,.25):
    cube("FPV_Glove_Blockout",(x,-.72,.56),(.22,.32,.18),rubber,.06)

uv_all()
# Export environment and weapon in one FBX; object names preserve semantic grouping.
bpy.ops.object.select_all(action="SELECT")
bpy.ops.export_scene.fbx(filepath=str(OUT/"BCFrontline_CoastalDistrict.fbx"),
    use_selection=True, apply_unit_scale=True, apply_scale_options="FBX_SCALE_ALL",
    path_mode="COPY", embed_textures=True, add_leaf_bones=False, bake_anim=False,
    object_types={"MESH"}, axis_forward="-Z", axis_up="Y")
print("Exported native O3DE FBX asset:", OUT/"BCFrontline_CoastalDistrict.fbx")
