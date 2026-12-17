# GKS monitors

## PNG

Run `d.mon start=PNG` to use the GKS PNG monitor. The
`gks-png` entry selects the same workstation. Set `GRASS_PNGFILE`
for the output path (default `map.png`), `GRASS_WIDTH` and
`GRASS_HEIGHT` for the canvas size, and `GRASS_BACKGROUNDCOLOR`
for an initial hexadecimal RGB background (default white).

GKS flushes drawing into memory as clients draw. A full-screen clear
writes the preceding picture and starts another with the selected
erase color. Stopping the monitor writes its final picture when it has
drawing or when no earlier picture was written. GRASS publishes
complete files and uses a numbered suffix for later pictures, starting
with `-2`.

The GKS workstation uses 256 source colors and writes opaque RGB PNG
images. Each color index stays stable within a picture. After all indices
are assigned, new RGB values use the closest assigned color.

Select `legacy-png` in a socket build with
`GRASS_BUILD_PNG_DRIVER` enabled to retain `GRASS_TRUECOLOR`,
`GRASS_TRANSPARENT`, or `GRASS_PNG_AUTO_WRITE` behavior.

## Win32 GDI

Run `d.mon start=gks-win32` when the GKS package includes the Win32 GDI
workstation. The monitor keeps its drawing across client connections.
Resizing the window scales the logical canvas with its aspect ratio.
Closing the window stops the monitor.

The GKS GDI backend has a black background and a monochrome palette.
GRASS maps each RGB value to the nearest available color.


## X11

Run `d.mon start=gks-x11` when the GKS package includes X11 and
a display is available. The window redraws the logical canvas on expose
and resize, keeps drawing across client connections, and stops on close.
The X11 workstation uses the same monochrome palette as Win32 GDI.
