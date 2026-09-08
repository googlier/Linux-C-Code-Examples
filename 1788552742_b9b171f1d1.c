#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
static int* singleton_instance = NULL;

int* get_instance() {
    if (singleton_instance == NULL) {
        singleton_instance = (int*)malloc(ARRAY_SIZE * sizeof(int));
        if (singleton_instance == NULL) {
            exit(1);
        }
        for (int i = 0; i < ARRAY_SIZE; i++) {
            singleton_instance[i] = rand() % 100;
        }
    }
    return singleton_instance;
}

void destroy_instance() {
    free(singleton_instance);
    singleton_instance = NULL;
}

int main() {
    srand(time(NULL));
    int* instance = get_instance();
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", instance[i]);
    }
    printf("\n");
    destroy_instance();
    return 0;
}