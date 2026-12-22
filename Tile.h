#pragma once

class Tile
{
private:

	int adjacent_mines{ 0 };
	int adjacent_flags{ 0 };
	bool is_mine{ 0 };
	bool is_killing_mine{ 0 };
	bool is_flagged{ 0 };
	bool is_false_flagged{ 0 };
	bool is_revealed{ 0 };

public:

	int get_adjacent_mines();
	int get_adjacent_flags();
	bool get_is_mine();
	bool get_is_killing_mine();
	bool get_is_flagged();
	bool get_is_false_flagged();
	bool get_is_revealed();

	void set_adjacent_mines(int mines);
	void set_adjacent_flags(int flags);
	void set_is_mine(bool new_is_mine);
	void set_is_killing_mine(bool new_is_killing_mine);
	void set_is_flagged(bool new_is_flagged);
	void set_is_false_flagged(bool new_is_false_flagged);
	void set_is_revealed(bool new_is_revealed);

	bool flip_flag_bool();
	void increment_adjacent_mines();
	void increment_adjacent_flags();
	void decrement_adjacent_flags();

	void reset_tile();

	Tile();

};