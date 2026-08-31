```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE static Singleton* instance = NULL

class Singleton {
private:
    Singleton() {}
    ~Singleton() {}
    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;
public:
    static Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }
    void doSomething() {
        printf("Singleton is doing something\n");
    }
};

// Problem: Implement a function to generate a random number between 1 and n using the Singleton pattern

int getRandomNumber(int n) {
    srand(time(NULL));
    return Singleton::getInstance()->doSomething() + rand() % n + 1;
}

int main() {
    int n = 10;
    printf("Random number between 1 and %d: %d\n", n, getRandomNumber(n));
    return 0;
}
```