#include "SU_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== SU_Board ====================

SU_Board::SU_Board()
    : bgf::Board<char>(3, 3, BLANK) {
}

int SU_Board::count_sus_through(int x, int y) const {
    auto is_sus = [this](int r0, int c0, int r1, int c1, int r2, int c2) {
        return board[r0][c0] == 'S' && board[r1][c1] == 'U' && board[r2][c2] == 'S';
    };

    int count = 0;
    if (is_sus(x, 0, x, 1, x, 2)) ++count;                // row
    if (is_sus(0, y, 1, y, 2, y)) ++count;                // column
    if (x == y && is_sus(0, 0, 1, 1, 2, 2)) ++count;      // main diagonal
    if (x + y == 2 && is_sus(0, 2, 1, 1, 2, 0)) ++count;  // anti-diagonal
    return count;
}

bool SU_Board::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;

   
    (sym == 'S' ? score_S : score_U) += count_sus_through(x, y);
    return true;
}

bool SU_Board::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }


    (board[x][y] == 'S' ? score_S : score_U) -= count_sus_through(x, y);

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool SU_Board::is_win(const bgf::Player<char>& player) const {
    char me = player.get_symbol();
    char other = (me == 'S') ? 'U' : 'S';
    return n_moves == 9 && get_score(me) > get_score(other);
}

bool SU_Board::is_lose(const bgf::Player<char>& player) const {
    char me = player.get_symbol();
    char other = (me == 'S') ? 'U' : 'S';
    return n_moves == 9 && get_score(me) < get_score(other);
}

bool SU_Board::is_draw(const bgf::Player<char>&) const {
    return n_moves == 9 && score_S == score_U;
}

std::unique_ptr<bgf::Board<char>> SU_Board::clone() const {
    return std::make_unique<SU_Board>(*this);
}

std::vector<bgf::Move<char>> SU_Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// ==================== SU_MinimaxPlayer ====================

SU_MinimaxPlayer::SU_MinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char SU_MinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'S') ? 'U' : 'S';
}

int SU_MinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 10 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 10;
    if (sim_board.is_draw(self_probe)) return 0;

    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            best_score = std::max(best_score, minimax(sim_board, depth + 1, false));
            sim_board.undo_move(move);
        }
        return best_score;
    }
    else {
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            best_score = std::min(best_score, minimax(sim_board, depth + 1, true));
            sim_board.undo_move(move);
        }
        return best_score;
    }
}

std::optional<bgf::Move<char>> SU_MinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

// ==================== SU_ConsoleUI ====================

SU_ConsoleUI::SU_ConsoleUI(std::shared_ptr<const SU_Board> board)
    : bgf::ConsoleUI<char>(3), score_board(std::move(board)) {
}

void SU_ConsoleUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
    bgf::ConsoleUI<char>::display_board_matrix(matrix);
    std::cout << "Score  S: " << score_board->get_score('S')
        << "   U: " << score_board->get_score('U') << "\n";
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> SU_ConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<SU_MinimaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    // Build in order so Player S is always asked first
    auto player_s = create_player("Player S", 'S');
    auto player_u = create_player("Player U", 'U');
    return { player_s, player_u };
}

std::optional<bgf::Move<char>> SU_ConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter row and column (0 to 5): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 5: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}

int main() {
    auto board = std::make_shared<SU_Board>();
    auto ui = std::make_shared<SU_ConsoleUI>(board);
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}