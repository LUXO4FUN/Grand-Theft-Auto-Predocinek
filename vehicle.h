#pragma once

typedef struct GTAVehicle
{
	float x;
	float y;
	float speed;
	float accel;
	float maxSpeed;
	float angle;
	Texture2D sprite;
}GTAVehicle;

void HandleVehicle(GTAVehicle* vehicle, GTAPlayer* player);
void DrawVehicle(GTAVehicle vehicle);