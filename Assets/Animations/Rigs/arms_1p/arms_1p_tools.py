# Arms 1P tools: sidebar panel (N) "Arms 1P" in the 3D viewport.
# - Import Pose Capture: reads a pose recorded in game with the console command g_capturePose1P <name> [seconds]
#   (Assets/Animations/Rigs/arms_1p/captures/<name>.json) and keys it on the rig controls, as a new action.
# - Export Animation: exports the current action of arms_rig to FBX for CryEngine and compiles it with the RC.
import bpy, json, os, math, subprocess
from mathutils import Matrix, Quaternion, Vector
from bpy_extras.io_utils import ImportHelper

# Blender bone axes from the CryEngine joint frame: Y = cry X, X = -cry Y, Z = cry Z
P = Matrix(((0, 1, 0), (-1, 0, 0), (0, 0, 1))).to_4x4()
FINGERS = [("0", "01", "02"), ("1", "11", "12"), ("2", "21", "22"), ("3", "31", "32"), ("4", "41", "42")]


def cry_to_blender(j):
    x, y, z, qw, qx, qy, qz = j
    m = Quaternion((qw, qx, qy, qz)).to_matrix().to_4x4() @ P
    m.translation = (x, y, z)
    return m


def local_basis(arm, name, parent_pose, pose):
    """matrix_basis of a pose bone that gives the armature space matrix 'pose' when its parent is at 'parent_pose'."""
    b = arm.data.bones[name]
    if b.parent:
        rest = b.parent.matrix_local.inverted() @ b.matrix_local
        return rest.inverted() @ parent_pose.inverted() @ pose
    return b.matrix_local.inverted() @ pose


def apply_capture(arm, data, action_name, fps):
    names = data["joints"]
    bones = arm.data.bones
    act = bpy.data.actions.new(action_name)
    arm.animation_data_create()
    arm.animation_data.action = act
    pb = arm.pose.bones
    # bones driven by constraints are set through the controls.
    # Finger bones are keyed too: the fingertip IK starts from that pose, so it stays on the captured one.
    driven = set()
    for s in "RL":
        driven |= {"Bip01 %s UpperArm" % s, "Bip01 %s Forearm" % s, "Bip01 %s Hand" % s,
                   "Bip01 %s ForeTwist1" % s, "Bip01 %s ForeTwist2" % s}
    driven.add("weapon_bone")
    last = -1
    for frame in data["frames"]:
        f = int(round(frame["t"] * fps))
        if f <= last:
            continue  # the game runs faster than the animation: keep one sample per frame
        last = f
        T = {n: cry_to_blender(j) for n, j in zip(names, frame["joints"]) if n in bones}

        def pose_of(n):
            return T.get(n, bones[n].matrix_local)

        def key(n, basis):
            p = pb[n]
            p.matrix_basis = basis
            p.keyframe_insert("location", frame=f, group=n)
            p.keyframe_insert("rotation_quaternion", frame=f, group=n)

        for n in T:
            if n in driven or n.startswith("CTRL_"):
                continue
            b = bones[n]
            par = pose_of(b.parent.name) if b.parent else Matrix()
            key(n, local_basis(arm, n, par, T[n]))
        # controls
        key("CTRL_root", Matrix())
        wpn = T["weapon_bone"]
        key("CTRL_weapon", local_basis(arm, "CTRL_weapon", pose_of("Bip01 Camera"), wpn))
        for s in "RL":
            hand = T["Bip01 %s Hand" % s]
            key("CTRL_hand_" + s, local_basis(arm, "CTRL_hand_" + s, wpn, hand))
            up, fo = T["Bip01 %s UpperArm" % s].translation, T["Bip01 %s Forearm" % s].translation
            mid = (up + hand.translation) / 2
            out = fo - mid
            out = out.normalized() if out.length > 1e-4 else Vector((0, -1, 0))
            key("CTRL_elbow_" + s, local_basis(arm, "CTRL_elbow_" + s, Matrix(), Matrix.Translation(fo + out * 0.35)))
            for ch in FINGERS:
                tipb = "Bip01 %s Finger%s" % (s, ch[2])
                m = T[tipb] @ Matrix.Translation((0, bones[tipb].length, 0))
                key("CTRL_finger%s_%s" % (ch[0], s), local_basis(arm, "CTRL_finger%s_%s" % (ch[0], s), hand, m))
    act.use_fake_user = True
    return last


