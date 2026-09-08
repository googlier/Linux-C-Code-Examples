#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE static Singleton* instance = NULL

class Singleton {
private:
    Singleton() {}
    ~Singleton() {}
    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;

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

// Problem: Implement a function that generates a random number between 1 and 100 and prints it

int generateRandomNumber() {
    srand(time(0));
    return rand() % 100 + 1;
}

int main() {
    Singleton* singleton = Singleton::getInstance();
    singleton->doSomething();

    int randomNumber = generateRandomNumber();
    printf("Random Number: %d\n", randomNumber);

    return 0;
}