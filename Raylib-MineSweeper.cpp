#include <raylib.h>
#include <iostream>

#include "Mine_Field.h"

Vector2 handle_mouse_input(int& mouse_key);

int main()
{
	InitWindow(800, 600, "Test");
	SetTargetFPS(60);

	Mine_Field mine_field(37, 50, 100);
	mine_field.random_mine_placement(5, 5);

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

			break;

		case -2: // zooming
			
			break;

		case -3: // no action

			break;
		}

		// draw
		BeginDrawing();

		ClearBackground(RAYWHITE);

		mine_field.draw_field();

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

	if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) // dragging cammera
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