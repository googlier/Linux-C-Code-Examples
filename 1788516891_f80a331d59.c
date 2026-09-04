#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 5

typedef struct {
    int data;
    int id;
} Singleton;

Singleton* instance[MAX_OBJECTS] = {NULL};

Singleton* SingletonGetInstance(int id) {
    if (id < 0 || id >= MAX_OBJECTS) {
        return NULL;
    }
    if (instance[id] == NULL) {
        instance[id] = (Singleton*)malloc(sizeof(Singleton));
        instance[id]->data = rand() % 100;
        instance[id]->id = id;
    }
    return instance[id];
}

// Problem: Generate a list of unique random numbers and display them using Singleton Design Pattern

int main() {
    srand(time(NULL));

    int num_count = 10;
    int numbers[num_count];

    for (int i = 0; i < num_count; i++) {
        int random_number;
        do {
            random_number = rand() % 100;
        } while (is_number_in_list(numbers, i, random_number));
        numbers[i] = random_number;
    }

    for (int i = 0; i < num_count; i++) {
        Singleton* singleton = SingletonGetInstance(numbers[i]);
        printf("Number %d: ID %d, Data %d\n", singleton->id, singleton->id, singleton->data);
    }

    return 0;
}

int is_number_in_list(int* list, int length, int number) {
    for (int i = 0; i < length; i++) {
        if (list[i] == number) {
            return 1;
        }
    }
    return 0;
}