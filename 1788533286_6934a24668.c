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
    int randomOperation = rand() % 2;
    if (randomOperation == 0) {
        INSTANCE->doSomething();
    } else {
        printf("No operation\n");
    }
    return 0;
}