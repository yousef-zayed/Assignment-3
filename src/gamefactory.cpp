#include "gamefactory.h"

#include "diamondXO.h"
#include "Four-in-a-row.h"
#include "inf-XO.h"
#include "memory_xo.h"
#include "misere.h"
#include "numerical_tic_tac_toe.h"
#include "obstacle_xo.h"
#include "SU_Game.h"
#include "pyramid.h"
#include "word_tic_tac_toe.h"
#include "XO4.h"
#include "XO5.h"

#include <QInputDialog>
#include <QStringList>

namespace
{

    template <typename T>
    using PlayerPtr = std::shared_ptr<bgf::Player<T>>;
    template <typename T>
    using AIMaker = std::function<PlayerPtr<T>(const std::string &, T)>;

    QString charFmt(char c) { return QString(QChar::fromLatin1(c)); }
    QString intFmt(int v) { return QString::number(v); }

    TypedSession<char>::Options charOptions(BoardLayout layout = BoardLayout::Grid)
    {
        TypedSession<char>::Options o;
        o.layout = layout;
        o.blank = ' ';
        o.cellFmt = charFmt;
        o.symFmt = charFmt;
        return o;
    }

    template <typename T>
    std::array<PlayerPtr<T>, 2> makePlayers(int mode, const std::string& n1, T s1,
                                            const std::string& n2, T s2,
                                            const AIMaker<T>& ai, QString& note) {
        PlayerPtr<T> p1;
        PlayerPtr<T> p2;
        if (mode == 0) {
            p1 = std::make_shared<bgf::Player<T>>(n1, s1, bgf::PlayerType::HUMAN);
            p2 = std::make_shared<bgf::Player<T>>(n2, s2, bgf::PlayerType::HUMAN);
        } else if (mode == 1) {
            p1 = std::make_shared<bgf::Player<T>>(n1, s1, bgf::PlayerType::HUMAN);
            p2 = std::make_shared<bgf::RandomPlayer<T>>("Computer", s2);
        } else if (mode == 2) {
            p1 = std::make_shared<bgf::Player<T>>(n1, s1, bgf::PlayerType::HUMAN);
            if (ai) {
                p2 = ai("Computer (AI)", s2);
            } else {
                p2 = std::make_shared<bgf::RandomPlayer<T>>("Computer", s2);
                note = QStringLiteral("This game has no AI player, so the computer plays randomly.");
            }
        } else if (mode == 3) {
            p1 = std::make_shared<bgf::RandomPlayer<T>>("Computer", s1);
            p2 = std::make_shared<bgf::Player<T>>(n2, s2, bgf::PlayerType::HUMAN);
        } else if (mode == 4) {
            p2 = std::make_shared<bgf::Player<T>>(n2, s2, bgf::PlayerType::HUMAN);
            if (ai) {
                p1 = ai("Computer (AI)", s1);
            } else {
                p1 = std::make_shared<bgf::RandomPlayer<T>>("Computer", s1);
                note = QStringLiteral("This game has no AI player, so the computer plays randomly.");
            }
        }
        return { p1, p2 };
    }

    template <typename T>
    std::unique_ptr<GameSession> build(std::shared_ptr<bgf::Board<T>> board, int mode,
                                       const std::string &n1, T s1,
                                       const std::string &n2, T s2,
                                       const AIMaker<T> &ai,
                                       typename TypedSession<T>::Options opts)
    {
        QString note;
        auto players = makePlayers<T>(mode, n1, s1, n2, s2, ai, note);
        opts.note = note;
        return std::make_unique<TypedSession<T>>(std::move(board), players, std::move(opts));
    }

    const AIMaker<char> memoryAI = [](const std::string &n, char s) -> PlayerPtr<char>
    {
        return std::make_shared<MemoryMinimax>(n, s);
    };
    const AIMaker<char> xo4AI = [](const std::string &n, char s) -> PlayerPtr<char>
    {
        return std::make_shared<XO4MinimaxPlayer>(n, s);
    };
    const AIMaker<char> susAI = [](const std::string &n, char s) -> PlayerPtr<char>
    {
        return std::make_shared<SU_MinimaxPlayer>(n, s);
    };
    const AIMaker<char> wordAI = [](const std::string &n, char s) -> PlayerPtr<char>
    {
        return std::make_shared<WordMinimax>(n, s);
    };
    const AIMaker<char> xo5AI = [](const std::string &n, char s) -> PlayerPtr<char>
    {
        return std::make_shared<XO5Minimax>(n, s);
    };
    const AIMaker<char> pyramidAI = [](const std::string &n, char s) -> PlayerPtr<char>
    {
        return std::make_shared<PyramidXOMinimaxPlayer>(n, s);
    };
    const AIMaker<char> misereAI = [](const std::string &n, char s) -> PlayerPtr<char>
    {
        return std::make_shared<misereMinMax>(n, s);
    };
    const AIMaker<char> diamondAI = [](const std::string &n, char s) -> PlayerPtr<char>
    {
        return std::make_shared<diamonminmax>(n, s);
    };
} // namespace

