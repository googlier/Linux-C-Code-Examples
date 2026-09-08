#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonGetInstance() {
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
        printf("Using Singleton Pattern\n");
        void* instance = SingletonGetInstance();
        printf("Instance Address: %p\n", instance);
    } else if (choice == 1) {
        printf("Using Factory Pattern\n");
        // Add factory pattern implementation here
    } else {
        printf("Using Observer Pattern\n");
        // Add observer pattern implementation here
    }

    return 0;
}