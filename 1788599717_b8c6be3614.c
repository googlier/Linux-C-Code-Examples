#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* operator_new(size_t size) {
    return malloc(size);
}

void operator_delete(void* ptr) {
    free(ptr);
}

class Singleton {
public:
    static Singleton* getInstance() {
        if (instance == nullptr) {
            instance = new Singleton();
        }
        return instance;
    }

    void showMessage() {
        printf("Hello, World!\n");
    }

private:
    Singleton() {}
    ~Singleton() {}

    static Singleton* instance;
};

Singleton* Singleton::instance = nullptr;

int main() {
    srand(time(0));
    int randomPattern = rand() % 3;

    if (randomPattern == 0) {
        Singleton* singleton = Singleton::getInstance();
        singleton->showMessage();
    } else if (randomPattern == 1) {
        operator_new(sizeof(Singleton));
        operator_delete(operator_new(sizeof(Singleton)));
    } else {
        Singleton* singleton1 = Singleton::getInstance();
        Singleton* singleton2 = Singleton::getInstance();
        if (singleton1 == singleton2) {
            printf("Singleton pattern works!\n");
        }
    }

    return 0;
}