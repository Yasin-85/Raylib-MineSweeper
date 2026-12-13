#include "Tile.h"

#include <stdexcept>

int Tile::get_adjacent_mines()
{
	return adjacent_mines;
}

bool Tile::get_is_mnine()
{
	return is_mine;
}

bool Tile::get_is_flagged()
{
	return is_flagged;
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

void Tile::set_is_mine(bool new_is_mine)
{
	is_mine = new_is_mine;
}

void Tile::set_is_flagged(bool new_is_flagged = 0)
{
	is_flagged = new_is_flagged;
}

void Tile::set_is_revelaed(bool new_is_revealed = 0)
{
	is_revealed = new_is_revealed;
}

// ================================================================================================

void Tile::increment_adjacent_mines()
{
	set_adjacent_mines(adjacent_mines + 1);
}

// ================================================================================================

Tile::Tile(int mines, bool new_is_mine)
{
	set_adjacent_mines(mines);
	set_is_mine(new_is_mine);
}
