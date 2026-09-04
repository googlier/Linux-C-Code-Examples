#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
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
        printf("Hello, Singleton!\n");
    }

private:
    Singleton() {}
};

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 10;

    if (randomNumber < 5) {
        Singleton* singleton = Singleton::getInstance();
        singleton->showMessage();
    } else {
        printf("No message shown.\n");
    }

    return 0;
}