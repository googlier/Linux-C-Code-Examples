#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE Singleton* getInstance()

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

    void showMessage() {
        printf("Hello from Singleton!\n");
    }
};

Singleton* Singleton::instance = NULL;

// Problem: Generate a random number between 1 and 100 and display it using the Singleton pattern.

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 100 + 1;

    Singleton* singleton = SINGLETON_INSTANCE;
    singleton->showMessage();

    printf("Random Number: %d\n", randomNumber);

    return 0;
}