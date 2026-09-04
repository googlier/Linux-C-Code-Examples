#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
// Singleton instance
static struct Singleton* instance = NULL;

// Singleton struct
struct Singleton {
    int data;
};

// Singleton constructor
struct Singleton* SingletonGetInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Function to demonstrate the use of Singleton
void useSingleton() {
    struct Singleton* s = SingletonGetInstance();
    printf("Singleton data: %d\n", s->data);
}

int main() {
    srand(time(NULL));
    useSingleton();
    useSingleton();
    return 0;
}