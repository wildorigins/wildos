#!/usr/bin/env python3
"""wildos-proton run starts a program the way Steam would: in the runtime
container when Steam has it, and without it when Steam doesn't."""
import json, os, pathlib, subprocess, sys, tempfile

TOOL = pathlib.Path(__file__).resolve().parent.parent / "data" / "wildos-proton"
SHOW = '#!/usr/bin/env python3\nimport json,os,sys\nprint(json.dumps([sys.argv, os.getcwd(), {k: v for k, v in os.environ.items() if k.startswith("STEAM_COMPAT")}]))\n'


def program(path, text=SHOW):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(text)
    path.chmod(0o755)


def run(home, *args):
    env = {"HOME": str(home), "PATH": os.environ["PATH"]}
    return subprocess.run([sys.executable, str(TOOL), "run", *map(str, args)], env=env, capture_output=True, text=True)


with tempfile.TemporaryDirectory() as folder:
    home = pathlib.Path(folder).resolve()
    steam = home / ".local/share/Steam"
    (steam / "steamapps").mkdir(parents=True)
    (home / ".steam").mkdir()
    (home / ".steam/root").symlink_to(steam)
    (home / ".steam/steam").symlink_to(steam)
    game = home / "My Games" / "game.exe"
    game.parent.mkdir()
    game.write_bytes(b"MZ")
    data = home / "data"

    assert run(home, data, game).returncode == 3, "no Proton"

    tool = steam / "compatibilitytools.d/wildos-proton"
    program(tool / "ge/proton")
    program(tool / "wildos-run")
    (tool / "toolmanifest.vdf").write_text('"manifest"\n{\n "require_tool_appid" "4183110"\n}\n')
    assert run(home, data, home / "gone.exe").returncode == 4, "no game"

    argv, where, env = json.loads(run(home, data, game, "-windowed").stdout)
    assert argv == [str(tool / "wildos-run"), "waitforexitandrun", str(game), "-windowed"], argv
    assert where == str(game.parent) and env["STEAM_COMPAT_DATA_PATH"] == str(data), (where, env)

    library = home / "drive"
    runtime = library / "steamapps/common/SteamLinuxRuntime_4"
    program(runtime / "_v2-entry-point")
    (library / "steamapps/appmanifest_4183110.acf").write_text('"AppState"\n{\n "installdir" "SteamLinuxRuntime_4"\n}\n')
    (steam / "steamapps/libraryfolders.vdf").write_text('"libraryfolders"\n{\n "1"\n {\n  "path" "%s"\n }\n}\n' % library)
    argv, where, env = json.loads(run(home, data, game).stdout)
    assert argv[:4] == [str(runtime / "_v2-entry-point"), "--verb=waitforexitandrun", "--", str(tool / "wildos-run")], argv
    assert env["STEAM_COMPAT_MOUNTS"] == "%s:%s" % (game.parent, data), env
print("run_test: ok")
