#include <deque>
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

inline constexpr float DISTANCE_BETWEEN_BASES{6.0f};
inline constexpr float HEIGHT_OF_PLAYERS{1.0f};
inline constexpr float OOB_MULT{100.f};
inline const raylib::Vector3 PITCHER_POSITION(0.0f, HEIGHT_OF_PLAYERS, 0.0f);                // Position where draw billboard
inline const raylib::Vector3 BATTER_POSITION(-DISTANCE_BETWEEN_BASES, HEIGHT_OF_PLAYERS, 0);
inline const raylib::Vector3 FIRST_POSITION(0, HEIGHT_OF_PLAYERS,  DISTANCE_BETWEEN_BASES);
inline const raylib::Vector3 SECOND_POSITION(DISTANCE_BETWEEN_BASES, HEIGHT_OF_PLAYERS, 0);
inline const raylib::Vector3 THIRD_POSITION(0 ,HEIGHT_OF_PLAYERS,-DISTANCE_BETWEEN_BASES);
inline const raylib::Vector3& HOME_POSITION(BATTER_POSITION);
inline const raylib::Vector3 OUT_OF_BOUNDS{OOB_MULT * DISTANCE_BETWEEN_BASES, OOB_MULT * DISTANCE_BETWEEN_BASES, OOB_MULT * DISTANCE_BETWEEN_BASES};
inline const raylib::Vector2 OUT_OF_BOUNDS_2D{OUT_OF_BOUNDS.x, OUT_OF_BOUNDS.y};

std::partial_ordering operator<=>(const raylib::Vector3& lhs, const raylib::Vector3& rhs)
{
    if (lhs == rhs) return std::partial_ordering::equivalent;
    const bool isLeftBigger{lhs.x > rhs.x || lhs.y > rhs.y || lhs.z > rhs.z};
    const bool isLeftSmaller{lhs.x < rhs.x || lhs.y < rhs.y || lhs.z < rhs.z};
    if (isLeftBigger && not isLeftSmaller) return std::partial_ordering::greater;
    if (isLeftSmaller && not isLeftBigger) return std::partial_ordering::less;
    return std::partial_ordering::unordered;
}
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
    raylib::Window window(screenWidth, screenHeight, "Baseball!");

    SetTargetFPS(60);   // Set our game to run at 60 frames-per-second
    //--------------------------------------------------------------------------------------

    raylib::Camera camera(
    BATTER_POSITION,  // Back-left-up offset
    PITCHER_POSITION,  // Look at batter
    raylib::Vector3(0.0f, 1.0f, 0.0f),
    45.0f,
    CAMERA_PERSPECTIVE);

    raylib::Texture2D bill("../shiv.png");     // Our texture billboard
    DisableCursor();

    std::vector<Baseball> baseballs;


    // Main game loop
    while (!window.ShouldClose())    // Detect window close button or ESC key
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
        ClearBackground(SKYBLUE);

        camera.BeginMode();
        //WHERE IT ALL HAPPENS
        {
            { //DRAW FLOOR, BASES AND LINES THEREFOR
                DrawPlane({0.0f, 0.0f, 0.0f}, {60.0f, 60.0f}, GREEN);
                DrawCubeV(FIRST_POSITION, {1, 1, 1}, RED);
                DrawCubeV(SECOND_POSITION, {1, 1, 1}, YELLOW);
                DrawCubeV(THIRD_POSITION, {1, 1, 1}, VIOLET);
                DrawLine3D(BATTER_POSITION, FIRST_POSITION, WHITE);
                DrawLine3D(FIRST_POSITION, SECOND_POSITION, WHITE);
                DrawLine3D(SECOND_POSITION, THIRD_POSITION, WHITE);
                DrawLine3D(THIRD_POSITION, HOME_POSITION, WHITE);
            }

            for (auto iter = baseballs.begin(); iter  != baseballs.end(); ++iter )
                {
                iter->Draw();
                if (iter->position > OUT_OF_BOUNDS)
                    iter = baseballs.erase(iter);
            }
            bill.DrawBillboard(camera, PITCHER_POSITION, 2.0f);
        }
        camera.EndMode();

                    // Funky batter ability indicator
            {
                raylib::Vector2 mousePos = GetMousePosition();
                static float ability = .00f; // 0.0-1.0 based on batter's skill

                // Base circle (pulsing outer ring)
                static float pulse = 0.0f;
                pulse += GetFrameTime() * 5.0f;
                float outerRadius = 30.0f + 5.0f * sin(pulse);
                Color baseColor = ColorFromHSV(fmod(GetTime() * 50.0f, 360.0f), 0.8f, 0.9f); // Rainbow effect

                // Ability-based inner circle
                float innerRadius = Lerp(15.0f, 40.0f, ability);
                Color innerColor = ColorAlpha(LIME, 0.7f * ability);

                // Distortion effect
                raylib::Vector2 distortedPos = mousePos + raylib::Vector2{
                    static_cast<float>(sin(GetTime() * 10.0f) * 3.0f),
                    static_cast<float>(cos(GetTime() * 8.0f) * 3.0f)
                };

                // Trail effect
                static std::deque<Vector2> trailPositions;
                trailPositions.push_front(distortedPos);
                if(trailPositions.size() > 10) trailPositions.pop_back();


                // Main circles
                //DrawCircleV(distortedPos, outerRadius, ColorAlpha(baseColor, 0.4f));
            DrawRing(distortedPos, innerRadius, outerRadius, 0, 360, 1, ColorAlpha(baseColor, 1.f));
                //DrawCircleV(distortedPos, innerRadius, innerColor);
            }

        DrawFPS(10, 10);
        DrawText("Shiv Dedloc....", 160, 200, 20, LIGHTGRAY);
        EndDrawing();
        //----------------------------------------------------------------------------------
    }
    return 0;
}

//----------------------------------------------------------------------------------
// Module Functions Definition
//----------------------------------------------------------------------------------

