# UltraHRUSH — Nintendo Switch port

Nintendo Switch NRO prototype and build setup.

## Build

Requires devkitPro/libnx plus `switch-sdl2`, `switch-sdl2_image`, and `switch-sdl2_mixer`.

```sh
make -f Makefile.switch
```

GitHub Actions builds `UltraHRUSH.nro` and publishes it as a workflow artifact.

## Status

This is an early prototype containing the boot/menu/tutorial flow. Full 3D rendering, model animation, combat, and level gameplay are not yet implemented. Runtime assets must be placed under `romfs/assets/`.