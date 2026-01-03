#include "raylib.h"

//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------
int main(void)
{
    // Initialization
    const int initialScreenWidth = 900;
    const int initialScreenHeight = 600;

    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_WINDOW_RESIZABLE);
    InitWindow(initialScreenWidth, initialScreenHeight, "gamepad vis");

    // Load Textures
    Texture2D gamePad = LoadTexture("resources/gamepad.png");
    Texture2D lTrigger = LoadTexture("resources/ltrigger.png");
    Texture2D rTrigger = LoadTexture("resources/rtrigger.png");
    Texture2D lButton = LoadTexture("resources/lbutton.png");
    Texture2D rButton = LoadTexture("resources/rbutton.png");
    Texture2D x = LoadTexture("resources/x.png");
    Texture2D y = LoadTexture("resources/y.png");
    Texture2D a = LoadTexture("resources/a.png");
    Texture2D b = LoadTexture("resources/b.png");
    Texture2D dUp = LoadTexture("resources/dpadup.png");
    Texture2D dRight = LoadTexture("resources/dpadright.png");
    Texture2D dLeft = LoadTexture("resources/dpadleft.png");
    Texture2D dDown = LoadTexture("resources/dpaddown.png");
    Texture2D start = LoadTexture("resources/start.png");
    Texture2D selec = LoadTexture("resources/select.png");
    Texture2D menu = LoadTexture("resources/menu.png");

    // Set axis deadzones
    const float leftStickDeadzoneX = 0.1f;
    const float leftStickDeadzoneY = 0.1f;
    const float rightStickDeadzoneX = 0.1f;
    const float rightStickDeadzoneY = 0.1f;
    const float triggerThreshold = -0.9f;

    SetTargetFPS(60);
    int gamepad = 0; 

    while (!WindowShouldClose())
    {
        // Handle controller switching
        if (IsKeyPressed(KEY_LEFT) && gamepad > 0) gamepad--;
        if (IsKeyPressed(KEY_RIGHT)) gamepad++;

        // --------------------------------------------------------
        // CALCULATE SCALING AND CENTERING (object-fit: contain)
        // --------------------------------------------------------
        float screenW = (float)GetScreenWidth();
        float screenH = (float)GetScreenHeight();
        
        // Ensure we don't divide by zero if textures aren't loaded or window is minimized
        if (gamePad.width == 0 || gamePad.height == 0 || screenW == 0 || screenH == 0) {
            BeginDrawing();
            ClearBackground(RAYWHITE);
            EndDrawing();
            continue;
        }

        float scaleX = screenW / (float)gamePad.width;
        float scaleY = screenH / (float)gamePad.height;
        
        // Use the smaller scale to ensure the image fits entirely
        float scale = (scaleX < scaleY) ? scaleX : scaleY;

        // Calculate new dimensions
        float newWidth = (float)gamePad.width * scale;
        float newHeight = (float)gamePad.height * scale;

        // Calculate offsets to center the image
        float offsetX = (screenW - newWidth) / 2.0f;
        float offsetY = (screenH - newHeight) / 2.0f;
        
        Vector2 drawPos = { offsetX, offsetY };
        // --------------------------------------------------------

        // Input Polling
        float leftStickX = GetGamepadAxisMovement(gamepad, GAMEPAD_AXIS_LEFT_X);
        float leftStickY = GetGamepadAxisMovement(gamepad, GAMEPAD_AXIS_LEFT_Y);
        float rightStickX = GetGamepadAxisMovement(gamepad, GAMEPAD_AXIS_RIGHT_X);
        float rightStickY = GetGamepadAxisMovement(gamepad, GAMEPAD_AXIS_RIGHT_Y);
        float leftTriggerVal = GetGamepadAxisMovement(gamepad, GAMEPAD_AXIS_LEFT_TRIGGER);
        float rightTriggerVal = GetGamepadAxisMovement(gamepad, GAMEPAD_AXIS_RIGHT_TRIGGER);

        // Deadzone Calculations
        if (leftStickX > -leftStickDeadzoneX && leftStickX < leftStickDeadzoneX) leftStickX = 0.0f;
        if (leftStickY > -leftStickDeadzoneY && leftStickY < leftStickDeadzoneY) leftStickY = 0.0f;
        if (rightStickX > -rightStickDeadzoneX && rightStickX < rightStickDeadzoneX) rightStickX = 0.0f;
        if (rightStickY > -rightStickDeadzoneY && rightStickY < rightStickDeadzoneY) rightStickY = 0.0f;

        // Drawing
        BeginDrawing();
        ClearBackground(RAYWHITE);

        // 1. Draw Base Controller
        // We use DrawTextureEx to support scaling
        DrawTextureEx(gamePad, drawPos, 0.0f, scale, WHITE);

        // 2. Draw Buttons (Textures overlaid on top)
        // Note: All textures are drawn with the same offset and scale
        
        // Face Buttons
        if (IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_RIGHT_FACE_DOWN))  DrawTextureEx(a, drawPos, 0.0f, scale, WHITE);
        if (IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_RIGHT_FACE_RIGHT)) DrawTextureEx(b, drawPos, 0.0f, scale, WHITE);
        if (IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_RIGHT_FACE_LEFT))  DrawTextureEx(x, drawPos, 0.0f, scale, WHITE);
        if (IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_RIGHT_FACE_UP))    DrawTextureEx(y, drawPos, 0.0f, scale, WHITE);

        // D-Pad
        if (IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_LEFT_FACE_UP))     DrawTextureEx(dUp, drawPos, 0.0f, scale, WHITE);
        if (IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_LEFT_FACE_DOWN))   DrawTextureEx(dDown, drawPos, 0.0f, scale, WHITE);
        if (IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_LEFT_FACE_LEFT))   DrawTextureEx(dLeft, drawPos, 0.0f, scale, WHITE);
        if (IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_LEFT_FACE_RIGHT))  DrawTextureEx(dRight, drawPos, 0.0f, scale, WHITE);

        // Bumpers / Shoulder Buttons
        if (IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_LEFT_TRIGGER_1))   DrawTextureEx(lButton, drawPos, 0.0f, scale, WHITE);
        if (IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_RIGHT_TRIGGER_1))  DrawTextureEx(rButton, drawPos, 0.0f, scale, WHITE);

        // Triggers
        if (leftTriggerVal > triggerThreshold)   DrawTextureEx(lTrigger, drawPos, 0.0f, scale, WHITE);
        if (rightTriggerVal > triggerThreshold)  DrawTextureEx(rTrigger, drawPos, 0.0f, scale, WHITE);

        // Center Buttons
        if (IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_MIDDLE_LEFT))  DrawTextureEx(selec, drawPos, 0.0f, scale, WHITE);
        if (IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_MIDDLE_RIGHT)) DrawTextureEx(start, drawPos, 0.0f, scale, WHITE);
        if (IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_MIDDLE))       DrawTextureEx(menu, drawPos, 0.0f, scale, WHITE);

        // 3. Draw Analog Sticks (Shapes)
        // We must manually scale the coordinates and the radii of the circles
        
        // Common Stick Math
        float stickDisplacement = 20.0f * scale; // Scale the movement range

        // Left Stick
        Color leftGamepadColor = BLACK;
        if (IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_LEFT_THUMB)) leftGamepadColor = RED;
        
        // Calculate scaled position based on original image coordinates (135, 415)
        int lsPosX = (int)(offsetX + (135 * scale));
        int lsPosY = (int)(offsetY + (415 * scale));
        
        DrawCircle(lsPosX, lsPosY, 39 * scale, BLACK);
        DrawCircle(lsPosX, lsPosY, 34 * scale, LIGHTGRAY);
        DrawCircle(lsPosX + (int)(leftStickX * stickDisplacement), lsPosY + (int)(leftStickY * stickDisplacement), 25 * scale, leftGamepadColor);

        // Right Stick
        Color rightGamepadColor = BLACK;
        if (IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_RIGHT_THUMB)) rightGamepadColor = RED;

        // Calculate scaled position based on original image coordinates (760, 415)
        int rsPosX = (int)(offsetX + (760 * scale));
        int rsPosY = (int)(offsetY + (415 * scale));

        DrawCircle(rsPosX, rsPosY, 38 * scale, BLACK);
        DrawCircle(rsPosX, rsPosY, 33 * scale, LIGHTGRAY);
        DrawCircle(rsPosX + (int)(rightStickX * stickDisplacement), rsPosY + (int)(rightStickY * stickDisplacement), 25 * scale, rightGamepadColor);

        EndDrawing();
    }

    // De-Initialization
    UnloadTexture(gamePad);
    UnloadTexture(lTrigger);
    UnloadTexture(rTrigger);
    UnloadTexture(lButton);
    UnloadTexture(rButton);
    UnloadTexture(x);
    UnloadTexture(y);
    UnloadTexture(a);
    UnloadTexture(b);
    UnloadTexture(dUp);
    UnloadTexture(dRight);
    UnloadTexture(dLeft);
    UnloadTexture(dDown);
    UnloadTexture(start);
    UnloadTexture(selec);
    UnloadTexture(menu);

    CloseWindow();

    return 0;
}