"""CyberEscape grey-box map, based on the three campus photos.
In Unreal: enable 'Python Editor Script Plugin', open the project,
Tools > Execute Python Script > Scripts/run_cp01_blockout.py. Re-running stages
the replacement before removing the old blockout.
Outside Unreal: 'python build_blockout.py' writes map_preview.png.
Units are metres. x = east, y = north."""

FOLDER = "CE_Blockout"
STAGING_FOLDER = FOLDER + "_Staging"
H = 4.0  # floor-to-ceiling

COL = {"floor": (.30,.30,.28), "red": (.25,.04,.03), "brick": (.30,.10,.05),
       "white": (.65,.65,.62), "concrete": (.28,.27,.25), "wood": (.18,.08,.03),
       "metal": (.05,.05,.06), "glass": (.02,.04,.06), "ext": (.55,.01,.01),
       "blue": (.02,.08,.35), "duct": (.20,.20,.21)}

parts = []  # (name, shape, colour, x, y, z, sx, sy, sz, group)

def box(name, col, x0, x1, y0, y1, z0, z1, group="Geo"):
    parts.append((name, "Cube", col, (x0+x1)/2, (y0+y1)/2, (z0+z1)/2,
                  x1-x0, y1-y0, z1-z0, group))

def cyl(name, col, x, y, d, z0=0, z1=H, group="Geo"):
    parts.append((name, "Cylinder", col, x, y, (z0+z1)/2, d, d, z1-z0, group))

def banded(name, x0, x1, y0, y1):
    """Brick / white / brick wall, as in photo 1."""
    for z0, z1, c in ((0, 1, "brick"), (1, 2.4, "white"), (2.4, H, "brick")):
        box(name, c, x0, x1, y0, y1, z0, z1)

