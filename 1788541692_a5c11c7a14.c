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
        printf("Doing something...\n");
    }
};

int main() {
    srand(time(0));
    int randomNumber = rand() % 10 + 1;
    if (randomNumber % 2 == 0) {
        INSTANCE->doSomething();
    }
    return 0;
}