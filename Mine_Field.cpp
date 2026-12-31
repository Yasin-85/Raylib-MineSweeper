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

bool Mine_Field::get_game_over()
{
	return game_over;
}

bool Mine_Field::get_first_click()
{
	return first_click;
}

int Mine_Field::get_revealed_tile()
{
	return revealed_tile;
}

int Mine_Field::get_flag_count()
{
	return flag_count;
}

// ================================================================================================

void Mine_Field::set_num_row(int rows)
{
	if (rows > 4 && rows < 51)
		num_row = rows;

	else
		throw std::invalid_argument("invalid rows entered (5 - 50)");
}

void Mine_Field::set_num_column(int columns)
{
	if (columns > 4 && columns < 51)
		num_column = columns;

	else
		throw std::invalid_argument("invalid columns entered (5 - 50)");
}

void Mine_Field::set_mine_count(int mines)
{
	if (mines > 0 && mines < (num_row * num_column - 10))
		mine_count = mines;

	else
		throw std::invalid_argument("invalid mines entered (1 - " + std::to_string(num_row * num_column - 9) + ")");
}

void Mine_Field::set_game_over(bool is_game_over)
{
	game_over = is_game_over;
}

void Mine_Field::set_first_click(bool is_first_click)
{
	first_click = is_first_click;
}

void Mine_Field::set_revealed_tile(int tiles_revealed)
{
	if (tiles_revealed <= (num_column * num_row) - mine_count)
	{
		revealed_tile = tiles_revealed;
	}
	else
	{
		throw std::runtime_error("invalid tiles revealed");
	}
}

void Mine_Field::set_flag_count(int flags)
{
	if (flags >= 0 && flags <= num_row * num_column)
	{
		flag_count = flags;
	}
	else
	{
		throw std::runtime_error("invalid flag count");
	}
}

// ================================================================================================

void Mine_Field::cycle_around_tile(int row, int column, std::function<void(int row, int column)> lambda_function)
{
	for (int i = -1; i < 2; i++)
	{
		for (int j = -1; j < 2; j++)
		{
			// the mine itself
			if (i == 0 && j == 0)
				continue;

			// row out of bounds
			if (row + i >= num_row || row + i < 0)
				continue;

			// column out of bounds
			if (column + j >= num_column || column + j < 0)
				continue;

			lambda_function(row + i, column + j);
		}
	}
}

void Mine_Field::random_mine_placement(int revealed_row, int revealed_column, int& elapsed_time)
{
	std::vector<int> available_tiles;

	// going through every tile in the field
	for (int row = 0; row < num_row; row++)
	{
		for (int column = 0; column < num_column; column++)
		{
			// skipping the revealed tile and all tiles around it to guarantee the first tile has 0 adjacent mines
			if (std::abs(row - revealed_row) <= 1 &&
				std::abs(column - revealed_column) <= 1)
				continue;

			// converting the row and column into a single index and adding it to the available tiles
			available_tiles.push_back(row * num_column + column);
		}
	}

	if (mine_count > available_tiles.size())
		throw std::runtime_error("not enough available tiles");

	int* sequence = LoadRandomSequence(mine_count, 0, static_cast<int>(available_tiles.size()) - 1);

	if (sequence == nullptr)
		throw std::runtime_error("random sequence loader failed");

	for (int i = 0; i < mine_count; i++)
	{
		// using the random index to get the actual tile index from the available tiles list
		int tile_index = available_tiles[sequence[i]];

		int row = tile_index / num_column;
		int column = tile_index % num_column;

		field[row][column].set_is_mine(true);

		// incrementing adjacent tile's mine count
		cycle_around_tile(row, column, [this](int row, int column) {this->field[row][column].increment_adjacent_mines();});
	}

	UnloadRandomSequence(sequence);

	elapsed_time = GetTime();
	reveal_tile(revealed_row, revealed_column, elapsed_time);
}

