#include "Mine_Field.h"

#include <stdexcept>
#include <string>
#include <raylib.h>
#include <cmath>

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

void Mine_Field::random_mine_placement()
{
    int* sequence = LoadRandomSequence(mine_count, 0, num_row * num_column - 1);

    if (sequence == nullptr)
    {
        UnloadRandomSequence(sequence);
        throw std::runtime_error("random sequence loader failed");
    }

    for (int i = 0; i < mine_count; i++)
    {
        int row = sequence[i] / num_column;
        int column = sequence[i] % num_column;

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

    UnloadRandomSequence(sequence);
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
