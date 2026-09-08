#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int(*get_data)(void);
    void(*set_data)(int);
} Singleton;

Singleton* instance = NULL;

Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->get_data = &getInstance->data;
        instance->set_data = &getInstance->data = (void (*)(int))set_instance_data;
    }
    return instance;
}

void set_instance_data(int value) {
    instance->data = value;
}

// Problem: Implement a function to generate a random number between 1 and 100 and print it using the Singleton pattern.

int main() {
    srand(time(0));
    int random_number = rand() % 100 + 1;
    Singleton* singleton_instance = getInstance();
    singleton_instance->set_data(random_number);
    printf("Random number: %d\n", singleton_instance->get_data());
    return 0;
}