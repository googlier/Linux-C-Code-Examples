#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE static Singleton* instance = NULL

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
    Singleton() {}
};

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 100;

    if (randomNumber < 50) {
        Singleton::getInstance()->showMessage();
    } else {
        printf("Random number is too high!\n");
    }

    return 0;
}