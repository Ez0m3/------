#include "employee.h"

Employee::Employee(int id, const std::string& name) 
    : Worker(id, name) {
}

void Employee::showInfo() const {
    std::cout << "职工 编号：" << m_id << "  姓名：" << m_name << std::endl;
}