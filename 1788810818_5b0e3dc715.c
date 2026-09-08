#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE Singleton::getInstance()

class Singleton {
public:
    static Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }

    void showMessage() {
        printf("Singleton instance\n");
    }

private:
    static Singleton* instance;
    Singleton() {}
};

int main() {
    srand(time(0));
    int num = rand() % 100;

    if (num < 50) {
        INSTANCE->showMessage();
    } else {
        printf("Random number is greater than or equal to 50\n");
    }

    return 0;
}

Singleton* Singleton::instance = NULL;