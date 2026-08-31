#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define SINGLETON_INSTANCE() Singleton::getInstance()

class Singleton {
private:
    static Singleton* instance;

    Singleton() {}
    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;

public:
    static Singleton* getInstance() {
        if (instance == nullptr) {
            instance = new Singleton();
        }
        return instance;
    }

    void doSomething() {
        printf("Singleton instance doing something\n");
    }
};

Singleton* Singleton::instance = nullptr;

int main() {
    srand(time(0));
    int random = rand() % 2;

    if (random == 0) {
        SINGLETON_INSTANCE()->doSomething();
    } else {
        printf("Random number is not zero, not doing anything\n");
    }

    return 0;
}