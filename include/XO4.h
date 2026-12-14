#ifndef XO4_H
#define XO4_H
 
#include "BoardGame_Framework.h" // Your bgf header
#include <array>
#include <memory>
#include <optional>
#include <vector>

class XO4Board : public bgf::Board<char> {
    private:
    static constexpr char BLANK = ' ';

    public:
    XO4Board();
    
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    bool undo_move(const bgf::Move<char>& move) override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    
};

class XO4MinimaxPlayer : public bgf::Player<char> {
    private:
    char opponent_symbol() const;
    // Alpha beta pruning with fail-hard negamax insted of traditional minimax
    int negamax(bgf::Board<char>& sim_board, int depth, int alpha, int beta) const; 
    public:
    XO4MinimaxPlayer(std::string name, char symbol);
    
    std::optional<bgf::Move<char>> choose_move() override;
};

class XO4ConsoleUI : public bgf::ConsoleUI<char> {
    public:
    XO4ConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

#endif