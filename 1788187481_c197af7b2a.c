#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* singleton_instance = NULL;

void* get_instance() {
    if (singleton_instance == NULL) {
        singleton_instance = malloc(sizeof(void*));
    }
    return singleton_instance;
}

void clean_instance() {
    if (singleton_instance != NULL) {
        free(singleton_instance);
        singleton_instance = NULL;
    }
}

int main() {
    srand(time(NULL));

    int* instance1 = (int*)get_instance();
    *instance1 = rand() % 100;

    int* instance2 = (int*)get_instance();

    printf("Instance 1: %d\n", *instance1);
    printf("Instance 2: %d\n", *instance2);

    if (instance1 == instance2) {
        printf("Singleton pattern is working.\n");
    } else {
        printf("Singleton pattern is not working.\n");
    }

    clean_instance();

    return 0;
}