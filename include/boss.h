#pragma once
#include "worker.h"

class Boss : public Worker {
public:
    Boss(int id, const std::string& name);
    virtual void showInfo() const override;
};