/*******************************************************************************************
*
*   raylib [core] example - Basic window
*
*   Welcome to raylib!
*
*   To test examples, just press F6 and execute raylib_compile_execute script
*   Note that compiled executable is placed in the same folder as .c file
*
*   You can find all basic examples on C:\raylib\raylib\examples folder or
*   raylib official webpage: www.raylib.com
*
*   Enjoy using raylib. :)
*
*   Example originally created with raylib 1.0, last time updated with raylib 1.0
*
*   Example licensed under an unmodified zlib/libpng license, which is an OSI-certified,
*   BSD-like license that allows static linking with closed source software
*b
*   Copyright (c) 2013-2022 Ramon Santamaria (@raysan5)
*
********************************************************************************************/
#include<print>
#include "raylib.h"
#include "Game.h"
#include "GameError.h"

int main(void)
{    
    try
    {
        Game game{};
        InitAudioDevice();
        auto sound = LoadSound("./hitHurt.ogg");
        while (!WindowShouldClose())    // Detect window close button or ESC key
        {
            game.Update();
            BeginDrawing();
            ClearBackground(BLACK);
            game.Render();
            EndDrawing();
        }
        CloseAudioDevice();
        std::string filename = "level.txt";  //TODO: never used
    }
    catch (const GameError& e) {
        std::println("GameError: {}", e.what());
        return 1;
    }
    catch (const WindowError& e) {
        std::println("WindowError: {}", e.what());
        return 1;
    }
    catch (const ResourceError& e) {
        std::println("ResourceError: {}", e.what());
        return 1;
    }
    catch (const std::exception& e) {
        std::println("Exception: {}", e.what());
        return 1;
    }
    catch (...) {
        std::println("Unknown failure occurred.");
        return 1;
    }

    return 0;
}