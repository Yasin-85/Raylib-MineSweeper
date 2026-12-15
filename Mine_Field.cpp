#include "Mine_Field.h"

#include <stdexcept>
#include <string>
#include <raylib.h>
#include <cmath>
#include <algorithm>

const std::vector<std::vector<Tile>>& Mine_Field::get_field()
{
	return field;
}

int Mine_Field::get_num_row()
{
	return num_row;
}

int Mine_Field::get_num_column()
{
	return num_column;
}

int Mine_Field::get_mine_count()
{
	return mine_count;
}

// ================================================================================================

void Mine_Field::set_num_row(int rows)
{
	if (rows > 2 && rows < 51)
		num_row = rows;

	else
		throw std::invalid_argument("invalid rows entered (0 - 50)");
}

void Mine_Field::set_num_column(int columns)
{
	if (columns > 2 && columns < 51)
		num_column = columns;

	else
		throw std::invalid_argument("invalid columns entered (0 - 50)");
}

void Mine_Field::set_mine_count(int mines)
{
	if (mines > 0 && mines < (num_row * num_column))
		mine_count = mines;

	else
		throw std::invalid_argument("invalid mines entered (0 - " + std::to_string(num_row * num_column) + ")");
}

// ================================================================================================

void Mine_Field::random_mine_placement(int revealed_row, int revealed_column)
{
	// calculating the different ranges between the revealed tile and how many mines each side should have
	int revealed_index = revealed_row * num_column + revealed_column;
	int total_tiles = num_row * num_column;

	int first_range_size = revealed_index;
	int second_range_size = total_tiles - revealed_index - 1;

	// using max because the first range must have at least some amount to allow the second range handle the rest for example
	// you have 10 mines, and the second range has room for only 7, You must put at least 3 mines in the first range.
	int min_first_mine = std::max(0, mine_count - second_range_size);

	// must not exceed the amount of total mines or how much the first range can handle
	int max_mines_first = std::min(mine_count, first_range_size);

	// devide the mines between the two sections (before revealed tile and after it)
	int devided_mine_count = GetRandomValue(min_first_mine, max_mines_first);

	// loading sequences
	int* sequence1 = nullptr;
	int* sequence2 = nullptr;

	if (devided_mine_count > 0)
		sequence1 = LoadRandomSequence(devided_mine_count, 0, revealed_index - 1);

	if (mine_count - devided_mine_count > 0)
		sequence2 = LoadRandomSequence(mine_count - devided_mine_count, revealed_index + 1, total_tiles - 1);

	// checking to see if loading random sequence has failed or no
	if (sequence1 == nullptr && devided_mine_count > 0 || sequence2 == nullptr && mine_count - devided_mine_count > 0)
	{
		UnloadRandomSequence(sequence1);
		UnloadRandomSequence(sequence2);
		throw std::runtime_error("random sequence loader failed");
	}

	// first half of the mines from (0, 0) to (revealed_row, revealed_column)
	for (int i = 0; i < devided_mine_count; i++)
	{
		int row = sequence1[i] / num_column;
		int column = sequence1[i] % num_column;

		field[row][column].set_is_mine(true);

		// incrementing adjacent tile's mine count
		for (int j = -1; j < 2; j++)
		{
			for (int k = -1; k < 2; k++)
			{
				// the mine itself
				if (j == 0 && k == 0)
					continue;

				// row out of bounds
				if (row + j >= num_row || row + j < 0)
					continue;

				// column out of bounds
				if (column + k >= num_column || column + k < 0)
					continue;

				field[row + j][column + k].increment_adjacent_mines();
			}
		}
	}

	// second half of the mines from (revealed_row, revealed_column) to (num_row, num_column)
	for (int i = 0; i < mine_count - devided_mine_count; i++)
	{
		int row = sequence2[i] / num_column;
		int column = sequence2[i] % num_column;

		field[row][column].set_is_mine(true);

		// incrementing adjacent tile's mine count
		for (int j = -1; j < 2; j++)
		{
			for (int k = -1; k < 2; k++)
			{
				// the mine itself
				if (j == 0 && k == 0)
					continue;

				// row out of bounds
				if (row + j >= num_row || row + j < 0)
					continue;

				// column out of bounds
				if (column + k >= num_column || column + k < 0)
					continue;

				field[row + j][column + k].increment_adjacent_mines();
			}
		}
	}

	UnloadRandomSequence(sequence1);
	UnloadRandomSequence(sequence2);
}

// ================================================================================================

Mine_Field::Mine_Field(int row, int column, int mines)
{
	set_num_row(row);
	set_num_column(column);
	set_mine_count(mines);

	field.reserve(row);

	for (auto& v : field)
	{
		v.reserve(column);
	}
}
