#include <algorithm>

#include "Utils.h"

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
	constexpr float HUD_HEIGHT = 192.0f;

	// calculating the entire field's height and width
	float field_width = mine_field.get_num_column() * 16.0f;
	float field_height = mine_field.get_num_row() * 16.0f;

	// calculating 
	float half_screen_width = GetScreenWidth() / (2.0f * camera.zoom);
	float half_screen_height = (GetScreenHeight() - HUD_HEIGHT) / (2.0f * camera.zoom);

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
	constexpr float HUD_HEIGHT = 192.0f;

	float field_width = mine_field.get_num_column() * 16.0f;
	float field_height = mine_field.get_num_row() * 16.0f;

	float min_zoom_width = GetScreenWidth() / field_width;
	float min_zoom_height = GetScreenHeight() - HUD_HEIGHT / field_height;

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

void draw_text_box(float pos_x, float pos_y, float height, float width, std::string text, std::string& data)
{
	Rectangle rect = { pos_x, pos_y, width, height };

	float font_size = 30.0f;

	int text_size = MeasureText(text.c_str(), font_size);

	float text_x = rect.x + (rect.width - text_size) / 2.0f;
	float text_y = rect.y - font_size - 10.0f;

	Vector2 position = GetMousePosition();

		DrawRectangleRec(rect, GRAY);
		DrawRectangleLinesEx(rect, 2, DARKGRAY);

	// label
	DrawText(text.c_str(), text_x, text_y, font_size, BLACK);

	// data inside the box
	float data_x = rect.x + 10.0f;
	float data_y = rect.y + (rect.height - font_size) / 2.0f;

	DrawText(data.c_str(), data_x, data_y, font_size, BLACK);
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

// ================================================================================================

bool main_menu(int& row, int& column, int& mines, int& id)
{
	std::string row_string = std::to_string(row);
	std::string column_string = std::to_string(column);
	std::string mines_string = std::to_string(mines);

	static bool row_valid{ true };
	static bool column_valid{ true };
	static bool mines_valid{ true };

	draw_text_box((GetScreenWidth() - 128) / 4 * 1, GetScreenHeight() / 3, 64, 128, "Row (5 - 50)", row_string, id, 0); // row input
	draw_text_box((GetScreenWidth() - 128) / 4 * 2, GetScreenHeight() / 3, 64, 128, "Column (5 - 50)", column_string, id, 1); // column input

	int valid_mine_count = row * column - 9;
	if (valid_mine_count < 0)
		valid_mine_count = 0;

	draw_text_box((GetScreenWidth() - 128) / 4 * 3, GetScreenHeight() / 3, 64, 128, "Mine Count (1 - " + std::to_string(valid_mine_count) + ")", mines_string, id, 2); // mine count input

	int key = GetKeyPressed(); // arrow key box movement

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

	// try catch input handeling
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

	// error massages
	if (!row_valid) // row
	{
		std::string text = "Invalid Row count entered ( 5 - 50)";
		int text_size = MeasureText(text.c_str(), 30.0f);

		DrawText(text.c_str(), (GetScreenWidth() - text_size) / 2, GetScreenHeight() / 5 * 3 + 64, 30.0f, RED);
	}

	if (!column_valid) // column
	{
		std::string text = "Invalid Column count entered ( 5 - 50)";
		int text_size = MeasureText(text.c_str(), 30.0f);

		DrawText(text.c_str(), (GetScreenWidth() - text_size) / 2, GetScreenHeight() / 5 * 3 + 96, 30.0f, RED);
	}

	if (!mines_valid) // mines
	{
		std::string text = "Invalid Mine count entered ( 1 - " + std::to_string(valid_mine_count) + " )";
		int text_size = MeasureText(text.c_str(), 30.0f);

		DrawText(text.c_str(), (GetScreenWidth() - text_size) / 2, GetScreenHeight() / 5 * 3 + 128, 30.0f, RED);
	}

	// start button
	if (draw_button_box((GetScreenWidth() - 256) / 2, GetScreenHeight() / 5 * 3, 64, 256, "START")) 
	{
		// range handeling
		if (row < 5 || row > 50)
			row_valid = false;
		else
			row_valid = true;

		if (column < 5 || column > 50)
			column_valid = false;
		else
			column_valid = true;

		if (mines < 1 || mines > valid_mine_count)
			mines_valid = false;
		else
			mines_valid = true;

		if (row_valid && column_valid && mines_valid)
			return true;
	}

	return false;
}

// ================================================================================================

void update_camera_offset(Camera2D& camera)
{
	constexpr float HUD_HEIGHT = 192.0f;

	camera.offset.x = GetScreenWidth() / 2.0f;
	camera.offset.y = HUD_HEIGHT + (GetScreenHeight() - HUD_HEIGHT) / 2.0f;
}

// ================================================================================================

int HUD(int mine_count, int time_elapsed, bool is_over)
{
	std::string mines = std::to_string(mine_count);
	static int time;

	if (!is_over)
		time = time_elapsed == -1 ? 0 : GetTime() - time_elapsed;
	
	std::string seconds = std::to_string(time);

	Rectangle rect;
	rect.x = 0;
	rect.y = 0;
	rect.width = GetScreenWidth();
	rect.height = 192;

	DrawRectangleRec(rect, GRAY);
	DrawRectangleLinesEx(rect, 2, DARKGRAY);

	draw_text_box((GetScreenWidth() - 64) / 5, (192 - 64) / 2.0f, 64, 64, "Mines", mines);
	draw_text_box((GetScreenWidth() - 64) / 5 * 4, (192 - 64) / 2.0f, 64, 64, "Time Elapsed", seconds);

	int id = -1;

	if (draw_button_box((GetScreenWidth() - 128) / 5 * 2, (192 - 128) / 2, 128, 128, "Restart"))
		id = 0;

	if (draw_button_box((GetScreenWidth() - 128) / 5 * 3, (192 - 128) / 2, 128, 128, "Go Back"))
		id = 1;

	return id;
}