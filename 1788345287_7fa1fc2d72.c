#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

void* singleton_instance = NULL;

void* get_singleton_instance() {
    if (singleton_instance == NULL) {
        singleton_instance = malloc(sizeof(int));
        if (singleton_instance == NULL) {
            exit(1);
        }
        * (int*) singleton_instance = rand() % MAX;
    }
    return singleton_instance;
}

int main() {
    srand(time(NULL));
    int* instance1 = (int*) get_singleton_instance();
    int* instance2 = (int*) get_singleton_instance();

    printf("Instance 1: %d\n", *instance1);
    printf("Instance 2: %d\n", *instance2);

    if (*instance1 == *instance2) {
        printf("Singleton pattern is working correctly.\n");
    } else {
        printf("Singleton pattern is not working correctly.\n");
    }

    free(singleton_instance);
    return 0;
}