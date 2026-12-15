#ifndef WORD_TIC_TAC_TOE_H
#define WORD_TIC_TAC_TOE_H

 
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <fstream>
#include <vector>

class WordBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    static std::vector<std::string> words; // reads the dictionary once and keeps a copy of all the words
    bool find_word(const std::string& word) const;

public:
    WordBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};


class WordMinimax : public bgf::Player<char>
{
    private:
        int minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing, int alpha, int beta)const;
    public:
        WordMinimax(std::string name, char symbol);

        std::optional<bgf::Move<char>> choose_move() override;
};


class WordConsoleUI : public bgf::ConsoleUI<char> {
public:
    WordConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

#endif
