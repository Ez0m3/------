#pragma once
#include <string>
#include <iostream>

class Worker {
public:
    Worker(int id, const std::string& name);
    virtual ~Worker() = default;
    
    virtual void showInfo() const = 0;
    
    int getId() const { return m_id; }
    const std::string& getName() const { return m_name; }
    
protected:
    int m_id;
    std::string m_name;
};