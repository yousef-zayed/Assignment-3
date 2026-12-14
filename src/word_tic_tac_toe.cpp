#include "word_tic_tac_toe.h"
#include <iostream>
#include <algorithm>
#include <limits>

// ==================== WordBoard ====================

WordBoard::WordBoard() : bgf::Board<char>(3, 3, BLANK) {}


// calls a lambda function that opens the dictionary dic.txt and reads every line and saves it into temp then returns the vector
std::vector<std::string> WordBoard::words = []() {
    std::vector<std::string> temp;
    std::ifstream file("dic.txt");
    if (!file.is_open())
    {
        std::cerr << "Error: Could not open dic.txt" << std::endl;
    }

    std::string line;
    while (std::getline(file, line))
    {
        line.erase(0, line.find_first_not_of(" \t\r\n"));
        line.erase(line.find_last_not_of(" \t\r\n") + 1);

        if (!line.empty())
            temp.push_back(line);
    }

    file.close();
    return temp;
}();

bool WordBoard::update_board(const bgf::Move<char>& move) {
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

bool WordBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}


// searches the vector for the word
bool WordBoard::find_word(const std::string& word) const
{
    return std::find(words.begin(), words.end(), word) != words.end();
}


// player wins if he formed a valid word in this move, whether in a row/column/diagonal
// it also checks for both ends of row/column/diagonal meaning in a row as "T A B" it checks "TAB" abd "BAT".
bool WordBoard::is_win(const bgf::Player<char>& player) const 
{
    if (n_moves < 3) return false;

    for (int i = 0; i < 3; ++i) 
    {
        std::string row, col, rev_row, rev_col;
        for (int j = 0; j < 3; j++) 
        {
            row.push_back(board[i][j]);
            rev_row.push_back(board[i][2 - j]);
            col.push_back(board[j][i]);
            rev_col.push_back(board[2 - j][i]);
        }

        if (find_word(row) || find_word(col) || find_word(rev_row) || find_word(rev_col)) return true;
    }

    std::string main, secondary, rev_main, rev_secondary; // main diagonal and secondary diagonal check

    main.push_back(board[0][0]);
    main.push_back(board[1][1]);
    main.push_back(board[2][2]);

    rev_main.push_back(board[2][2]);
    rev_main.push_back(board[1][1]);
    rev_main.push_back(board[0][0]);

    secondary.push_back(board[0][2]);
    secondary.push_back(board[1][1]);
    secondary.push_back(board[2][0]);

    rev_secondary.push_back(board[2][0]);
    rev_secondary.push_back(board[1][1]);
    rev_secondary.push_back(board[0][2]);

    return (find_word(main) || find_word(secondary) || find_word(rev_main) || find_word(rev_secondary));
}

bool WordBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> WordBoard::clone() const {
    return std::make_unique<WordBoard>(*this);
}

std::vector<bgf::Move<char>> WordBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);

    for (int i = 0; i < rows; ++i) 
    {
        for (int j = 0; j < columns; ++j) 
        {
            if (board[i][j] == BLANK) 
            {
                std::string alphabetic = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

                for (char c : alphabetic)
                    moves.emplace_back(i, j, c);
            }
        }
    }

    return moves;
}


// =================== WordMiniMax =======================

WordMinimax::WordMinimax(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

int WordMinimax::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing, int alpha, int beta) const 
{
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);

    if (sim_board.is_win(self_probe))
    {
        if (is_maximizing) return -1;
        else return 1;
    }
    if (sim_board.is_draw(self_probe) || depth == 0) return 0;

    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            best_score = std::max(best_score, minimax(sim_board, depth - 1, false, alpha, beta));
            sim_board.undo_move(move);

            alpha = std::max(best_score, alpha);
            if (alpha >= beta) break;
        }
        return best_score;
    }
    else {
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            best_score = std::min(best_score, minimax(sim_board, depth - 1, true, alpha, beta));
            sim_board.undo_move(move);

            beta = std::min(best_score, beta);
            if (beta <= alpha) break;
        }
        return best_score;
    }
}
 
std::optional<bgf::Move<char>> WordMinimax::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int alpha = std::numeric_limits<int>::min();
    int beta = std::numeric_limits<int>::max();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 1, false, alpha, beta);
        sim_board->undo_move(move);

        if (score > alpha) {
            alpha = score;
            best_move = move;
        }
    }

    return best_move;
}

// ==================== WordConsoleUI ====================

WordConsoleUI::WordConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> WordConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<WordMinimax>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("1st Player", 'a'),
        create_player("2nd Player", 'b')
    };
}

std::optional<bgf::Move<char>> WordConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    char c;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 2) and an alphabetical letter (a-z): ";

    while (!(std::cin >> x >> y >> c) || x < 0 || x > 2 || y < 0 || y > 2 || !isalpha(c)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2 and a valid letter: ";
    }

    return bgf::Move<char>(x, y, toupper(c));
}
