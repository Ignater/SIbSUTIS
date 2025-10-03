/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 5.12.4
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCommandLinkButton>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTableView>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QAction *action;
    QAction *action_2;
    QAction *action_4;
    QWidget *centralWidget;
    QPushButton *pushButton_3;
    QWidget *layoutWidget;
    QHBoxLayout *horizontalLayout;
    QPushButton *pushButton;
    QPushButton *pushButton_2;
    QTableView *tableView;
    QPushButton *pushButton_4;
    QCommandLinkButton *commandLinkButton;
    QPushButton *pushButton_5;
    QLineEdit *lineEditSearch;
    QStatusBar *statusBar;
    QMenuBar *menuBar;
    QMenu *menu_2;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
        MainWindow->resize(1163, 495);
        MainWindow->setStyleSheet(QString::fromUtf8("background-color: #8d0bff;\n"
"border: 1px solid #d9d9d9;\n"
"color: #333333;\n"
"border-radius: 5px;\n"
"padding: 5px 10px;\n"
"                                                 "));
        action = new QAction(MainWindow);
        action->setObjectName(QString::fromUtf8("action"));
        action_2 = new QAction(MainWindow);
        action_2->setObjectName(QString::fromUtf8("action_2"));
        action_4 = new QAction(MainWindow);
        action_4->setObjectName(QString::fromUtf8("action_4"));
        centralWidget = new QWidget(MainWindow);
        centralWidget->setObjectName(QString::fromUtf8("centralWidget"));
        pushButton_3 = new QPushButton(centralWidget);
        pushButton_3->setObjectName(QString::fromUtf8("pushButton_3"));
        pushButton_3->setGeometry(QRect(640, 350, 161, 41));
        QFont font;
        font.setFamily(QString::fromUtf8("Trebuchet MS"));
        font.setPointSize(11);
        font.setBold(false);
        font.setItalic(false);
        pushButton_3->setFont(font);
        pushButton_3->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"    background-color: #61007c;\n"
"    border: 1px solid #3498db;\n"
"    color: #2c2c2c;\n"
"    border-radius: 5px;\n"
"    padding: 5px 10px;\n"
"    font: 11pt 'Trebuchet MS';\n"
"    transition: background-color 0.3s ease; \n"
"}\n"
"\n"
"QPushButton:hover {\n"
"    background-color: rgba(225, 225, 225, 0.7); \n"
"}"));
        layoutWidget = new QWidget(centralWidget);
        layoutWidget->setObjectName(QString::fromUtf8("layoutWidget"));
        layoutWidget->setGeometry(QRect(10, 400, 271, 41));
        horizontalLayout = new QHBoxLayout(layoutWidget);
        horizontalLayout->setSpacing(6);
        horizontalLayout->setContentsMargins(11, 11, 11, 11);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        pushButton = new QPushButton(layoutWidget);
        pushButton->setObjectName(QString::fromUtf8("pushButton"));
        pushButton->setFont(font);
        pushButton->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"    background-color: #aa00ff;\n"
"    border: 1px solid #3498db;\n"
"    color: #2c2c2c;\n"
"    border-radius: 5px;\n"
"    padding: 5px 10px;\n"
"    font: 11pt 'Trebuchet MS';\n"
"    transition: background-color 0.3s ease; \n"
"}\n"
"\n"
"QPushButton:hover {\n"
"    background-color: rgba(225, 225, 225, 0.7); \n"
"}"));

        horizontalLayout->addWidget(pushButton);

        pushButton_2 = new QPushButton(layoutWidget);
        pushButton_2->setObjectName(QString::fromUtf8("pushButton_2"));
        pushButton_2->setFont(font);
        pushButton_2->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"    background-color: #730090;\n"
