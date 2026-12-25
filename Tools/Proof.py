import unreal as u
lib=u.EditorAssetLibrary
root='/Game/RakshasaStreet/Render'
name='Proof58'
cfg=lib.load_asset(root+'/UHD24')
if not lib.does_asset_exist(root+'/'+name):
 lib.duplicate_asset(root+'/UHD24',root+'/'+name)
proof=lib.load_asset(root+'/'+name)
out=proof.find_or_add_setting_by_class(u.MoviePipelineOutputSetting)
out.use_custom_playback_range=True
out.custom_start_frame=1392
out.custom_end_frame=1393
out.output_directory=u.DirectoryPath('{project_dir}/Saved/Proof58')
lib.save_loaded_asset(proof,False)
u.log('LQ_PROOF_CONFIG')
