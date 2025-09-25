#ifndef SCHEDULERS_H
#define SCHEDULERS_H

#include <iostream>
#include <queue>
#include <vector>
#include <iomanip>
#include <algorithm>

// ===================== Proceso =====================
struct Proceso {
    bool state;
    int  priority;
    int  burstTime;      // BT
    int  arrivalTime;    // AT
    int  id;
    int  waitingTime;    // WT
    int  turnaroundTime; // TAT
    int  startTime;      // ST
    int  endTime;        // CT
    int  time;           // remaining time
    bool baja;
    bool setTime;

    Proceso(int s, int p, int b, int a, int i)
        : state(false), priority(p), burstTime(b), arrivalTime(a), id(i),
          waitingTime(0), turnaroundTime(0), startTime(-1), endTime(-1),
          time(b), baja(false), setTime(false) {}

    Proceso() : state(false), priority(0), burstTime(0), arrivalTime(0), id(0),
          waitingTime(0), turnaroundTime(0), startTime(-1), endTime(-1),
          time(0), baja(false), setTime(false) {}

    void reduceTime() { if (time > 0) --time; }
    int getResponseTime() const { return startTime - arrivalTime; }
    int getCompletionTime() const { return endTime; }
};

// ===================== Scheduler Base =====================
struct Scheduler {
    std::queue<Proceso> processes;
    std::vector<Proceso> processList;
    int currentTime;
    int totalWaitingTime;
    int totalTurnaroundTime;
    int totalProcesses;
    int totalBurstTime;

    Scheduler()
        : currentTime(0), totalWaitingTime(0), totalTurnaroundTime(0),
          totalProcesses(0), totalBurstTime(0) {}

    void addProcess(const Proceso &p) {
        totalBurstTime += p.burstTime;
        if (processes.empty() || p.arrivalTime >= processes.back().arrivalTime) {
            processes.push(p);
        } else {
            std::queue<Proceso> temp;
            bool inserted = false;
            while (!processes.empty()) {
                Proceso q = processes.front();
                processes.pop();
                if (!inserted && p.arrivalTime < q.arrivalTime) {
                    temp.push(p);
                    inserted = true;
                }
                temp.push(q);
            }
            if (!inserted) temp.push(p);
            processes.swap(temp);
        }
    }

    void setCurrentTime(int c) { currentTime = c; }
    int getCurrentTime() const { return currentTime; }
    void increaseCurrentTime() { ++currentTime; }
    void reduceTotalBurstTime() { if (totalBurstTime > 0) --totalBurstTime; }

    void sumTotalWaitingTime(int t) { totalWaitingTime += t; }
    void sumTotalTurnaroundTime(int t) { totalTurnaroundTime += t; }
    void sumProcesses() { ++totalProcesses; }

    std::queue<Proceso>* getProcesses() { return &processes; }
    std::vector<Proceso>* getProcessesList() { return &processList; }

    // Impresión final
    void printProccesses() const {
        std::cout << "PID;BT;AT;WT;CT;RT;TAT\n";

        double sumWT = 0, sumCT = 0, sumRT = 0, sumTAT = 0;
        int n = processList.size();

        for (const auto &pr : processList) {
            std::cout << pr.id << ";"
                      << pr.burstTime << ";"
                      << pr.arrivalTime << ";"
                      << pr.waitingTime << ";"
                      << pr.endTime << ";"
                      << pr.getResponseTime() << ";"
                      << pr.turnaroundTime << "\n";

            sumWT  += pr.waitingTime;
            sumCT  += pr.endTime;
            sumRT  += pr.getResponseTime();
            sumTAT += pr.turnaroundTime;
        }

        if (n > 0) {
            std::cout << "WT="  << std::fixed << std::setprecision(2) << sumWT / n
                      << "; CT="  << sumCT / n
                      << "; RT="  << sumRT / n
                      << "; TAT=" << sumTAT / n << "\n";
        }
    }

    virtual void run() = 0;
};

// ===================== FCFS =====================
struct FCFS : public Scheduler {
    void run() override {
        auto *q = getProcesses();
        while (!q->empty()) {
            Proceso p = q->front();
            if (p.arrivalTime > getCurrentTime()) {
                setCurrentTime(p.arrivalTime);
            }
            p.startTime = getCurrentTime();
            p.setTime   = true;
            while (p.time > 0) {
                p.reduceTime();
                increaseCurrentTime();
                reduceTotalBurstTime();
            }
            p.endTime        = getCurrentTime();
            p.turnaroundTime = p.endTime - p.arrivalTime;
            p.waitingTime    = p.turnaroundTime - p.burstTime;
            sumTotalWaitingTime(p.waitingTime);
            sumTotalTurnaroundTime(p.turnaroundTime);
            getProcessesList()->push_back(p);
            q->pop();
            sumProcesses();
        }
    }
};

