#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SingletonClass Singleton

struct Singleton {
    static Singleton *instance;
    int data;
};

Singleton *Singleton::instance = nullptr;

Singleton *Singleton::getInstance(int newData) {
    if (instance == nullptr) {
        instance = (Singleton *)malloc(sizeof(Singleton));
        instance->data = newData;
    }
    return instance;
}

void Singleton::setData(int newData) {
    instance->data = newData;
}

int Singleton::getData() {
    return instance->data;
}

// Problem: Implement a function that generates a random number and sets it in the Singleton instance
void generateRandomNumber() {
    srand(time(0));
    int randomNumber = rand();
    Singleton::getInstance(randomNumber)->setData(randomNumber);
}

int main() {
    generateRandomNumber();
    printf("Random Number: %d\n", Singleton::getInstance(0)->getData());
    return 0;
}