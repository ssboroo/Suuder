"""Create a primitive greybox for the KHAR SUUDER first vertical slice.

Run inside Unreal Editor 5.6 using Tools > Execute Python Script.
The script creates /Game/Maps/L_SnowRoad and saves it.
This is a greybox layout, not final art.
"""
import unreal

MAP_PATH = "/Game/Maps/L_SnowRoad"

def spawn_mesh(mesh_path, label, location, scale, rotation=None):
    mesh = unreal.load_asset(mesh_path)
    if not mesh:
        raise RuntimeError("Missing engine primitive: " + mesh_path)
    actor = unreal.EditorLevelLibrary.spawn_actor_from_class(
        unreal.StaticMeshActor, unreal.Vector(*location),
        rotation or unreal.Rotator(0.0, 0.0, 0.0)
    )
    actor.set_actor_label(label)
    component = actor.get_component_by_class(unreal.StaticMeshComponent)
    component.set_static_mesh(mesh)
    actor.set_actor_scale3d(unreal.Vector(*scale))
    component.set_collision_profile_name("BlockAll")
    return actor

def spawn_light(label, location, intensity, color, radius):
    actor = unreal.EditorLevelLibrary.spawn_actor_from_class(
        unreal.PointLight, unreal.Vector(*location), unreal.Rotator(0, 0, 0)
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

    # Snowfield, access road, roadside rocks, and abandoned vehicle blockout.
    spawn_mesh(cube, "Greybox_Snowfield", (0, 0, -80), (120, 100, 1))
    spawn_mesh(cube, "Greybox_Road", (-1800, 0, -20), (55, 7, 0.15))
    spawn_mesh(cube, "Roadside_Rock_A", (-1000, 520, 20), (2.8, 2.1, 1.2))
    spawn_mesh(cube, "Roadside_Rock_B", (300, -650, 10), (2.0, 3.0, 0.8))
    spawn_mesh(cube, "Abandoned_Vehicle_Blockout", (-2100, 180, 85), (3.0, 1.5, 1.3))

    # Ger blockout: roughly six metres across, with a low domed roof.
    spawn_mesh(cylinder, "Ger_Body_Blockout", (500, 0, 115), (6.0, 6.0, 1.15))
    spawn_mesh(sphere, "Ger_Roof_Blockout", (500, 0, 245), (6.0, 6.0, 2.0))
    spawn_mesh(cube, "Ger_Door_Blockout", (800, 0, 85), (0.12, 0.55, 0.85))
    spawn_mesh(cube, "Ger_Interior_Floor", (500, 0, 12), (3.0, 3.0, 0.08))
    spawn_mesh(cube, "Evidence_Table_Blockout", (450, -80, 62), (0.65, 0.45, 0.08))
    photo_marker = spawn_mesh(cube, "Photograph_Clue_Blockout", (450, -80, 71), (0.22, 0.16, 0.015))
    photo_marker.get_component_by_class(unreal.StaticMeshComponent).set_collision_enabled(
        unreal.CollisionEnabled.NO_COLLISION
    )

    # Interactable photograph evidence and a battery pickup make the blockout playable.
    pickup_class = unreal.load_class(None, "/Script/Suuder.SuuderPickupActor")
    if not pickup_class:
        raise RuntimeError("SuuderPickupActor class unavailable; compile the C++ project first")
    photograph = unreal.EditorLevelLibrary.spawn_actor_from_class(
        pickup_class, unreal.Vector(450, -80, 88), unreal.Rotator(0, 0, 0)
    )
    photograph.set_actor_label("CH01_Evidence_FamilyPhotograph")
    photograph.set_editor_property("pickup_type", unreal.SuuderPickupType.EVIDENCE)
    photograph.set_editor_property("evidence_id", "CH01_FAMILY_PHOTOGRAPH")
    photograph.set_editor_property("evidence_title", unreal.Text("Гэр бүлийн хуучин зураг"))
    photograph.set_editor_property("evidence_text", unreal.Text("Зураг дээрх хүн чамтай адилхан хувцастай. Гэвч энэ зураг 1998 оноос өмнөх бололтой."))

    battery = unreal.EditorLevelLibrary.spawn_actor_from_class(
        pickup_class, unreal.Vector(-1450, 160, 45), unreal.Rotator(0, 0, 0)
    )
    battery.set_actor_label("CH01_Pickup_FlashlightBattery")
    battery.set_editor_property("pickup_type", unreal.SuuderPickupType.BATTERY)
    battery.set_editor_property("battery_restore_seconds", 150.0)

    # Distant human-shaped silhouette is a composition marker, not an AI enemy.
    spawn_mesh(cylinder, "Distant_Figure_Body_Blockout", (2400, 900, 95), (0.22, 0.22, 0.95))
    spawn_mesh(sphere, "Distant_Figure_Head_Blockout", (2400, 900, 205), (0.22, 0.22, 0.22))

    unreal.EditorLevelLibrary.spawn_actor_from_class(
        unreal.PlayerStart, unreal.Vector(-3000, 0, 120), unreal.Rotator(0, 0, 0)
    )
    # First scripted scare: the apparition reveals briefly as the player approaches the ger.
    shadow_class = unreal.load_class(None, "/Script/Suuder.SuuderShadowEvent")
    if not shadow_class:
        raise RuntimeError("SuuderShadowEvent class unavailable; compile the C++ project first")
    shadow_event = unreal.EditorLevelLibrary.spawn_actor_from_class(
        shadow_class, unreal.Vector(-850, 0, 90), unreal.Rotator(0, 0, 0)
    )
    shadow_event.set_actor_label("HorrorEvent_FirstRoadApparition")

    # First chapter dialogue encounter: an old woman warns the player about the shadow.
    story_class = unreal.load_class(None, "/Script/Suuder.SuuderStoryBeat")
    if not story_class:
        raise RuntimeError("SuuderStoryBeat class unavailable; compile the C++ project first")
    story_beat = unreal.EditorLevelLibrary.spawn_actor_from_class(
        story_class, unreal.Vector(500, -260, 100), unreal.Rotator(0, 0, 0)
    )
    story_beat.set_actor_label("CH01_Dialogue_OldWoman")

    # A stalker prototype waits beyond the ger and reacts to sight and sound.
    stalker_class = unreal.load_class(None, "/Script/Suuder.SuuderStalker")
    if not stalker_class:
        raise RuntimeError("SuuderStalker class unavailable; compile the C++ project first")
    stalker = unreal.EditorLevelLibrary.spawn_actor_from_class(
        stalker_class, unreal.Vector(1900, 600, 110), unreal.Rotator(0, 180, 0)
    )
    stalker.set_actor_label("HorrorAI_ShadowStalker_Prototype")

    # Nav mesh volume is needed for AI MoveTo pathfinding in this greybox.
    nav_volume_class = unreal.NavMeshBoundsVolume
    nav_volume = unreal.EditorLevelLibrary.spawn_actor_from_class(
        nav_volume_class, unreal.Vector(-500, 0, 300), unreal.Rotator(0, 0, 0)
    )
    nav_volume.set_actor_label("NavigationBounds_Greybox")
    nav_volume.set_actor_scale3d(unreal.Vector(20, 10, 5))

    audio_class = unreal.load_class(None, "/Script/Suuder.SuuderAmbientDirector")
    if not audio_class:
        raise RuntimeError("SuuderAmbientDirector class unavailable; compile the C++ project first")
    audio_director = unreal.EditorLevelLibrary.spawn_actor_from_class(
        audio_class, unreal.Vector(0, 0, 0), unreal.Rotator(0, 0, 0)
    )
    audio_director.set_actor_label("AudioDirector_AmbientHorror_ConfigureSounds")

    spawn_light("Ger_Warm_Light_Blockout", (500, 0, 170), 900.0, (1.0, 0.58, 0.28), 650.0)
    spawn_light("Road_Cold_Light_Blockout", (-1700, 0, 300), 1200.0, (0.48, 0.62, 1.0), 1800.0)

    fog = unreal.EditorLevelLibrary.spawn_actor_from_class(
        unreal.ExponentialHeightFog, unreal.Vector(0, 0, 0), unreal.Rotator(0, 0, 0)
    )
    fog.set_actor_label("Atmosphere_Fog_Blockout")
    fog_component = fog.get_component_by_class(unreal.ExponentialHeightFogComponent)
    fog_component.set_editor_property("fog_density", 0.012)
    fog_component.set_editor_property("fog_height_falloff", 0.18)

    unreal.EditorLevelLibrary.save_current_level()
    unreal.log("KHAR SUUDER greybox level created: " + MAP_PATH)

build()
