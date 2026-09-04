#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
#define SingletonInstance static_instance

class Singleton {
public:
    static Singleton* getInstance() {
        if (!SingletonInstance) {
            SingletonInstance = new Singleton();
        }
        return SingletonInstance;
    }
    void showMessage() {
        printf("Singleton Pattern\n");
    }
private:
    Singleton() {}
    Singleton(const Singleton&) {}
    Singleton& operator=(const Singleton&) {}
    static Singleton* SingletonInstance;
};

Singleton* Singleton::SingletonInstance = nullptr;

int main() {
    srand(time(0));
    int randomNumber = rand() % 100;

    if (randomNumber < 50) {
        Singleton* instance = Singleton::getInstance();
        instance->showMessage();
    } else {
        printf("Random number is greater than or equal to 50\n");
    }

    return 0;
}