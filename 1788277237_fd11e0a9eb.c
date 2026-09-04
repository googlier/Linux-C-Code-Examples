#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define SINGLETON_INSTANCE Singleton* getInstance()

class Singleton {
public:
    static SINGLETON_INSTANCE;
private:
    Singleton() {}
    Singleton(const Singleton&) {}
    Singleton& operator=(const Singleton&) {}
};

SINGLETON_INSTANCE {
    return new Singleton();
}

// Problem: Generate a random number and display it

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 100;
    printf("Random Number: %d\n", randomNumber);
    return 0;
}