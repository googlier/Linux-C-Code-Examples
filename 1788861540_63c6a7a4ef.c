#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define SINGLETON_INSTANCE static Singleton* instance = NULL

class Singleton {
private:
    Singleton() {}
    Singleton(const Singleton&) {}
    Singleton& operator=(const Singleton&) {}

public:
    static Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }

    void showMessage() {
        printf("Singleton Instance\n");
    }
};

int main() {
    srand(time(0));
    int choice = rand() % 3;

    switch (choice) {
        case 0:
            Singleton::getInstance()->showMessage();
            break;
        case 1:
            printf("Factory Pattern\n");
            break;
        case 2:
            printf("Observer Pattern\n");
            break;
    }

    return 0;
}