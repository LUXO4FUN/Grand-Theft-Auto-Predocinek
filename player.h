#pragma once

typedef struct GTAVehicle GTAVehicle;

typedef struct GTAPlayer
{
    float x;
    float y;
    float speed;
    float angle;
    Texture2D sprite;
    bool driving;
    GTAVehicle* currentVehicle;
} GTAPlayer;

void MovePlayer(GTAPlayer* player, Camera2D camera);
void DrawPlayer(GTAPlayer player);