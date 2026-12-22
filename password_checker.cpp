#include <iostream>
#include <string>

class PasswordChecker {
private:
    std::string value;
    bool lower = false, upper = false, digit = false, symbol = false;

public:
    void set(const std::string& v) {
        value = v;
        lower = upper = digit = symbol = false;

        for (char c : value) {
            if (c >= 'a' && c <= 'z') lower = true;
            else if (c >= 'A' && c <= 'Z') upper = true;
            else if (c >= '0' && c <= '9') digit = true;
            else if (c > ' ' && c <= '~') symbol = true;  // printable ASCII symbols
        }
    }

    // One point each: length 8+, length 12+, lower, upper, digit, symbol
    int score() const {
        return (value.length() >= 8) + (value.length() >= 12)
             + lower + upper + digit + symbol;
    }

    std::string strength() const {
        if (value.length() < 8 || score() <= 2) return "Weak";
        if (value.length() < 12 || score() <= 4) return "Medium";
        return "Strong";
    }

    void report() const {
        std::cout << "\nLength: " << value.length() << " characters"
                  << "\nScore: " << score() << "/6"
                  << "\nStrength: " << strength() << '\n';

        if (value.length() < 12) std::cout << "- Use at least 12 characters\n";
        if (!lower)  std::cout << "- Add a lowercase letter\n";
        if (!upper)  std::cout << "- Add an uppercase letter\n";
        if (!digit)  std::cout << "- Add a digit\n";
        if (!symbol) std::cout << "- Add a symbol\n";
    }
};

class PasswordApp {
private:
    PasswordChecker checker;

public:
    void run() {
        std::string input, choice;

        while (true) {
            std::cout << "\nEnter a password (or 'exit' to quit): ";
            if (!std::getline(std::cin, input) || input == "exit") return;

            if (input.empty()) {
                std::cout << "Password cannot be empty.\n";
                continue;
            }

            checker.set(input);
            checker.report();

            if (checker.strength() == "Weak") {
                std::cout << "This password is too weak, try another one.\n";
                continue;
            }

            do {
                std::cout << "\n1. Use this password\n2. Change it\nChoice: ";
                if (!std::getline(std::cin, choice)) return;
            } while (choice != "1" && choice != "2");

            if (choice == "1") {
                std::cout << "Password accepted.\n";
                return;
            }
        }
    }
};

int main() {
    PasswordApp app;
    app.run();
    return 0;
}
