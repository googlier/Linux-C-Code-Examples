#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Pattern
static int* single_instance = NULL;

int* get_singleton_instance() {
    if (single_instance == NULL) {
        single_instance = (int*)malloc(SIZE * sizeof(int));
        if (single_instance == NULL) {
            exit(1);
        }
        for (int i = 0; i < SIZE; i++) {
            single_instance[i] = rand() % 100;
        }
    }
    return single_instance;
}

int main() {
    srand(time(NULL));
    int* instance = get_singleton_instance();
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", instance[i]);
    }
    printf("\n");
    return 0;
}