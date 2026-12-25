import unreal as u
lib=u.EditorAssetLibrary
dest='/Game/RakshasaStreet/FX/NS_Motes'
if not lib.does_asset_exist(dest):
 src=u.load_asset('/Niagara/DefaultAssets/Templates/Systems/FountainLightweight')
 assert src and u.AssetToolsHelpers.get_asset_tools().duplicate_asset('NS_Motes','/Game/RakshasaStreet/FX',src)
fx=lib.load_asset(dest)
assert isinstance(fx,u.NiagaraSystem)
u.log('LQ_MOTES '+str(fx.get_class().get_name()))
lib.save_loaded_asset(fx,False)
