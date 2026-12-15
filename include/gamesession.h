#pragma once

#include "BoardGame_Framework.h"

#include <QString>
#include <QWidget>

#include <array>
#include <functional>
#include <memory>
#include <optional>
#include <utility>

enum class BoardLayout { Grid, Diamond, Column };

// What MainWindow sees. It knows nothing about char/int boards.
class GameSession {
public:
    virtual ~GameSession() = default;

    virtual BoardLayout layout() const = 0;
    virtual int rows() const = 0;
    virtual int cols() const = 0;
    virtual QString cellText(int r, int c) const = 0;
    virtual bool isCellClickable(int r, int c) const = 0;
    virtual bool isCellValid(int, int) const { return true; }   // false for cells outside the shape
    virtual bool isOver() const = 0;
    virtual bool currentIsHuman() const = 0;
    virtual bool humanMove(int r, int c, QWidget* parent) = 0;
    virtual bool computerMove() = 0;
    virtual QString statusText() const = 0;
};

template <typename T>
class TypedSession : public GameSession {
public:
    struct Options {
        BoardLayout layout = BoardLayout::Grid;
        T blank{};
        bool hideSymbols = false;                       // Memory XO
        std::function<QString(T)> cellFmt;              // how a cell value is drawn
        std::function<QString(T)> symFmt;               // how a player's symbol is described
        // Games where the human also picks a number/letter (Numerical, Word).
        std::function<std::optional<T>(const bgf::Player<T>&, QWidget*)> chooseSymbol;
        std::function<QString()> extraInfo;             // e.g. SUS score
        std::function<bool(int, int)> validCell;        // cells that belong to the board shape (Diamond)
        QString note;                                   // e.g. "no AI, using random"
    };

    TypedSession(std::shared_ptr<bgf::Board<T>> board,
                 std::array<std::shared_ptr<bgf::Player<T>>, 2> players,
                 Options options)
        : board_(std::move(board)), opts_(std::move(options)), engine_(board_, players) {}

    BoardLayout layout() const override { return opts_.layout; }
    int rows() const override { return board_->get_rows(); }
    int cols() const override { return board_->get_columns(); }

    QString cellText(int r, int c) const override {
        T v = board_->get_cell(r, c);
        if (v == opts_.blank) return QString();
        if (opts_.hideSymbols && !isOver()) return QStringLiteral("@");
        return opts_.cellFmt(v);
    }

    bool isCellValid(int r, int c) const override {
        return !opts_.validCell || opts_.validCell(r, c);
    }

    bool isCellClickable(int r, int c) const override {
        if (!isCellValid(r, c)) return false;
        int row = (opts_.layout == BoardLayout::Column) ? 0 : r;   // Four-in-a-row: whole column
        return board_->get_cell(row, c) == opts_.blank;
    }

    bool isOver() const override {
        return engine_.get_status() != bgf::GameStatus::IN_PROGRESS;
    }

    bool currentIsHuman() const override {
        return engine_.get_current_player().get_type() == bgf::PlayerType::HUMAN;
    }

    bool humanMove(int r, int c, QWidget* parent) override {
        if (isOver() || !isCellClickable(r, c)) return false;

        const bgf::Player<T>& p = engine_.get_current_player();
        T sym = p.get_symbol();
        if (opts_.chooseSymbol) {
            std::optional<T> picked = opts_.chooseSymbol(p, parent);
            if (!picked) return false;                 // dialog cancelled
            sym = *picked;
        }
        int x = (opts_.layout == BoardLayout::Column) ? 0 : r;
        return engine_.submit_move(bgf::Move<T>(x, c, sym));
    }

    bool computerMove() override { return engine_.step_ai(); }

    QString statusText() const override {
        QString s;
        if (isOver()) s = QString::fromStdString(engine_.get_status_message());
        else          s = describe(engine_.get_current_player()) + QStringLiteral("'s turn");
        if (opts_.extraInfo) s += QStringLiteral("   |   ") + opts_.extraInfo();
        if (!opts_.note.isEmpty()) s += QStringLiteral("\n") + opts_.note;
        return s;
    }

private:
    QString describe(const bgf::Player<T>& p) const {
        QString s = QString::fromStdString(p.get_name());
        QString sym = opts_.symFmt ? opts_.symFmt(p.get_symbol()) : QString();
        if (!sym.isEmpty()) s += QStringLiteral(" (") + sym + QStringLiteral(")");
        return s;
    }

    std::shared_ptr<bgf::Board<T>> board_;
    Options opts_;
    bgf::GameEngine<T> engine_;
};