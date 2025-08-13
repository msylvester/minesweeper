#ifndef MINESWEEPER_H
#define MINESWEEPER_H

#include <vector>

class Minesweeper {
private:
    struct Cell {
        bool is_mine;
        bool is_revealed;
        bool is_flagged;
        int adjacent_mines;
        
        Cell() : is_mine(false), is_revealed(false), is_flagged(false), adjacent_mines(0) {}
    };
    
    std::vector<std::vector<Cell>> board;
    int rows;
    int cols;
    int total_mines;
    int flags_used;
    bool game_over;
    bool game_won;
    
    void place_mines();
    void calculate_adjacent_mines();
    int count_adjacent_mines(int row, int col);
    void reveal_empty_cells(int row, int col);
    bool is_valid_position(int row, int col);
    
public:
    Minesweeper(int rows = 10, int cols = 10, int mines = 10);
    
    void reset_game();
    bool reveal_cell(int row, int col);
    bool flag_cell(int row, int col);
    bool unflag_cell(int row, int col);
    
    bool is_game_over() const;
    bool is_game_won() const;
    bool is_cell_revealed(int row, int col) const;
    bool is_cell_flagged(int row, int col) const;
    bool is_cell_mine(int row, int col) const;
    int get_adjacent_mines(int row, int col) const;
    
    int get_rows() const;
    int get_cols() const;
    int get_total_mines() const;
    int get_flags_used() const;
    int get_remaining_flags() const;
    
    void print_board() const;
    void print_debug_board() const;
};

#endif