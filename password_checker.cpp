#include <cctype>
#include <iostream>
#include <string>

class Password {
private:
    std::string value;

    bool has(int (*test)(int)) const {
        for (unsigned char c : value)
            if (test(c)) return true;
        return false;
    }

public:
    void set(const std::string& v) { value = v; }

    std::size_t length() const { return value.length(); }

    // One point each: length 8+, length 12+, lower, upper, digit, symbol
    int score() const {
        return (length() >= 8) + (length() >= 12) + has(std::islower)
             + has(std::isupper) + has(std::isdigit) + has(std::ispunct);
    }

    std::string strength() const {
        if (length() < 8 || score() <= 2) return "Weak";
        if (score() <= 4) return "Medium";
        return "Strong";
    }

    void report() const {
        std::cout << "\nLength: " << length() << " characters"
                  << "\nStrength: " << strength() << '\n';

        if (length() < 12) std::cout << "- Use at least 12 characters\n";
        if (!has(std::islower)) std::cout << "- Add a lowercase letter\n";
        if (!has(std::isupper)) std::cout << "- Add an uppercase letter\n";
        if (!has(std::isdigit)) std::cout << "- Add a digit\n";
        if (!has(std::ispunct)) std::cout << "- Add a symbol\n";
    }
};

class PasswordManager {
private:
    Password password;

public:
    void run() {
        std::string input, choice;

        while (true) {
            std::cout << "\nEnter a password: ";
            if (!std::getline(std::cin, input)) return;
            if (input.empty()) {
                std::cout << "Password cannot be empty.\n";
                continue;
            }

            password.set(input);
            password.report();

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
    PasswordManager manager;
    manager.run();
    return 0;
}
