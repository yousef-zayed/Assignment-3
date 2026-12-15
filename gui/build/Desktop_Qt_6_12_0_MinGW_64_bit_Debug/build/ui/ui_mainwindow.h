/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.12.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QHBoxLayout *horizontalLayout;
    QStackedWidget *stackedWidget;
    QWidget *menuPage;
    QLabel *titleLabel;
    QComboBox *gameCombo;
    QComboBox *modeCombo;
    QPushButton *startButton;
    QWidget *page_3;
    QWidget *gamePage;
    QLabel *statusLabel;
    QWidget *boardContainer;
    QPushButton *restartButton;
    QPushButton *backButton;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(1029, 711);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        horizontalLayout = new QHBoxLayout(centralwidget);
        horizontalLayout->setObjectName("horizontalLayout");
        stackedWidget = new QStackedWidget(centralwidget);
        stackedWidget->setObjectName("stackedWidget");
        menuPage = new QWidget();
        menuPage->setObjectName("menuPage");
        titleLabel = new QLabel(menuPage);
        titleLabel->setObjectName("titleLabel");
        titleLabel->setGeometry(QRect(310, 20, 381, 101));
        QFont font;
        font.setPointSize(24);
        font.setBold(true);
        titleLabel->setFont(font);
        titleLabel->setAlignment(Qt::AlignmentFlag::AlignCenter);
        gameCombo = new QComboBox(menuPage);
        gameCombo->addItem(QString());
        gameCombo->addItem(QString());
        gameCombo->addItem(QString());
        gameCombo->addItem(QString());
        gameCombo->addItem(QString());
        gameCombo->addItem(QString());
        gameCombo->addItem(QString());
        gameCombo->addItem(QString());
        gameCombo->addItem(QString());
        gameCombo->addItem(QString());
        gameCombo->addItem(QString());
        gameCombo->addItem(QString());
        gameCombo->setObjectName("gameCombo");
        gameCombo->setGeometry(QRect(270, 260, 461, 81));
        modeCombo = new QComboBox(menuPage);
        modeCombo->addItem(QString());
        modeCombo->addItem(QString());
        modeCombo->addItem(QString());
        modeCombo->setObjectName("modeCombo");
        modeCombo->setGeometry(QRect(270, 350, 461, 71));
        startButton = new QPushButton(menuPage);
        startButton->setObjectName("startButton");
        startButton->setGeometry(QRect(330, 480, 341, 29));
        stackedWidget->addWidget(menuPage);
        page_3 = new QWidget();
        page_3->setObjectName("page_3");
        stackedWidget->addWidget(page_3);
        gamePage = new QWidget();
        gamePage->setObjectName("gamePage");
        statusLabel = new QLabel(gamePage);
        statusLabel->setObjectName("statusLabel");
        statusLabel->setGeometry(QRect(70, 10, 881, 51));
        QFont font1;
        font1.setPointSize(16);
        font1.setBold(true);
        statusLabel->setFont(font1);
        statusLabel->setAlignment(Qt::AlignmentFlag::AlignCenter);
        boardContainer = new QWidget(gamePage);
        boardContainer->setObjectName("boardContainer");
        boardContainer->setGeometry(QRect(10, 70, 981, 491));
        QSizePolicy sizePolicy(QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Expanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(boardContainer->sizePolicy().hasHeightForWidth());
        boardContainer->setSizePolicy(sizePolicy);
        restartButton = new QPushButton(gamePage);
        restartButton->setObjectName("restartButton");
        restartButton->setGeometry(QRect(230, 570, 141, 29));
        backButton = new QPushButton(gamePage);
        backButton->setObjectName("backButton");
        backButton->setGeometry(QRect(680, 570, 141, 29));
        stackedWidget->addWidget(gamePage);

        horizontalLayout->addWidget(stackedWidget);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 1029, 26));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        titleLabel->setText(QCoreApplication::translate("MainWindow", "Board Games", nullptr));
        gameCombo->setItemText(0, QCoreApplication::translate("MainWindow", "Infinity XO", nullptr));
        gameCombo->setItemText(1, QCoreApplication::translate("MainWindow", "Memory XO", nullptr));
        gameCombo->setItemText(2, QCoreApplication::translate("MainWindow", "Mis\303\250re", nullptr));
        gameCombo->setItemText(3, QCoreApplication::translate("MainWindow", "Four-in-a-Row", nullptr));
        gameCombo->setItemText(4, QCoreApplication::translate("MainWindow", "Numerical Tic-Tac-Toe", nullptr));
        gameCombo->setItemText(5, QCoreApplication::translate("MainWindow", "Obstacles XO", nullptr));
        gameCombo->setItemText(6, QCoreApplication::translate("MainWindow", "SUS", nullptr));
        gameCombo->setItemText(7, QCoreApplication::translate("MainWindow", "Word Tic-Tac-Toe", nullptr));
        gameCombo->setItemText(8, QCoreApplication::translate("MainWindow", "XO (3x3)", nullptr));
        gameCombo->setItemText(9, QCoreApplication::translate("MainWindow", "XO 4x4", nullptr));
        gameCombo->setItemText(10, QCoreApplication::translate("MainWindow", "XO 5x5", nullptr));
        gameCombo->setItemText(11, QCoreApplication::translate("MainWindow", "Diamond XO\n"
"", nullptr));

        modeCombo->setItemText(0, QCoreApplication::translate("MainWindow", "Human vs Human", nullptr));
        modeCombo->setItemText(1, QCoreApplication::translate("MainWindow", "Human vs Random", nullptr));
        modeCombo->setItemText(2, QCoreApplication::translate("MainWindow", "Human vs AI", nullptr));

        startButton->setText(QCoreApplication::translate("MainWindow", "Start Game", nullptr));
        statusLabel->setText(QCoreApplication::translate("MainWindow", "Player x's turn", nullptr));
        restartButton->setText(QCoreApplication::translate("MainWindow", "Restart", nullptr));
        backButton->setText(QCoreApplication::translate("MainWindow", "Back to menu", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
