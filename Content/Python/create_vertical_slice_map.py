"""Create a primitive greybox for the KHAR SUUDER first vertical slice.

Run inside Unreal Editor 5.6:
  Tools > Execute Python Script
Select this file. The script creates /Game/Maps/L_SnowRoad and saves it.

This is a greybox layout, not final art.
"""
import unreal

MAP_PATH = "/Game/Maps/L_SnowRoad"

def spawn_mesh(mesh_path, label, location, scale, rotation=None):
    mesh = unreal.load_asset(mesh_path)
    if not mesh:
        raise RuntimeError("Missing engine primitive: " + mesh_path)
    actor = unreal.EditorLevelLibrary.spawn_actor_from_class(
        unreal.StaticMeshActor,
        unreal.Vector(*location),
        rotation or unreal.Rotator(0.0, 0.0, 0.0)
    )
    actor.set_actor_label(label)
    component = actor.get_component_by_class(unreal.StaticMeshComponent)
    component.set_static_mesh(mesh)
    actor.set_actor_scale3d(unreal.Vector(*scale))
    component.set_collision_profile_name("BlockAll")
    return actor

def spawn_light(label, location, intensity, color, radius, rotation=None):
    actor = unreal.EditorLevelLibrary.spawn_actor_from_class(
        unreal.PointLight,
        unreal.Vector(*location),
        rotation or unreal.Rotator(0.0, 0.0, 0.0)
    )
    actor.set_actor_label(label)
    light = actor.get_component_by_class(unreal.PointLightComponent)
    light.set_editor_property("intensity", intensity)
    light.set_editor_property("light_color", unreal.LinearColor(*color))
    light.set_editor_property("attenuation_radius", radius)
    return actor

def build():
    unreal.EditorAssetLibrary.make_directory("/Game/Maps")
    if not unreal.EditorLevelLibrary.new_level(MAP_PATH):
        raise RuntimeError("Could not create level: " + MAP_PATH)

    cube = "/Engine/BasicShapes/Cube.Cube"
    cylinder = "/Engine/BasicShapes/Cylinder.Cylinder"
    sphere = "/Engine/BasicShapes/Sphere.Sphere"

    # Large snowfield and the road leading toward the first ger.
    spawn_mesh(cube, "Greybox_Snowfield", (0, 0, -80), (120, 100, 1))
    spawn_mesh(cube, "Greybox_Road", (-1800, 0, -20), (55, 7, 0.15))
    spawn_mesh(cube, "Roadside_Rock_A", (-1000, 520, 20), (2.8, 2.1, 1.2))
    spawn_mesh(cube, "Roadside_Rock_B", (300, -650, 10), (2.0, 3.0, 0.8))
    spawn_mesh(cube, "Abandoned_Vehicle_Blockout", (-2100, 180, 85), (3.0, 1.5, 1.3))

    # First ger: cylinder wall, low dome roof, and a simple doorway marker.
    spawn_mesh(cylinder, "Ger_Body_Blockout", (500, 0, 110), (1.55, 1.55, 1.15))
    spawn_mesh(sphere, "Ger_Roof_Blockout", (500, 0, 215), (1.65, 1.65, 0.72))
    spawn_mesh(cube, "Ger_Door_Blockout", (650, 0, 70), (0.12, 0.48, 0.72))

    # Interior floor and a table-sized clue prop.
    spawn_mesh(cube, "Ger_Interior_Floor", (500, 0, 12), (1.25, 1.25, 0.08))
    spawn_mesh(cube, "Evidence_Table_Blockout", (450, -80, 62), (0.65, 0.45, 0.08))
    spawn_mesh(cube, "Photograph_Clue_Blockout", (450, -80, 71), (0.22, 0.16, 0.015))

    # Distant human-shaped silhouette used only as a composition marker.
    spawn_mesh(cylinder, "Distant_Figure_Body_Blockout", (2400, 900, 95), (0.22, 0.22, 0.95))
    spawn_mesh(sphere, "Distant_Figure_Head_Blockout", (2400, 900, 205), (0.22, 0.22, 0.22))

    # Player start and a warm light inside the ger.
    unreal.EditorLevelLibrary.spawn_actor_from_class(
        unreal.PlayerStart, unreal.Vector(-3000, 0, 120), unreal.Rotator(0, 0, 0)
    )
    spawn_light("Ger_Warm_Light_Blockout", (500, 0, 170), 900.0, (1.0, 0.58, 0.28), 650.0)
    spawn_light("Road_Cold_Light_Blockout", (-1700, 0, 300), 1200.0, (0.48, 0.62, 1.0), 1800.0)

    fog = unreal.EditorLevelLibrary.spawn_actor_from_class(
        unreal.ExponentialHeightFog,
        unreal.Vector(0, 0, 0),
        unreal.Rotator(0, 0, 0)
    )
    fog.set_actor_label("Atmosphere_Fog_Blockout")
    fog_component = fog.get_component_by_class(unreal.ExponentialHeightFogComponent)
    fog_component.set_editor_property("fog_density", 0.012)
    fog_component.set_editor_property("fog_height_falloff", 0.18)

    unreal.EditorLevelLibrary.save_current_level()
    unreal.log("KHAR SUUDER greybox level created: " + MAP_PATH)
    unreal.log("Next: set this map as the default map and compile the Suuder C++ module.")

build()
