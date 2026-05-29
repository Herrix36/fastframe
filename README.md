# fastframe

Small C++ project for extracting frames from MP4 videos and filtering similar frames with OpenCV.

## Quickstart

This repository is set up to work with the local `vcpkg` folder that is already present in the workspace.

### Requirements

- Windows
- Visual Studio 2026 with C++ workload
- CMake
- OpenCV installed through the local `vcpkg` directory

### Configure

From the project root:

```powershell
& 'C:\Program Files\CMake\bin\cmake.exe' -S . -B build-vcpkg -DCMAKE_TOOLCHAIN_FILE='C:/Users/hendr/Desktop/fastframe/vcpkg/scripts/buildsystems/vcpkg.cmake' -DVCPKG_TARGET_TRIPLET=x64-windows
```

### Build

```powershell
& 'C:\Program Files\CMake\bin\cmake.exe' --build build-vcpkg --config Release
```

### Run

The build creates these executables in `build-vcpkg/Release`:

- `main.exe`
- `videoToFrames.exe`
- `splitFramesInNOSW.exe`

Example:

```powershell
.\build-vcpkg\Release\videoToFrames.exe
```

### Notes

- The source files live in `src/`.
- If you move `vcpkg`, update the `CMAKE_TOOLCHAIN_FILE` path accordingly.
- If CMake cannot find OpenCV, make sure the `vcpkg` OpenCV package was installed for `x64-windows`.