"    border: 1px solid #3498db;\n"
"    color: #2c2c2c;\n"
"    border-radius: 5px;\n"
"    padding: 5px 10px;\n"
"    font: 11pt 'Trebuchet MS';\n"
"    transition: background-color 0.3s ease; \n"
"}\n"
"\n"
"QPushButton:hover {\n"
"    background-color: rgba(225, 225, 225, 0.7); \n"
"}"));

        horizontalLayout->addWidget(pushButton_2);

        tableView = new QTableView(centralWidget);
        tableView->setObjectName(QString::fromUtf8("tableView"));
        tableView->setGeometry(QRect(10, 10, 941, 331));
        tableView->setStyleSheet(QString::fromUtf8("background-color: rgb(225, 225, 225);\n"
""));
        pushButton_4 = new QPushButton(centralWidget);
        pushButton_4->setObjectName(QString::fromUtf8("pushButton_4"));
        pushButton_4->setGeometry(QRect(460, 350, 171, 41));
        QFont font1;
        font1.setFamily(QString::fromUtf8("Trebuchet MS"));
        font1.setPointSize(11);
        font1.setBold(false);
        font1.setItalic(false);
        font1.setStyleStrategy(QFont::PreferDefault);
        pushButton_4->setFont(font1);
        pushButton_4->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"    background-color: #8700cb;\n"
"    border: 1px solid #3498db;\n"
"    color: #2c2c2c;\n"
"    border-radius: 5px;\n"
"    padding: 5px 10px;\n"
"    font: 11pt 'Trebuchet MS';\n"
"    transition: background-color 0.3s ease; \n"
"}\n"
"\n"
"QPushButton:hover {\n"
"    background-color: rgba(225, 225, 225, 0.7); \n"
"}"));
        commandLinkButton = new QCommandLinkButton(centralWidget);
        commandLinkButton->setObjectName(QString::fromUtf8("commandLinkButton"));
        commandLinkButton->setGeometry(QRect(960, 20, 191, 41));
        commandLinkButton->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"    background-color: rgb(191, 0, 255);\n"
"    border: 1px solid #3498db;\n"
"    color: #2c2c2c;\n"
"    border-radius: 5px;\n"
"    padding: 5px 10px;\n"
"    font: 11pt 'Trebuchet MS';\n"
"    transition: background-color 0.3s ease; \n"
"}\n"
"\n"
"QPushButton:hover {\n"
"    background-color: rgba(225, 225, 225, 0.7); \n"
"}\n"
""));
        QIcon icon;
        icon.addFile(QString::fromUtf8("../../Downloads/free-icon-question-2476199.png"), QSize(), QIcon::Normal, QIcon::Off);
        commandLinkButton->setIcon(icon);
        pushButton_5 = new QPushButton(centralWidget);
        pushButton_5->setObjectName(QString::fromUtf8("pushButton_5"));
        pushButton_5->setGeometry(QRect(300, 350, 151, 41));
        QFont font2;
        font2.setFamily(QString::fromUtf8("Trebuchet MS"));
        font2.setPointSize(11);
        font2.setBold(false);
        font2.setItalic(false);
        font2.setKerning(true);
        pushButton_5->setFont(font2);
        pushButton_5->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"    background-color: #aa00ff;\n"
"    border: 1px solid #3498db;\n"
"    color: #2c2c2c;\n"
"    border-radius: 5px;\n"
"    padding: 5px 10px;\n"
"    font: 11pt 'Trebuchet MS';\n"
"    transition: background-color 0.3s ease; \n"
"}\n"
"\n"
"QPushButton:hover {\n"
"    background-color: rgba(225, 225, 225, 0.7); \n"
"}"));
        lineEditSearch = new QLineEdit(centralWidget);
        lineEditSearch->setObjectName(QString::fromUtf8("lineEditSearch"));
        lineEditSearch->setGeometry(QRect(10, 350, 271, 41));
        QFont font3;
        font3.setPointSize(9);
        font3.setBold(true);
        font3.setItalic(false);
        font3.setUnderline(false);
        font3.setStrikeOut(false);
        font3.setKerning(true);
        font3.setStyleStrategy(QFont::PreferDefault);
        lineEditSearch->setFont(font3);
        lineEditSearch->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"    background-color: #d500ff;\n"
