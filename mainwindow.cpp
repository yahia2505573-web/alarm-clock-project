#include <QMessageBox>
#include "ui_mainwindow.h"
#include "mainwindow.h"

// turns an alarm into text like  wake up / 7:05  (the same look as your displayalarm)
static QString alarmText(const alarm& al) {
    return QString::fromStdString(al.label) + " / " + QString::number(al.hours) + ":" +
           QString("%1").arg(al.minutes, 2, 10, QChar('0'));    // minutes always get 2 digits
}

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);                                           // builds the window made in Qt Designer
    connect(&timer, &QTimer::timeout, this, &MainWindow::checkClock);   // every time the timer ends, run checkClock
    timer.start(1000);                                           // 1000 milliseconds = every second
    showTime();
    showAlarms();
}

MainWindow::~MainWindow() {
    delete ui;
}

// the same look as your console clock:  10 : 05
void MainWindow::showTime() {
    ui->lblTime->setText(QString::number(myClock.currentH) + " : " +
                         QString("%1").arg(myClock.currentM, 2, 10, QChar('0')));
}

// like your showAlarms, but it writes the alarms in the list
void MainWindow::showAlarms() {
    ui->listAlarms->clear();                                     // remove the old rows
    vector<alarm> list = myClock.getAlarms();
    for (const alarm& al : list)
        ui->listAlarms->addItem(alarmText(al));                  // one row for each alarm
    if (list.empty())
        ui->listAlarms->addItem("there is no alarms");
}

// like your runClock: move the clock when a minute passed, then ring the alarms that are due
void MainWindow::checkClock() {
    while (myClock.tick()) {                                     // true when 60 seconds passed and the clock moved
        showTime();
        while (myClock.alarmDue()) {                             // ring every alarm set for this minute
            alarm al = myClock.popAlarm();                       // take it out of the heap
            ringAlarm(al);
        }
    }
}

// like your ring: show the alarm, beep, ask about snooze
void MainWindow::ringAlarm(alarm al) {
    timer.stop();                                                // pause the clock while we wait for the answer (your console waited on cin)
    Beep(1000, 1000);                                            // the same Beep as your ring
    QMessageBox::StandardButton answer =
        QMessageBox::question(this, "Alarm", alarmText(al) + "\n\nsnooze 5 minutes ?");   // a window with Yes and No
    if (answer == QMessageBox::Yes)
        myClock.snooze(al);                                      // your snooze: 5 minutes later, back in the map and the heap
    else
        myClock.dismiss(al);                                     // your else part: remove it from the map
    showAlarms();
    timer.start(1000);                                           // continue the clock
}

void MainWindow::on_btnAdd_clicked() {
    string label = ui->lineLabel->text().trimmed().toStdString();   // the label typed in the box
    int h = ui->spinHours->value();                              // the hours chosen in the box
    int m = ui->spinMinutes->value();                            // the minutes chosen in the box
    if (label.empty()) {
        QMessageBox::warning(this, "Alarm", "enter a label");
        return;
    }
    alarm existing;
    if (myClock.getAlarm(label, existing)) {                     // is the label already used?
        QMessageBox::warning(this, "Alarm", "alarm label is already taken try again");
        return;
    }
    myClock.addAlarm(label, h, m);                               // your addAlarm
    ui->lineLabel->clear();
    showAlarms();
}

void MainWindow::on_btnEdit_clicked() {
    string label = ui->lineLabel->text().trimmed().toStdString();
    int newh = ui->spinHours->value();
    int newm = ui->spinMinutes->value();
    alarm existing;
    if (!myClock.getAlarm(label, existing)) {                    // does the label exist?
        QMessageBox::warning(this, "Alarm", "alarm not found");
        return;
    }
    myClock.editAlarm(label, newh, newm);                        // your editAlarm
    myClock.rebuildHeap();                                       // your editAlarm leaves only the edited alarm in the heap, this refills it from the map
    showAlarms();
}

void MainWindow::on_btnDelete_clicked() {
    string label = ui->lineLabel->text().trimmed().toStdString();
    alarm existing;
    if (!myClock.getAlarm(label, existing)) {
        QMessageBox::warning(this, "Alarm", "alarm not found");
        return;
    }
    myClock.canceLAlarm(label);                                  // your canceLAlarm
    ui->lineLabel->clear();
    showAlarms();
}
