#include "boss.h"

Boss::Boss(int id, const std::string& name) 
    : Worker(id, name) {
}

void Boss::showInfo() const {
    std::cout << "老板 编号：" << m_id << "  姓名：" << m_name << std::endl;
}