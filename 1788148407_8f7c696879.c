#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
static int* singleton_instance = NULL;

int* get_singleton_instance() {
    if (singleton_instance == NULL) {
        singleton_instance = (int*)malloc(ARRAY_SIZE * sizeof(int));
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            singleton_instance[i] = rand() % 100;
        }
    }
    return singleton_instance;
}

int main() {
    int* instance = get_singleton_instance();
    printf("Singleton instance values:\n");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", instance[i]);
    }
    printf("\n");
    return 0;
}