"    border: 1px solid #3498db;\n"
"    color: #d500ff;\n"
"    border-radius: 5px;\n"
"    padding: 5px 10px;\n"
"    font: 11pt 'Trebuchet MS';\n"
"    transition: background-color 0.3s ease; \n"
"}\n"
"\n"
"QPushButton:hover {\n"
"    background-color: rgba(225, 225, 225, 0.7); \n"
"	color: #d500ff:\n"
"}\n"
"\n"
"qproperty-alignment: 'AlignCenter';"));
        MainWindow->setCentralWidget(centralWidget);
        statusBar = new QStatusBar(MainWindow);
        statusBar->setObjectName(QString::fromUtf8("statusBar"));
        MainWindow->setStatusBar(statusBar);
        menuBar = new QMenuBar(MainWindow);
        menuBar->setObjectName(QString::fromUtf8("menuBar"));
        menuBar->setGeometry(QRect(0, 0, 1163, 34));
        menu_2 = new QMenu(menuBar);
        menu_2->setObjectName(QString::fromUtf8("menu_2"));
        menu_2->setStyleSheet(QString::fromUtf8("color: #fffffff;"));
        MainWindow->setMenuBar(menuBar);

        menuBar->addAction(menu_2->menuAction());
        menu_2->addAction(action);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QApplication::translate("MainWindow", "MainWindow", nullptr));
        action->setText(QApplication::translate("MainWindow", "\320\236 \320\277\321\200\320\276\320\263\321\200\320\260\320\274\320\274\320\265", nullptr));
#ifndef QT_NO_SHORTCUT
        action->setShortcut(QApplication::translate("MainWindow", "Shift+\320\241", nullptr));
#endif // QT_NO_SHORTCUT
        action_2->setText(QApplication::translate("MainWindow", "\320\242\321\200\320\265\320\275\320\265\321\200\321\213", nullptr));
        action_4->setText(QApplication::translate("MainWindow", "\320\242\321\200\320\265\320\275\320\265\321\200\321\213", nullptr));
        pushButton_3->setText(QApplication::translate("MainWindow", "\320\222\321\213\321\205\320\276\320\264", nullptr));
#ifndef QT_NO_ACCESSIBILITY
        pushButton->setAccessibleDescription(QApplication::translate("MainWindow", "<html><head/><body><p><br/></p></body></html>", nullptr));
#endif // QT_NO_ACCESSIBILITY
        pushButton->setText(QApplication::translate("MainWindow", "\320\224\320\276\320\261\320\260\320\262\320\270\321\202\321\214", nullptr));
        pushButton_2->setText(QApplication::translate("MainWindow", "\320\243\320\264\320\260\320\273\320\270\321\202\321\214", nullptr));
        pushButton_4->setText(QApplication::translate("MainWindow", "\320\236\320\261\320\275\320\276\320\262\320\270\321\202\321\214", nullptr));
#ifndef QT_NO_TOOLTIP
        commandLinkButton->setToolTip(QApplication::translate("MainWindow", "<html><head/><body><p><br/></p></body></html>", nullptr));
#endif // QT_NO_TOOLTIP
        commandLinkButton->setText(QApplication::translate("MainWindow", "\320\237\320\276\320\274\320\276\321\211\321\214 \321\201 \320\277\321\200\320\270\320\273\320\276\320\266\320\265\320\275\320\270\320\265\320\274", nullptr));
        commandLinkButton->setDescription(QApplication::translate("MainWindow", "\320\241\320\277\321\200\320\260\320\262\320\272\320\260", nullptr));
        pushButton_5->setText(QApplication::translate("MainWindow", "\320\221\321\200\320\276\320\275\320\270\321\200\320\276\320\262\320\260\320\275\320\270\320\265", nullptr));
#ifndef QT_NO_TOOLTIP
        lineEditSearch->setToolTip(QApplication::translate("MainWindow", "<html><head/><body><p align=\"center\"><br/></p></body></html>", nullptr));
#endif // QT_NO_TOOLTIP
#ifndef QT_NO_WHATSTHIS
        lineEditSearch->setWhatsThis(QApplication::translate("MainWindow", "<html><head/><body><p><br/></p></body></html>", nullptr));
#endif // QT_NO_WHATSTHIS
        lineEditSearch->setText(QString());
        lineEditSearch->setPlaceholderText(QApplication::translate("MainWindow", "\320\237\320\276\320\270\321\201\320\272", nullptr));
        menu_2->setTitle(QApplication::translate("MainWindow", "\320\241\320\277\321\200\320\260\320\262\320\272\320\260", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
