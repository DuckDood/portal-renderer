# Build engine style renderer
## Build engine style software renderer written in C and SDL3.

![screenshot](screenshot.png)

## Try it out
You can find a web build [here](https://duckdood.github.io/terra/doom/).

## Building locally (tested on GNU/Linux with GCC)
You will need SDL3 headers.
```
git clone https://github.com/DuckDood/portal-renderer.git
cd portal-renderer
make
```
This will put a binary in the build directory.

## Credits
[This video by jdh](https://www.youtube.com/watch?v=fSjc8vLMg8c) for inspiration on this project and the explanation of the logic for the renderer, and [this blog post](https://lodev.org/cgtutor/raycasting2.html) for the logic for finding the depth of ceilings and floors.

## AI use
AI was not able to read any of my code, and the only use would be the AI overview on Google searches.

## Technical info
This uses a similar technique to the build engine for Duke Nukem 3D, which uses a portal style renderer. This means that the world is broken up into convex "sectors", that have special walls called "portals" connecting them. The process for rendering them is as follows: find the sector the player is in (pretty easy if they're all convex), render all the walls in that sector (you don't need a depth buffer because the sector is convex), find which walls are portals, and render whatever sector that portal connects to through that wall. It's pretty simple to understand, but more challenging to implement than you might think when the sectors might have different floor and ceiling heights and rendering the floors and ceilings themselves.
