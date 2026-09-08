#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define SINGLETON_INSTANCE static Singleton *instance = NULL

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
    int randomNumber = rand() % 2;

    if (randomNumber == 0) {
        Singleton* singleton = Singleton::getInstance();
        singleton->showMessage();
    } else {
        printf("Singleton not created\n");
    }

    return 0;
}