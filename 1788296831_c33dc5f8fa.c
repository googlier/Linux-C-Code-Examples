#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE static Singleton* instance = NULL;

class Singleton {
private:
    Singleton() {}
    ~Singleton() {}
    Singleton(const Singleton&) {}
    Singleton& operator=(const Singleton&) {}

public:
    static Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }

    void doSomething() {
        printf("Singleton instance is doing something\n");
    }
};

// Problem: Implement a function to generate and print a random number between 1 and 100 using Singleton

int generateRandomNumber() {
    srand(time(NULL));
    return Singleton::getInstance()->doSomething() ? (rand() % 100 + 1) : 0;
}

int main() {
    int randomNumber = generateRandomNumber();
    printf("Random number generated: %d\n", randomNumber);
    return 0;
}