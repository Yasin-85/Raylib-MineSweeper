#pragma once

#include <vector>
#include <functional>
#include <raylib.h>
#include <queue>

#include "Tile.h"

class Mine_Field
{
private:

	std::vector<std::vector<Tile>> field;
	int num_row, num_column; // num_row and num_column are not 0 based index so remember to -1 them
	int mine_count;

	bool game_over{ false };

	Texture2D tile_texture[14]; // 0 is blank, 9 is mine, 10 is flag, 11 is unrevealed, 12 is false_flag, 13 is killing_mine

public:

	const std::vector<std::vector<Tile>>& get_field();
	int get_num_row();
	int get_num_column();
	int get_mine_count();

	void set_num_row(int rows);
	void set_num_column(int columns);
	void set_mine_count(int mines);

	void cycle_around_tile(int row, int column, std::function<void(int row, int column)> lambda_function);
	void random_mine_placement(int revealed_rew, int revealed_column);
	void tile_is_clicked(int row, int column);
	void reveal_tile(int row, int column);
	void chord_tile(int row, int column);
	void reveal_all_bombs();
	void flag_tile(int row, int column);
	void game_is_over(Tile& tile);

	// draw functions
	void draw_tile(int row, int column);
	void draw_field();

	void load_textures();
	void unload_textures();
	Mine_Field(int row, int column, int mines);
	~Mine_Field();

};