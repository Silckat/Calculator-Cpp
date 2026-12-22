#pragma once
#include <string>

class MathCore {
public:
    static std::string formatResult(double value);
    std::string calculateBinary(double a, double b, const std::string& op);
    std::string calculateUnary(double a, const std::string& op);
};
