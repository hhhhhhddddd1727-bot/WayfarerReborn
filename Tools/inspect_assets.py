import unreal, json, os

registry = unreal.AssetRegistryHelpers.get_asset_registry()
registry.search_all_assets(True)
report = []
for path in ['/Game/ThirdPerson', '/Game/Characters', '/Game/Input']:
    for asset in registry.get_assets_by_path(path, recursive=True):
        report.append({'path': str(asset.package_name), 'class': str(asset.asset_class_path.asset_name)})
bp = unreal.load_object(None, '/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter.BP_ThirdPersonCharacter_C')
if bp:
    cdo = unreal.get_default_object(bp)
    unreal.log('VALE_TEMPLATE_CDO ' + str(cdo))
    for name in ['mesh', 'character_movement', 'camera_boom']:
        try: unreal.log('VALE_TEMPLATE_PROPERTY ' + name + ' ' + str(cdo.get_editor_property(name)))
        except Exception as e: unreal.log(str(e))
out = os.path.join(unreal.Paths.project_dir(), 'Evidence', 'installed-assets.json')
with open(out, 'w') as f: json.dump(report, f, indent=2)
unreal.log('VALE_ASSET_INSPECTION_COMPLETE ' + str(len(report)))
