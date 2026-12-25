from pathlib import Path
import unreal as u
exec(Path(__file__).with_name('ScenePath.py').read_text().split("if __name__")[0])
root='/Game/RakshasaStreet/'
lib=u.EditorAssetLibrary
tools=u.AssetToolsHelpers.get_asset_tools()
def asset(folder,name,cls,factory):
 path=root+folder+'/'+name
 return lib.load_asset(path) if lib.does_asset_exist(path) else tools.create_asset(name,root+folder,cls,factory())
cfg=asset('Render','UHD24',u.MoviePipelinePrimaryConfig,u.MoviePipelinePrimaryConfigFactory)
out=cfg.find_or_add_setting_by_class(u.MoviePipelineOutputSetting)
out.output_resolution=u.IntPoint(3840,2160)
out.use_custom_frame_rate=True
out.output_frame_rate=u.FrameRate(24,1)
out.output_directory=u.DirectoryPath('{project_dir}/Saved/MovieRenders/{sequence_name}')
out.file_name_format='{sequence_name}.{frame_number}'
cfg.find_or_add_setting_by_class(u.MoviePipelineDeferredPassBase)
cfg.find_or_add_setting_by_class(u.MoviePipelineImageSequenceOutput_PNG)
aa=cfg.find_or_add_setting_by_class(u.MoviePipelineAntiAliasingSetting)
aa.set_editor_property('temporal_sample_count',4)
aa.set_editor_property('engine_warm_up_count',48)
lib.save_loaded_asset(cfg,False)
u.log('LQ_CONFIG UHD24')
seq=asset('Sequences','MainSequence',u.LevelSequence,u.LevelSequenceFactoryNew)
seq.set_display_rate(u.FrameRate(24,1))
seq.set_playback_start(0)
seq.set_playback_end(len(frames))
import math
path=root+'Maps/MainWorld'
ls=u.get_editor_subsystem(u.LevelEditorSubsystem)
actors=u.get_editor_subsystem(u.EditorActorSubsystem)
if lib.does_asset_exist(path):
 assert ls.load_level(path)
else:
 assert ls.new_level(path)
def single(cls):
 return next((a for a in actors.get_all_level_actors() if isinstance(a,cls)),None) or actors.spawn_actor_from_class(cls,u.Vector())
street=single(u.LQOldStreet)
actor=single(u.CineCameraActor)
actor.set_actor_label('StreetLens')
lens=actor.get_cine_camera_component()
lens.set_editor_property('filmback',u.CameraFilmbackSettings(sensor_width=36,sensor_height=20.25))
focus=lens.get_editor_property('focus_settings')
focus.set_editor_property('focus_method',u.CameraFocusMethod.DISABLE)
lens.set_editor_property('focus_settings',focus)
assert ls.save_current_level()
u.log('LQ_MAINWORLD')
for track in seq.get_tracks():
 if isinstance(track,u.MovieSceneCameraCutTrack):seq.remove_track(track)
for b in reversed(seq.get_bindings()):b.remove()
cam=seq.add_possessable(actor)
optics=seq.add_possessable(lens)
optics.set_parent(cam)
zoom=optics.add_track(u.MovieSceneFloatTrack)
zoom.set_property_name_and_path('CurrentFocalLength','CurrentFocalLength')
z=zoom.add_section()
z.set_range(0,len(frames))
focal=z.get_channels_by_type(u.MovieSceneScriptingFloatChannel)[0]
track=cam.add_track(u.MovieScene3DTransformTrack)
part=track.add_section()
part.set_range(0,len(frames))
channels=part.get_channels_by_type(u.MovieSceneScriptingDoubleChannel)
for i,(x,y,z,p,yaw,fov) in enumerate(frames):
 focal.add_key(u.FrameNumber(i),18/math.tan(math.radians(fov/2)),interpolation=u.MovieSceneKeyInterpolation.LINEAR)
 for c,val in zip(channels,[x,y,z,0,p,yaw,1,1,1]):
  c.add_key(u.FrameNumber(i),val,interpolation=u.MovieSceneKeyInterpolation.LINEAR)
cut=seq.add_track(u.MovieSceneCameraCutTrack).add_section()
cut.set_range(0,len(frames))
cut.set_camera_binding_id(seq.get_binding_id(cam))
lib.save_loaded_asset(seq,False)
u.log('LQ_SEQUENCE 1872')

