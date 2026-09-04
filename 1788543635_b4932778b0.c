#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

struct Singleton {
    static struct Singleton* instance;
    int data;
    Singleton() { data = rand(); }
};
struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance() {
    if (Singleton::instance == NULL) {
        Singleton::instance = new Singleton();
    }
    return Singleton::instance;
}

// Problem: Implement a function to generate a random number and print it

void printRandomNumber() {
    srand(time(NULL));
    int randomNumber = rand();
    printf("Random Number: %d\n", randomNumber);
}

int main() {
    getInstance()->data = printRandomNumber();
    return 0;
}