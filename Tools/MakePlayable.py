"""Create and verify a standalone LingQi ZIP from one UAT archive."""
from pathlib import Path
import argparse
import configparser
import re
from zipfile import ZipFile, ZIP_DEFLATED

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("batch")
args = parser.parse_args()
if not re.fullmatch(r"\d{8}-\d{6}-\d{3}",args.batch):
    parser.error("Expected UAT run timestamp")
root = Path(__file__).resolve().parents[1]
game = root/"Packaging"/args.batch/"Windows"
config = configparser.ConfigParser(strict=False,interpolation=None)
config.read(root/"Config"/"DefaultGame.ini",encoding="utf-8")
version = config["/Script/EngineSettings.GeneralProjectSettings"]["ProjectVersion"]
destination = root.parent/f"LingQi-{version}-Win64.zip"
for item in ["ProjectLingQi.exe","Engine","ProjectLingQi/Binaries/Win64/ProjectLingQi.exe","ProjectLingQi/Content/Paks"]:
    if not (game/item).exists():
        raise SystemExit(f"Cannot find archive member {item}")
if destination.exists():
    raise SystemExit(f"Existing ZIP retained at {destination}")
for name,options in [("PlayWindowed",""),("Training"," -LingQiTraining")]:
    command = '@echo off\nsetlocal\nstart "" /D "%~dp0." "%~dp0ProjectLingQi.exe" -windowed -ResX=1280 -ResY=720'+options+'\nexit /b 0\n'
    (game/(name+".cmd")).write_text(command,encoding="ascii",newline="\r\n")
guide = (root/"Docs"/"PlayGuide.md").read_text(encoding="utf-8")
assert version in guide
(game/"试玩说明.txt").write_text(guide,encoding="utf-8-sig",newline="\r\n")
with ZipFile(destination,"x",compression=ZIP_DEFLATED,compresslevel=4) as archive:
    for path in sorted(game.rglob("*")):
        rel = path.relative_to(game)
        if not path.is_file() or "Saved" in rel.parts or path.suffix.lower() in (".log",".pdb",".tmp"):
            continue
        if rel.parts[0] in {"Engine","ProjectLingQi","PlayWindowed.cmd","Training.cmd","ProjectLingQi.exe","试玩说明.txt"}:
            archive.write(path,rel)
with ZipFile(destination) as archive:
    failed = archive.testzip()
    if failed:
        raise SystemExit(f"CRC failure {failed}")
    print("ZIP verified",len(archive.namelist()),"files",destination.stat().st_size,"bytes",destination)
