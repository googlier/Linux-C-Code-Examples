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
        printf("Hello, World!\n");
    }
};

Singleton* Singleton::instance = NULL;

int main() {
    srand(time(NULL));
    int random = rand() % 2;

    if (random == 0) {
        getInstance()->showMessage();
    }

    return 0;
}