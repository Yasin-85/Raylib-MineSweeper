#pragma once

class Tile
{
private:

	int adjacent_mines;
	bool is_mine;
	bool is_flagged;
	bool is_revealed;

public:

	int get_adjacent_mines();
	bool get_is_mine();
	bool get_is_flagged();
	bool get_is_revealed();

	void set_adjacent_mines(int mines);
	void set_is_mine(bool new_is_mine);
	void set_is_flagged(bool new_is_flagged);
	void set_is_revelaed(bool new_is_revealed);

	void flip_flag_bool();
	void increment_adjacent_mines();

	Tile() = default;

};