#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include "gamefactory.h"
#include "gamesession.h"

#include <QGridLayout>
#include <QPushButton>
#include <QSizePolicy>
#include <QTimer>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("Board Games");

    // Filled in code so the index order always matches createGame().
    ui->gameCombo->clear();
    ui->gameCombo->addItems({"Diamond XO", "Four-in-a-Row", "Infinity XO", "Memory XO",
                             "Misère", "Numerical Tic-Tac-Toe", "Obstacles XO", "SUS",
                             "Word Tic-Tac-Toe", "XO 4x4", "XO 5x5"});
    ui->modeCombo->clear();
    ui->modeCombo->addItems({"Human vs Human", "Human vs Random", "Human vs AI"});

    ui->statusLabel->setAlignment(Qt::AlignCenter);
    ui->boardContainer->setStyleSheet(
        "QPushButton { font-size: 28px; font-weight: bold; color: #111;"
        "              background: #f4f4f4; border: 1px solid #888; border-radius: 6px; }"
        "QPushButton:hover:enabled { background: #dce9ff; }"
        "QPushButton:disabled { color: #111; background: #e2e2e2; }");

    ui->stackedWidget->setCurrentWidget(ui->menuPage);

    connect(ui->startButton,   &QPushButton::clicked, this, &MainWindow::startGame);
    connect(ui->restartButton, &QPushButton::clicked, this, &MainWindow::restartGame);
    connect(ui->backButton,    &QPushButton::clicked, this, &MainWindow::backToMenu);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::startGame()
{
    launch(ui->gameCombo->currentIndex(), ui->modeCombo->currentIndex());
}

void MainWindow::restartGame()
{
    launch(currentGame, currentMode);
}

void MainWindow::backToMenu()
{
    session.reset();
    clearBoard();
    ui->stackedWidget->setCurrentWidget(ui->menuPage);
}

void MainWindow::launch(int game, int mode)
{
    currentGame = game;
    currentMode = mode;

    session = createGame(game, mode);
    if (!session) return;

    buildBoard();
    refreshBoard();
    ui->stackedWidget->setCurrentWidget(ui->gamePage);
    scheduleComputer();
}

void MainWindow::clearBoard()
{
    buttons.clear();
    if (QLayout *old = ui->boardContainer->layout()) {
        while (QLayoutItem *item = old->takeAt(0)) {
            if (QWidget *w = item->widget()) {
                w->hide();
                w->deleteLater();
            }
            delete item;
        }
        delete old;
    }
}

void MainWindow::buildBoard()
{
    clearBoard();

    const int R = session->rows();
    const int C = session->cols();
    const bool diamond = session->layout() == BoardLayout::Diamond;

    auto *grid = new QGridLayout(ui->boardContainer);
    grid->setSpacing(4);

    buttons.assign(R, std::vector<QPushButton *>(C, nullptr));

    for (int r = 0; r < R; ++r) {
        for (int c = 0; c < C; ++c) {
            auto *b = new QPushButton;
            b->setMinimumSize(diamond ? 60 : 80, diamond ? 60 : 80);
            b->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
            connect(b, &QPushButton::clicked, this, [this, r, c]() { onCellClicked(r, c); });

            // Diamond: cell (r,c) sits on diagonal row r+c, shifted horizontally by c-r.
            int gridRow = diamond ? r + c : r;
            int gridCol = diamond ? c - r + (R - 1) : c;
            grid->addWidget(b, gridRow, gridCol);
            buttons[r][c] = b;
        }
    }

    const int gridRows = diamond ? 2 * R - 1 : R;
    const int gridCols = diamond ? 2 * C - 1 : C;
    for (int i = 0; i < gridRows; ++i) grid->setRowStretch(i, 1);
    for (int i = 0; i < gridCols; ++i) grid->setColumnStretch(i, 1);
}

void MainWindow::refreshBoard()
{
    if (!session) return;

    const bool allowClicks = !session->isOver() && session->currentIsHuman();
    for (int r = 0; r < session->rows(); ++r) {
        for (int c = 0; c < session->cols(); ++c) {
            QPushButton *b = buttons[r][c];
            b->setText(session->cellText(r, c));
            b->setEnabled(allowClicks && session->isCellClickable(r, c));
        }
    }
    ui->statusLabel->setText(session->statusText());
}

void MainWindow::onCellClicked(int r, int c)
{
    if (!session || session->isOver() || !session->currentIsHuman()) return;

    session->humanMove(r, c, this);   // false = invalid move or cancelled dialog
    refreshBoard();
    scheduleComputer();
}

void MainWindow::scheduleComputer()
{
    if (!session || session->isOver() || session->currentIsHuman()) return;

    QTimer::singleShot(400, this, [this]() {
        if (!session || session->isOver() || session->currentIsHuman()) return;
        bool moved = session->computerMove();
        refreshBoard();
        if (moved) scheduleComputer();
    });
}