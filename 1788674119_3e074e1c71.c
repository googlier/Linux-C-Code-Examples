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
    srand(time(0));
    int choice = rand() % 3;

    if (choice == 0) {
        printf("Singleton Design Pattern\n");
        void* instance = SingletonGetInstance();
        printf("Instance: %p\n", instance);
    } else if (choice == 1) {
        printf("Observer Design Pattern\n");
        // Implement Observer pattern here
    } else {
        printf("Strategy Design Pattern\n");
        // Implement Strategy pattern here
    }

    return 0;
}