#include "core.h"
#include <cmath>
#include <sstream>
#include <iomanip>

std::string MathCore::formatResult(double value) {
    if (std::isnan(value) || std::isinf(value)) {
        return "Ошибка";
    }
    // Если число целое (с учётом погрешности float)
    if (std::abs(value - std::round(value)) < 1e-9 && std::abs(value) < 1e15) {
        return std::to_string(static_cast<long long>(std::round(value)));
    }
    std::ostringstream out;
    out << std::setprecision(10) << std::noshowpoint << value;
    std::string str = out.str();
    // Убираем лишние нули после точки, если есть
    if (str.find('.') != std::string::npos) {
        str.erase(str.find_last_not_of('0') + 1, std::string::npos);
        if (str.back() == '.') str.pop_back();
    }
    return str;
}

std::string MathCore::calculateBinary(double a, double b, const std::string& op) {
    double res = 0.0;
    if (op == "+") {
        res = a + b;
    } else if (op == "-") {
        res = a - b;
    } else if (op == "×") {
        res = a * b;
    } else if (op == "÷") {
        if (b == 0.0) return "Ошибка";
        res = a / b;
    } else if (op == "xʸ") {
        res = std::pow(a, b);
    } else {
        return "Ошибка";
    }
    return formatResult(res);
}

std::string MathCore::calculateUnary(double a, const std::string& op) {
    double res = 0.0;
    if (op == "√x") {
        if (a < 0.0) return "Ошибка";
        res = std::sqrt(a);
    } else if (op == "x²") {
        res = std::pow(a, 2.0);
    } else if (op == "%") {
        res = a / 100.0;
    } else if (op == "±") {
        res = -a;
    } else {
        return "Ошибка";
    }
    return formatResult(res);
}
