#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE_NAME SingletonInstance

class Singleton {
private:
    static Singleton* INSTANCE_NAME;
    Singleton() {}
public:
    static Singleton* getInstance() {
        if (INSTANCE_NAME == NULL) {
            INSTANCE_NAME = new Singleton();
        }
        return INSTANCE_NAME;
    }
};

Singleton* Singleton::INSTANCE_NAME = NULL;

// Problem: Generate a random number between 1 and 100 and display it

int main() {
    srand(time(0));
    int random_number = Singleton::getInstance()->rand() % 100 + 1;
    printf("Random Number: %d\n", random_number);
    return 0;
}