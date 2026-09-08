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

    void showMessage() {
        printf("Hello from Singleton!\n");
    }

private:
    static Singleton* instance;
    Singleton() {}
};

Singleton* Singleton::instance = NULL;

// Problem: Generate a random number between 1 and 100 and print it

int main() {
    srand(time(0));
    int randomNumber = rand() % 100 + 1;
    INSTANCE.showMessage();
    printf("Random number: %d\n", randomNumber);
    return 0;
}