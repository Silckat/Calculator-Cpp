#include "core.h"
#include "interface.h"
#include <optional>
#include <cctype>

class CalculatorController {
private:
    MathCore core;
    IOSCalculatorUI ui;

    std::string currentInput = "0";
    std::optional<double> firstOperand = std::nullopt;
    std::string pendingOperator = "";
    bool resetOnNextDigit = false;

    void inputDigit(const std::string& digit) {
        if (currentInput == "Ошибка" || resetOnNextDigit) {
            currentInput = digit;
            resetOnNextDigit = false;
        } else {
            if (currentInput == "0") {
                currentInput = digit;
            } else if (currentInput.length() < 15) {
                currentInput += digit;
            }
        }
    }

    void inputDot() {
        if (currentInput == "Ошибка" || resetOnNextDigit) {
            currentInput = "0.";
            resetOnNextDigit = false;
        } else if (currentInput.find('.') == std::string::npos) {
            currentInput += ".";
        }
    }

    void clearAll() {
        currentInput = "0";
        firstOperand = std::nullopt;
        pendingOperator = "";
        resetOnNextDigit = false;
    }

    void backspace() {
        if (currentInput == "Ошибка" || resetOnNextDigit) {
            currentInput = "0";
            resetOnNextDigit = false;
            return;
        }
        if (currentInput.length() > 1) {
            currentInput.pop_back();
            if (currentInput == "-") currentInput = "0";
        } else {
            currentInput = "0";
        }
    }

    void applyUnary(const std::string& op) {
        if (currentInput == "Ошибка") return;
        double val = std::stod(currentInput);
        currentInput = core.calculateUnary(val, op);
        resetOnNextDigit = true;
    }

    void setOperator(const std::string& op) {
        if (currentInput == "Ошибка") return;
        if (firstOperand.has_value() && !resetOnNextDigit) {
            evaluate();
        }
        if (currentInput != "Ошибка") {
            firstOperand = std::stod(currentInput);
            pendingOperator = op;
            resetOnNextDigit = true;
        }
    }

    void evaluate() {
        if (!firstOperand.has_value() || pendingOperator.empty() || currentInput == "Ошибка") {
            return;
        }
        double secondOperand = std::stod(currentInput);
        currentInput = core.calculateBinary(firstOperand.value(), secondOperand, pendingOperator);
        firstOperand = std::nullopt;
        pendingOperator = "";
        resetOnNextDigit = true;
    }

public:
    CalculatorController(HINSTANCE hInstance)
        : ui(hInstance, [this](const std::string& key) { this->handleInput(key); }) {}

    void handleInput(const std::string& key) {
        if (key.length() == 1 && std::isdigit(static_cast<unsigned char>(key[0]))) {
            inputDigit(key);
        } else if (key == ".") {
            inputDot();
        } else if (key == "AC") {
            clearAll();
        } else if (key == "⌫") {
            backspace();
        } else if (key == "√x" || key == "x²" || key == "%" || key == "±") {
            applyUnary(key);
        } else if (key == "+" || key == "-" || key == "×" || key == "÷" || key == "xʸ") {
            setOperator(key);
        } else if (key == "=") {
            evaluate();
        }
        ui.updateDisplay(currentInput);
    }

    int run() {
        return ui.run();
    }
};

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int) {
    CalculatorController app(hInstance);
    return app.run();
}
