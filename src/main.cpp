#include "BoardGame_Framework.h"
#include "inf-XO.h"
#include "numerical_tic_tac_toe.h"
#include "XO5.h"
#include "word_tic_tac_toe.h"
#include "obstacle_xo.h"
#include "memory_xo.h"
#include "misere.h"
#include "diamondXO.h"
#include "XO4.h"
#include "pyramid.h"
//#include "SU_Game.h"
#include "Four-in-a-row.h"
#include <iostream>

template <class T, class S, class C>
void play_game()
{
    auto ui = std::make_shared<T>();
    auto board = std::make_shared<S>();
    auto players = ui->setup_players();

    bgf::GameEngine<C> game(board, players, ui);
    game.run();
}

int main()
{
    while (true)
    {
        std::cout << "\n==============================\n"
                  << "   Available Board Games\n"
                  << "==============================\n"
                  << "[1] Numerical X-O (3x3)\n"
                  << "[2] Infinite X-O (3x3)\n"
                  << "[3] 5x5 X-O\n"
                  << "[4] Word Tic-Tac-Toe\n"
                  << "[5] Obstacles Tic-Tac-Toe\n"
                  << "[6] Memory Tic-Tac-Tow\n"
                  << "[7] Misere Tic-Tac-Tow\n"
                  << "[8] Diamond Tic-Tac-Tow\n"
                  << "[9] 4x4 XO \n"
                  << "[10] Pyramid XO \n"
                  << "[11] SUS Tic-Tac-Toe\n"
                  << "[12] Four in a row\n"
                  << "[0] Exit\n\n"
                  << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice))
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0)
            break;

        switch (choice)
        {
        case 1:
            play_game<NumericalConsoleUI, NumericalBoard, int>();
            break;
        case 2:
            play_game<InfXOUI, InfXOBoard, char>();
            break;
        case 3:
            play_game<XO5ConsoleUI, XO5Board, char>();
            break;
        case 4:
            play_game<WordConsoleUI, WordBoard, char>();
            break;
        case 5:
            play_game<ObstacleXOConsoleUI, ObstacleXOBoard, char>();
            break;
        case 6:
            play_game<MemoryXOConsoleUI, MemoryXOBoard, char>();
            break;
        case 7:
            play_game<misereUI, misereXO, char>();
            break;
        case 8:
            play_game<diamondUI, diamondXO, char>();
            break;
        case 9:
            play_game<XO4ConsoleUI, XO4Board, char>();
            break;
        case 10:
            play_game<PyramidXOConsoleUI, PyramidXO, char>();
            break;
        /*case 11:
            play_game<SU_ConsoleUI, SU_Board, char>();
            break;*/
        case 12:
            play_game<Four_row_ConsoleUI, Four_row_Board, char>();
            break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }

    return 0;
}
