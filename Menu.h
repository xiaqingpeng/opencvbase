#ifndef OPENCV_MENU_H
#define OPENCV_MENU_H

#include <functional>
#include <string>
#include <vector>

namespace opencvdemo {

class Menu {
public:
    using Action = std::function<void()>;

    explicit Menu(std::string title);

    void addItem(char key, std::string label, Action action, bool pauseAfterAction = true);
    void run() const;

private:
    struct Item {
        char key;
        std::string label;
        Action action;
        bool pauseAfterAction;
    };

    std::string title_;
    std::vector<Item> items_;
};

void waitForEnter();
void printSection(const std::string& title);

} // namespace opencvdemo

#endif