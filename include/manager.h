#pragma once
#include "worker.h"

class Manager : public Worker {
public:
    Manager(int id, const std::string& name);
    virtual void showInfo() const override;
};