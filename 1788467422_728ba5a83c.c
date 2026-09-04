#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE Singleton* getInstance()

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
        printf("Singleton instance doing something\n");
    }
};

Singleton* Singleton::instance = NULL;

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 10;

    if (randomNumber % 2 == 0) {
        INSTANCE->doSomething();
    } else {
        printf("No action taken\n");
    }

    return 0;
}