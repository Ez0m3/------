#include "workersystem.h"
#include "employee.h"
#include "manager.h"
#include "boss.h"
#include <iostream>
#include <fstream>
#include <algorithm>
#include <limits>

WorkerSystem::WorkerSystem() {
    m_workers.reserve(5);  // 初始容量
}

WorkerSystem::~WorkerSystem() {
    clearWorkers();
}

void WorkerSystem::addWorker() {
    int id;
    std::string name;
    int type;
    
    std::cout << "请输入职工编号：" << std::endl;
    while (!(std::cin >> id)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "输入无效，请输入数字：" << std::endl;
    }
    
    // 检查ID是否已存在
    if (findWorkerIndex(id) != -1) {
        std::cout << "编号已存在！" << std::endl;
        return;
    }
    
    std::cout << "请输入职工姓名：" << std::endl;
    std::cin >> name;
    
    std::cout << "该员工为：1.职工 2.经理 3.老板" << std::endl;
    while (true) {
        if (!(std::cin >> type) || type < 1 || type > 3) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "输入无效，请输入1-3：" << std::endl;
            continue;
        }
        break;
    }
    
    Worker* worker = createWorker(id, name, type);
    if (worker) {
        m_workers.push_back(worker);
        std::cout << "员工添加成功" << std::endl;
    }
}

void WorkerSystem::showWorkers() const {
    if (m_workers.empty()) {
        std::cout << "系统中没有员工信息" << std::endl;
        return;
    }
    
    for (const auto* worker : m_workers) {
        worker->showInfo();
    }
}

void WorkerSystem::deleteWorker() {
    int id;
    std::cout << "请输入需要删除的员工编号（输入0取消）：" << std::endl;
    
    while (true) {
        if (!(std::cin >> id)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "输入无效，请输入数字：" << std::endl;
            continue;
        }
        
        if (id == 0) {
            std::cout << "删除操作已取消" << std::endl;
            return;
        }
        
        int index = findWorkerIndex(id);
        if (index == -1) {
            std::cout << "未找到编号为" << id << "的员工，请重新输入：" << std::endl;
            continue;
        }
        
        delete m_workers[index];
        m_workers.erase(m_workers.begin() + index);
        std::cout << "员工删除成功" << std::endl;
        return;
    }
}

void WorkerSystem::modifyWorker() {
    int id;
    std::cout << "请输入需要修改的员工编号（输入0取消）：" << std::endl;
    
    while (true) {
        if (!(std::cin >> id)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "输入无效，请输入数字：" << std::endl;
            continue;
        }
        
        if (id == 0) {
            std::cout << "修改操作已取消" << std::endl;
            return;
        }
        
        int index = findWorkerIndex(id);
        if (index == -1) {
            std::cout << "未找到编号为" << id << "的员工，请重新输入：" << std::endl;
            continue;
        }
        
        // 显示当前信息
        m_workers[index]->showInfo();
        
        // 获取新信息
        int newId;
        std::string newName;
        int newType;
        
        std::cout << "输入新编号：" << std::endl;
        std::cin >> newId;
        std::cout << "输入新姓名：" << std::endl;
        std::cin >> newName;
        std::cout << "选择新岗位（1.职工 2.经理 3.老板）：" << std::endl;
        
        while (true) {
            if (!(std::cin >> newType) || newType < 1 || newType > 3) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "输入无效，请输入1-3：" << std::endl;
                continue;
            }
            break;
        }
        
        // 创建新员工并替换
        Worker* newWorker = createWorker(newId, newName, newType);
        if (newWorker) {
            delete m_workers[index];
            m_workers[index] = newWorker;
            std::cout << "员工信息修改成功" << std::endl;
            newWorker->showInfo();
        }
        return;
    }
}

void WorkerSystem::findWorker() const {
    int choice;
    std::cout << "1.按编号查找 2.按姓名查找 0.退出查找" << std::endl;
    
    while (true) {
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "输入无效：" << std::endl;
            continue;
        }
        
        switch (choice) {
            case 0:
                return;
            case 1: {
                int id;
                std::cout << "请输入员工编号（输入0取消）：" << std::endl;
                while (true) {
                    if (!(std::cin >> id)) {
                        std::cin.clear();
                        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                        std::cout << "输入无效，请输入数字：" << std::endl;
                        continue;
                    }
                    
                    if (id == 0) {
                        std::cout << "查找已取消" << std::endl;
                        return;
                    }
                    
                    int index = findWorkerIndex(id);
                    if (index == -1) {
                        std::cout << "未找到该员工，请重新输入：" << std::endl;
                        continue;
                    }
                    
                    m_workers[index]->showInfo();
                    return;
                }
            }
            case 2: {
                std::string name;
                std::cout << "请输入员工姓名（输入-1取消）：" << std::endl;
                while (true) {
                    std::cin >> name;
                    if (name == "-1") {
                        std::cout << "查找已取消" << std::endl;
                        return;
                    }
                    
                    bool found = false;
                    for (const auto* worker : m_workers) {
                        if (worker->getName() == name) {
                            worker->showInfo();
                            found = true;
                            break;
                        }
                    }
                    
                    if (found) return;
                    
                    std::cout << "未找到该员工，请重新输入姓名：" << std::endl;
                }
            }
            default:
                std::cout << "输入无效，请重新选择：" << std::endl;
        }
    }
}

void WorkerSystem::sortWorkers() {
    std::sort(m_workers.begin(), m_workers.end(), 
              [](const Worker* a, const Worker* b) {
                  return a->getId() < b->getId();
              });
    
    std::cout << "员工信息已按编号升序排列！输入1查看排序结果：" << std::endl;
    int choice;
    std::cin >> choice;
    if (choice == 1) {
        showWorkers();
    }
}

void WorkerSystem::clearWorkers() {
    for (auto* worker : m_workers) {
        delete worker;
    }
    m_workers.clear();
    std::cout << "所有员工信息已清空" << std::endl;
}

void WorkerSystem::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cout << "无法打开文件进行保存" << std::endl;
        return;
    }
    
    for (const auto* worker : m_workers) {
        file << worker->getId() << " " 
             << worker->getName() << " " 
             << getWorkerType(worker) << std::endl;
    }
    
    file.close();
    std::cout << "数据已保存到 " << filename << std::endl;
}

void WorkerSystem::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "员工信息文件不存在，将创建新的数据库" << std::endl;
        return;
    }
    
    int id, type;
    std::string name;
    
    while (file >> id >> name >> type) {
        Worker* worker = createWorker(id, name, type);
        if (worker) {
            m_workers.push_back(worker);
        }
    }
    
    file.close();
    std::cout << "已加载" << m_workers.size() << "条员工信息" << std::endl;
}

int WorkerSystem::findWorkerIndex(int id) const {
    for (size_t i = 0; i < m_workers.size(); ++i) {
        if (m_workers[i]->getId() == id) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

Worker* WorkerSystem::createWorker(int id, const std::string& name, int type) {
    switch (type) {
        case 1: return new Employee(id, name);
        case 2: return new Manager(id, name);
        case 3: return new Boss(id, name);
        default: 
            std::cout << "无效的员工类型" << std::endl;
            return nullptr;
    }
}

int WorkerSystem::getWorkerType(const Worker* worker) const {
    if (dynamic_cast<const Employee*>(worker)) return 1;
    if (dynamic_cast<const Manager*>(worker)) return 2;
    if (dynamic_cast<const Boss*>(worker)) return 3;
    return 0;
}