#include <iostream>
#include <string>

int main() {
    std::cout << "=== HelloTestApp ===\n";
    std::cout << "Enter your name: ";

    std::string name;
    std::getline(std::cin >> std::ws, name);

    std::cout << "Hello, " << name << "! Welcome to HelloTestApp 🎉\n";
    std::cout << "Press Enter to exit...";
    std::cin.get();
    return 0;
}
