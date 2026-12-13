# ESP32-Bonsai

Watch a bonsai grow from a two-leaf shoot into a flowering tree on the M5StickC Plus. A round window frames the mountains behind the tree.

<p align="center"><img src="docs/images/demo.gif" width="432" alt="A bonsai grows in a teal pot and changes with the seasons"></p>

![ESP32](https://img.shields.io/badge/platform-ESP32-blue)
![M5StickC Plus](https://img.shields.io/badge/device-M5StickC%20Plus-orange)
![Arduino](https://img.shields.io/badge/framework-Arduino-00979D)
![License](https://img.shields.io/badge/license-Apache--2.0-blue)

## Controls

| Gesture | Action |
|---|---|
| Tap A | Pause or resume growth and leaf movement |
| Hold A | Replant and return to spring |
| Tap B | Cycle through spring blossom, summer green, autumn foliage and winter snow |

The tree grows over **90 seconds on the device** and remains mature until replanted. The GIF shows growth at ten times the normal speed. Seasons are selected manually on the device.

| Seedling | Growing | Mature |
|---|---|---|
| ![Shoot](docs/images/start.png) | ![Branches](docs/images/action.png) | ![Crown](docs/images/late.png) |

## Drawing the tree

The trunk grows in four sections along quadratic curves. Nine side branches extend at different ages, then sprout smaller twigs. The roots spread over the moss while the trunk thickens. Each cluster of leaves uses a fixed seed so its shape stays consistent as it grows.

Adjust GrowthMs in [Config.h](Bonsai/Config.h) to change the duration. For example, 600000 gives a ten-minute growth cycle.

All graphics are drawn in C++ on a 240 × 135 RGB565 canvas of 64,800 bytes. Two eight-row DMA strips transfer the image. The default 50 ms frame interval caps refresh at 20 FPS.

## Hardware and setup

| Board | Landscape output |
|---|---|
| M5StickC Plus | Native 240 × 135 |
| M5Stack Core2 | 320 × 180 centred on 320 × 240 |

1. Install the M5Stack board package in Arduino IDE and select your board.
2. Install [M5Unified](https://github.com/m5stack/M5Unified) and [M5GFX](https://github.com/m5stack/M5GFX), both version 0.3.1.
3. Open [Bonsai.ino](Bonsai/Bonsai.ino), select the serial port and upload.
4. Open the serial monitor at 115200 baud for memory usage and frame timing.

To compile with local library copies, start in a fresh checkout with Git, Arduino CLI and m5stack:esp32 2.0.8 installed.

~~~sh
git clone --depth 1 -b 0.3.1 https://github.com/m5stack/M5GFX.git build/M5GFX
git clone --depth 1 -b 0.3.1 https://github.com/m5stack/M5Unified.git build/M5Unified
arduino-cli compile --fqbn m5stack:esp32:stickc_plus --library build/M5GFX --library build/M5Unified Bonsai
arduino-cli compile --fqbn m5stack:esp32:core2 --library build/M5GFX --library build/M5Unified Bonsai
~~~

Physical display timing and button response still need testing on a device.

## Desktop simulator

The [simulator](tools/simulator/README.md) runs the same scene code as the ESP32. The demo runs the scene at 10× speed. With the default settings the tree reaches full size after nine seconds of video. The last three seconds show summer, autumn and winter.

With CMake, a C++17 compiler and ImageMagick 7 on PATH, run the following in PowerShell.

~~~powershell
./tools/simulator/make_images.ps1
ctest --test-dir build -C Release --output-on-failure
~~~

## Project structure

~~~text
Bonsai/
├── Bonsai.ino    Display, DMA, controls and serial diagnostics
├── Config.h       Shared settings
├── Canvas.h       Pixel drawing and display scaling
└── Scene.h / .cpp Simulation and rendering
tools/simulator/   Desktop demo and image export
tests/             CTest checks
docs/images/       Generated GIF and PNGs
~~~

## License

[Apache License 2.0](LICENSE). Based on the display and simulator code from [ESP32-Aquarium](https://github.com/luisllamasbinaburo/ESP32-Aquarium) by [Luis Llamas](https://www.luisllamas.es).
