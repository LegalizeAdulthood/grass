import argparse
from contextlib import contextmanager
import os
from pathlib import Path
import struct
import subprocess
import sys
import tempfile
import time
import zlib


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


def wait_until(condition, description, timeout=8):
    deadline = time.monotonic() + timeout
    while time.monotonic() < deadline:
        value = condition()
        if value:
            return value
        time.sleep(0.05)
    raise RuntimeError(f"Timed out waiting for {description}")


@contextmanager
def monitor(prefix, name, width, height, **settings):
    env = dict(os.environ, GRASS_WIDTH=str(width), GRASS_HEIGHT=str(height),
               GRASS_BACKGROUNDCOLOR="black", **settings)
    d_mon = executable(prefix, "etc/bin/cmd", "d.mon")

    def command(name, *args, data=None):
        return run([executable(prefix, "etc/bin/cmd", name), *args],
                   env=env, data=data)

    def stopped():
        return any(name in line.split() and "not running" in line
                   for line in command("d.mon", "-L").splitlines())

    with Path("monitor.log").open("w", encoding="utf-8") as log:
        try:
            # The monitor outlives its launcher, so it cannot inherit a pipe
            # that the launcher client waits to drain.
            subprocess.run([d_mon, "-s", f"start={name}"], env=env, text=True,
                           stdout=log, stderr=log, check=True, timeout=20)
            try:
                command("d.mon", f"select={name}")
                yield command
            finally:
                if not stopped():
                    command("d.mon", f"stop={name}")
                wait_until(stopped, f"{name} to stop")
        except Exception:
            print(Path("monitor.log").read_text(encoding="utf-8", errors="replace"),
                  file=sys.stderr)
            raise


