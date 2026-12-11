"""Configures Epic's installed test arena for native locomotion QA, not Ashen Vale."""
import unreal
levels = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
if not levels.load_level('/Game/ThirdPerson/Lvl_ThirdPerson'):
    raise RuntimeError('Could not load installed Epic test map')
world = unreal.get_editor_subsystem(unreal.UnrealEditorSubsystem).get_editor_world()
gm = unreal.load_class(None, '/Game/Wayfarer/Core/BP_ValeGameMode.BP_ValeGameMode_C')
if not gm: raise RuntimeError('Native character GameMode missing')
world.get_world_settings().set_editor_property('default_game_mode', gm)
if not levels.save_current_level(): raise RuntimeError('Could not save validation map')
unreal.log('VALE_VALIDATION_MAP_READY - EPIC TEMPLATE, NOT ASHEN VALE')
