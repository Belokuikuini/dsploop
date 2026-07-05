# Dsploop : A quick utility for making gamecube DSPADPCM files loop

## Usage

Dsploop is a quickly put together utility for modding custom tracks into 
gamecube games. It is mainly intended for Metroid Prime, but any game 
using the same format should also work

`dsploop [music_track.dsp]`

> Note : RSO3, which is used by Metroid Prime 2 : Echoes is not *yet* 
> supported

> WARNING : For now, the file header contents get overwritten, so make 
> sure to backup your file before modifying it

To convert a track to dsp, use the [audacity fork](https://github.com/jackoalan/audacity/releases) for that purpose, or for advanced users, 
directly use the [encoder](https://github.com/jackoalan/gc-dspadpcm-encode/blob/master/) (if you can build it, I've not yet tested it)

One of the main drawbacks of the audacity fork is that you cannot modify 
loop data, as such, if you wanted to mod a track in, you had to match 
the exact length and mix it to fit looping points.

This is where dsploop comes in : it modifies the header data so that the 
track loops from start to finish, effectively getting rid of the loop 
points restriction 

Then, to have your track play in-game, simply drag and drop it into the 
Audio folder of your decompressed ISO, using the same name as the track 
you intend to replace.

### Windows

Since I haven't used `unistd.h` so far, this _should_ work on Windows, 
but I can't test this right now. Worst case scenario, [wsl](https://learn.microsoft.com/en-us/windows/wsl/install) should do the trick to get this
working, if you can compile it on windows to begin with.

## Compiling

This repo comes with a Makefile, so `make` should produce the binary.
`make clean` will remove it and all object files. The compilation 
process uses gcc as its main compiler, but the code should behave the 
same regardless of your compiler.