def layout():
    parts.clear()
    # floor, leaving the open void (x 8..16, y 12..44)
    for x0, x1, y0, y1 in ((0,8,0,56), (16,48,0,56), (8,16,0,12), (8,16,44,56), (-10,0,16,28)):
        box("Floor", "floor", x0, x1, y0, y1, -.2, 0)
        box("Ceiling", "concrete", x0, x1, y0, y1, H, H+.2, "Ceiling")
    # red tile strips
    for x in (1, 7, 17, 31, 39):
        box("Strip", "red", x, x+.4, 0, 56, 0, .01)
    for y in (6, 50):
        box("Strip", "red", 0, 48, y, y+.4, 0, .012)
    for y in (14, 22, 30, 38):
        box("Strip", "red", 16, 32, y, y+.4, 0, .014)
    # west corridor walls, with separate entrances into both computer labs
    for y0, y1 in ((0, 17.5), (19.5, 24), (26, 56)):
        banded("Wall_W", -.3, 0, y0, y1)
    for y0, y1 in ((17.5, 19.5), (24, 26)):
        box("Wall_W_Door_Lintel", "brick", -.3, 0, y0, y1, 2.6, H)
    box("Wall_E", "concrete", 48, 48.3, 0, 56, 0, H)
    banded("Wall_S", 0, 48, -.3, 0)
    banded("Wall_N", 0, 39, 56, 56.3)
    banded("Wall_N", 41, 48, 56, 56.3)
    box("Wall_N_Lintel", "brick", 39, 41, 56, 56.3, 2.6, H)
    # two computer labs share an outer room behind the west corridor
    box("Lab_W", "white", -10.3, -10, 16, 28, 0, H)
    box("Lab_S", "white", -10, -.3, 15.7, 16, 0, H)
    box("Lab_N", "white", -10, -.3, 28, 28.3, 0, H)
    box("Lab_Divider", "white", -10, -.3, 21.9, 22.1, 0, H)
    for room, ys in (("ComputerLab_A", (17, 19.2)), ("ComputerLab_B", (23, 25.2))):
        for x in (-8.8, -6.2):
            for y in ys:
                box("ComputerDesk", "wood", x, x+1.2, y, y+1.3, 0, .75, room)
                box("ComputerMonitor", "metal", x+.15, x+1.05, y+.72, y+.82, .75, 1.35, room)
    # separate networking lab in the east gallery
    box("NetworkLab_N", "white", 32, 47.7, 13.7, 14, 0, H, "NetworkingLab")
    box("NetworkLab_S", "white", 32, 47.7, 28, 28.3, 0, H, "NetworkingLab")
    box("NetworkLab_W_A", "white", 31.7, 32, 14, 19.5, 0, H, "NetworkingLab")
    box("NetworkLab_W_B", "white", 31.7, 32, 21.5, 28, 0, H, "NetworkingLab")
    for x in (34, 36, 38):
        box("ServerRack", "metal", x, x+.9, 15, 16, 0, 2.1, "NetworkingLab")
        for z in (.35, .85, 1.35):
            box("ServerRackPanel", "blue", x+.08, x+.82, 15.98, 16.02, z, z+.12, "NetworkingLab")
    for x in (40, 42):
        box("NetworkDesk", "wood", x, x+1.3, 23, 25, 0, .75, "NetworkingLab")
        box("NetworkMonitor", "metal", x+.15, x+1.15, 23.7, 23.8, .75, 1.35, "NetworkingLab")
    # gameplay doors and simple frames
    for label, y0, y1 in (("Door_ComputerLab_A", 17.5, 19.5), ("Door_ComputerLab_B", 24, 26)):
        box(label, "wood", -.2, -.1, y0, y1, 0, 2.6, "Gameplay")
        box("DoorFrame", "metal", -.32, .02, y0-.12, y0, 0, 2.8, "Gameplay")
        box("DoorFrame", "metal", -.32, .02, y1, y1+.12, 0, 2.8, "Gameplay")
        box("DoorFrameTop", "metal", -.32, .02, y0, y1, 2.6, 2.8, "Gameplay")
    box("Door_NetworkingLab", "wood", 31.8, 31.9, 19.5, 21.5, 0, 2.6, "Gameplay")
    box("DoorFrame", "metal", 31.58, 31.7, 19.35, 21.65, 0, 2.8, "Gameplay")
    box("DoorFrameTop", "metal", 31.58, 32, 19.5, 21.5, 2.6, 2.8, "Gameplay")
    box("Door_Exit", "metal", 39, 41, 56.1, 56.2, 0, 2.6, "Gameplay")
    # west-facing windows for the two computer labs
    for y0 in (17, 24):
        box("Lab_Window", "glass", -10.05, -9.98, y0, y0+1.5, 1.2, 2.6, "ComputerLab")
    # decorative classroom doors, windows, extinguishers (west)
    for y in (8, 11, 34, 37):
        box("Door_Fake", "wood", 0, .08, y, y+1.6, 0, 2.6, "Props")
        cyl("Extinguisher", "ext", .2, y-.4, .22, .5, 1.2, "Props")
    for y in (4, 14, 31, 42, 47):
        box("Window_W", "glass", 0, .05, y, y+.5, .9, 2.3, "Props")
    # east wall windows and AC units (photo 3)
    for y in range(4, 54, 5):
        box("Window_E", "glass", 47.95, 48, y, y+1.5, 1.4, 3.2, "Props")
        box("AC_Unit", "white", 47.55, 48, y+2.2, y+3.2, 2.4, 2.9, "Props")
    # railings around the void
    for x0, x1, y0, y1 in ((8,8.08,12,44), (15.92,16,12,44), (8,16,12,12.08), (8,16,43.92,44)):
        box("Rail_Top", "wood", x0, x1, y0, y1, 1.05, 1.15)
        box("Rail_Low", "metal", x0, x1, y0, y1, .12, .18)
        along_y = (y1-y0) > (x1-x0)
        for i in range(int(max(x1-x0, y1-y0)/.5)+1):
            px, py = (x0, y0+i*.5) if along_y else (x0+i*.5, y0)
            box("Rail_Post", "metal", px, px+.05, py, py+.05, 0, 1.05)
        # invisible-height guard so nobody falls or walks off
        box("Rail_Guard", "metal", x0, x1, y0, y1, 0, .1)
    # square columns beside the void
    for y in (12, 20, 28, 36, 44):
        for x in (7.6, 16.4):
            box("Column_Sq", "concrete", x-.4, x+.4, y-.4, y+.4, 0, H)
    # round columns: hall (photo 2) and gallery (photo 3)
    for x in (21, 27):
        for y in (8, 18, 28, 38, 48):
            cyl("Column", "concrete", x, y, .5)
    for y in range(6, 54, 5):
        cyl("Column", "concrete", 37, y, .5)
    # block partitions: hiding places that break line of sight
    for x0, x1, y0, y1 in ((29, 30, 6, 13), (29, 30, 34, 41)):
        box("Partition", "concrete", x0, x1, y0, y1, 0, H)
    # beams, ducts, pipes
    for y in range(4, 56, 6):
        box("Beam_A", "concrete", 0, 8, y, y+.4, H-.45, H, "Ceiling")
        box("Beam_B", "concrete", 16, 48, y, y+.4, H-.45, H, "Ceiling")
    box("Duct", "duct", 1, 1.9, 0, 40, 3.1, 3.55, "Ceiling")
    box("Duct", "duct", 46.6, 47.6, 0, 56, 3.2, 3.55, "Ceiling")
    for x in (2.5, 3.0, 5.0):
        box("Pipe", "white", x, x+.15, 0, 50, 3.4, 3.55, "Ceiling")
    # props
    for x in (2, 3.6):
        box("Table", "metal", x, x+1.4, 53, 53.8, .7, .78, "Props")
        for dx in (0, 1.35):
            box("Table_Leg", "metal", x+dx, x+dx+.05, 53, 53.05, 0, .7, "Props")
    box("Podium", "wood", 5.8, 6.5, 53, 53.6, 0, 1.15, "Props")
    box("Bin", "white", 6.6, 7.1, 11, 11.5, 0, .7, "Props")
    for x, y, c in ((23,24,"ext"), (25.5,23,"ext"), (26.5,22.5,"blue")):
        box("Chair_Seat", c, x, x+.5, y, y+.5, .4, .48, "Props")
        box("Chair_Back", c, x, x+.5, y+.45, y+.5, .48, .95, "Props")
    for x in (33.5, 35):
        for y in (43, 46, 49):
            cyl("Cafe_Table", "wood", x, y, .9, .7, .76, "Props")
            cyl("Cafe_Leg", "metal", x, y, .08, 0, .7, "Props")
    return parts

