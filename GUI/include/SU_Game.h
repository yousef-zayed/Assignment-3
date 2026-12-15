#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class SU_Board : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    int score_S = 0;
    int score_U = 0;

   
    int count_sus_through(int x, int y) const;

public:
    SU_Board();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    int get_score(char symbol) const { return symbol == 'S' ? score_S : score_U; }

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class SU_MinimaxPlayer : public bgf::Player<char> {
private:
    char opponent_symbol() const;
    int minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const;

public:
    SU_MinimaxPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};

class SU_ConsoleUI : public bgf::ConsoleUI<char> {
private:
    std::shared_ptr<const SU_Board> score_board;

public:
    explicit SU_ConsoleUI(std::shared_ptr<const SU_Board> board);

    void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};