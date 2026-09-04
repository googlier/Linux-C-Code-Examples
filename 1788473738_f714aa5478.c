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
};

Singleton* Singleton::instance = NULL;

// Problem: Generate and print a random number between 1 and 100

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 100 + 1;
    INSTANCE->printNumber(randomNumber);
    return 0;
}