def png_pixels(path, expected_size):
    raw = path.read_bytes()
    if raw[:8] != b"\x89PNG\r\n\x1a\n":
        raise RuntimeError("Missing PNG signature")
    chunks = {}
    offset = 8
    while offset + 12 <= len(raw):
        length, tag = struct.unpack_from(">I4s", raw, offset)
        chunks.setdefault(tag, []).append(raw[offset + 8:offset + 8 + length])
        offset += length + 12
    if b"IEND" not in chunks or offset != len(raw):
        raise RuntimeError("Incomplete PNG")
    width, height, depth, color, compression, filtering, interlace = struct.unpack(
        ">IIBBBBB", chunks[b"IHDR"][0])
    if ((width, height) != expected_size or depth != 8 or color not in (2, 6)
            or any((compression, filtering, interlace))):
        raise RuntimeError(f"Unexpected PNG format: {width}x{height}, {depth}, {color}")

    samples = zlib.decompress(b"".join(chunks[b"IDAT"]))
    channels = 3 if color == 2 else 4
    stride = channels * width
    if len(samples) != height * (stride + 1):
        raise RuntimeError("Unexpected PNG scanline size")
    rows = []
    previous = bytes(stride)
    for scanline in range(height):
        start = scanline * (stride + 1)
        kind = samples[start]
        row = bytearray(samples[start + 1:start + 1 + stride])
        for col in range(stride):
            left = row[col - channels] if col >= channels else 0
            up = previous[col]
            diagonal = previous[col - channels] if col >= channels else 0
            if kind == 4:
                estimate = left + up - diagonal
                predictor = min((left, up, diagonal), key=lambda value: abs(value - estimate))
            else:
                predictor = (0, left, up, (left + up) // 2)[kind]
            row[col] = (row[col] + predictor) & 255
        rows.append(row)
        previous = row

    def pixel(x, y):
        return tuple(rows[y][x * channels:x * channels + 3])

    return pixel


def headless(prefix):
    commands = "etc/bin/cmd"
    gisrc = Path(os.environ["GISRC"]).read_text(encoding="ascii")
    gisdbase = next(line.split(":", 1)[1].strip() for line in gisrc.splitlines()
                    if line.startswith("GISDBASE:"))
    vectors = Path(gisdbase) / "check" / "smoke" / "dig_ascii"
    vectors.mkdir(exist_ok=True)
    (vectors / "line_fixture").write_text(
        "ORGANIZATION: GRASS\nDIGIT DATE:   January 1 1990\nDIGIT NAME:   fixture\n"
        "MAP NAME:     line_fixture\nMAP DATE:     1990\nMAP SCALE:    10000\n"
        "OTHER INFO:   fixture\nZONE:         0\n"
        "WEST EDGE:    0\nEAST EDGE:    3\nSOUTH EDGE:   0\nNORTH EDGE:   2\n"
        "MAP THRESH:   0\nVERTI:\nL 2\n 0.5 0.25\n 0.5 2.75\n",
        encoding="ascii")
    run([executable(prefix, commands, "v.in.ascii"), "-s",
         "input=line_fixture", "output=line_fixture"])
    run([executable(prefix, commands, "r.colors"), "map=fixture", "color=grey"])

    output = Path("layered scene.png").resolve()
    with monitor(prefix, "gks-png", 120, 80, GRASS_PNGFILE=str(output)) as cmd:
        cmd("d.rast", "map=fixture")
        cmd("d.vect", "map=line_fixture", "color=red")
        cmd("d.text", "at=10,92", "size=18", "color=blue", data="GRASS\n")

    wait_until(lambda: output.is_file() and b"IEND" in output.read_bytes()[-12:],
               "a complete monitor PNG")
    pixel = png_pixels(output, (120, 80))
    left, right = pixel(15, 68), pixel(100, 68)
    if left[0] != left[1] or left[1] != left[2] or right != (255, 255, 255) or left == right:
        raise RuntimeError(f"Raster samples did not show the expected grey ramp: {left}, {right}")
    if not any(pixel(60, row) == (255, 0, 0) for row in range(58, 63)):
        raise RuntimeError("The vector line did not cross the center of the raster")
    if not any(b > 200 and r < 50 and g < 50
               for r, g, b in (pixel(x, y) for x in range(12, 80) for y in range(5, 26))):
        raise RuntimeError("The text did not render in the expected part of the image")


def x11_desktop(prefix):
    from desktop import X11

    with X11() as desktop:
        with monitor(prefix, "gks-x11", 150, 100) as cmd:
            window = wait_until(desktop.window, "the GKS X11 window")
            cmd("d.graph", data="color white\nmove 10 50\ndraw 90 50\n")
            wait_until(lambda: desktop.white_at(window, 75, 50),
                       "the first X11 client drawing")
            desktop.resize(window, 300, 200)
            wait_until(lambda: desktop.white_at(window, 150, 100),
                       "the X11 drawing to repaint after resize")
        wait_until(lambda: not desktop.window(), "the X11 window to close")


def win32_desktop(prefix):
    from desktop import Win32

    desktop = Win32()
    with monitor(prefix, "gks-win32", 150, 100) as cmd:
        window = wait_until(desktop.window, "the GKS Win32 window")
        cmd("d.graph", data="color white\nmove 10 50\ndraw 90 50\n")
        wait_until(lambda: desktop.white_at(window, 75, 50),
                   "the first Win32 client drawing")
        cmd("d.mon", "-r")
        cmd("d.mon", "select=gks-win32")
        cmd("d.graph", data="color white\nmove 10 30\ndraw 90 30\n")
        wait_until(lambda: desktop.white_at(window, 75, 70),
                   "the reconnected Win32 client drawing")
        if not desktop.white_at(window, 75, 50):
            raise RuntimeError("The Win32 workstation lost its first drawing")
        desktop.close(window)
        wait_until(lambda: not desktop.window(), "the Win32 window to close")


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
        env = dict(os.environ, PYTHONDONTWRITEBYTECODE="1")
        for name in ("GISBASE", "GISDBASE", "GISRC", "GIS_LOCK", "LOCATION_NAME",
                     "MAPSET", "MONITOR_OVERRIDE", "GRASS_GKS_WORKSTATION"):
            env.pop(name, None)
        if os.name == "nt":
            windows = Path(env["SYSTEMROOT"])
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
    parser.add_argument("mode", choices=("cli", "headless", "x11", "win32"))
    parser.add_argument("--in-session", action="store_true", help=argparse.SUPPRESS)
    args = parser.parse_args()
    prefix = args.prefix.resolve()
    if args.in_session:
        if Path(os.environ["GISBASE"]).resolve() != prefix:
            raise RuntimeError("GRASS session did not use the requested install prefix")
        cli(prefix)
        if args.mode == "headless":
            headless(prefix)
        elif args.mode == "x11":
            x11_desktop(prefix)
        elif args.mode == "win32":
            win32_desktop(prefix)
    else:
        session(prefix, args.mode)
        print(f"Installed GRASS {args.mode} smoke passed")


if __name__ == "__main__":
    main()
