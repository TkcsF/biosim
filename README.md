# BioSim – Evolution Simulator

BioSim egy C++ alapú evolúciós szimulátor, amely autonóm lények viselkedését modellezi
neurális hálókkal, genetikai mutációval, szelekcióval és vizuális megjelenítéssel.

## Fő funkciók
- 128×128-as rácsos világ
- Több ezer lény valós idejű mozgása
- Neurális hálós döntéshozatal
- Genetikus evolúció (mutáció, szelekció)
- Szenzorok: távolság, populáció, genetikai hasonlóság, stb.
- Akciók: mozgás, LPD állítás, oszcillátor, stb.
- PNG frame-ek generálása
- ffmpeg videó export
- Optimalizált prefix-grid és neighbor-cache

## Build (Windows)
mkdir build
cd build
cmake ..
cmake --build . --config Release

Kód

## Futtatás
cd build/Release
EvoSim.exe

Kód

## Követelmények
- CMake 3.20+
- Visual Studio Build Tools (MSVC)
- ffmpeg (PATH-ben)