LIGHTS = [(4,8), (4,30), (4,52), (24,12), (24,36), (43,10), (43,30), (43,50), (-5,22)]
PLAYER = (4, 3)
TERMINAL = (1.0, 25)

def to_ue(unreal, x, y, z):
    # Unreal: X = north, Y = east, centimetres
    return unreal.Vector(y*100, x*100, z*100)

def build(unreal):
    actors = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
    for a in actors.get_all_level_actors():
        if str(a.get_folder_path()).startswith(STAGING_FOLDER + "/"):
            actors.destroy_actor(a)
    tools = unreal.AssetToolsHelpers.get_asset_tools()
    mel = unreal.MaterialEditingLibrary
    mats = {}
    for key, rgb in COL.items():
        path = "/Game/CyberEscape/Blockout/M_" + key
        if unreal.EditorAssetLibrary.does_asset_exist(path):
            mats[key] = unreal.load_asset(path)
            continue
        m = tools.create_asset("M_"+key, "/Game/CyberEscape/Blockout", unreal.Material, unreal.MaterialFactoryNew())
        e = mel.create_material_expression(m, unreal.MaterialExpressionConstant3Vector, -300, 0)
        e.set_editor_property("constant", unreal.LinearColor(*rgb, 1.0))
        mel.connect_material_property(e, "", unreal.MaterialProperty.MP_BASE_COLOR)
        mel.recompile_material(m)
        mats[key] = m
    meshes = {s: unreal.load_asset(f"/Engine/BasicShapes/{s}.{s}") for s in ("Cube", "Cylinder")}

    def place(actor, label, group):
        actor.set_actor_label(label)
        actor.set_folder_path(f"{STAGING_FOLDER}/{group}")

    for name, shape, col, x, y, z, sx, sy, sz, group in layout():
        a = actors.spawn_actor_from_class(unreal.StaticMeshActor, to_ue(unreal, x, y, z))
        c = a.static_mesh_component
        c.set_static_mesh(meshes[shape])
        c.set_material(0, mats[col])
        a.set_actor_scale3d(unreal.Vector(sy, sx, sz))  # basic shapes are 1 m
        place(a, name, group)
    for x, y in LIGHTS:
        a = actors.spawn_actor_from_class(unreal.PointLight, to_ue(unreal, x, y, 3.0))
        c = a.get_component_by_class(unreal.PointLightComponent)
        c.set_mobility(unreal.ComponentMobility.MOVABLE)
        c.set_editor_property("intensity_units", unreal.LightUnits.CANDELAS)
        c.set_intensity(30.0)
        c.set_attenuation_radius(1400.0)
        c.set_light_color(unreal.LinearColor(.7, .8, 1.0, 1.0))
        place(a, "TubeLight", "Lights")
    atmosphere = actors.spawn_actor_from_class(
        unreal.SkyAtmosphere, to_ue(unreal, 24, 28, 0.0)
    )
    place(atmosphere, "CampusSky", "Lights")
    sun = actors.spawn_actor_from_class(
        unreal.DirectionalLight, to_ue(unreal, 24, 28, 5.0)
    )
    sun.set_actor_rotation(unreal.Rotator(-35.0, -35.0, 0.0), False)
    sun_component = sun.get_component_by_class(unreal.DirectionalLightComponent)
    sun_component.set_editor_property("intensity_units", unreal.LightUnits.LUX)
    sun_component.set_intensity(35.0)
    sun_component.set_light_color(unreal.LinearColor(.68, .76, 1.0, 1.0))
    place(sun, "DimSun", "Lights")
    sky = actors.spawn_actor_from_class(
        unreal.SkyLight, to_ue(unreal, 24, 28, 5.0)
    )
    sky_component = sky.get_component_by_class(unreal.SkyLightComponent)
    sky_component.set_mobility(unreal.ComponentMobility.MOVABLE)
    sky_component.set_editor_property(
        "source_type", unreal.SkyLightSourceType.SLS_CAPTURED_SCENE
    )
    sky_component.set_editor_property("real_time_capture", True)
    sky_component.set_intensity(.7)
    sky_component.set_light_color(unreal.LinearColor(.68, .76, 1.0, 1.0))
    sky_component.recapture_sky()
    place(sky, "CampusSkyLight", "Lights")
    p = actors.spawn_actor_from_class(unreal.PlayerStart, to_ue(unreal, *PLAYER, 1.0))
    place(p, "PlayerStart", "Gameplay")
    t = actors.spawn_actor_from_class(unreal.TargetPoint, to_ue(unreal, *TERMINAL, 1.0))
    place(t, "PUT_TERMINAL_HERE", "Gameplay")
    # Fit the volume to the campus footprint. The spawned engine brush size can
    # vary, so use its initial bounds to calculate scale rather than assuming it.
    nav = actors.spawn_actor_from_class(
        unreal.NavMeshBoundsVolume, to_ue(unreal, 19, 28, 2.0)
    )
    nav_origin, nav_extent = nav.get_actor_bounds(False, False)
    target_extent = unreal.Vector(2800.0, 2900.0, 300.0)
    nav.set_actor_scale3d(unreal.Vector(
        target_extent.x / nav_extent.x,
        target_extent.y / nav_extent.y,
        target_extent.z / nav_extent.z,
    ))
    place(nav, "CampusNavBounds", "Gameplay")
    # Keep the last good blockout until every new actor has spawned successfully.
    for a in actors.get_all_level_actors():
        folder = str(a.get_folder_path())
        if folder.startswith(FOLDER + "/") and not folder.startswith(STAGING_FOLDER + "/"):
            actors.destroy_actor(a)
    for a in actors.get_all_level_actors():
        folder = str(a.get_folder_path())
        if folder.startswith(STAGING_FOLDER + "/"):
            a.set_folder_path(folder.replace(STAGING_FOLDER, FOLDER, 1))
    unreal.log("CyberEscape blockout, three labs, sky lighting, and campus NavMesh bounds created.")

