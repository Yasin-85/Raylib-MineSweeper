#include <raylib.h>
#include <raymath.h>
#include <iostream>
#include <string>
#include <algorithm>

#include "Mine_Field.h"
#include "Utils.h"

int main()
{
	SetConfigFlags(FLAG_WINDOW_RESIZABLE);
	InitWindow(1280, 720, "Raylib - MineSweeper");
	SetTargetFPS(60);

	double press_time{ 0 };
	bool is_pressed{ false };
	int button{ -3 };

	int previous_width = GetScreenWidth();
	int previous_height = GetScreenHeight();

	int row{ 0 }, column{ 0 }, mines{ 0 }, id{ -1 };

	try
	{
		while (!WindowShouldClose())
		{
			// main menu
			while (!WindowShouldClose())
			{
				// update

				// full screen handeling
				if (IsKeyPressed(KEY_F11))
					ToggleFullscreen();

				// draw
				BeginDrawing();

				ClearBackground(LIGHTGRAY);

				DrawFPS(GetScreenWidth() - 25, 5);
				if (main_menu(row, column, mines, id))
				{
					while (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
					{
						BeginDrawing();
						ClearBackground(LIGHTGRAY);
						EndDrawing();
					}

					break;
				}

				EndDrawing();
			}

			Mine_Field mine_field(row, column, mines);

			Camera2D camera;
			camera.target = { mine_field.get_num_column() * 16 / 2.0f, mine_field.get_num_row() * 16 / 2.0f };
			camera.offset = { GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f };
			camera.rotation = 0;
			camera.zoom = 4.0f;
			handle_camera_zoom(mine_field, { 0, 0 }, camera);

			// gameplay
			while (!WindowShouldClose())
			{
				// update
				// fullscreen handeling
				if (IsKeyPressed(KEY_F11))
				{
					ToggleFullscreen();

					int current_width = GetScreenWidth();
					int current_height = GetScreenHeight();

					if (current_width != previous_width || current_height != previous_height)
					{
						camera.offset = { current_width / 2.0f, current_height / 2.0f };

						handle_camera_zoom(mine_field, { 0, 0 }, camera);
						handle_camera_movement(mine_field, { 0, 0 }, camera);

						previous_width = current_width;
						previous_height = current_height;
					}
				}

				int mouse_key{ -3 };

				Vector2 position = handle_mouse_input(mouse_key, press_time, is_pressed, button);

				if (mine_field.get_game_over())
				{
					int key = GetKeyPressed();

					if (mouse_key == MOUSE_BUTTON_LEFT || key == KEY_SPACE)
					{
						mine_field.reset_game();

						// Reset mouse input state so the next click is fresh.
						is_pressed = false;
						button = -3;
						mouse_key = -3;
					}
				}
				else
				{
					switch (mouse_key)
					{
					case MOUSE_BUTTON_LEFT:
					{
						position = GetScreenToWorld2D(position, camera);

						int row = (int)(position.y / 16);
						int column = (int)(position.x / 16);

						if (row >= 0 && row < mine_field.get_num_row() &&
							column >= 0 && column < mine_field.get_num_column())
						{
							mine_field.tile_is_clicked(row, column);
						}
					}
					break;

					case MOUSE_BUTTON_RIGHT:
					{
						position = GetScreenToWorld2D(position, camera);

						int row = (int)(position.y / 16);
						int column = (int)(position.x / 16);

						if (row >= 0 && row < mine_field.get_num_row() &&
							column >= 0 && column < mine_field.get_num_column())
						{
							mine_field.flag_tile(row, column);
						}
					}
					break;

					case -1:
						handle_camera_movement(mine_field, position, camera);
						break;

					case -2:
						handle_camera_zoom(mine_field, position, camera);
						break;
					}
				}

				camera.offset = { GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f };

				// ========================================================================================

				// draw
				BeginDrawing();

				ClearBackground(LIGHTGRAY);

				BeginMode2D(camera);

				DrawFPS(GetScreenWidth() - 25, 5);
				mine_field.draw_field();

				EndMode2D();

				EndDrawing();
			}
		}

	}
	catch (const std::exception& e)
	{
		std::clog << e.what() << '\n';
	}

	CloseWindow();
}