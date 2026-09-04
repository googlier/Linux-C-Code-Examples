#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonGetInstance(void) {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(void*));
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int choice = rand() % 3 + 1;
    void* instance = SingletonGetInstance();

    if (choice == 1) {
        printf("Using Singleton Pattern\n");
    } else if (choice == 2) {
        printf("Using Factory Pattern\n");
    } else {
        printf("Using Observer Pattern\n");
    }

    free(instance);
    return 0;
}