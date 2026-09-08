#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE Singleton* getInstance() { static Singleton instance; return &instance; }

typedef struct {
    int data;
    SINGLETON_INSTANCE
} Singleton;

void set(Singleton* self, int value) {
    self->data = value;
}

int get(Singleton* self) {
    return self->data;
}

// Problem: Implement a function to generate a random number between 1 and 100 and use it to update the data in the Singleton instance

int main() {
    srand(time(0));
    int randomNumber = rand() % 100 + 1;
    Singleton* instance = getInstance();
    set(instance, randomNumber);
    printf("Updated data in Singleton: %d\n", get(instance));
    return 0;
}