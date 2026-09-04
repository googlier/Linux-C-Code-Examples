#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* Singleton::getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = 0;
    }
    return instance;
}

void setSingletonData(int value) {
    Singleton* singleton = Singleton::getInstance();
    singleton->data = value;
}

int getSingletonData() {
    Singleton* singleton = Singleton::getInstance();
    return singleton->data;
}

// Problem: Implement a function that generates a random number between 1 and 100 using the Singleton pattern

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100 + 1;
    setSingletonData(randomValue);
    printf("Random Value: %d\n", getSingletonData());
    return 0;
}