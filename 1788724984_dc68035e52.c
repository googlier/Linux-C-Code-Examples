#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* singletonInstance = NULL;

void* getInstance() {
    if (singletonInstance == NULL) {
        singletonInstance = malloc(sizeof(void));
    }
    return singletonInstance;
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    if (choice == 0) {
        void* instance1 = getInstance();
        void* instance2 = getInstance();

        if (instance1 == instance2) {
            printf("Singleton works correctly\n");
        } else {
            printf("Singleton does not work correctly\n");
        }
    } else {
        printf("Random number generated: %d\n", rand());
    }

    return 0;
}