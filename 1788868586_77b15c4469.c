#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE static Singleton* instance = NULL

class Singleton {
private:
    SINGLETON_INSTANCE;
    Singleton() {}
public:
    static Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }
    void doSomething() {
        printf("Singleton is doing something\n");
    }
};

int main() {
    srand(time(0));
    int choice = rand() % 3;

    switch (choice) {
        case 0:
            Singleton* singletonInstance = Singleton::getInstance();
            singletonInstance->doSomething();
            break;
        case 1:
            printf("Using Factory Method\n");
            break;
        case 2:
            printf("Using Observer Pattern\n");
            break;
    }

    return 0;
}