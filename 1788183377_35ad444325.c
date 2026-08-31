#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SingletonInstance static Singleton* instance = NULL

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
    ~Singleton() {}
    Singleton(const Singleton&) {}
    Singleton& operator=(const Singleton&) {}
};

int main() {
    srand(time(0));
    int random = rand() % 5;

    if (random == 0) {
        Singleton* singleton = Singleton::getInstance();
        singleton->showMessage();
    } else {
        printf("No message displayed\n");
    }

    return 0;
}