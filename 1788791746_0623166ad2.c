#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SingletonInstance Singleton *getInstance()
class Singleton {
private:
    static Singleton *instance;
    Singleton() {}
public:
    static Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }
    void showMessage() {
        printf("Hello from Singleton!\n");
    }
};
Singleton *Singleton::instance = NULL;

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    if (choice == 0) {
        SingletonInstance->showMessage();
    } else {
        printf("No message shown.\n");
    }

    return 0;
}