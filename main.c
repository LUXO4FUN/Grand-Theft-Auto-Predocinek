#include <stdio.h>
#include "raylib.h"
#include "raymath.h"
#include "player.h"
#include "vehicle.h"

const int screenWidth = 1024;
const int screenHeight = 768;
const int tileSize = 64;

int gameMap[][16] = { {0, 6, 1, 2, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                      {0, 6, 1, 2, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                      {0, 6, 1, 2, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                      {0, 6, 1, 2, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                      {0, 6, 1, 2, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                      {0, 6, 1, 2, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                      {0, 6, 1, 2, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                      {0, 6, 1, 2, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                      {0, 6, 1, 2, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                      {0, 6, 1, 2, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 0, 0},
                      {0, 6, 5, 5, 3, 3, 3, 3, 3, 3, 3, 5, 5, 6, 0, 0},
                      {0, 6, 5, 5, 4, 4, 4, 4, 4, 4, 4, 5, 5, 6, 0, 0},
                      {0, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 1, 2, 6, 0, 0},
                      {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 6, 1, 2, 6, 0, 0},
                      {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 6, 1, 2, 6, 0, 0},
                      {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 6, 1, 2, 6, 0, 0} };

Camera2D camera = { 0 };
GTAPlayer player = { 0, 0, 5, 0 };
GTAVehicle car1 = {0, 0, 0, 0.1, 9};
GTAVehicle car2 = { 100, 0, 0, 0.1, 8 };

int main()
{
    InitWindow(screenWidth, screenHeight, "gta");
    SetTargetFPS(180);

    Image icon = LoadImage("assets/ICON.png");
    SetWindowIcon(icon);

    Texture2D grassTile = LoadTexture("assets/tiles/grass.png");
    Texture2D roadLeft = LoadTexture("assets/tiles/roadleft.png");
    Texture2D roadRight = LoadTexture("assets/tiles/roadright.png");
    Texture2D roadUp = LoadTexture("assets/tiles/roadup.png");
    Texture2D roadDown = LoadTexture("assets/tiles/roaddown.png");
    Texture2D roadBlank = LoadTexture("assets/tiles/roadblank.png");
    Texture2D sidewalk = LoadTexture("assets/tiles/sidewalk.png");

    Texture2D playerSprite = LoadTexture("assets/PLAYER1.png");
    Texture2D carSprite1 = LoadTexture("assets/CAR1.png");
    Texture2D carSprite2 = LoadTexture("assets/CAR2.png");
    player.sprite = playerSprite;
    car1.sprite = carSprite1;
    car2.sprite = carSprite2;

    camera.target = (Vector2) { player.x, player.y };
    camera.offset = (Vector2) { screenWidth / 2.0f, screenHeight / 2.0f };
    camera.rotation = 0.0;
    camera.zoom = 2.0;

    while (!WindowShouldClose())
    {
        BeginDrawing();

        ClearBackground(RAYWHITE);

        BeginMode2D(camera);

        camera.target = (Vector2){ player.x, player.y };
        for (int i = 0; i < 16; i++)
        {
            for (int j = 0; j < 16; j++)
            {
                switch (gameMap[i][j])
                {
                case 0:
                    DrawTexture(grassTile, j * tileSize, i * tileSize, WHITE);
                    break;
                case 1:
                    DrawTexture(roadLeft, j * tileSize, i * tileSize, WHITE);
                    break;
                case 2:
                    DrawTexture(roadRight, j * tileSize, i * tileSize, WHITE);
                    break;
                case 3:
                    DrawTexture(roadUp, j * tileSize, i * tileSize, WHITE);
                    break;
                case 4:
                    DrawTexture(roadDown, j * tileSize, i * tileSize, WHITE);
                    break;
                case 5:
                    DrawTexture(roadBlank, j * tileSize, i * tileSize, WHITE);
                    break;
                case 6:
                    DrawTexture(sidewalk, j * tileSize, i * tileSize, WHITE);
                    break;
                }
            }
        }
        HandleVehicle(&car1, &player);
        DrawVehicle(car1);
        HandleVehicle(&car2, &player);
        DrawVehicle(car2);
        MovePlayer(&player, camera);
        DrawPlayer(player);

        EndMode2D();
        if (!player.driving && IsKeyPressed(KEY_ENTER))
        {
            player.driving = true;
            player.currentVehicle = &car1;
        }
        else if (player.driving && IsKeyPressed(KEY_ENTER))
        {
            player.driving = false;
            player.currentVehicle = NULL;
        }

        if (player.driving)
        {
            DrawText(TextFormat("speed: %.1f", car1.speed), 0, 0, 20, LIGHTGRAY);
        }

        DrawFPS(0, GetScreenHeight() - 20);

        EndDrawing();
    }

    UnloadTexture(playerSprite);
    UnloadTexture(carSprite1);

    CloseWindow();
    return 0;
}