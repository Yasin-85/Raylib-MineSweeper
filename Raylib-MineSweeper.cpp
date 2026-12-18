#include <raylib.h>
#include <iostream>

#include "Mine_Field.h"

int main()
{
	InitWindow(800, 600, "Test");
	SetTargetFPS(60);

	Mine_Field mine_field(37, 50, 100);
	mine_field.random_mine_placement(5, 5);

	while (!WindowShouldClose())
	{
		// update



		// draw
		BeginDrawing();

		ClearBackground(RAYWHITE);

		mine_field.draw_field();

		EndDrawing();
	}

	CloseWindow();
}