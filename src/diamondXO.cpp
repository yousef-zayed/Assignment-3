#include "BoardGame_Framework.h"
#include "diamondXO.h"
#include <iostream>
#include <iomanip>
#include <memory>
#include <string>
#include <limits>
#include <algorithm>
#include <cstdlib>

diamondXO::diamondXO()
    : bgf::Board<char>(7, 7, ' ') {}

bool diamondXO::is_playable(int r, int c)
{
    return r >= 0 && r < 7 && c >= 0 && c < 7 &&
           std::abs(r - 3) + std::abs(c - 3) <= 3;
}

std::vector<bgf::Move<char>> diamondXO::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;
    moves.reserve(25);

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < columns; j++)
        {
            if (is_playable(i, j) && board[i][j] == ' ')
            {
                moves.emplace_back(i, j, symbol);
            }
        }
    }

    return moves;
}

bool diamondXO::update_board(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!is_playable(x, y) || board[x][y] != ' ')
    {
        return false;
    }

    board[x][y] = move.get_symbol();
    n_moves++;
    return true;
}

std::unique_ptr<bgf::Board<char>> diamondXO::clone() const
{
    return std::make_unique<diamondXO>(*this);
}
bool diamondXO::undo_move(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!is_playable(x, y) || board[x][y] == ' ')
    {
        return false;
    }

    board[x][y] = ' ';
    n_moves--;
    return true;
}

bool diamondXO::is_win(const bgf::Player<char> &player) const
{
    char s = player.get_symbol();

    int dr[4] = {0, 1, 1, 1};
    int dc[4] = {1, 0, 1, -1};
    int best[4] = {0, 0, 0, 0};

    for (int d = 0; d < 4; d++)
    {
        for (int r = 0; r < 7; r++)
        {
            for (int c = 0; c < 7; c++)
            {
                int len = 0;
                int rr = r, cc = c;

                while (in_bounds(rr, cc) && board[rr][cc] == s)
                {
                    len++;
                    rr += dr[d];
                    cc += dc[d];
                }

                if (len > best[d])
                    best[d] = len;
            }
        }
    }

    for (int a = 0; a < 4; a++)
        for (int b = 0; b < 4; b++)
            if (a != b && best[a] >= 4 && best[b] >= 3)
                return true;

    return false;
}

bool diamondXO::is_draw(const bgf::Player<char> &player) const
{
    return n_moves == 25 && !is_win(player);
}
diamonminmax::diamonminmax(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

char diamonminmax::opponent_symbol() const
{
    return symbol == 'X' ? 'O' : 'X';
}

std::optional<bgf::Move<char>> diamonminmax::choose_move()
{
    auto sim = get_board_ptr()->clone();
    auto moves = sim->get_valid_moves(symbol);
    if (moves.empty())
        return std::nullopt;

    std::sort(moves.begin(), moves.end(),
              [](const bgf::Move<char> &a, const bgf::Move<char> &b)
              {
                  return std::abs(a.get_x() - 3) + std::abs(a.get_y() - 3) <
                         std::abs(b.get_x() - 3) + std::abs(b.get_y() - 3);
              });

    int empty = static_cast<int>(moves.size());
    int depth = (empty <= 11) ? empty : 5;

    int alpha = -100000, beta = 100000, best_score = -100000;
    bgf::Move<char> best_move = moves[0];

    for (const auto &m : moves)
    {
        sim->update_board(m);
        int score = minimax(*sim, depth - 1, alpha, beta, false);
        sim->undo_move(m);

        if (score > best_score)
        {
            best_score = score;
            best_move = m;
        }
        alpha = std::max(alpha, score);
    }
    return best_move;
}

static int evaluate(const bgf::Board<char> &b, char sym)
{
    int dr[4] = {0, 1, 1, 1};
    int dc[4] = {1, 0, 1, -1};
    int score = 0;

    for (int d = 0; d < 4; d++)
    {
        int best = 0;
        for (int r = 0; r < 7; r++)
            for (int c = 0; c < 7; c++)
            {
                int len = 0, rr = r, cc = c;
                while (b.in_bounds(rr, cc) && b.get_cell(rr, cc) == sym)
                {
                    len++;
                    rr += dr[d];
                    cc += dc[d];
                }
                best = std::max(best, len);
            }
        score += best * best;
    }
    return score;
}

int diamonminmax::minimax(bgf::Board<char> &board, int depth, int alpha, int beta,
                          bool ai_turn) const
{
    bgf::Player<char> opp("opp", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (board.is_win(*this))
        return 1000 + depth;
    if (board.is_win(opp))
        return -(1000 + depth);
    if (depth == 0)
        return evaluate(board, symbol) - evaluate(board, opponent_symbol());

    char sym = ai_turn ? symbol : opponent_symbol();
    auto moves = board.get_valid_moves(sym);
    if (moves.empty())
        return 0;

    int best = ai_turn ? -100000 : 100000;
    for (const auto &m : moves)
    {
        board.update_board(m);
        int score = minimax(board, depth - 1, alpha, beta, !ai_turn);
        board.undo_move(m);

        if (ai_turn)
        {
            best = std::max(best, score);
            alpha = std::max(alpha, best);
        }
        else
        {
            best = std::min(best, score);
            beta = std::min(beta, best);
        }
        if (alpha >= beta)
            break;
    }
    return best;
}
diamondUI::diamondUI()
    : bgf::ConsoleUI<char>(3)
{
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> diamondUI::setup_players()
{
    auto create_player = [this](const std::string &label, char symbol) -> std::shared_ptr<bgf::Player<char>>
    {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type)
        {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<diamonminmax>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')};
}

void diamondUI::display_board_matrix(const std::vector<std::vector<char>> &m) const
{
    const int N = 7;

    auto off = [](int r)
    { return std::abs(3 - r); };

    auto border = [&](int o)
    {
        std::cout << "   " << std::string(4 * o, ' ')
                  << std::string(4 * (N - 2 * o) + 1, '-') << "\n";
    };

    std::cout << "\n   ";
    for (int c = 0; c < N; c++)
        std::cout << "  " << c << " ";
    std::cout << "\n";

    for (int r = 0; r < N; r++)
    {
        int o = off(r);
        border(r == 0 ? o : std::min(o, off(r - 1)));

        std::cout << std::setw(2) << r << " " << std::string(4 * o, ' ');
        for (int c = o; c <= N - 1 - o; c++)
            std::cout << "| " << m[r][c] << " ";
        std::cout << "|\n";
    }
    border(off(N - 1));

    std::cout << "\n  Type: row col\n\n";
}

std::optional<bgf::Move<char>>
diamondUI::get_human_move(const bgf::Player<char> &player)
{
    int row, col;

    std::cout << player.get_name()
              << " (" << player.get_symbol() << ") > ";

    if (!(std::cin >> row >> col))
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "  Please enter two numbers, like: 3 3\n";
        return std::nullopt;
    }

    if (row < 0 || row > 6 || col < 0 || col > 6)
    {
        std::cout << "  Row and column must be between 0 and 6.\n";
        return std::nullopt;
    }

    return bgf::Move<char>(row, col, player.get_symbol());
}
