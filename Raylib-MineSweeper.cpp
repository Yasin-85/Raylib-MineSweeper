#include <raylib.h>
#include <raymath.h>
#include <iostream>
#include <algorithm>

#include "Mine_Field.h"

Vector2 handle_mouse_input(int& mouse_key);
void handle_camera_movement(Mine_Field& mine_field, Vector2 movement, Camera2D& camera);
void handle_camera_zoom(Mine_Field& mine_field, Vector2 zoom, Camera2D& camera);

int main()
{
	InitWindow(1280, 720, "Raylib - MineSweeper");
	SetTargetFPS(60);

	Mine_Field mine_field(20, 20, 100);
	mine_field.random_mine_placement(5, 5);

	Camera2D camera;
	camera.target = { mine_field.get_num_column() * 16 / 2.0f, mine_field.get_num_row() * 16 / 2.0f };
	camera.offset = { GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f };
	camera.rotation = 0;
	camera.zoom = 4.0f;

	while (!WindowShouldClose())
	{
		// update
		int mouse_key{ -3 };
		Vector2 position = handle_mouse_input(mouse_key);

		switch (mouse_key)
		{
		case MOUSE_BUTTON_LEFT: // revealing
		{
			int row = (int)(position.y / 16);
			int column = (int)(position.x / 16);

			if (row >= 0 && row < mine_field.get_num_row() && column >= 0 && column < mine_field.get_num_column())
			{
				mine_field.reveal_tile(row, column);
			}
		}
			break;

		case MOUSE_BUTTON_RIGHT: // flagging
		{
			int row = (int)(position.y / 16);
			int column = (int)(position.x / 16);

			if (row >= 0 && row < mine_field.get_num_row() && column >= 0 && column < mine_field.get_num_column())
			{
				mine_field.flag_tile(row, column);
			}
		}
			break;

		case -1: // dragging cammera
			handle_camera_movement(mine_field, position, camera);
			break;

		case -2: // zooming
			handle_camera_zoom(mine_field, position, camera);
			break;

		case -3: // no action

			break;
		}

		// ========================================================================================

		// draw
		BeginDrawing();

		ClearBackground(RAYWHITE);

		BeginMode2D(camera);

		mine_field.draw_field();

		EndMode2D();

		// hud drawing outside of mode 2d

		EndDrawing();
	}

	CloseWindow();
}

Vector2 handle_mouse_input(int& mouse_key)
{
	if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) // revealing
	{
		mouse_key = MOUSE_BUTTON_RIGHT;
		return GetMousePosition();
	}

	if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) // flagging
	{
		mouse_key = MOUSE_BUTTON_LEFT;
		return GetMousePosition();
	}

	if (IsMouseButtonDown(MOUSE_BUTTON_LEFT) || IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) // dragging cammera
	{
		mouse_key = -1;
		return GetMouseDelta();
	}

	Vector2 scroll_movement= GetMouseWheelMoveV(); // zooming
	if (scroll_movement.y != 0 || scroll_movement.x != 0)
	{
		mouse_key = -2;
		return scroll_movement;
	}

	mouse_key = -3; // no action
	return { (float)0 , (float)0 };
}

void handle_camera_movement(Mine_Field& mine_field, Vector2 movement, Camera2D& camera)
{
	// calculating the entire field's height and width
	float field_width = mine_field.get_num_column() * 16.0f;
	float field_height = mine_field.get_num_row() * 16.0f;

	// calculating 
	float half_screen_width = GetScreenWidth() / (2.0f * camera.zoom);
	float half_screen_height = GetScreenHeight() / (2.0f * camera.zoom);

	camera.target.x -= movement.x / camera.zoom;
	camera.target.y -= movement.y / camera.zoom;

	// limiting the camera's horizontal movement
	if (field_width > half_screen_width * 2)
	{
		camera.target.x = Clamp(camera.target.x, half_screen_width, field_width - half_screen_width);
	}
	else
	{
		camera.target.x = field_width / 2.0f;
	}

	// limiting the camera's vertical movement
	if (field_height > half_screen_height * 2)
	{
		camera.target.y = Clamp(camera.target.y, half_screen_height, field_height - half_screen_height);
	}
	else
	{
		camera.target.y = field_height / 2.0f;
	}
}

void handle_camera_zoom(Mine_Field& mine_field, Vector2 zoom, Camera2D& camera)
{
	float field_width = mine_field.get_num_column() * 16.0f;
	float field_height = mine_field.get_num_row() * 16.0f;

	float min_zoom_width = GetScreenWidth() / field_width;
	float min_zoom_height = GetScreenHeight() / field_height;

	float min_zoom = std::min(min_zoom_width, min_zoom_height);

	camera.zoom += zoom.y;
	camera.zoom = Clamp(camera.zoom, min_zoom, 5.0f);

	// calculating 
	float half_screen_width = GetScreenWidth() / (2.0f * camera.zoom);
	float half_screen_height = GetScreenHeight() / (2.0f * camera.zoom);

	// limiting the camera's horizontal movement
	if (field_width > half_screen_width * 2)
	{
		camera.target.x = Clamp(camera.target.x, half_screen_width, field_width - half_screen_width);
	}
	else
	{
		camera.target.x = field_width / 2.0f;
	}

	// limiting the camera's vertical movement
	if (field_height > half_screen_height * 2)
	{
		camera.target.y = Clamp(camera.target.y, half_screen_height, field_height - half_screen_height);
	}
	else
	{
		camera.target.y = field_height / 2.0f;
	}
}