#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
static int* singleton_instance = NULL;

int* get_singleton_instance() {
    if (singleton_instance == NULL) {
        singleton_instance = (int*)malloc(sizeof(int) * ARRAY_SIZE);
        if (singleton_instance == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(1);
        }
        for (int i = 0; i < ARRAY_SIZE; i++) {
            singleton_instance[i] = rand() % 100;
        }
    }
    return singleton_instance;
}

int main() {
    srand(time(NULL));
    int* data = get_singleton_instance();
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");
    return 0;
}