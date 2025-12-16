#pragma once
#include "worker.h"

class Employee : public Worker {
public:
    Employee(int id, const std::string& name);
    virtual void showInfo() const override;
};