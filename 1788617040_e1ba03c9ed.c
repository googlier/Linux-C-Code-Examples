#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define INSTANCE(type) ((type *)Singleton::getInstance(type))

class Singleton {
private:
    static Singleton* instance;
    Singleton() {}
    Singleton(const Singleton&);
    Singleton& operator=(const Singleton&);
public:
    static Singleton* getInstance();
    void doSomething();
};

Singleton* Singleton::instance = NULL;

Singleton* Singleton::getInstance() {
    if (instance == NULL) {
        instance = new Singleton();
    }
    return instance;
}

void Singleton::doSomething() {
    printf("Singleton is doing something\n");
}

// Problem: Implement a program that prints "Hello, World!" only once using the Singleton design pattern.

int main() {
    INSTANCE(Singleton)->doSomething();
    return 0;
}