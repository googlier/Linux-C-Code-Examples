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
        printf("Hello, World!\n");
    }

private:
    Singleton() {}
    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;
};

int main() {
    srand(time(0));
    int randomNumber = rand() % 100;

    if (randomNumber % 2 == 0) {
        Singleton::getInstance()->showMessage();
    }

    return 0;
}