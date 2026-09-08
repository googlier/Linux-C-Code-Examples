#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE static Singleton* instance = NULL

class Singleton {
private:
    Singleton() {}
    ~Singleton() {}
    SINGLETON_INSTANCE;

public:
    static Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }

    void showMessage() {
        printf("Singleton instance\n");
    }
};

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    if (choice == 0) {
        Singleton* singleton = Singleton::getInstance();
        singleton->showMessage();
    } else {
        printf("No instance created\n");
    }

    return 0;
}