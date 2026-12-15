#pragma once

#include <vector>

#include "Tile.h"

class Mine_Field
{
private:

	std::vector<std::vector<Tile>> field;
	// num_row and num_column are not 0 based index so remember to -1 them
	int num_row, num_column;
	int mine_count;

public:

	const std::vector<std::vector<Tile>>& get_field();
	int get_num_row();
	int get_num_column();
	int get_mine_count();

	void set_num_row(int rows);
	void set_num_column(int columns);
	void set_mine_count(int mines);

	void random_mine_placement(int revealed_rew, int revealed_column);

	Mine_Field(int row, int column, int mines);

};