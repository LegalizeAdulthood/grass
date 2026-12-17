# GKS PNG monitor

Run `d.mon start=gks-png` to select the PNG monitor. Set `GRASS_PNGFILE`
to choose an output file. The default is `map.png`. Set `GRASS_WIDTH`
and `GRASS_HEIGHT` to set the picture size.

A command flush updates the in-memory picture. A full-screen clear
writes the previous picture and starts a new one with the selected erase
color. Stopping the monitor writes the final picture if it contains drawing
or if no pictures have been written yet. Additional pictures use a
numbered suffix
before the extension, starting with `-2`. GRASS publishes each PNG
after GKS closes the image.

The PNG workstation has 256 color indices. Within a picture, GRASS
keeps each assigned color stable so later drawing cannot recolor
earlier layers. When the picture uses every index, further RGB values
use the closest color already assigned to that picture.
