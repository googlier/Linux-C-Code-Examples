#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton pattern
static int *single_instance = NULL;

int* get_instance() {
    if (single_instance == NULL) {
        single_instance = (int*)malloc(ARRAY_SIZE * sizeof(int));
        if (single_instance == NULL) {
            return NULL;
        }
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            single_instance[i] = rand() % 100;
        }
    }
    return single_instance;
}

int main() {
    int* instance = get_instance();
    if (instance == NULL) {
        printf("Failed to create instance\n");
        return 1;
    }
    printf("Random numbers: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", instance[i]);
    }
    printf("\n");
    free(instance);
    return 0;
}