#include "raylib.h"
#include "raymath.h"
#include "player.h"
#include "vehicle.h"

void MovePlayer(GTAPlayer* player, Camera2D camera)
{
	if (player->driving) 
	{
		return;
	}
	if(IsKeyDown(KEY_D))
	{
		player->x += GetFrameTime() * player->speed  * 50.0;
	}
	if (IsKeyDown(KEY_A))
	{
		player->x -= GetFrameTime() * player->speed * 50.0;
	}
	if (IsKeyDown(KEY_W))
	{
		player->y -= GetFrameTime() * player->speed * 50.0;
	}
	if (IsKeyDown(KEY_S))
	{
		player->y += GetFrameTime() * player->speed * 50.0;
	}
	Vector2 mouseWorldPos = GetScreenToWorld2D(GetMousePosition(), camera);
	player->angle = atan2f(mouseWorldPos.y - player->y, mouseWorldPos.x - player->x) * RAD2DEG;
}

void DrawPlayer(GTAPlayer player)
{
	if (player.driving)
	{
		return;
	}
	DrawTexturePro(player.sprite, (Rectangle) { 0, 0, player.sprite.width, player.sprite.height }, (Rectangle) { player.x, player.y, player.sprite.width, player.sprite.height }, (Vector2) { player.sprite.width / 2, player.sprite.height / 2 }, player.angle, WHITE);
}