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
	int revealed_tile;
	int flag_count;

	bool game_over{ false };
	bool first_click{ true }; // is this click going to the first one aka the board is still blank

	Texture2D tile_texture[14]; // 0 is blank, 9 is mine, 10 is flag, 11 is unrevealed, 12 is false_flag, 13 is killing_mine

public:

	const std::vector<std::vector<Tile>>& get_field();
	int get_num_row();
	int get_num_column();
	int get_mine_count();
	bool get_game_over();
	bool get_first_click();
	int get_revealed_tile();
	int get_flag_count();

	void set_num_row(int rows);
	void set_num_column(int columns);
	void set_mine_count(int mines);
	void set_game_over(bool is_game_over);
	void set_first_click(bool is_first_click);
	void set_revealed_tile(int tiles_revealed);
	void set_flag_count(int flags);

	void cycle_around_tile(int row, int column, std::function<void(int row, int column)> lambda_function);
	void random_mine_placement(int revealed_rew, int revealed_column, int& elapsed_time);
	void tile_is_clicked(int row, int column, int& elapsed_time);
	void reveal_tile(int row, int column, int& elapsed_time);
	void increment_revealed_tile();
	void chord_tile(int row, int column, int& elapsed_time);
	void reveal_all_bombs();
	void flag_all_bombs();
	void flag_tile(int row, int column);
	void increment_flag_count();
	void decremen_flag_count();
	void game_is_over(Tile& tile);
	void game_is_over();
	void reset_game();

	// draw functions
	void draw_tile(int row, int column);
	void draw_field();

	void load_textures();
	void unload_textures();

	Mine_Field(int row, int column, int mines);
	~Mine_Field();

};