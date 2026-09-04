#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

// Singleton structure
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

// Function to get the instance of Singleton
Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
    }
    return instance;
}

// Function to set data in Singleton
void setData(int value) {
    getInstance()->data = value;
}

// Function to get data from Singleton
int getData() {
    return getInstance()->data;
}

// Problem: Generate a random number between 1 and 100 and store it in the Singleton instance

int main() {
    srand(time(0));
    int randomNum = rand() % 100 + 1;
    setData(randomNum);
    printf("Random number stored in Singleton: %d\n", getData());
    return 0;
}