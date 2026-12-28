#include <raylib.h>
#include <raymath.h>
#include <iostream>
#include <string>
#include <algorithm>

#include "Mine_Field.h"


Vector2 handle_mouse_input(int& mouse_key, double& press_time, bool& is_pressed, int& button);
void handle_camera_movement(Mine_Field& mine_field, Vector2 movement, Camera2D& camera);
void handle_camera_zoom(Mine_Field& mine_field, Vector2 zoom, Camera2D& camera);
bool main_menu(int& row, int& column, int& mines, int& id);
void draw_text_box(float pos_x, float pos_y, float height, float width, std::string text, std::string& data, int& id, int box_id);
bool draw_button_box(float pos_x, float pos_y, float height, float width, std::string text);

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

// ================================================================================================

Vector2 handle_mouse_input(int& mouse_key, double& press_time, bool& is_pressed, int& button)
{
	double held_time;

	if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && !is_pressed)
	{
		is_pressed = true;
		button = MOUSE_BUTTON_LEFT;
		press_time = GetTime();
	}

	if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT) && !is_pressed)
	{
		is_pressed = true;
		button = MOUSE_BUTTON_RIGHT;
		press_time = GetTime();
	}

	if ((button == MOUSE_BUTTON_LEFT && IsMouseButtonDown(MOUSE_BUTTON_LEFT)) || (button == MOUSE_BUTTON_RIGHT && IsMouseButtonDown(MOUSE_BUTTON_RIGHT)))
	{
		held_time = GetTime() - press_time;

		if (held_time >= 0.1)
		{
			mouse_key = -1;
			is_pressed = true;
			return GetMouseDelta();
		}
	}

	if ((button == 0 && IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) || (button == 1 && IsMouseButtonReleased(MOUSE_BUTTON_RIGHT)))
	{
		held_time = GetTime() - press_time;

		if (held_time >= 0.2)
		{
			mouse_key = -1;
			is_pressed = false;
			return GetMouseDelta();
		}
		else
		{
			mouse_key = button;
			is_pressed = false;
			return GetMousePosition();
		}
	}

	Vector2 scroll_movement = GetMouseWheelMoveV(); // zooming
	if (scroll_movement.y != 0 || scroll_movement.x != 0)
	{
		mouse_key = -2;
		return scroll_movement;
	}

	mouse_key = -3; // no action
	return { (float)0 , (float)0 };
}

// ================================================================================================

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

// ================================================================================================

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

// ================================================================================================

bool main_menu(int& row, int& column, int& mines, int& id)
{
	std::string row_string = std::to_string(row);
	std::string column_string = std::to_string(column);
	std::string mines_string = std::to_string(mines);

	draw_text_box((GetScreenWidth() - 128) / 4 * 1, GetScreenHeight() / 3, 64, 128, "Row (5 - 50)", row_string, id, 0);
	draw_text_box((GetScreenWidth() - 128) / 4 * 2, GetScreenHeight() / 3, 64, 128, "Column (5 - 50)", column_string, id, 1);

	int valid_mine_count = row * column - 9;
	if (valid_mine_count < 0)
		valid_mine_count = 0;

	draw_text_box((GetScreenWidth() - 128) / 4 * 3, GetScreenHeight() / 3, 64, 128, "Mine Count (1 - " + std::to_string(valid_mine_count) + ")", mines_string, id, 2);

	int key = GetKeyPressed();

	if (key == KEY_RIGHT)
	{
		if (++id == 3)
			id = 0;
	}
	else if (key == KEY_LEFT)
	{
		if (--id == -1)
			id = 2;
	}

	try
	{
		row = std::stoi(row_string);
	}
	catch (std::exception& e)
	{
		row = 0;
	}

	try
	{
		column = std::stoi(column_string);
	}
	catch (std::exception& e)
	{
		column = 0;
	}

	try
	{
		mines = std::stoi(mines_string);
	}
	catch (std::exception& e)
	{
		mines = 0;
	}

	if (draw_button_box((GetScreenWidth() - 256) / 2, GetScreenHeight() / 5 * 3, 64, 256, "START"))
	{
		return true;
	}
	else
	{
		return false;
	}
}

// ================================================================================================

void draw_text_box(float pos_x, float pos_y, float height, float width, std::string text, std::string& data, int& id, int box_id)
{
	Rectangle rect = { pos_x, pos_y, width, height };

	float font_size = 30.0f;

	int text_size = MeasureText(text.c_str(), font_size);

	float text_x = rect.x + (rect.width - text_size) / 2.0f;
	float text_y = rect.y - font_size - 10.0f;

	Vector2 position = GetMousePosition();

	// hovering over box
	if (position.x >= rect.x && position.x <= rect.x + rect.width
		&& position.y >= rect.y && position.y <= rect.y + rect.height)
	{
		DrawRectangleRec(rect, LIGHTGRAY);
		DrawRectangleLinesEx(rect, 2, GRAY);

		if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
			id = box_id;
	}
	else
	{
		DrawRectangleRec(rect, GRAY);
		DrawRectangleLinesEx(rect, 2, DARKGRAY);
	}

	// label
	DrawText(text.c_str(), text_x, text_y, font_size, BLACK);

	// selected
	if (id == box_id)
	{
		// input
		if (IsKeyPressed(KEY_BACKSPACE) && !data.empty())
			data.pop_back();

		int key = GetCharPressed();

		if (key >= '0' && key <= '9')
			data += static_cast<char>(key);

		int data_width = MeasureText(data.c_str(), font_size);
	}

	// data inside the box
	float data_x = rect.x + 10.0f;
	float data_y = rect.y + (rect.height - font_size) / 2.0f;

	DrawText(data.c_str(), data_x, data_y, font_size, BLACK);

	// selected
	if (id == box_id && static_cast<int>(GetTime() * 2) % 2 == 0)
	{
		// blinking cursor
		int data_width = MeasureText(data.c_str(), font_size);

		DrawLine(data_x + data_width + 2, rect.y + 10, data_x + data_width + 2, rect.y + rect.height - 10, BLACK);
	}
}

// ================================================================================================

bool draw_button_box(float pos_x, float pos_y, float height, float width, std::string text)
{
	Rectangle rect = { pos_x, pos_y, width, height };

	float font_size = 30.0f;

	int text_size = MeasureText(text.c_str(), font_size);

	float text_x = rect.x + (rect.width - text_size) / 2.0f;
	float text_y = rect.y + (rect.height - font_size) / 2.0f;

	Vector2 position = GetMousePosition();

	if (position.x >= rect.x && position.x <= rect.x + rect.width
		&& position.y >= rect.y && position.y <= rect.y + rect.height)
	{
		DrawRectangleRec(rect, LIGHTGRAY);
		DrawRectangleLinesEx(rect, 2, GRAY);
		DrawText(text.c_str(), text_x, text_y, font_size, WHITE);

		if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
			return true;
	}
	else
	{
		DrawRectangleRec(rect, GRAY);
		DrawRectangleLinesEx(rect, 2, DARKGRAY);
		DrawText(text.c_str(), text_x, text_y, font_size, BLACK);
	}

	return false;
}