"""Import first-level effects once from AudioSource with the UE Python editor plug-in."""
from pathlib import Path
import unreal as ue

folder = "/Game/LingQi/Audio"
source = Path(ue.Paths.convert_relative_path_to_full(ue.Paths.project_dir())) / "AudioSource"
library = ue.EditorAssetLibrary
for name in ("Conjure", "Slash", "Cleave", "Rupture", "Clash", "Hiss", "Boot", "Wind", "Seal"):
    path = folder + "/" + name
    if not library.does_asset_exist(path):
        task = ue.AssetImportTask()
        task.set_editor_property("filename", str(source / (name + ".wav")))
        task.set_editor_property("destination_path", folder)
        task.set_editor_property("automated", True)
        task.set_editor_property("save", True)
        ue.AssetToolsHelpers.get_asset_tools().import_asset_tasks([task])
    assert isinstance(library.load_asset(path), ue.SoundWave), name
    if name=="Wind":
        sound=library.load_asset(path)
        sound.set_editor_property("looping", True)
        assert library.save_loaded_asset(sound,only_if_is_dirty=False)
    ue.log("LQ_AUDIO imported " + name)
