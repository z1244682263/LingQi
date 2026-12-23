"""Rebuild and run the exact portable rules included by the UE runtime."""
import argparse
import configparser
import hashlib
import json
import os
from pathlib import Path
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
BUILD = ROOT / "Saved" / "Checks"
MODULE = ROOT / "Source" / "ProjectLingQi"
BRIEF_HASH = "d42e9d9205eb279088907990a50f118f33ff88df4e84a2c8f74e89ee350ea7f2"


def read_config(name):
    doc = configparser.ConfigParser(strict=False, interpolation=None)
    with (ROOT / "Config" / ("Default" + name + ".ini")).open(encoding="utf-8-sig") as stream:
        doc.read_file(stream)
    return doc


def check(ok, message):
    if not ok:
        raise ValueError(message)
    print("PASS", message)


def validate():
    brief = (ROOT / "PROJECT_BRIEF.md").read_bytes()
    check(hashlib.sha256(brief).hexdigest() == BRIEF_HASH, "original project brief SHA-256")
    project = json.loads((ROOT / "ProjectLingQi.uproject").read_text(encoding="utf-8"))
    check(project["EngineAssociation"] == "5.7" and project["Modules"][0]["Name"] == MODULE.name,
          "engine and module association")
    check(any(x["Name"] == "EnhancedInput" and x["Enabled"] for x in project["Plugins"]),
          "Enhanced Input plugin")
    for target in ("ProjectLingQi", "ProjectLingQiEditor"):
        file = ROOT / "Source" / (target + ".Target.cs")
        check("class " + target + "Target" in file.read_text(encoding="utf-8"), target + " rules")
    engine, game, inputs = map(read_config, ("Engine", "Game", "Input"))
    maps = engine["/Script/EngineSettings.GameMapsSettings"]
    check(maps["EditorStartupMap"] == maps["GameDefaultMap"] == "/Engine/Maps/Entry"
          and maps["GameDefaultMap"] in game["/Script/UnrealEd.ProjectPackagingSettings"]["+MapsToCook"],
          "editor, game and cook map agree")
    check(maps["GlobalDefaultGameMode"] == "/Script/ProjectLingQi.LQGameMode", "game mode")
    settings = inputs["/Script/Engine.InputSettings"]
    check(settings["DefaultPlayerInputClass"].endswith(".EnhancedPlayerInput")
          and settings["DefaultInputComponentClass"].endswith(".EnhancedInputComponent"),
          "enhanced player and component")
    controls = inputs["/Script/ProjectLingQi.LQPlayerController"]
    keys = [value.strip().lower() for key, value in controls.items() if key.endswith("key")]
    expected = "Forward Back Left Right Run Jump Dodge Light Heavy Lock Previous Next Guard Interact Duel Ranged Armored".split()
    check(len(set(keys)) == len(keys) and all(keys) and all(k+"Key" in controls for k in expected),
          "distinct movement and combat keys")
    for header in sorted(MODULE.rglob("*.h")):
        lines = header.read_text(encoding="utf-8").splitlines()
        if any("UCLASS(" in line for line in lines):
            includes = [line for line in lines if line.startswith("#include ")]
            check(includes[-1] == '#include "' + header.stem + '.generated.h"', header.name + " UHT include order")
    values = game["/Script/ProjectLingQi.LQHero"]
    gravity = -engine["/Script/Engine.PhysicsSettings"].getfloat("DefaultGravityZ") * values.getfloat("GravityFactor")
    check(0 < values.getfloat("WalkSpeed") < values.getfloat("RunSpeed")
          and 0 < values.getfloat("WalkingFov") <= values.getfloat("RunningFov") < 145
          and values.getfloat("JumpSpeed") > 0 and gravity > 0 and values.getfloat("DodgeDistance") > 0
          and 0 < values.getfloat("DodgeTime") < 1 and values.getfloat("DodgeRecovery") > 0,
          "movement configuration ranges")
    return [values["JumpSpeed"], str(gravity), values["RunSpeed"], values["DodgeTime"],
            values["DodgeRecovery"], values["DodgeDistance"]]


def vcvars():
    installer = Path(os.environ.get("ProgramFiles(x86)", "C:/Program Files (x86)"))
    query = installer / "Microsoft Visual Studio" / "Installer" / "vswhere.exe"
    if query.is_file():
        result = subprocess.check_output([str(query), "-latest", "-products", "*", "-version", "[17.0,18.0)",
                                          "-requires", "Microsoft.VisualStudio.Component.VC.Tools.x86.x64",
                                          "-property", "installationPath", "-utf8"], encoding="utf-8-sig").strip()
        if result:
            return Path(result) / "VC/Auxiliary/Build/vcvars64.bat"
    return Path("E:/VS2022/Community/VC/Auxiliary/Build/vcvars64.bat")


def run(command, env=None):
    print(">", subprocess.list2cmdline(list(map(str, command))), flush=True)
    subprocess.run(command, check=True, cwd=BUILD, env=env)


def compile_check(which, args):
    BUILD.mkdir(parents=True, exist_ok=True)
    output = BUILD / ("Traversal-" + which + ".exe")
    source = ROOT / "Tests" / "TraversalChecks.cpp"
    if which == "msvc":
        setup = vcvars()
        if not setup.is_file():
            raise FileNotFoundError(setup)
        # Use a fixed relative invocation from Saved/Checks, including when the project has spaces.
        env = os.environ.copy()
        env["LQ_VCVARS"] = str(setup)
        env["VSCMD_SKIP_SENDTELEMETRY"] = "1"
        command = (r'call "%LQ_VCVARS%" && cl.exe /nologo /std:c++20 /W4 /WX /EHsc /utf-8 '
                   r'/I"..\..\Source\ProjectLingQi" "..\..\Tests\TraversalChecks.cpp" /Fe:Traversal-msvc.exe')
        (BUILD / "compile.cmd").write_text("@echo off\n" + command + "\n", encoding="ascii")
        run([os.environ["COMSPEC"], "/d", "/c", "compile.cmd"], env=env)
    else:
        run(["g++", "-std=c++11", "-Wall", "-Wextra", "-pedantic", "-Werror", "-I" + str(MODULE),
             str(source), "-o", str(output)])
    run([str(output), *args])


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--compiler", choices=["auto", "msvc", "gcc", "both"], default="auto")
    opt = parser.parse_args()
    try:
        params = validate()
        choice = opt.compiler
        if choice == "auto":
            choice = "msvc" if vcvars().is_file() else "gcc"
        for name in (["msvc", "gcc"] if choice == "both" else [choice]):
            compile_check(name, params)
        print("OK: portable checks only. UE build and game smoke test are separate.")
    except (ValueError, KeyError, OSError, subprocess.CalledProcessError, configparser.Error) as error:
        print("FAILED:", error, file=sys.stderr)
        sys.exit(1)
