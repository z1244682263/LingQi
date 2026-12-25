import unreal as u
root='/Game/RakshasaStreet/Render/'
lib=u.EditorAssetLibrary
name=root+'DailyUHD'
if not lib.does_asset_exist(name):lib.duplicate_asset(root+'UHD24',name)
cfg=lib.load_asset(name)
for s in cfg.get_all_settings():
 if isinstance(s,u.MoviePipelineImageSequenceOutput_PNG):cfg.remove_setting(s)
cfg.find_or_add_setting_by_class(u.MoviePipelineImageSequenceOutput_JPG)
cfg.find_or_add_setting_by_class(u.MoviePipelineAntiAliasingSetting).set_editor_property('temporal_sample_count',1)
out=cfg.find_or_add_setting_by_class(u.MoviePipelineOutputSetting)
out.output_directory=u.DirectoryPath('{project_dir}/Saved/UHD')
lib.save_loaded_asset(cfg,False)
u.log('LQ_UHD_READY')