std::unique_ptr<GameSession> createGame(int game, int mode)
{
    switch (game)
    {
    case 0:
    { // Diamond XO (no AI class exists -> random)
        auto o = charOptions(BoardLayout::Diamond);
        o.validCell = [](int r, int c)
        { return diamondXO::is_playable(r, c); };
        return build<char>(std::make_shared<diamondXO>(), mode,
                           "Player X", 'X', "Player O", 'O', diamondAI, o);
    }

    case 1: // Four-in-a-Row (click a column)
        return build<char>(std::make_shared<Four_row_Board>(), mode,
                           "Player X", 'X', "Player O", 'O', nullptr,
                           charOptions(BoardLayout::Column));

    case 2: // Infinity XO
        return build<char>(std::make_shared<InfXOBoard>(), mode,
                           "Player X", 'X', "Player O", 'O', nullptr, charOptions());

    case 3:
    { // Memory XO (symbols hidden as '@' until the game ends)
        auto o = charOptions();
        o.hideSymbols = true;
        return build<char>(std::make_shared<MemoryXOBoard>(), mode,
                           "Player X", 'X', "Player O", 'O', memoryAI, o);
    }

    case 4: // Misere
        return build<char>(std::make_shared<misereXO>(), mode,
                           "Player X", 'X', "Player O", 'O', misereAI, charOptions());

    case 5:
    { // Numerical Tic-Tac-Toe (int board: odd player = 1, even player = 2)
        auto board = std::make_shared<NumericalBoard>();
        TypedSession<int>::Options o;
        o.blank = 0;
        o.cellFmt = intFmt;
        o.symFmt = [](int s) -> QString
        { return s == 1 ? "odd" : "even"; };
        o.chooseSymbol = [board](const bgf::Player<int> &p, QWidget *parent) -> std::optional<int>
        {
            std::array<bool, 10> used{};
            for (const auto &row : board->get_board_matrix())
                for (int v : row)
                    if (v > 0)
                        used[v] = true;

            QStringList items;
            for (int n = (p.get_symbol() == 1 ? 1 : 2); n <= 9; n += 2)
                if (!used[n])
                    items << QString::number(n);
            if (items.isEmpty())
                return std::nullopt;

            bool ok = false;
            QString pick = QInputDialog::getItem(
                parent, "Choose a number",
                QString::fromStdString(p.get_name()) + ", pick a number:",
                items, 0, false, &ok);
            if (!ok)
                return std::nullopt;
            return pick.toInt();
        };
        return build<int>(board, mode, "Player Odd", 1, "Player Even", 2, nullptr, o);
    }

    case 6: // Obstacles XO
        return build<char>(std::make_shared<ObstacleXOBoard>(), mode,
                           "Player X", 'X', "Player O", 'O', nullptr, charOptions());

    case 7:
    { // Pyramid XO
        auto o = charOptions(BoardLayout::Pyramid);
        o.validCell = [](int r, int c)
        { return abs(c - 2) <= r; };
        return build<char>(std::make_shared<PyramidXO>(), mode,
                           "Player X", 'X', "Player O", 'O', pyramidAI, o);
    }

    case 8:
    { // SUS (S and U players, minimax AI, live score)
        auto board = std::make_shared<SU_Board>();
        auto o = charOptions();
        o.extraInfo = [board]()
        {
            return QString("Score  S: %1   U: %2")
                .arg(board->get_score('S'))
                .arg(board->get_score('U'));
        };
        return build<char>(board, mode, "Player S", 'S', "Player U", 'U', susAI, o);
    }

    case 9:
    { // Word Tic-Tac-Toe (the player picks a letter after clicking a cell)
        auto o = charOptions();
        o.symFmt = [](char)
        { return QString(); }; // players have no fixed symbol
        o.chooseSymbol = [](const bgf::Player<char> &p, QWidget *parent) -> std::optional<char>
        {
            QStringList letters;
            for (char c = 'A'; c <= 'Z'; ++c)
                letters << QString(QChar::fromLatin1(c));
            bool ok = false;
            QString pick = QInputDialog::getItem(
                parent, "Choose a letter",
                QString::fromStdString(p.get_name()) + ", pick a letter:",
                letters, 0, false, &ok);
            if (!ok || pick.isEmpty())
                return std::nullopt;
            return pick.at(0).toLatin1();
        };
        return build<char>(std::make_shared<WordBoard>(), mode,
                           "Player 1", 'a', "Player 2", 'b', wordAI, o);
    }
    case 10: // XO 4x4
        return build<char>(std::make_shared<XO4Board>(), mode,
                           "Player X", 'X', "Player O", 'O', xo4AI, charOptions());

    case 11: // XO 5x5
        return build<char>(std::make_shared<XO5Board>(), mode,
                           "Player X", 'X', "Player O", 'O', xo5AI, charOptions());
    }
    return nullptr;
}