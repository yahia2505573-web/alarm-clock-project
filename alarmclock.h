#include <iostream>
#include <iomanip>
#include <windows.h>
#include <ctime>
#include<unordered_map>
#include<queue>
#include<vector>
using namespace std;
class alarm {
public:
    int hours;
    int minutes;
    string label;
    alarm() {}
    alarm(string label, int hours, int minutes) {
        this->label = label;
        this->hours = hours;
        this->minutes = minutes;
    }
    void displayalarm() {
        cout << "\n" << label << " / " << hours << ":"
            << setfill('0') << setw(2) << minutes
            << setfill(' ') << "\n";
    }
    void addminuts(int m) {
        minutes += m;
        if (minutes > 59) {
            minutes -= 60;
            if (hours != 23)
                hours++;
            else
                hours = 0;

        }
    }
    void addHours(int h) {
        hours += h;
        if (hours > 23) {
            hours -= 24;
        }
    }
    bool operator>(const alarm& other) const {
        if (hours != other.hours) return hours > other.hours;
        return minutes > other.minutes;
    }
};
class alarmclock {
private:
    unordered_map<string, alarm> alrm;
    priority_queue<alarm, vector<alarm>, greater<alarm>> alarms;
    time_t lastTick;   

public:
    int currentH;
    int currentM;
    alarmclock() {
        time_t now = time(nullptr);     
        tm t;
        localtime_s(&t, &now);          
        currentH = t.tm_hour;
        currentM = t.tm_min;
        lastTick = now - t.tm_sec;      
    }
    void addAlarm(string label, int hours, int minutes) {
        if (alrm.find(label) != alrm.end()) {
            cout << "alarm label is already taken try again\n";
            return;
        }
        alarm a(label, hours, minutes);
        alrm[label] = a;
        alarms.push(a);
    }
    void editAlarm(string label, int newh, int newm) {
        if (newh > 23 || newh < 0 || newm > 59 || newm < 0) {
            cerr << "invalid time \n";
            return;
        }
        for (auto& x : alrm) {
            if (label == x.first) {
                alarm a(label, newh, newm);
                x.second = a;
                alarms.push(a);
                alarms = priority_queue<alarm, vector<alarm>, greater<alarm>>();
                alarms.push(x.second);
                return;
            }
        }
        cout << "alarm not found \n";
    }
    void canceLAlarm(string label) {
        if (alrm.find(label) == alrm.end()) {
            cerr << "alarm not found\n";
            return;
        }
        alrm.erase(label);
        alarms = priority_queue<alarm, vector<alarm>, greater<alarm>>();
        for (const auto& x : alrm) {
            alarms.push(x.second);
        }

    }
    void runClock() {
        while (time(nullptr) - lastTick >= 60) {         
            lastTick += 60;                              
            if (currentH == 23 && currentM == 59) {
                currentH = 0;
                currentM = 0;
            }
            else if (currentH != 23 && currentM == 59) {
                currentH++;
                currentM = 0;
            }
            else
                currentM++;
            while (!alarms.empty() && alarms.top().hours == currentH && alarms.top().minutes == currentM) {
                alarm a = alarms.top();
                alarms.pop();
                ring(a);
            }
        }
    }
    void snooze(alarm a) {
        a.addminuts(5);
        alrm[a.label] = a;
        alarms.push(a);
    }
    void ring(alarm a) {
        a.displayalarm();
        Beep(1000, 1000);
        cout <<" snooze 5 minutes ? (y, n) : ";
        char x;
        cin >> x;
        if (x == 'y')
            snooze(a);
        else {
            alrm.erase(a.label);
        }
    }
    void showAlarms() {
        for (auto& x : alrm) {
            x.second.displayalarm();
        }
        if (alrm.empty())
            cerr << "\nthere is no alarms\n";
    }

    // ---- added for the Qt window, nothing above this line was changed ----
    // gets one alarm by its label, false if it does not exist
    bool getAlarm(string label, alarm& out) {
        auto it = alrm.find(label);
        if (it == alrm.end())
            return false;
        out = it->second;
        return true;
    }
    // all the alarms in the map, in the same order as showAlarms
    vector<alarm> getAlarms() {
        vector<alarm> list;
        for (auto& x : alrm) {
            list.push_back(x.second);
        }
        return list;
    }
    // moves the clock one minute forward when 60 seconds passed (the same steps as runClock), false if not yet
    bool tick() {
        if (time(nullptr) - lastTick < 60)
            return false;
        lastTick += 60;
        if (currentH == 23 && currentM == 59) {
            currentH = 0;
            currentM = 0;
        }
        else if (currentH != 23 && currentM == 59) {
            currentH++;
            currentM = 0;
        }
        else
            currentM++;
        return true;
    }
    // true if the earliest alarm is set for the current time (the same check as in runClock)
    bool alarmDue() {
        return !alarms.empty() && alarms.top().hours == currentH && alarms.top().minutes == currentM;
    }
    // takes the earliest alarm out of the heap and gives it back
    alarm popAlarm() {
        alarm a = alarms.top();
        alarms.pop();
        return a;
    }
    // the alarm is finished, remove it from the map (the else part of ring)
    void dismiss(alarm a) {
        alrm.erase(a.label);
    }
    // empties the heap and refills it from the map (the same steps as canceLAlarm)
    void rebuildHeap() {
        alarms = priority_queue<alarm, vector<alarm>, greater<alarm>>();
        for (const auto& x : alrm) {
            alarms.push(x.second);
        }
    }

};
