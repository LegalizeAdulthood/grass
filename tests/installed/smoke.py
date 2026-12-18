import argparse
import os
from pathlib import Path
import subprocess
import sys
import tempfile


def executable(prefix, directory, name):
    return prefix / directory / (name + (".exe" if os.name == "nt" else ""))


def run(args, *, cwd=None, env=None, data=None, timeout=20):
    result = subprocess.run(args, cwd=cwd, env=env, input=data, text=True,
                            capture_output=True, timeout=timeout)
    if result.returncode:
        raise RuntimeError(
            f"{args} exited with {result.returncode}\n"
            f"{result.stdout}\n{result.stderr}"
        )
    return result.stdout


def cli(prefix):
    cmd = "etc/bin/cmd"
    mapset = run([executable(prefix, cmd, "g.gisenv"), "get=MAPSET"]).strip()
    if mapset != "smoke":
        raise RuntimeError(f"Unexpected mapset: {mapset!r}")

    raster = ("north: 2\nsouth: 0\neast: 3\nwest: 0\nrows: 2\ncols: 3\n"
              "11 * -13\n21 22 23\n")
    Path("input raster.asc").write_text(raster, encoding="ascii")
    run([executable(prefix, cmd, "r.in.ascii"), "-i",
         "input=input raster.asc", "output=fixture"])
    actual = run([executable(prefix, cmd, "r.out.ascii"), "input=fixture"])
    if actual.split() != raster.split():
        raise RuntimeError(f"Unexpected raster round trip:\n{actual}")


def session(prefix, mode):
    with tempfile.TemporaryDirectory(prefix="installed GRASS smoke ") as scratch:
        root = Path(scratch)
        location = root / "database with spaces" / "check"
        permanent = location / "PERMANENT"
        permanent.mkdir(parents=True)
        region = ("proj: 0\nzone: 0\nnorth: 2\nsouth: 0\neast: 3\nwest: 0\n"
                  "rows: 2\ncols: 3\ne-w resol: 1\nn-s resol: 1\n")
        (permanent / "DEFAULT_WIND").write_text(region, encoding="ascii")
        mapset = location / "smoke"
        env = dict(os.environ)
        for name in ("GISBASE", "GISDBASE", "GISRC", "GIS_LOCK", "LOCATION_NAME",
                     "MAPSET", "MONITOR_OVERRIDE", "GRASS_GKS_WORKSTATION"):
            env.pop(name, None)
        if os.name == "nt":
            windows = Path(env["SystemRoot"])
            env["PATH"] = os.pathsep.join(map(str, (windows / "System32", windows)))
        else:
            env["PATH"] = os.defpath
        launcher = executable(prefix, "bin", "grass5")
        run([launcher, "-text", mapset, "--exec", sys.executable,
             Path(__file__).resolve(), prefix, mode, "--in-session"],
            cwd=root, env=env, timeout=90)
        if not (mapset / "WIND").is_file() or (mapset / ".gislock").exists():
            raise RuntimeError("Installed launcher did not initialize and release the mapset")


def main():
    parser = argparse.ArgumentParser(description="Exercise an installed GRASS prefix.")
    parser.add_argument("prefix", type=Path)
    parser.add_argument("mode", choices=("cli",))
    parser.add_argument("--in-session", action="store_true", help=argparse.SUPPRESS)
    args = parser.parse_args()
    prefix = args.prefix.resolve()
    if args.in_session:
        if Path(os.environ["GISBASE"]).resolve() != prefix:
            raise RuntimeError("GRASS session did not use the requested install prefix")
        cli(prefix)
    else:
        session(prefix, args.mode)
        print(f"Installed GRASS {args.mode} smoke passed")


if __name__ == "__main__":
    main()
