#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE Singleton::getInstance()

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
        printf("Hello, I am a Singleton!\n");
    }
};

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 10 + 1;

    if (randomNumber % 2 == 0) {
        INSTANCE->showMessage();
    } else {
        printf("No message shown.\n");
    }

    return 0;
}