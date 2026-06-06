#include "Menu.h"
#include <iostream>
#include <limits>

namespace opencvdemo {

Menu::Menu(std::string title) : title_(std::move(title)) {}

void Menu::addItem(char key, std::string label, Action action, bool pauseAfterAction) {
    items_.push_back({key, std::move(label), std::move(action), pauseAfterAction});
}

void Menu::run() const {
    while (true) {
        // Clear screen (works on most terminals)
        std::cout << "\033[2J\033[H";
        
        // Print title
        std::cout << "╔════════════════════════════════════════╗\n";
        std::cout << "║     " << title_ << "     ║\n";
        std::cout << "╠════════════════════════════════════════╣\n";
        
        // Print menu items
        for (const auto& item : items_) {
            std::cout << "║  " << item.key << ". " << item.label;
            size_t padding = std::max(0, 33 - (int)item.label.length() - 4);
            std::cout << std::string(padding, ' ') << "║\n";
        }
        
        std::cout << "╚════════════════════════════════════════╝\n";
        std::cout << "请输入选择: ";
        
        // Get user input
        char choice;
        std::cin >> choice;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        
        // Find and execute action
        bool found = false;
        for (const auto& item : items_) {
            if (item.key == choice) {
                item.action();
                
                if (item.pauseAfterAction) {
                    waitForEnter();
                }
                
                found = true;
                break;
            }
        }
        
        if (!found) {
            std::cout << "无效选择，请重新输入！\n";
            waitForEnter();
        }
    }
}

void waitForEnter() {
    std::cout << "\n按 Enter 键继续...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void printSection(const std::string& title) {
    std::cout << "\n === " << title << " ===\n";
}

} // namespace opencvdemo