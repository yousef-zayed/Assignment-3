#ifndef MEMORY_XO_H
#define MEMORY_XO_H
 
#include "BoardGame_Framework.h" // Your bgf header
#include <array>
#include <memory>
#include <optional>
#include <vector>

class MemoryXOBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    int calculate_symbol_score(char s) const;

public:
    MemoryXOBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};


class MemoryXOConsoleUI : public bgf::ConsoleUI<char> {
public:
    MemoryXOConsoleUI();

    void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

#endif
