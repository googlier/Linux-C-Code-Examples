#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 5

typedef struct {
    int data;
    int ref_count;
} Singleton;

Singleton* instance[MAX_OBJECTS] = {NULL};

Singleton* get_instance(int data) {
    for (int i = 0; i < MAX_OBJECTS; i++) {
        if (instance[i] == NULL) {
            instance[i] = (Singleton*)malloc(sizeof(Singleton));
            instance[i]->data = data;
            instance[i]->ref_count = 1;
            return instance[i];
        } else if (instance[i]->data == data) {
            instance[i]->ref_count++;
            return instance[i];
        }
    }
    return NULL;
}

void release_instance(Singleton* obj) {
    for (int i = 0; i < MAX_OBJECTS; i++) {
        if (instance[i] == obj) {
            instance[i]->ref_count--;
            if (instance[i]->ref_count == 0) {
                free(instance[i]);
                instance[i] = NULL;
            }
            return;
        }
    }
}

// Problem: Implement a program that generates a random number between 1 and 100 and uses the Singleton design pattern to ensure that only one instance of a struct containing this number is created. The program should also provide a function to release this instance when it's no longer needed.

int main() {
    srand(time(NULL));
    int random_number = rand() % 100 + 1;

    Singleton* singleton = get_instance(random_number);
    if (singleton != NULL) {
        printf("Singleton instance created with data: %d\n", singleton->data);
    } else {
        printf("Failed to create Singleton instance\n");
    }

    // Simulate program running for a while
    sleep(5);

    release_instance(singleton);
    printf("Singleton instance released\n");

    return 0;
}