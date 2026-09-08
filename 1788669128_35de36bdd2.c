#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE static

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

SINGLETON_INSTANCE Singleton* Singleton::instance = NULL;

int main() {
    srand(time(0));
    int randomNumber = rand() % 100 + 1;

    Singleton* singleton = Singleton::getInstance();
    singleton->showMessage();

    printf("Random Number: %d\n", randomNumber);

    return 0;
}