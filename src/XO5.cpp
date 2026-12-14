#include "XO5.h"


// ==================== XO5Board ====================

XO5Board::XO5Board()
    : bgf::Board<char>(5, 5, BLANK) {
}

bool XO5Board::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool XO5Board::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}


int XO5Board::calculate_symbol_score(char s) const
{
    int score = 0;

    for (int i = 0; i < 5; i++) 
    {
        for (int j = 0; j < 3; j++)
        {
            if (board[i][j] == s && board[i][j + 1] == s && board[i][j + 2] == s) 
                score++;

            if (board[j][i] == s && board[j + 1][i] == s && board[j + 2][i] == s)
                score++;
        }
    }

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (board[i][j] == s && board[i + 1][j + 1] == s && board[i + 2][j + 2] == s)
                score++;

            if (board[i][columns - j - 1] == s && board[i + 1][columns - j - 2] == s && board[i + 2][columns - j -3] == s)
                score++;
        }
    }

    return score;
}


bool XO5Board::is_win(const bgf::Player<char>& player) const 
{
    char s = player.get_symbol(), opp = (s == 'X') ? 'O' : 'X';
    
    return (n_moves == 24 && (calculate_symbol_score(s) > calculate_symbol_score(opp)));
}


bool XO5Board::is_lose(const bgf::Player<char>& player) const
{
    char s = player.get_symbol(), opp = (s == 'X') ? 'O' : 'X';

    return (n_moves == 24 && (calculate_symbol_score(s) < calculate_symbol_score(opp)));
}


bool XO5Board::is_draw(const bgf::Player<char>& player) const {
    return (n_moves == 24 && !is_win(player) && !is_lose(player));
}

std::unique_ptr<bgf::Board<char>> XO5Board::clone() const {
    return std::make_unique<XO5Board>(*this);
}

std::vector<bgf::Move<char>> XO5Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(25 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}


// ==================== XO5Minimax ======================

char XO5Minimax::get_opponent_symbol() const
{
    return (this->symbol == 'X') ? 'O' : 'X';
}

XO5Minimax::XO5Minimax(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

int XO5Minimax::minimax(XO5Board& board, int depth, bool is_maximizing, int alpha, int beta, bgf::Player<char> &self_probe, bgf::Player<char> &opponent_probe) const 
{
    if (board.is_win(self_probe)) return 1000;
    if (board.is_win(opponent_probe)) return  -1000;
    if (board.is_draw(self_probe)) return 0; 
    if (!depth)
    {
        return (board.calculate_symbol_score(self_probe.get_symbol()) - board.calculate_symbol_score(opponent_probe.get_symbol()));
    }

    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : board.get_valid_moves(this->symbol)) {
            board.update_board(move);
            best_score = std::max(best_score, minimax(board, depth - 1, false, alpha, beta, self_probe, opponent_probe));
            board.undo_move(move);

            alpha = std::max(best_score, alpha);
            if (alpha >= beta) break;
        }
        return best_score;
    }
    else {
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : board.get_valid_moves(opponent_probe.get_symbol())) {
            board.update_board(move);
            best_score = std::min(best_score, minimax(board, depth - 1, true, alpha, beta, self_probe, opponent_probe));
            board.undo_move(move);

            beta = std::min(best_score, beta);
            if (beta <= alpha) break;
        }
        return best_score;
    }
}
 
std::optional<bgf::Move<char>> XO5Minimax::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int alpha = std::numeric_limits<int>::min();
    int beta = std::numeric_limits<int>::max();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    XO5Board &br = dynamic_cast<XO5Board&>(*sim_board);
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opponent_probe("opp", get_opponent_symbol(), bgf::PlayerType::HUMAN);

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = minimax(br, 5, false, alpha, beta, self_probe, opponent_probe);
        sim_board->undo_move(move);

        if (score > alpha) {
            alpha = score;
            best_move = move;
        }
    }

    return best_move;
}


// ==================== XO5ConsoleUI ====================

XO5ConsoleUI::XO5ConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> XO5ConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<XO5Minimax>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> XO5ConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
