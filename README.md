# Toy SDF Renderer

This is a simple CLI graphics renderer written in C++ that uses pixel shader to render some SDFs.
This was created out of personal curiosity with minimal planning. Expect some problems in runtime,
design, or implementation.

## Previews

### Warped Box

![Warped Box](previews/Warped%20Box.png)

### Icosahedron

![Icosahedron](previews/Icosahedron.png)

### Blocky World

![Blocks](previews/Blocks.png)

## Building

Make sure to install `make` and `ncurses` library before building.
To build and run it, simply run this command:
```sh
make && ./render
```
