#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int data[MAX_OBJECTS];
    int count;
    int (*get_data)(int);
    void (*add_data)(int);
} Singleton;

Singleton* Singleton_instance = NULL;

Singleton* Singleton_get_instance() {
    if (Singleton_instance == NULL) {
        Singleton_instance = (Singleton*)malloc(sizeof(Singleton));
        Singleton_instance->count = 0;
        Singleton_instance->get_data = (int (*)(int))malloc(sizeof(int (*)(int)));
        Singleton_instance->add_data = (void (*)(int))malloc(sizeof(void (*)(int)));
        *Singleton_instance->get_data = (int (*)(int))get_data;
        *Singleton_instance->add_data = (void (*)(int))add_data;
    }
    return Singleton_instance;
}

int get_data(int index) {
    return Singleton_instance->data[index];
}

void add_data(int value) {
    if (Singleton_instance->count < MAX_OBJECTS) {
        Singleton_instance->data[Singleton_instance->count++] = value;
    } else {
        printf("Singleton instance is full\n");
    }
}

// Problem: Implement a function that generates a random number between 1 and 100 and adds it to a Singleton object.

int main() {
    srand(time(NULL));
    Singleton* singleton = Singleton_get_instance();
    (*singleton->add_data)(rand() % 100 + 1);
    printf("Random number added to Singleton: %d\n", (*singleton->get_data)(0));
    free(singleton->get_data);
    free(singleton->add_data);
    free(singleton);
    return 0;
}