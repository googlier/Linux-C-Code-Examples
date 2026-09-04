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

    void doSomething() {
        printf("Singleton instance is doing something!\n");
    }

private:
    Singleton() {}
    ~Singleton() {}
    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;
};

int main() {
    srand(time(0));

    if (rand() % 2 == 0) {
        Singleton* singleton = Singleton::getInstance();
        singleton->doSomething();
    } else {
        printf("No action taken.\n");
    }

    return 0;
}