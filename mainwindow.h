#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>
#include "alarmclock.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:                    // functions that run when something happens in the window
    void on_btnAdd_clicked();     // the Add button was pressed
    void on_btnEdit_clicked();    // the Edit button was pressed
    void on_btnDelete_clicked();  // the Delete button was pressed
    void checkClock();            // the timer calls this every second

private:
    Ui::MainWindow* ui;           // the window designed in Qt Designer (mainwindow.ui)
    alarmclock myClock;           // your alarmclock class, it holds the heap and the hash map
    QTimer timer;                 // calls checkClock every second (it replaces the loop in main)
    void showTime();              // writes the current time on the big label
    void showAlarms();            // fills the list with the pending alarms
    void ringAlarm(alarm al);     // shows the alarm and asks about snooze
};

#endif
