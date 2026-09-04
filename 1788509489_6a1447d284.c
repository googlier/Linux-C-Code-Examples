#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define SingletonInstance static Singleton* getInstance()
#define SingletonDestroy deleteInstance()

class Singleton {
private:
    static Singleton* instance;

    Singleton() {}
    ~Singleton() {}

    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;

public:
    static Singleton* getInstance() {
        if (instance == nullptr) {
            instance = new Singleton();
        }
        return instance;
    }

    static void deleteInstance() {
        if (instance != nullptr) {
            delete instance;
            instance = nullptr;
        }
    }

    void doSomething() {
        printf("Singleton instance is doing something\n");
    }
};

Singleton* Singleton::instance = nullptr;

int main() {
    srand(time(0));
    int choice = rand() % 2;

    if (choice == 0) {
        SingletonInstance->doSomething();
    } else {
        SingletonDestroy;
    }

    return 0;
}