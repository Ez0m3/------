#pragma once
#include "worker.h"
#include <string>
#include <vector>

class WorkerSystem {
public:
    WorkerSystem();
    ~WorkerSystem();
    
    // 核心功能
    void addWorker();
    void showWorkers() const;
    void deleteWorker();
    void modifyWorker();
    void findWorker() const;
    void sortWorkers();
    void clearWorkers();
    
    // 文件操作
    void saveToFile(const std::string& filename = "employee.txt") const;
    void loadFromFile(const std::string& filename = "employee.txt");
    
private:
    std::vector<Worker*> m_workers;
    
    // 辅助函数
    int findWorkerIndex(int id) const;
    void expandCapacity();
    Worker* createWorker(int id, const std::string& name, int type);
    int getWorkerType(const Worker* worker) const;
};