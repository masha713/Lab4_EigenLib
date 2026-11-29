# Lab 4 — EigenLib

Проєкт лабораторної роботи з реалізації динамічної/статичної бібліотеки `EigenLib` та тестового консольного застосунку `App` на C++20 із використанням CMake та MSVC.

## Структура проєкту

- `CMakeLists.txt` — кореневий сценарій збірки CMake.
- `EigenLib/include/EigenLib.h` — публічний заголовковий файл бібліотеки.
- `EigenLib/src/EigenLib.cpp` — реалізація функцій бібліотеки.
- `EigenLib/CMakeLists.txt` — конфігурація збірки бібліотеки.
- `App/main.cpp` — тестова програма, що викликає функції `EigenLib`.
- `App/CMakeLists.txt` — конфігурація збірки застосунку.

## Збірка та запуск

```powershell
cmake -B build
cmake --build build --config Debug
.\build\Debug\EigenApp.exe