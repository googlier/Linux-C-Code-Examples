#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
    Singleton(int val) : data(val) {}
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance(int value) {
    if (instance == NULL) {
        instance = new Singleton(value);
    }
    return instance;
}

// Problem: Generate a random number between 1 and 100 and store it in a Singleton instance
int main() {
    srand(time(0));
    int randomNumber = rand() % 100 + 1;
    getInstance(randomNumber)->data = randomNumber;
    printf("Random Number: %d\n", getInstance(0)->data);
    return 0;
}