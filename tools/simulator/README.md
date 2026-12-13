# Bonsai desktop simulator

Build from the root with CMake 3.16 or later and a C++17 compiler.

~~~sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
./build/tools/simulator/scene_sim tools/simulator/frames
~~~

For Visual Studio use build/tools/simulator/Release/scene_sim.exe. For MinGW on Windows add -G "MinGW Makefiles" to the configure command.

The demo runs the scene at 10× speed. With the default settings the tree reaches full size after nine seconds of video. The last three seconds show summer, autumn and winter.

The optional directory argument selects the output folder. The simulator writes 240 numbered PPM frames and four named stills. Matching files are overwritten. On Windows, run ./tools/simulator/make_images.ps1 in PowerShell with ImageMagick 7 on PATH to generate a 12-second GIF at 20 FPS and PNGs in docs/images.

The tests cover pausing, maturity, seasonal controls and replanting, consistent timing, byte order, partial strips, buffer guards and both output sizes. They expect the default settings in Config.h.
