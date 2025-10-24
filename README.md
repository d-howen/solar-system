## Pré-requis
- CMake >= 3.16
- Compilateur supportant C++23 (gcc 12+, clang 14+, MSVC 2019+)
- Git


## Build
```bash
git clone --recursive <this-repo>
cd solar-system
mkdir build && cd build
cmake ..
cmake --build . -j$(nproc)
./Project

- libxinerama-dev
- libxcursor-dev
- libxi-dev
- libxrandr-dev
- libxext-dev
- libgl1-mesa-dev
- xorg-dev