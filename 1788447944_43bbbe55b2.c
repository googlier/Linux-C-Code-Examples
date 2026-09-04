#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define INSTANCE Singleton::getInstance()

class Singleton {
private:
    static Singleton* instance;
    Singleton() {}
public:
    static Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }
    void printMessage() {
        printf("Hello, this is a Singleton instance.\n");
    }
};

int main() {
    srand(time(0));
    int choice = rand() % 3 + 1;

    if (choice == 1) {
        INSTANCE->printMessage();
    } else if (choice == 2) {
        INSTANCE->printMessage();
    } else {
        INSTANCE->printMessage();
    }

    return 0;
}