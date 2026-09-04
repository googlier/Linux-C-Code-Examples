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
        printf("Hello from Singleton!\n");
    }
};

Singleton* Singleton::instance = NULL;

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    if (choice == 0) {
        SINGLETON_INSTANCE->showMessage();
    } else {
        printf("No message to show\n");
    }

    return 0;
}