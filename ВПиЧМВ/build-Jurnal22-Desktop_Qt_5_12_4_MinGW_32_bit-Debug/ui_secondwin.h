/********************************************************************************
** Form generated from reading UI file 'secondwin.ui'
**
** Created by: Qt User Interface Compiler version 5.12.4
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SECONDWIN_H
#define UI_SECONDWIN_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDateEdit>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_SecondWin
{
public:
    QWidget *layoutWidget;
    QGridLayout *gridLayout;
    QLabel *label_6;
    QDateEdit *dateEdit;
    QLabel *label_9;
    QComboBox *comboBox_2;
    QLabel *label;
    QComboBox *comboBox;
    QWidget *layoutWidget_2;
    QHBoxLayout *horizontalLayout;
    QPushButton *pushButton_3;
    QPushButton *pushButton_2;
    QPushButton *pushButton;
    QWidget *layoutWidget_3;
    QGridLayout *gridLayout_2;
    QLabel *label_2;
    QLineEdit *lineEdit_5;

    void setupUi(QWidget *SecondWin)
    {
        if (SecondWin->objectName().isEmpty())
            SecondWin->setObjectName(QString::fromUtf8("SecondWin"));
        SecondWin->resize(373, 250);
        SecondWin->setStyleSheet(QString::fromUtf8("background-color: #5400ba;\n"
"border: 1px solid #3498db;\n"
"color: #2c2c2c;\n"
"border-radius: 5px;\n"
"padding: 5px 10px;\n"
"font: 11pt \"Trebuchet MS\";"));
        layoutWidget = new QWidget(SecondWin);
        layoutWidget->setObjectName(QString::fromUtf8("layoutWidget"));
        layoutWidget->setGeometry(QRect(9, 99, 342, 68));
        gridLayout = new QGridLayout(layoutWidget);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        gridLayout->setContentsMargins(0, 0, 0, 0);
        label_6 = new QLabel(layoutWidget);
        label_6->setObjectName(QString::fromUtf8("label_6"));
        QFont font;
        font.setFamily(QString::fromUtf8("Trebuchet MS"));
        font.setPointSize(11);
        font.setBold(false);
        font.setItalic(false);
        label_6->setFont(font);
        label_6->setStyleSheet(QString::fromUtf8("background-color: #cc00ff;\n"
"border: 1px solid #3498db;\n"
"color: #2c2c2c;\n"
"border-radius: 5px;\n"
"padding: 5px 10px;\n"
"font: 11pt \"Trebuchet MS\";"));
        label_6->setAlignment(Qt::AlignCenter);

        gridLayout->addWidget(label_6, 0, 1, 1, 1);

        dateEdit = new QDateEdit(layoutWidget);
        dateEdit->setObjectName(QString::fromUtf8("dateEdit"));
        dateEdit->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"    background-color: rgb(225, 225, 225);\n"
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
        dateEdit->setDateTime(QDateTime(QDate(2022, 12, 9), QTime(10, 0, 0)));
        dateEdit->setCurrentSection(QDateTimeEdit::DaySection);
        dateEdit->setCalendarPopup(true);

        gridLayout->addWidget(dateEdit, 1, 2, 1, 1);

        label_9 = new QLabel(layoutWidget);
        label_9->setObjectName(QString::fromUtf8("label_9"));
        label_9->setFont(font);
        label_9->setStyleSheet(QString::fromUtf8("background-color: #cc00ff;\n"
"border: 1px solid #3498db;\n"
"color: #2c2c2c;\n"
"border-radius: 5px;\n"
"padding: 5px 10px;\n"
"font: 11pt \"Trebuchet MS\";"));
        label_9->setAlignment(Qt::AlignCenter);

        gridLayout->addWidget(label_9, 0, 2, 1, 1);

        comboBox_2 = new QComboBox(layoutWidget);
        comboBox_2->addItem(QString());
        comboBox_2->addItem(QString());
        comboBox_2->addItem(QString());
        comboBox_2->addItem(QString());
        comboBox_2->addItem(QString());
        comboBox_2->setObjectName(QString::fromUtf8("comboBox_2"));
        comboBox_2->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"    background-color: rgb(225, 225, 225);\n"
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

        gridLayout->addWidget(comboBox_2, 1, 1, 1, 1);

        label = new QLabel(layoutWidget);
        label->setObjectName(QString::fromUtf8("label"));
        label->setFont(font);
        label->setStyleSheet(QString::fromUtf8("background-color:#cc00ff;\n"
"border: 1px solid #3498db;\n"
"color: #2c2c2c;\n"
"border-radius: 5px;\n"
"padding: 5px 10px;\n"
"font: 11pt \"Trebuchet MS\";"));

        gridLayout->addWidget(label, 0, 0, 1, 1);

        comboBox = new QComboBox(layoutWidget);
        comboBox->addItem(QString());
        comboBox->addItem(QString());
        comboBox->addItem(QString());
        comboBox->addItem(QString());
        comboBox->addItem(QString());
        comboBox->addItem(QString());
        comboBox->addItem(QString());
        comboBox->setObjectName(QString::fromUtf8("comboBox"));
        comboBox->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"    background-color: #cc00ff;\n"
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

        gridLayout->addWidget(comboBox, 1, 0, 1, 1);

        layoutWidget_2 = new QWidget(SecondWin);
        layoutWidget_2->setObjectName(QString::fromUtf8("layoutWidget_2"));
        layoutWidget_2->setGeometry(QRect(9, 199, 341, 31));
        horizontalLayout = new QHBoxLayout(layoutWidget_2);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        pushButton_3 = new QPushButton(layoutWidget_2);
        pushButton_3->setObjectName(QString::fromUtf8("pushButton_3"));
        pushButton_3->setFont(font);
        pushButton_3->setStyleSheet(QString::fromUtf8("QPushButton {\n"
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

        horizontalLayout->addWidget(pushButton_3);

        pushButton_2 = new QPushButton(layoutWidget_2);
        pushButton_2->setObjectName(QString::fromUtf8("pushButton_2"));
        pushButton_2->setFont(font);
        pushButton_2->setStyleSheet(QString::fromUtf8("QPushButton {\n"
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

        horizontalLayout->addWidget(pushButton_2);

        pushButton = new QPushButton(layoutWidget_2);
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
"}\n"
"\n"
""));

        horizontalLayout->addWidget(pushButton);

        layoutWidget_3 = new QWidget(SecondWin);
        layoutWidget_3->setObjectName(QString::fromUtf8("layoutWidget_3"));
        layoutWidget_3->setGeometry(QRect(10, 10, 351, 68));
        gridLayout_2 = new QGridLayout(layoutWidget_3);
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        gridLayout_2->setContentsMargins(0, 0, 0, 0);
        label_2 = new QLabel(layoutWidget_3);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        label_2->setFont(font);
        label_2->setStyleSheet(QString::fromUtf8("background-color: #cc00ff;\n"
"border: 1px solid #3498db;\n"
"color: #2c2c2c;\n"
"border-radius: 5px;\n"
"padding: 5px 10px;\n"
"font: 11pt \"Trebuchet MS\";"));
        label_2->setAlignment(Qt::AlignCenter);

        gridLayout_2->addWidget(label_2, 0, 0, 1, 1);

        lineEdit_5 = new QLineEdit(layoutWidget_3);
        lineEdit_5->setObjectName(QString::fromUtf8("lineEdit_5"));
        lineEdit_5->setStyleSheet(QString::fromUtf8("background-color: #cc00ff;\n"
"border: 1px solid #3498db;\n"
"color: #2c2c2c;\n"
"border-radius: 5px;\n"
"padding: 5px 10px;\n"
"font: 11pt \"Trebuchet MS\";"));

        gridLayout_2->addWidget(lineEdit_5, 1, 0, 1, 1);


        retranslateUi(SecondWin);

        QMetaObject::connectSlotsByName(SecondWin);
    } // setupUi

    void retranslateUi(QWidget *SecondWin)
    {
        SecondWin->setWindowTitle(QApplication::translate("SecondWin", "Form", nullptr));
        label_6->setText(QApplication::translate("SecondWin", "\320\232\320\276\320\274\320\277\321\214\321\216\321\202\320\265\321\200", nullptr));
        label_9->setText(QApplication::translate("SecondWin", "\320\224\320\260\321\202\320\260", nullptr));
        comboBox_2->setItemText(0, QApplication::translate("SecondWin", "1", nullptr));
        comboBox_2->setItemText(1, QApplication::translate("SecondWin", "2", nullptr));
        comboBox_2->setItemText(2, QApplication::translate("SecondWin", "3", nullptr));
        comboBox_2->setItemText(3, QApplication::translate("SecondWin", "4", nullptr));
        comboBox_2->setItemText(4, QApplication::translate("SecondWin", "5", nullptr));

        label->setText(QApplication::translate("SecondWin", "\320\227\320\260\320\273", nullptr));
        comboBox->setItemText(0, QApplication::translate("SecondWin", "\320\2202", nullptr));
        comboBox->setItemText(1, QApplication::translate("SecondWin", "\320\2204", nullptr));
        comboBox->setItemText(2, QApplication::translate("SecondWin", "\320\2406", nullptr));
        comboBox->setItemText(3, QApplication::translate("SecondWin", "\320\2322", nullptr));
        comboBox->setItemText(4, QApplication::translate("SecondWin", "\320\2326", nullptr));
        comboBox->setItemText(5, QApplication::translate("SecondWin", "\320\2451", nullptr));
        comboBox->setItemText(6, QApplication::translate("SecondWin", "\320\2455", nullptr));

        pushButton_3->setText(QApplication::translate("SecondWin", "\320\236\321\202\320\274\320\265\320\275\320\260", nullptr));
        pushButton_2->setText(QApplication::translate("SecondWin", "\320\241\320\261\321\200\320\276\321\201", nullptr));
        pushButton->setText(QApplication::translate("SecondWin", "\320\241\320\276\321\205\321\200\320\260\320\275\320\270\321\202\321\214", nullptr));
        label_2->setText(QApplication::translate("SecondWin", "\320\244\320\230\320\236", nullptr));
    } // retranslateUi

};

namespace Ui {
    class SecondWin: public Ui_SecondWin {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SECONDWIN_H
