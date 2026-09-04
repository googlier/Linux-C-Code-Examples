#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Singleton Pattern
#define INSTANCE Singleton* getInstance()
#define DELETE deleteInstance()

class Singleton {
private:
    static Singleton* instance;
    Singleton() {}
    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;
public:
    static INSTANCE {
        if (!instance) {
            instance = new Singleton();
        }
        return instance;
    }
    static DELETE {
        delete instance;
        instance = nullptr;
    }
    void doSomething() {
        printf("Singleton instance doing something\n");
    }
};

Singleton* Singleton::instance = nullptr;

int main() {
    srand(time(0));
    int random = rand() % 3;

    if (random == 0) {
        INSTANCE->doSomething();
    } else if (random == 1) {
        INSTANCE->doSomething();
    } else {
        INSTANCE->doSomething();
    }

    DELETE;
    return 0;
}