#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*get_data)(void);
    void (*set_data)(int);
} Singleton;

Singleton* Singleton_instance = NULL;

Singleton* Singleton_getInstance() {
    if (Singleton_instance == NULL) {
        Singleton_instance = (Singleton*)malloc(sizeof(Singleton));
        Singleton_instance->data = 0;
        Singleton_instance->get_data = &Singleton_getData;
        Singleton_instance->set_data = &Singleton_setData;
    }
    return Singleton_instance;
}

int Singleton_getData() {
    return Singleton_instance->data;
}

void Singleton_setData(int value) {
    Singleton_instance->data = value;
}

// Problem: Implement a function to generate a random number between a given range using the Singleton pattern.

int generateRandomNumber(int min, int max) {
    Singleton* instance = Singleton_getInstance();
    instance->set_data((rand() % (max - min + 1)) + min);
    return instance->get_data();
}

int main() {
    srand(time(0));
    int min = 10;
    int max = 100;
    int random_number = generateRandomNumber(min, max);
    printf("Random number between %d and %d: %d\n", min, max, random_number);
    return 0;
}