def preview():
    import matplotlib
    matplotlib.use("Agg")
    import matplotlib.pyplot as plt
    from matplotlib.patches import Rectangle, Circle
    fig, ax = plt.subplots(figsize=(10, 9.5))
    for name, shape, col, x, y, z, sx, sy, sz, group in sorted(layout(), key=lambda p: p[5]):
        if group == "Ceiling" or name == "Wall_W_Lintel" or name == "Wall_N_Lintel":
            continue
        if shape == "Cube":
            ax.add_patch(Rectangle((x-sx/2, y-sy/2), sx, sy, color=COL[col]))
        else:
            ax.add_patch(Circle((x, y), sx/2, color=COL[col]))
    for x, y, t in ((4,3,"START"), (1,25,"TERMINAL"), (40,54,"EXIT"),
                    (-5,18,"COMPUTER A"), (-5,25,"COMPUTER B"),
                    (40,21,"NETWORK LAB"), (12,28,"VOID"), (24,33,"HALL"),
                    (43,35,"GALLERY"), (4,40,"CORRIDOR")):
        ax.plot(x, y, "o", color="black", ms=3)
        ax.text(x, y+.8, t, ha="center", fontsize=9, weight="bold")
    ax.set_xlim(-11, 49); ax.set_ylim(-1, 57); ax.set_aspect("equal")
    ax.set_title("CyberEscape blockout, top view (metres, north up)")
    fig.savefig("map_preview.png", dpi=130, bbox_inches="tight")
    print(len(parts), "parts")

try:
    import unreal
except ImportError:
    preview()
else:
    build(unreal)
