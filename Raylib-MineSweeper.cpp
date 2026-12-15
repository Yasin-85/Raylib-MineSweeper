#include <raylib.h>
#include <iostream>

int main()
{
	InitWindow(800, 600, "Test");
	SetTargetFPS(60);

	while (!WindowShouldClose())
	{
		// update



		// draw
		BeginDrawing();

		ClearBackground(RAYWHITE);

		EndDrawing();
	}

	CloseWindow();
}