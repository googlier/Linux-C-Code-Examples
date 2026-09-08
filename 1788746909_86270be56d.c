#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton

// Singleton pattern structure
typedef struct {
    int data;
    int (*increment)(struct Singleton*);
} Singleton;

// Static pointer to the single instance
static Singleton* instance = NULL;

// Function to create the instance of Singleton
Singleton* get_instance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance != NULL) {
            instance->data = 0;
            instance->increment = increment;
        }
    }
    return instance;
}

// Function to increment data
int increment(Singleton* self) {
    self->data++;
    return self->data;
}

int main() {
    srand(time(NULL));
    int random_number = rand() % 100;

    Singleton* s = get_instance();
    s->data = random_number;

    printf("Initial data: %d\n", s->data);
    printf("Incremented data: %d\n", s->increment(s));

    return 0;
}