/********************************************************************************
** Form generated from reading UI file 'raspisanie.ui'
**
** Created by: Qt User Interface Compiler version 5.12.4
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_RASPISANIE_H
#define UI_RASPISANIE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTableView>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_raspisanie
{
public:
    QWidget *layoutWidget;
    QGridLayout *gridLayout;
    QPushButton *pushButton;
    QPushButton *pushButton_4;
    QTableView *tableView;

    void setupUi(QDialog *raspisanie)
    {
        if (raspisanie->objectName().isEmpty())
            raspisanie->setObjectName(QString::fromUtf8("raspisanie"));
        raspisanie->resize(807, 442);
        raspisanie->setStyleSheet(QString::fromUtf8("background-color: #7700ff;\n"
""));
        layoutWidget = new QWidget(raspisanie);
        layoutWidget->setObjectName(QString::fromUtf8("layoutWidget"));
        layoutWidget->setGeometry(QRect(25, 21, 751, 401));
        gridLayout = new QGridLayout(layoutWidget);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        gridLayout->setContentsMargins(0, 0, 0, 0);
        pushButton = new QPushButton(layoutWidget);
        pushButton->setObjectName(QString::fromUtf8("pushButton"));
        pushButton->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"    background-color: #9d00ff;\n"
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

        gridLayout->addWidget(pushButton, 1, 1, 1, 1);

        pushButton_4 = new QPushButton(layoutWidget);
        pushButton_4->setObjectName(QString::fromUtf8("pushButton_4"));
        pushButton_4->setStyleSheet(QString::fromUtf8("QPushButton {\n"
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
"}\n"
"\n"
""));

        gridLayout->addWidget(pushButton_4, 1, 0, 1, 1);

        tableView = new QTableView(layoutWidget);
        tableView->setObjectName(QString::fromUtf8("tableView"));
        tableView->setStyleSheet(QString::fromUtf8("background-color: rgb(247, 0, 255);\n"
"border-radius: 5px;"));

        gridLayout->addWidget(tableView, 0, 0, 1, 2);


        retranslateUi(raspisanie);

        QMetaObject::connectSlotsByName(raspisanie);
    } // setupUi

    void retranslateUi(QDialog *raspisanie)
    {
        raspisanie->setWindowTitle(QApplication::translate("raspisanie", "Dialog", nullptr));
        pushButton->setText(QApplication::translate("raspisanie", "\320\227\320\260\320\277\320\270\321\201\320\260\321\202\321\214", nullptr));
        pushButton_4->setText(QApplication::translate("raspisanie", "\320\241\320\276\321\205\321\200\320\260\320\275\320\270\321\202\321\214", nullptr));
    } // retranslateUi

};

namespace Ui {
    class raspisanie: public Ui_raspisanie {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_RASPISANIE_H
