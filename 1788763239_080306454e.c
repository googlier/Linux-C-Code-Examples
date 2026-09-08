#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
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
        printf("Singleton instance created\n");
    }
};

Singleton* Singleton::instance = NULL;

int main() {
    srand(time(0));
    int randomNumber = rand() % 2;

    if (randomNumber == 0) {
        Singleton* singleton = Singleton::getInstance();
        singleton->showMessage();
    } else {
        printf("No singleton instance created\n");
    }

    return 0;
}