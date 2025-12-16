#include "manager.h"

Manager::Manager(int id, const std::string& name) 
    : Worker(id, name) {
}

void Manager::showInfo() const {
    std::cout << "经理 编号：" << m_id << "  姓名：" << m_name << std::endl;
}