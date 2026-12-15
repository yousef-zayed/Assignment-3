#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <memory>
#include <vector>

class GameSession;
class QPushButton;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void startGame();
    void restartGame();
    void backToMenu();
    void onCellClicked(int r, int c);

private:
    void launch(int game, int mode);
    void clearBoard();
    void buildBoard();
    void refreshBoard();
    void scheduleComputer();

    Ui::MainWindow *ui;
    std::unique_ptr<GameSession> session;
    std::vector<std::vector<QPushButton *>> buttons;
    int currentGame = 0;
    int currentMode = 0;
};

#endif // MAINWINDOW_H