void Mine_Field::tile_is_clicked(int row, int column, int& elapsed_time)
{
	Tile& tile = field[row][column];

	if (first_click)
	{
		first_click = false;
		random_mine_placement(row, column, elapsed_time);
		return;
	}

	if (tile.get_is_revealed())
	{
		chord_tile(row, column, elapsed_time);
	}
	else
	{
		reveal_tile(row, column, elapsed_time);
	}
}

void Mine_Field::reveal_tile(int row, int column, int& elapsed_time)
{
	// skip on being flagged or already revealed
	if (field[row][column].get_is_flagged() || field[row][column].get_is_revealed())
		return;

	// creating a queue to store tiles that need to be revealed
	std::queue<Vector2> tiles_to_reveal;

	// adding the initially selected tile to the queue
	tiles_to_reveal.push({ (float)column, (float)row });

	// going through the queue until there are no more tiles to reveal
	while (!tiles_to_reveal.empty())
	{
		// getting the next tile from the queue
		Vector2 current_tile = tiles_to_reveal.front();
		tiles_to_reveal.pop();

		int current_row = (int)current_tile.y;
		int current_column = (int)current_tile.x;

		Tile& tile = field[current_row][current_column];

		if (tile.get_is_revealed())
			continue;

		tile.set_is_revealed(true);
		increment_revealed_tile();

		if (tile.get_is_mine())
		{
			// game over logic
			elapsed_time = GetTime();
			game_is_over(tile);
			continue;
		}

		if (revealed_tile == (num_column * num_row) - mine_count)
		{
			elapsed_time = GetTime();
			game_is_over();
			continue;
		}

		if (tile.get_adjacent_mines() == 0)
		{
			// adding all neighbouring tiles to the queue
			cycle_around_tile(current_row, current_column, [this, &tiles_to_reveal](int row, int column)
				{
					Tile& tile = field[row][column];
					if (!tile.get_is_revealed())
						tiles_to_reveal.push({ (float)column, (float)row });
				});
		}
	}
}

void Mine_Field::increment_revealed_tile()
{
	set_revealed_tile(revealed_tile + 1);
}

void Mine_Field::chord_tile(int row, int column, int& elapsed_time)
{
	Tile& tile = field[row][column];

	if (!tile.get_is_revealed())
		return;

	if (tile.get_adjacent_flags() != tile.get_adjacent_mines())
		return;

	cycle_around_tile(row, column, [this, &elapsed_time](int row, int column) {reveal_tile(row, column, elapsed_time);});
}

void Mine_Field::reveal_all_bombs()
{
	for (int i = 0; i < num_row; i++)
	{
		for (int j = 0; j < num_column; j++)
		{
			Tile& tile = field[i][j];
			if (tile.get_is_mine())
			{
				tile.set_is_revealed(true);
			}
		}
	}
}

void Mine_Field::flag_all_bombs()
{
	for (int i = 0; i < num_row; i++)
	{
		for (int j = 0; j < num_column; j++)
		{
			Tile& tile = field[i][j];
			if (tile.get_is_mine())
			{
				tile.set_is_flagged(true);
			}
		}
	}
}

void Mine_Field::flag_tile(int row, int column)
{
	Tile& tile = field[row][column];

	if (tile.get_is_revealed())
		return;

	if (tile.flip_flag_bool())
	{
		cycle_around_tile(row, column, [this](int row, int column) {field[row][column].increment_adjacent_flags();});
		increment_flag_count();
	}
	else
	{
		cycle_around_tile(row, column, [this](int row, int column) {field[row][column].decrement_adjacent_flags();});
		decremen_flag_count();
	}
}

void Mine_Field::increment_flag_count()
{
	set_flag_count(flag_count + 1);
}

void Mine_Field::decremen_flag_count()
{
	set_flag_count(flag_count - 1);
}

void Mine_Field::game_is_over(Tile& tile)
{
	game_over = true;
	first_click = true;
	revealed_tile = 0;
	tile.set_is_killing_mine(true);
	reveal_all_bombs();
}

void Mine_Field::game_is_over()
{
	game_over = true;
	first_click = true;
	revealed_tile = 0;
	flag_all_bombs();
}

