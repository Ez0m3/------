#include "workersystem.h"
#include <iostream>
#include <limits>

void showMenu() {
    std::cout << "****** 职工管理系统 1.0 ******" << std::endl;
    std::cout << "****** 0. 退出管理系统 ******" << std::endl;
    std::cout << "****** 1. 添加职工信息 ******" << std::endl;
    std::cout << "****** 2. 显示职工信息 ******" << std::endl;
    std::cout << "****** 3. 删除职工信息 ******" << std::endl;
    std::cout << "****** 4. 修改职工信息 ******" << std::endl;
    std::cout << "****** 5. 查找职工信息 ******" << std::endl;
    std::cout << "****** 6. 按照编号排序 ******" << std::endl;
    std::cout << "****** 7. 清空职工信息 ******" << std::endl;
}

void runMenu(WorkerSystem& system) {
    while (true) {
        showMenu();
        int choice;
        
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "输入无效，请重新输入" << std::endl;
            ::system("pause");
            ::system("cls");
            continue;
        }
        
        switch (choice) {
            case 0:
                std::cout << "感谢使用，再见！" << std::endl;
                return;
            case 1:
                system.addWorker();
                break;
            case 2:
                system.showWorkers();
                break;
            case 3:
                system.deleteWorker();
                break;
            case 4:
                system.modifyWorker();
                break;
            case 5:
                system.findWorker();
                break;
            case 6:
                system.sortWorkers();
                break;
            case 7:
                system.clearWorkers();
                break;
            default:
                std::cout << "输入无效，请重新选择" << std::endl;
        }
        
        ::system("pause");
        ::system("cls");
    }
}

int main() {
    WorkerSystem system;
    system.loadFromFile();
    runMenu(system);
    system.saveToFile();
    return 0;
}