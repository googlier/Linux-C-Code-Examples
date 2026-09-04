#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SingletonInstance static Singleton* instance = NULL; \
    static Singleton* getInstance() { \
        if (instance == NULL) { \
            instance = new Singleton(); \
        } \
        return instance; \
    }

class Singleton {
public:
    SingletonInstance
    void showMessage() {
        printf("Hello from Singleton!\n");
    }
private:
    Singleton() {}
};

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 5 + 1;

    Singleton* singleton = Singleton::getInstance();
    if (randomNumber % 2 == 0) {
        singleton->showMessage();
    } else {
        printf("No message shown today!\n");
    }

    return 0;
}