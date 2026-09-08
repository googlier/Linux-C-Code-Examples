#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE static Singleton* instance = NULL

class Singleton {
private:
    Singleton() {}
    ~Singleton() {}

    SINGLETON_INSTANCE;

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

int main() {
    srand(time(NULL));

    int randomNumber = rand() % 100;

    if (randomNumber < 50) {
        Singleton* singleton = Singleton::getInstance();
        singleton->showMessage();
    } else {
        printf("Singleton not created\n");
    }

    return 0;
}