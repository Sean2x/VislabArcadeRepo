/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.7.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QGridLayout *gridLayout;
    QLabel *label_4;
    QPushButton *pushButton_2;
    QPushButton *pushButton_3;
    QPushButton *pushButton;
    QLabel *label;
    QLabel *label_2;
    QLabel *label_3;
    QPushButton *pushButton_4;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(800, 600);
        MainWindow->setStyleSheet(QString::fromUtf8("background-color: qlineargradient(spread:pad, x1:0.5, y2:0, x2:0.5, y2:0.4, stop:0 rgba(0, 0, 41, 255), stop:1 rgba(15, 15, 15, 255));"));
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        gridLayout = new QGridLayout(centralwidget);
        gridLayout->setObjectName("gridLayout");
        label_4 = new QLabel(centralwidget);
        label_4->setObjectName("label_4");
        QFont font;
        font.setFamilies({QString::fromUtf8("Cantarell Extra Bold")});
        font.setPointSize(20);
        font.setBold(true);
        label_4->setFont(font);
        label_4->setStyleSheet(QString::fromUtf8("color: rgb(0, 255, 255);\n"
"background-color: qlineargradient(spread:pad, x1:1, y1:0.5, x2:1, y2:0, stop:0 rgba(20, 20, 20, 255), stop:1 rgba(0, 0, 150, 255));"));

        gridLayout->addWidget(label_4, 2, 1, 1, 2, Qt::AlignBottom);

        pushButton_2 = new QPushButton(centralwidget);
        pushButton_2->setObjectName("pushButton_2");
        pushButton_2->setFont(font);
        pushButton_2->setStyleSheet(QString::fromUtf8("border-radius: 15ps;\n"
"color: rgb(0, 255, 255);\n"
"background-color: qlineargradient(spread:pad, x1:1, y1:0.5, x2:1, y2:0, stop:0 rgba(20, 20, 20, 255), stop:1 rgba(0, 0, 150, 255));"));

        gridLayout->addWidget(pushButton_2, 3, 0, 1, 1);

        pushButton_3 = new QPushButton(centralwidget);
        pushButton_3->setObjectName("pushButton_3");
        pushButton_3->setFont(font);
        pushButton_3->setStyleSheet(QString::fromUtf8("border-radius: 15ps;\n"
"color: rgb(0, 255, 255);\n"
"background-color: qlineargradient(spread:pad, x1:1, y1:0.5, x2:1, y2:0, stop:0 rgba(20, 20, 20, 255), stop:1 rgba(0, 0, 150, 255));"));

        gridLayout->addWidget(pushButton_3, 3, 3, 1, 1);

        pushButton = new QPushButton(centralwidget);
        pushButton->setObjectName("pushButton");
        pushButton->setFont(font);
        pushButton->setStyleSheet(QString::fromUtf8("border-radius: 15ps;\n"
"color: rgb(0, 255, 255);\n"
"background-color: qlineargradient(spread:pad, x1:1, y1:0.5, x2:1, y2:0, stop:0 rgba(20, 20, 20, 255), stop:1 rgba(0, 0, 150, 255));"));

        gridLayout->addWidget(pushButton, 3, 1, 1, 2);

        label = new QLabel(centralwidget);
        label->setObjectName("label");
        label->setStyleSheet(QString::fromUtf8("background-color: rgba(255, 255, 255, 0);"));

        gridLayout->addWidget(label, 0, 0, 1, 1);

        label_2 = new QLabel(centralwidget);
        label_2->setObjectName("label_2");
        label_2->setStyleSheet(QString::fromUtf8("background-color: rgba(255, 255, 255, 0);"));

        gridLayout->addWidget(label_2, 0, 3, 1, 1);

        label_3 = new QLabel(centralwidget);
        label_3->setObjectName("label_3");
        label_3->setStyleSheet(QString::fromUtf8("background-color: rgba(255, 255, 255, 0);"));

        gridLayout->addWidget(label_3, 0, 1, 1, 2);

        pushButton_4 = new QPushButton(centralwidget);
        pushButton_4->setObjectName("pushButton_4");
        pushButton_4->setStyleSheet(QString::fromUtf8("color: rgb(0, 255, 30);"));

        gridLayout->addWidget(pushButton_4, 2, 0, 1, 1);

        MainWindow->setCentralWidget(centralwidget);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        label_4->setText(QCoreApplication::translate("MainWindow", "TextLabel", nullptr));
        pushButton_2->setText(QCoreApplication::translate("MainWindow", "<<", nullptr));
        pushButton_3->setText(QCoreApplication::translate("MainWindow", ">>", nullptr));
        pushButton->setText(QCoreApplication::translate("MainWindow", "PLAY", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "Alien Left", nullptr));
        label_2->setText(QCoreApplication::translate("MainWindow", "Alien Right", nullptr));
        label_3->setText(QCoreApplication::translate("MainWindow", "Game Image", nullptr));
        pushButton_4->setText(QCoreApplication::translate("MainWindow", "Close UI", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
