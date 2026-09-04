#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* Singleton(void* arg) {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(void*));
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int choice = rand() % 3;

    if (choice == 0) {
        printf("Singleton Pattern\n");
        void* instance = Singleton(NULL);
        printf("Instance address: %p\n", instance);
    } else if (choice == 1) {
        printf("Factory Method Pattern\n");
        // Factory method implementation goes here
    } else {
        printf("Observer Pattern\n");
        // Observer pattern implementation goes here
    }

    return 0;
}