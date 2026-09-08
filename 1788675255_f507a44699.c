#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE Singleton*

class Singleton {
public:
    static INSTANCE getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }

    void showMessage() {
        printf("Hello from Singleton!\n");
    }

private:
    Singleton() {}
    static INSTANCE instance;
};

INSTANCE Singleton::instance = NULL;

int main() {
    srand(time(NULL));
    int random_number = rand() % 10 + 1;

    if (random_number % 2 == 0) {
        INSTANCE singleton = Singleton::getInstance();
        singleton->showMessage();
    } else {
        printf("Random number is odd, no message shown.\n");
    }

    return 0;
}