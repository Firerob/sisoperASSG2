#include "schedulers.h"
#include <sstream>

int main() {
    std::vector<Proceso> procesos;
    std::string line;
    int idCounter = 1;

    while (std::getline(std::cin, line)) {
        if (line.empty() || line[0] == '#') continue;

        std::stringstream ss(line);
        std::string pid, btStr, atStr, qStr, prStr;
        if (std::getline(ss, pid, ';') &&
            std::getline(ss, btStr, ';') &&
            std::getline(ss, atStr, ';') &&
            std::getline(ss, qStr, ';') &&
            std::getline(ss, prStr, ';')) 
        {
            int bt = std::stoi(btStr);
            int at = std::stoi(atStr);
            int pr = std::stoi(prStr);
            
            procesos.push_back(Proceso(0, pr, bt, at, idCounter++));
        }
    }

    // ===================== FCFS =====================
    {
        FCFS fcfs;
        for (auto p : procesos) fcfs.addProcess(p);
        fcfs.run();
        std::cout << "==== FCFS ====\n";
        fcfs.printProccesses();
        std::cout << "\n";
    }

    // ===================== SJF =====================
    {
        SJF sjf;
        for (auto p : procesos) sjf.addProcess(p);
        sjf.run();
        std::cout << "==== SJF ====\n";
        sjf.printProccesses();
        std::cout << "\n";
    }

    // ===================== STCF =====================
    {
        STCF stcf;
        for (auto p : procesos) stcf.addProcess(p);
        stcf.run();
        std::cout << "==== STCF ====\n";
        stcf.printProccesses();
        std::cout << "\n";
    }

    // ===================== Round Robin =====================
    {
        int quantum = 3; // configurable
        RR rr(quantum);
        for (auto p : procesos) rr.addProcess(p);
        rr.run();
        std::cout << "==== Round Robin (Q=" << quantum << ") ====\n";
        rr.printProccesses();
        std::cout << "\n";
    }

    return 0;
}
