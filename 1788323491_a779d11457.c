#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define GET_SINGLETON_INSTANCE() Singleton* Singleton::getInstance()

class Singleton {
public:
    static Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }

    void showMessage() {
        printf("Hello, I am a Singleton instance!\n");
    }

private:
    Singleton() {}
    static Singleton* instance;
};

Singleton* Singleton::instance = NULL;

// Problem: Implement a function to generate a random number between 1 and 100

int generateRandomNumber() {
    srand(time(0));
    return rand() % 100 + 1;
}

int main() {
    GET_SINGLETON_INSTANCE()->showMessage();
    int randomNumber = generateRandomNumber();
    printf("Random Number: %d\n", randomNumber);
    return 0;
}