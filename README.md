# amberUniverse · Star Paths

[简体中文](README.zh-CN.md) · [Offline simulator](simulator/AmberCube-Paths.html) · [Firmware](firmware/) · [MIT](LICENSE)

What would a memory look like on a desk? Star Paths fits twelve pixel stars and planets into a slowly rotating sky. Amber dashes trace two orbital guides. Blue dashes connect related stars.

<p align="center"><img src="simulator/AmberCube-Paths.png" width="480" alt="Simulated clear prism on a black base with twelve pixel bodies and dashed connections"></p>

**A visual companion to [amberMemory](https://github.com/sichenli129/amberMemory).** This first prototype uses fictional data. It runs offline, makes no network requests and has no live memory integration. The image above is a rendering. Physical hardware testing is pending.

## Try it in a minute

1. [Download the source ZIP](https://github.com/sichenli129/amberUniverse/archive/refs/heads/main.zip), extract it and open `simulator/AmberCube-Paths.html` in a browser.
2. Pause the sky. Toggle **Orbits** and **Links** separately to see how the same twelve points form different patterns.
3. Drag the prism to change your viewing angle. Compare **Prism** and **Raw TFT**, then replay a star birth.

The prism preview approximates reflection from a single screen. Black pixels may still show backlight on a real TFT.

## Inside the Cube

[AmberCube](firmware/main/cube.c) owns the screen, serial input and app lifecycle. [AmberUniverse](firmware/main/universe.c) is one built-in app. It draws into a shared RGB565 framebuffer through the [CubeApp interface](firmware/main/app.h). Adding another app currently requires rebuilding the host.

## Build the prototype

Use an ESP-IDF 5.5.4 shell in a fresh checkout. The generated sprites are already included.

```sh
cd firmware
idf.py set-target esp32s3
idf.py build
```

If you change the simulator catalog or sprite artwork, run `node assets.cjs` from `firmware/` before rebuilding. The generator reads the local simulator source. Use a trusted checkout.

**Hardware assumptions** — ESP32-S3 N16R8, 240 × 240 ST7789 over SPI, RGB, inversion enabled, zero offsets. SCLK 12, MOSI 11, RESET 10, DC 9, CS 8. Confirm the panel, pins and prism orientation on your kit. The ESP-IDF Clang build produced an image that passed esptool validation. The board has not been flashed or tested.

**Before flashing**, back up and verify the original firmware. This project builds a complete host image. Flashing it can replace the factory software.

UART0 at 115200 baud accepts `1` to launch, `0` to exit, `p` to pause, `o` for orbits, `l` for links and `b` for star birth.
