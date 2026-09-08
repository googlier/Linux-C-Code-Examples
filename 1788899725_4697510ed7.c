#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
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
    void doSomething() {
        printf("Doing something\n");
    }
};

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    if (choice == 0) {
        INSTANCE->doSomething();
    } else {
        printf("Doing nothing\n");
    }

    return 0;
}