#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define SingletonClassName Singleton
#define SingletonInstanceName instance

class Singleton {
public:
    static Singleton* getInstance() {
        if (SingletonInstanceName == NULL) {
            SingletonInstanceName = new Singleton();
        }
        return SingletonInstanceName;
    }

    void showMessage() {
        printf("Hello, this is a Singleton instance!\n");
    }

private:
    Singleton() {}
    static Singleton* SingletonInstanceName;
};

Singleton* Singleton::SingletonInstanceName = NULL;

int main() {
    srand(time(0));
    int choice = rand() % 2;

    Singleton* singleton = Singleton::getInstance();
    if (choice == 0) {
        singleton->showMessage();
    } else {
        printf("Singleton instance not used.\n");
    }

    return 0;
}