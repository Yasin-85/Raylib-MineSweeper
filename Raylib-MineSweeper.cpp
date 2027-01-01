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
			main_menu:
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

			// ====================================================================================

			Mine_Field mine_field(row, column, mines);

			Camera2D camera;
			camera.target = { mine_field.get_num_column() * 16 / 2.0f, mine_field.get_num_row() * 16 / 2.0f };
			update_camera_offset(camera);
			camera.rotation = 0;
			camera.zoom = 4.0f;
			handle_camera_zoom(mine_field, { 0, 0 }, camera);

			static bool was_maximized = IsWindowMaximized();
			static int elapsed_time{ -1 };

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
						update_camera_offset(camera);

						handle_camera_zoom(mine_field, { 0, 0 }, camera);
						handle_camera_movement(mine_field, { 0, 0 }, camera);

						previous_width = current_width;
						previous_height = current_height;
					}
				}

				// maximized handeling
				if (was_maximized != IsWindowMaximized())
				{
					update_camera_offset(camera);
					was_maximized = IsWindowMaximized();
				}

				int mouse_key{ -3 };
				
				if (!mine_field.get_game_over())
				{
					Vector2 position = handle_mouse_input(mouse_key, press_time, is_pressed, button);

					switch (mouse_key)
					{
					case MOUSE_BUTTON_LEFT:
					{
						if (position.y <= 192)
							break;

						// grid tile is clicked
						position = GetScreenToWorld2D(position, camera);

						int row = (int)(position.y / 16);
						int column = (int)(position.x / 16);

						if (row >= 0 && row < mine_field.get_num_row() &&
							column >= 0 && column < mine_field.get_num_column())
						{
							mine_field.tile_is_clicked(row, column, elapsed_time);
						}
					}
					break;

					case MOUSE_BUTTON_RIGHT:
					{
						if (position.y <= 192)
							break;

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

				// ========================================================================================

				// draw
				BeginDrawing();

				ClearBackground(LIGHTGRAY);

				// restrict camera rendering to the area below the HUD
				BeginScissorMode(0, 192, GetScreenWidth(), GetScreenHeight() - 192);

				BeginMode2D(camera);
				mine_field.draw_field();
				EndMode2D();

				EndScissorMode();

				// draw HUD independently
				int button;
				button = HUD(mine_field.get_mine_count() - mine_field.get_flag_count(), elapsed_time, mine_field.get_game_over());

				switch (button)
				{
				case 0:
					mine_field.reset_game();

					// Reset mouse input state so the next click is fresh
					is_pressed = false;
					button = -3;
					mouse_key = -3;
					elapsed_time = -1;

					break;


				case 1:
					mine_field.reset_game();

					// Reset mouse input state so the next click is fresh
					is_pressed = false;
					button = -3;
					mouse_key = -3;
					elapsed_time = -1;

					goto main_menu;

					break;

				default:
					break;
				}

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