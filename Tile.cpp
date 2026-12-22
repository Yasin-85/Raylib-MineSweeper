#include "Tile.h"

#include <stdexcept>

int Tile::get_adjacent_mines()
{
	return adjacent_mines;
}

int Tile::get_adjacent_flags()
{
	return adjacent_flags;
}

bool Tile::get_is_mine()
{
	return is_mine;
}

bool Tile::get_is_killing_mine()
{
	return is_killing_mine;
}

bool Tile::get_is_flagged()
{
	return is_flagged;
}

bool Tile::get_is_false_flagged()
{
	return is_false_flagged;
}

bool Tile::get_is_revealed()
{
	return is_revealed;
}

// ================================================================================================

void Tile::set_adjacent_mines(int mines)
{
	if (mines > -1 && mines < 9)
		adjacent_mines = mines;

	else
		throw std::invalid_argument("invalid adjacent mines entered, (0 - 8)");
}

void Tile::set_adjacent_flags(int flags)
{
	if (flags > -1 && flags < 9)
		adjacent_flags = flags;

	else
		throw std::invalid_argument("invalid adjacent flags entered, (0 - 8)");

}

void Tile::set_is_mine(bool new_is_mine)
{
	is_mine = new_is_mine;
}

void Tile::set_is_killing_mine(bool new_is_killing_mine)
{
	is_killing_mine = new_is_killing_mine;
}

void Tile::set_is_flagged(bool new_is_flagged = 0)
{
	is_flagged = new_is_flagged;
}

void Tile::set_is_false_flagged(bool new_is_false_flagged)
{
	is_false_flagged = new_is_false_flagged;
}

void Tile::set_is_revealed(bool new_is_revealed = 0)
{
	is_revealed = new_is_revealed;
}

// ================================================================================================

bool Tile::flip_flag_bool()
{
	is_flagged = not is_flagged;

	if (!is_mine)
		set_is_false_flagged(is_flagged);

	return is_flagged;
}

void Tile::increment_adjacent_mines()
{
	set_adjacent_mines(adjacent_mines + 1);
}

void Tile::increment_adjacent_flags()
{
	set_adjacent_flags(adjacent_flags + 1);
}

void Tile::decrement_adjacent_flags()
{
	set_adjacent_flags(adjacent_flags - 1);
}

void Tile::reset_tile()
{
	adjacent_mines = 0;
	adjacent_flags = 0;
	is_mine = 0;
	is_killing_mine = 0;
	is_flagged = 0;
	is_false_flagged = 0;
	is_revealed = 0;
}

// ================================================================================================

Tile::Tile()
{
	reset_tile();
}