#include "raylib.h"
#include "raymath.h"
#include "player.h"
#include "vehicle.h"

void HandleVehicle(GTAVehicle* vehicle, GTAPlayer* player)
{
	if (IsKeyDown(KEY_D) && player->driving && player->currentVehicle == vehicle)
	{
		vehicle->angle += GetFrameTime() * (1 * vehicle->speed) / 6.0 * 150.0;
	}
	if (IsKeyDown(KEY_A) && player->driving && player->currentVehicle == vehicle)
	{
		vehicle->angle -= GetFrameTime() * (1 * vehicle->speed) / 6.0 * 150.0;
	}
	if (IsKeyDown(KEY_W) && player->driving && player->currentVehicle == vehicle)
	{
		vehicle->speed += GetFrameTime() * vehicle->accel * 50.0;
		if (vehicle->speed > vehicle->maxSpeed)
		{
			vehicle->speed = vehicle->maxSpeed;
		}
	}
	else
	{
		if (vehicle->speed > 0)
		{
			vehicle->speed -= GetFrameTime() * 0.15 * 50.0;
			if (vehicle->speed < 0.1)
			{
				vehicle->speed = 0;
			}
		}
	}
	if (IsKeyDown(KEY_S) && player->driving && player->currentVehicle == vehicle)
	{
		vehicle->speed -= GetFrameTime() * (vehicle->accel / 2) * 50.0;
		if (vehicle->speed < -5)
		{
			vehicle->speed = -5;
		}
	}
	else
	{
		if (vehicle->speed < 0)
		{
			vehicle->speed += GetFrameTime() * 0.1 * 50.0;
			if (vehicle->speed > -0.1)
			{
				vehicle->speed = 0;
			}
		}
	}
	vehicle->x -= GetFrameTime() * (sinf(vehicle->angle * DEG2RAD) * vehicle->speed) * 50.0;
	vehicle->y += GetFrameTime() * (cosf(vehicle->angle * DEG2RAD) * vehicle->speed) * 50.0;
	if (player->driving && player->currentVehicle == vehicle)
	{
		player->x = vehicle->x;
		player->y = vehicle->y;
	}
}

void DrawVehicle(GTAVehicle vehicle)
{
	DrawTexturePro(vehicle.sprite, (Rectangle) { 0, 0, vehicle.sprite.width, vehicle.sprite.height }, (Rectangle) { vehicle.x, vehicle.y, vehicle.sprite.width, vehicle.sprite.height }, (Vector2) { vehicle.sprite.width / 2, (vehicle.sprite.height / 2) + 12 }, vehicle.angle, WHITE);
}