void Mine_Field::reset_game()
{
	game_over = false;  
	first_click = true;
	set_flag_count(0);

	field.clear();
	field.resize(num_row);

	for (auto& v : field)
	{
		v.resize(num_column);
	}
}

// ================================================================================================

void Mine_Field::draw_tile(int row, int column)
{
	Tile& tile = field[row][column];
	int pos_x = 16 * column;
	int pos_y = 16 * row;

	if (tile.get_is_false_flagged() && game_over)
	{
		DrawTexture(tile_texture[12], pos_x, pos_y, WHITE);
		return;
	}

	if (tile.get_is_flagged())
	{
		DrawTexture(tile_texture[10], pos_x, pos_y, WHITE);
		return;
	}

	if (!tile.get_is_revealed())
	{
		DrawTexture(tile_texture[11], pos_x, pos_y, WHITE);
		return;
	}

	if (tile.get_is_killing_mine())
	{
		DrawTexture(tile_texture[13], pos_x, pos_y, WHITE);
		return;
	}

	if (tile.get_is_mine())
	{
		DrawTexture(tile_texture[9], pos_x, pos_y, WHITE);
		return;
	}

	switch (tile.get_adjacent_mines())
	{
	case 0:
		DrawTexture(tile_texture[0], pos_x, pos_y, WHITE);
		return;

	case 1:
		DrawTexture(tile_texture[1], pos_x, pos_y, WHITE);
		return;

	case 2:
		DrawTexture(tile_texture[2], pos_x, pos_y, WHITE);
		return;

	case 3:
		DrawTexture(tile_texture[3], pos_x, pos_y, WHITE);
		return;

	case 4:
		DrawTexture(tile_texture[4], pos_x, pos_y, WHITE);
		return;

	case 5:
		DrawTexture(tile_texture[5], pos_x, pos_y, WHITE);
		return;

	case 6:
		DrawTexture(tile_texture[6], pos_x, pos_y, WHITE);
		return;

	case 7:
		DrawTexture(tile_texture[7], pos_x, pos_y, WHITE);
		return;

	case 8:
		DrawTexture(tile_texture[8], pos_x, pos_y, WHITE);
		return;

	default:
		throw std::runtime_error("invalid adjacent mines count");
		break;
	}

}

void Mine_Field::draw_field()
{
	for (int i = 0; i < num_row; i++)
	{
		for (int j = 0; j < num_column; j++)
		{
			draw_tile(i, j);
		}
	}
}

// ================================================================================================

void Mine_Field::load_textures()
{
	tile_texture[0] = LoadTexture("Graphics/empty0.png");
	tile_texture[1] = LoadTexture("Graphics/empty1.png");
	tile_texture[2] = LoadTexture("Graphics/empty2.png");
	tile_texture[3] = LoadTexture("Graphics/empty3.png");
	tile_texture[4] = LoadTexture("Graphics/empty4.png");
	tile_texture[5] = LoadTexture("Graphics/empty5.png");
	tile_texture[6] = LoadTexture("Graphics/empty6.png");
	tile_texture[7] = LoadTexture("Graphics/empty7.png");
	tile_texture[8] = LoadTexture("Graphics/empty8.png");
	tile_texture[9] = LoadTexture("Graphics/mine.png");
	tile_texture[10] = LoadTexture("Graphics/flag.png");
	tile_texture[11] = LoadTexture("Graphics/default.png");
	tile_texture[12] = LoadTexture("Graphics/false_flag.png");
	tile_texture[13] = LoadTexture("Graphics/killing_mine.png");
}

void Mine_Field::unload_textures()
{
	for (int i = 0; i < 14; i++)
	{
		UnloadTexture(tile_texture[i]);
	}
}

Mine_Field::Mine_Field(int row, int column, int mines)
{
	set_num_row(row);
	set_num_column(column);
	set_mine_count(mines);

	field.resize(row);

	for (auto& v : field)
	{
		v.resize(column);
	}

	load_textures();
}

Mine_Field::~Mine_Field()
{
	unload_textures();
}
