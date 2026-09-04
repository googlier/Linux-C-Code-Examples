#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE Singleton::getInstance()

class Singleton {
public:
    static Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }
    void printMessage() {
        printf("Hello, World!\n");
    }
private:
    Singleton() {}
    Singleton(const Singleton&) {}
    Singleton& operator=(const Singleton&) {}
    static Singleton* instance;
};

Singleton* Singleton::instance = NULL;

// Problem: Implement a function to generate a random number between 1 and 100 and return it

int generateRandomNumber() {
    srand(time(NULL));
    return rand() % 100 + 1;
}

int main() {
    INSTANCE->printMessage();
    int randomNumber = generateRandomNumber();
    printf("Random Number: %d\n", randomNumber);
    return 0;
}