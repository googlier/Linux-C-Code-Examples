#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE Singleton* getInstance() { \
    static Singleton* instance = NULL; \
    if (instance == NULL) { \
        instance = new Singleton(); \
    } \
    return instance; \
}

class Singleton {
private:
    INSTANCE;
    Singleton() {}

public:
    void showMessage() {
        printf("Hello, Singleton!\n");
    }
};

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    if (choice == 0) {
        Singleton* singleton = Singleton::getInstance();
        singleton->showMessage();
    } else {
        printf("No instance created.\n");
    }

    return 0;
}