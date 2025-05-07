#include <raylib-cpp/raylib-cpp.hpp>
#include "Baseball.hpp"

/*******************************************************************************************
*
*   raylib-cpp [core] example - Basic window (adapted for HTML5 platform)
*
*   This example is prepared to compile for PLATFORM_WEB, PLATFORM_DESKTOP and PLATFORM_RPI
*   As you will notice, code structure is slightly diferent to the other examples...
*   To compile it for PLATFORM_WEB just uncomment #define PLATFORM_WEB at beginning
*
*   This example has been created using raylib-cpp (www.raylib.com)
*   raylib is licensed under an unmodified zlib/libpng license (View raylib.h for details)
*
*   Copyright (c) 2015 Ramon Santamaria (@raysan5)
*
********************************************************************************************/


//----------------------------------------------------------------------------------
// Global Variables Definition
//----------------------------------------------------------------------------------
int screenWidth = 800;
int screenHeight = 450;

const raylib::Vector3 PITCHER_POSITION(0.0f, 1.0f, 0.0f);                // Position where draw billboard
const raylib::Vector3 BATTER_POSITION(5.0f, 1.0f, 5.0f);
//----------------------------------------------------------------------------------
// Module Functions Declaration
//----------------------------------------------------------------------------------
void UpdateDrawFrame(void);     // Update and Draw one frame

//----------------------------------------------------------------------------------
// Main Enry Point
//----------------------------------------------------------------------------------
int main()
{
    // Initialization
    //--------------------------------------------------------------------------------------
    raylib::Window window(screenWidth, screenHeight, "raylib-cpp [core] example - basic window");

    SetTargetFPS(60);   // Set our game to run at 60 frames-per-second
    //--------------------------------------------------------------------------------------

    raylib::Camera camera(
    BATTER_POSITION + raylib::Vector3(3.0f, 2.0f, 3.0f),  // Back-left-up offset
    BATTER_POSITION,  // Look at batter
    raylib::Vector3(0.0f, 1.0f, 0.0f),
    45.0f,
    CAMERA_PERSPECTIVE);

    raylib::Texture2D bill("../shiv.png");     // Our texture billboard
    //DisableCursor();

    std::vector<Baseball> baseballs;


    // Main game loop
    while (!window.ShouldClose())    // Detect window close button or ESC key
    {
        {
            // Update
            //----------------------------------------------------------------------------------
            // TODO: Update your variables here
            //----------------------------------------------------------------------------------
            camera.Update(CAMERA_CUSTOM);

            float dt = GetFrameTime();

            // Press SPACE to throw a baseball
            if (IsKeyPressed(KEY_SPACE)) {
                TraceLog(LOG_INFO,"Space pressed!");
                raylib::Vector3 dir = (BATTER_POSITION - PITCHER_POSITION).Normalize();
                baseballs.emplace_back(PITCHER_POSITION, dir * 10.0f);
            }

            // Update all baseballs
            for (auto& ball : baseballs) {
                ball.Update(dt);
            }



            // Draw
            //----------------------------------------------------------------------------------
            BeginDrawing();
            {
                ClearBackground(RAYWHITE);

                camera.BeginMode();
                {
                    DrawPlane({0.0f, 0.0f, 0.0f}, {10.0f, 10.0f}, GREEN);
                    //DrawGrid(10, 1.0f);        // Draw a grid


                    for (const auto& ball : baseballs) {
                         ball.Draw();
                    }
                    bill.DrawBillboard(camera, PITCHER_POSITION, 2.0f);
                }
                camera.EndMode();

                DrawFPS(10, 10);
                DrawText("Shiv Dedloc....", 160, 200, 20, LIGHTGRAY);

            }
            EndDrawing();
            //----------------------------------------------------------------------------------
        }
    }
    return 0;
}

//----------------------------------------------------------------------------------
// Module Functions Definition
//----------------------------------------------------------------------------------