class ARMS1P_OT_import_capture(bpy.types.Operator, ImportHelper):
    """Key a pose recorded in game (g_capturePose1P) on the rig, as a new action"""
    bl_idname = "arms1p.import_capture"
    bl_label = "Import Pose Capture"
    filename_ext = ".json"
    filter_glob: bpy.props.StringProperty(default="*.json", options={'HIDDEN'})

    def invoke(self, context, event):
        self.filepath = bpy.path.abspath("//captures/")
        return ImportHelper.invoke(self, context, event)

    def execute(self, context):
        arm = bpy.data.objects.get("arms_rig")
        data = json.load(open(self.filepath))
        name = os.path.splitext(os.path.basename(self.filepath))[0]
        scn = context.scene
        last = apply_capture(arm, data, name, scn.render.fps)
        scn.frame_start, scn.frame_end = 0, max(1, last)
        scn.frame_set(0)
        self.report({'INFO'}, "Imported %s: %d frames" % (name, len(data["frames"])))
        return {'FINISHED'}


RC = "D:/CRYENGINE/CRYENGINE Launcher/Engines/crytek/cryengine-57-lts/5.7.1/Tools/rc/rc.exe"


class ARMS1P_OT_export(bpy.types.Operator):
    """Export the current action of arms_rig to FBX and compile it to a CryEngine animation"""
    bl_idname = "arms1p.export"
    bl_label = "Export Animation"

    def execute(self, context):
        arm = bpy.data.objects.get("arms_rig")
        scn = context.scene
        if not arm or not arm.animation_data or not arm.animation_data.action:
            self.report({'ERROR'}, "arms_rig has no action")
            return {'CANCELLED'}
        name = arm.animation_data.action.name
        folder = bpy.path.abspath(scn.arms1p_export_folder)
        os.makedirs(folder, exist_ok=True)
        fbx = os.path.join(folder, name + ".fbx")
        bpy.ops.object.mode_set(mode='OBJECT') if context.object and context.object.mode != 'OBJECT' else None
        for o in context.view_layer.objects:
            o.select_set(False)
        arm.select_set(True)
        context.view_layer.objects.active = arm
        bpy.ops.export_scene.fbx(filepath=fbx, use_selection=True, object_types={'ARMATURE'},
                                 use_armature_deform_only=True, add_leaf_bones=False,
                                 primary_bone_axis='X', secondary_bone_axis='-Y',
                                 axis_forward='Y', axis_up='Z', global_scale=1.0, apply_unit_scale=True,
                                 apply_scale_options='FBX_SCALE_NONE', bake_space_transform=False,
                                 bake_anim=True, bake_anim_use_all_bones=True, bake_anim_use_nla_strips=False,
                                 bake_anim_use_all_actions=False, bake_anim_force_startend_keying=True,
                                 bake_anim_step=1.0, bake_anim_simplify_factor=0.0)
        req = {"version": 1, "source_filename": name + ".fbx", "output_ext": "caf", "unit_size": "m", "scale": 1.0,
               "forward_up_axes": "-Y+Z", "scene_origin": True,
               "animation": {"name": "", "motionNodePath": "", "startFrame": scn.frame_start, "endFrame": scn.frame_end}}
        jp = os.path.join(folder, name + ".json")
        json.dump(req, open(jp, "w"), indent=1)
        log = ""
        if scn.arms1p_compile and os.path.exists(RC):
            r = subprocess.run([RC, jp, "/overwriteextension=fbx", "/refresh"], capture_output=True, text=True)
            log = r.stdout[-2000:]
            print(log)
        self.report({'INFO'}, "Exported %s %s" % (fbx, "(see the console for the RC log)" if log else ""))
        return {'FINISHED'}


class ARMS1P_PT_panel(bpy.types.Panel):
    bl_label = "Arms 1P (CryEngine)"
    bl_space_type = 'VIEW_3D'
    bl_region_type = 'UI'
    bl_category = "Arms 1P"

    def draw(self, context):
        col = self.layout.column()
        col.operator("arms1p.import_capture", icon='IMPORT')
        col.separator()
        col.prop(context.scene, "arms1p_export_folder")
        col.prop(context.scene, "arms1p_compile")
        col.operator("arms1p.export", icon='EXPORT')


classes = (ARMS1P_OT_import_capture, ARMS1P_OT_export, ARMS1P_PT_panel)


def register():
    bpy.types.Scene.arms1p_export_folder = bpy.props.StringProperty(
        name="Folder", subtype='DIR_PATH', default="//../../human/male/weapons/m4/1p/")
    bpy.types.Scene.arms1p_compile = bpy.props.BoolProperty(name="Compile with RC", default=True)
    for c in classes:
        try:
            bpy.utils.register_class(c)
        except ValueError:
            bpy.utils.unregister_class(c)
            bpy.utils.register_class(c)


if __name__ == "__main__":
    register()
