#pragma once
#include <string>

class Robot;

class Status {
public:
    virtual ~Status() = default;

    virtual std::string GetName() const = 0;
    virtual void OnTurnEnd(Robot& target) = 0;

    virtual bool IsExpired() const = 0;
};
