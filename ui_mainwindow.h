/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.12.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QLabel *lblTime;
    QLineEdit *lineLabel;
    QHBoxLayout *layoutTime;
    QLabel *lblHours;
    QSpinBox *spinHours;
    QLabel *lblMinutes;
    QSpinBox *spinMinutes;
    QHBoxLayout *layoutButtons;
    QPushButton *btnAdd;
    QPushButton *btnEdit;
    QPushButton *btnDelete;
    QLabel *lblPending;
    QListWidget *listAlarms;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(420, 480);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setObjectName("verticalLayout");
        lblTime = new QLabel(centralwidget);
        lblTime->setObjectName("lblTime");
        QFont font;
        font.setPointSize(32);
        font.setBold(true);
        lblTime->setFont(font);
        lblTime->setAlignment(Qt::AlignCenter);

        verticalLayout->addWidget(lblTime);

        lineLabel = new QLineEdit(centralwidget);
        lineLabel->setObjectName("lineLabel");

        verticalLayout->addWidget(lineLabel);

        layoutTime = new QHBoxLayout();
        layoutTime->setObjectName("layoutTime");
        lblHours = new QLabel(centralwidget);
        lblHours->setObjectName("lblHours");

        layoutTime->addWidget(lblHours);

        spinHours = new QSpinBox(centralwidget);
        spinHours->setObjectName("spinHours");
        spinHours->setMaximum(23);

        layoutTime->addWidget(spinHours);

        lblMinutes = new QLabel(centralwidget);
        lblMinutes->setObjectName("lblMinutes");

        layoutTime->addWidget(lblMinutes);

        spinMinutes = new QSpinBox(centralwidget);
        spinMinutes->setObjectName("spinMinutes");
        spinMinutes->setMaximum(59);

        layoutTime->addWidget(spinMinutes);


        verticalLayout->addLayout(layoutTime);

        layoutButtons = new QHBoxLayout();
        layoutButtons->setObjectName("layoutButtons");
        btnAdd = new QPushButton(centralwidget);
        btnAdd->setObjectName("btnAdd");

        layoutButtons->addWidget(btnAdd);

        btnEdit = new QPushButton(centralwidget);
        btnEdit->setObjectName("btnEdit");

        layoutButtons->addWidget(btnEdit);

        btnDelete = new QPushButton(centralwidget);
        btnDelete->setObjectName("btnDelete");

        layoutButtons->addWidget(btnDelete);


        verticalLayout->addLayout(layoutButtons);

        lblPending = new QLabel(centralwidget);
        lblPending->setObjectName("lblPending");

        verticalLayout->addWidget(lblPending);

        listAlarms = new QListWidget(centralwidget);
        listAlarms->setObjectName("listAlarms");

        verticalLayout->addWidget(listAlarms);

        MainWindow->setCentralWidget(centralwidget);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "Alarm Clock", nullptr));
        lblTime->setText(QCoreApplication::translate("MainWindow", "0 : 00", nullptr));
        lineLabel->setPlaceholderText(QCoreApplication::translate("MainWindow", "alarm label", nullptr));
        lblHours->setText(QCoreApplication::translate("MainWindow", "Hours", nullptr));
        lblMinutes->setText(QCoreApplication::translate("MainWindow", "Minutes", nullptr));
        btnAdd->setText(QCoreApplication::translate("MainWindow", "Add", nullptr));
        btnEdit->setText(QCoreApplication::translate("MainWindow", "Edit", nullptr));
        btnDelete->setText(QCoreApplication::translate("MainWindow", "Delete", nullptr));
        lblPending->setText(QCoreApplication::translate("MainWindow", "Pending alarms", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
