#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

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

    void showMessage() {
        printf("Singleton instance is here!\n");
    }
};

Singleton* Singleton::instance = NULL;

int main() {
    srand(time(NULL));
    int choice = rand() % 3 + 1;

    if (choice == 1) {
        Singleton* singleton = Singleton::getInstance();
        singleton->showMessage();
    } else if (choice == 2) {
        Singleton* singleton = Singleton::getInstance();
        singleton->showMessage();
    } else {
        Singleton* singleton = Singleton::getInstance();
        singleton->showMessage();
    }

    return 0;
}