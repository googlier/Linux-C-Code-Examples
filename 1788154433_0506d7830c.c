#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation

struct Singleton {
    static struct Singleton* getInstance();
    void printMessage();
    struct Singleton(const struct Singleton&) = delete;
    struct Singleton& operator=(const struct Singleton&) = delete;
private:
    static struct Singleton* instance;
    struct Singleton() {}
};

struct Singleton* Singleton::instance = nullptr;

struct Singleton* Singleton::getInstance() {
    if (instance == nullptr) {
        instance = new struct Singleton();
    }
    return instance;
}

void Singleton::printMessage() {
    printf("Singleton instance created\n");
}

int main() {
    srand(time(0));
    int choice = rand() % 3;

    if (choice == 0) {
        struct Singleton* singleton = Singleton::getInstance();
        singleton->printMessage();
    } else if (choice == 1) {
        struct Singleton* singleton = Singleton::getInstance();
        singleton->printMessage();
    } else {
        struct Singleton* singleton = Singleton::getInstance();
        singleton->printMessage();
    }

    return 0;
}