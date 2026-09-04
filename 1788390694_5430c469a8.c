#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
static int *instance = NULL;
int *get_instance() {
    if (instance == NULL) {
        instance = (int *)malloc(SIZE * sizeof(int));
        if (instance == NULL) {
            return NULL;
        }
        for (int i = 0; i < SIZE; i++) {
            instance[i] = rand() % 100;
        }
    }
    return instance;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    int *data = get_instance();
    if (data == NULL) {
        printf("Failed to create instance\n");
        return 1;
    }

    // Print data
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");

    // Clean up
    free(data);

    return 0;
}