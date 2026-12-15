#ifndef DIAMONDXO_H
#define DIAMONDXO_H

#include "BoardGame_Framework.h"
#include <utility>
#include <vector>
#include <array>
#include <memory>
#include <optional>
#include <string>

class diamondXO : public bgf::Board<char>
{
public:
    diamondXO();

    static bool is_playable(int r, int c);

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;

    bool undo_move(const bgf::Move<char> &move) override;

    bool update_board(const bgf::Move<char> &move) override;

    bool is_win(const bgf::Player<char> &player) const override;

    bool is_draw(const bgf::Player<char> &player) const override;
};

class diamonminmax : public bgf::Player<char>
{
private:
    char opponent_symbol() const;
    int minimax(bgf::Board<char> &board, int depth, int alpha, int beta, bool ai_turn) const;

public:
    diamonminmax(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};
class diamondUI : public bgf::ConsoleUI<char>
{
public:
    diamondUI();
    void display_board_matrix(const std::vector<std::vector<char>> &matrix) const override;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char> &player) override;
};

#endif