// ===================== SJF =====================
struct SJF : public Scheduler {
    void run() override {
        std::vector<Proceso> all;
        while (!getProcesses()->empty()) {
            all.push_back(getProcesses()->front());
            getProcesses()->pop();
        }
        std::sort(all.begin(), all.end(),
                  [](const Proceso&a,const Proceso&b){ return a.arrivalTime < b.arrivalTime; });

        int n = all.size();
        while ((int)getProcessesList()->size() < n) {
            int best = -1;
            for (int i=0;i<n;i++) {
                if (all[i].time > 0 && all[i].arrivalTime <= getCurrentTime()) {
                    if (best==-1 || all[i].burstTime < all[best].burstTime) {
                        best = i;
                    }
                }
            }
            if (best==-1) {
                for (int i=0;i<n;i++) {
                    if (all[i].time > 0) {
                        setCurrentTime(all[i].arrivalTime);
                        break;
                    }
                }
                continue;
            }
            Proceso &p = all[best];
            p.startTime = getCurrentTime();
            p.setTime   = true;
            while (p.time > 0) {
                p.reduceTime();
                increaseCurrentTime();
                reduceTotalBurstTime();
            }
            p.endTime        = getCurrentTime();
            p.turnaroundTime = p.endTime - p.arrivalTime;
            p.waitingTime    = p.turnaroundTime - p.burstTime;
            sumTotalWaitingTime(p.waitingTime);
            sumTotalTurnaroundTime(p.turnaroundTime);
            getProcessesList()->push_back(p);
            sumProcesses();
        }
    }
};

// ===================== STCF =====================
struct STCF : public Scheduler {
    void run() override {
        std::vector<Proceso> all;
        while (!getProcesses()->empty()) {
            all.push_back(getProcesses()->front());
            getProcesses()->pop();
        }
        std::sort(all.begin(), all.end(),
                  [](const Proceso&a,const Proceso&b){ return a.arrivalTime < b.arrivalTime; });

        int n = all.size(), finished = 0;
        while (finished < n) {
            int best = -1;
            for (int i=0;i<n;i++) {
                if (all[i].time > 0 && all[i].arrivalTime <= getCurrentTime()) {
                    if (best==-1 || all[i].time < all[best].time) {
                        best = i;
                    }
                }
            }
            if (best==-1) {
                for (int i=0;i<n;i++) {
                    if (all[i].time > 0) {
                        setCurrentTime(all[i].arrivalTime);
                        break;
                    }
                }
                continue;
            }
            Proceso &p = all[best];
            if (!p.setTime) {
                p.startTime = getCurrentTime();
                p.setTime   = true;
            }
            p.reduceTime();
            increaseCurrentTime();
            reduceTotalBurstTime();
            if (p.time==0) {
                p.endTime        = getCurrentTime();
                p.turnaroundTime = p.endTime - p.arrivalTime;
                p.waitingTime    = p.turnaroundTime - p.burstTime;
                sumTotalWaitingTime(p.waitingTime);
                sumTotalTurnaroundTime(p.turnaroundTime);
                getProcessesList()->push_back(p);
                sumProcesses();
                finished++;
            }
        }
    }
};

// ===================== RR =====================
struct RR : public Scheduler {
    int quantum;
    explicit RR(int q) : quantum(q) {}
    void run() override {
        std::vector<Proceso> all;
        while (!getProcesses()->empty()) {
            all.push_back(getProcesses()->front());
            getProcesses()->pop();
        }
        std::sort(all.begin(), all.end(),
                  [](const Proceso&a,const Proceso&b){ return a.arrivalTime < b.arrivalTime; });

        std::queue<int> ready;
        int n = all.size(), nextArrival = 0;

        while ((int)getProcessesList()->size() < n) {
            while (nextArrival < n && all[nextArrival].arrivalTime <= getCurrentTime()) {
                ready.push(nextArrival);
                nextArrival++;
            }
            if (ready.empty()) {
                if (nextArrival < n) {
                    setCurrentTime(all[nextArrival].arrivalTime);
                    continue;
                }
            }
            if (ready.empty()) break;

            int idx = ready.front(); ready.pop();
            Proceso &p = all[idx];
            if (!p.setTime) {
                p.startTime = getCurrentTime();
                p.setTime   = true;
            }
            int slice = std::min(quantum, p.time);
            for (int t=0;t<slice;t++) {
                p.reduceTime();
                increaseCurrentTime();
                reduceTotalBurstTime();
                while (nextArrival < n && all[nextArrival].arrivalTime <= getCurrentTime()) {
                    ready.push(nextArrival);
                    nextArrival++;
                }
            }
            if (p.time == 0) {
                p.endTime        = getCurrentTime();
                p.turnaroundTime = p.endTime - p.arrivalTime;
                p.waitingTime    = p.turnaroundTime - p.burstTime;
                sumTotalWaitingTime(p.waitingTime);
                sumTotalTurnaroundTime(p.turnaroundTime);
                getProcessesList()->push_back(p);
                sumProcesses();
            } else {
                ready.push(idx);
            }
        }
    }
};

#endif
