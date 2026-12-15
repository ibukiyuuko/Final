# Space Invaders

Thanks to Liv and Erik for creating the original game and sharing their code for this course.

## Build and run with Visual Studio 2026

Install the **Desktop development with C++** workload with the MSVC v145 x64 build tools and a Windows SDK. Open **SpaceInvaders.sln**, select **Debug | x64**, and press **F5**. **Release | x64** is also available.

Both configurations build at **Warning Level 4 (`/W4`)** and run **C++ Core Check GSL Rules** during the build. Expect diagnostics from the starter game code.

The build puts the executable, raylib 4.2 DLL, textures, and audio in **Build\x64\Debug** or **Build\x64\Release**. When starting it from a terminal, run **SpaceInvaders.exe** from that output directory so the game's relative asset paths resolve.

Debug uses the Visual Studio debug CRT. To run Release on a machine without Visual Studio, install the [current x64 Visual C++ Redistributable](https://learn.microsoft.com/en-us/cpp/windows/latest-supported-vc-redist/).
