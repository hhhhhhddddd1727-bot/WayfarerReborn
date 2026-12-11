"""Run with UnrealEditor-Cmd -run=pythonscript -script=<this file>.
Creates content assets for the native locomotion implementation. Idempotent.
The Epic mannequin is an explicitly temporary animation validation asset.
"""
import unreal

assets = unreal.AssetToolsHelpers.get_asset_tools()
lib = unreal.EditorAssetLibrary
root = '/Game/Wayfarer'

def require(path):
    asset = unreal.load_asset(path)
    if not asset:
        raise RuntimeError('Missing required asset: ' + path)
    return asset

def blueprint(name, folder, parent):
    path = folder + '/' + name
    if lib.does_asset_exist(path):
        return require(path)
    factory = unreal.BlueprintFactory()
    factory.set_editor_property('parent_class', parent)
    result = assets.create_asset(name, folder, unreal.Blueprint, factory)
    if not result: raise RuntimeError('Could not create ' + path)
    return result

config_path = root + '/Character/DA_Movement'
if lib.does_asset_exist(config_path):
    config = require(config_path)
else:
    factory = unreal.DataAssetFactory()
    factory.set_editor_property('data_asset_class', unreal.ValeMovementConfig)
    config = assets.create_asset('DA_Movement', root + '/Character', unreal.ValeMovementConfig, factory)

action_path = root + '/Input/IA_Run'
if lib.does_asset_exist(action_path):
    run = require(action_path)
else:
    run = assets.create_asset('IA_Run', root + '/Input', unreal.InputAction, unreal.InputAction_Factory())
run.set_editor_property('value_type', unreal.InputActionValueType.BOOLEAN)
mapping_path = root + '/Input/IMC_Vale'
if lib.does_asset_exist(mapping_path):
    mapping = require(mapping_path)
else:
    mapping = assets.create_asset('IMC_Vale', root + '/Input', unreal.InputMappingContext, unreal.InputMappingContext_Factory())
mapping.unmap_all()
for name in ['LeftShift', 'Gamepad_LeftThumbstick']:
    key = unreal.Key()
    key.set_editor_property('key_name', name)
    mapping.map_key(run, key)

bp = blueprint('BP_ValeCharacter', root + '/Character', unreal.ValeCharacter)
unreal.BlueprintEditorLibrary.compile_blueprint(bp)
cdo = unreal.get_default_object(bp.generated_class())
for prop, value in {
    'movement_config': config,
    'default_mapping': require('/Game/Input/IMC_Default'),
    'mouse_mapping': require('/Game/Input/IMC_MouseLook'),
    'run_mapping': mapping,
    'move_action': require('/Game/Input/Actions/IA_Move'),
    'look_action': require('/Game/Input/Actions/IA_Look'),
    'mouse_look_action': require('/Game/Input/Actions/IA_MouseLook'),
    'jump_action': require('/Game/Input/Actions/IA_Jump'),
    'run_action': run,
}.items():
    cdo.set_editor_property(prop, value)
mesh = cdo.get_editor_property('mesh')
mesh.set_skeletal_mesh_asset(require('/Game/Characters/Mannequins/Meshes/SKM_Manny_Simple'))
anim = unreal.load_class(None, '/Game/Characters/Mannequins/Anims/Unarmed/ABP_Unarmed.ABP_Unarmed_C')
if not anim: raise RuntimeError('Missing unarmed AnimBP')
mesh.set_anim_instance_class(anim)
unreal.BlueprintEditorLibrary.compile_blueprint(bp)

gm = blueprint('BP_ValeGameMode', root + '/Core', unreal.ValeGameMode)
unreal.BlueprintEditorLibrary.compile_blueprint(gm)
unreal.get_default_object(gm.generated_class()).set_editor_property('default_pawn_class', bp.generated_class())
unreal.BlueprintEditorLibrary.compile_blueprint(gm)
for asset in [config, run, mapping, bp, gm]:
    if not lib.save_loaded_asset(asset, only_if_is_dirty=False):
        raise RuntimeError('Save failed: ' + str(asset))
unreal.log('VALE_CHARACTER_SETUP_COMPLETE')
