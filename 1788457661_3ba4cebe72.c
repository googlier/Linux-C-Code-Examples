#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_NUMBERS 10

static int *number_set = NULL;
static int set_size = 0;

int* GetNumberSet() {
    if (number_set == NULL) {
        number_set = (int*)malloc(MAX_NUMBERS * sizeof(int));
        if (number_set == NULL) {
            return NULL;
        }
        srand(time(NULL));
        for (int i = 0; i < MAX_NUMBERS; i++) {
            number_set[i] = rand() % 100;
        }
        set_size = MAX_NUMBERS;
    }
    return number_set;
}

void FreeNumberSet() {
    if (number_set != NULL) {
        free(number_set);
        number_set = NULL;
        set_size = 0;
    }
}

int main() {
    int* numbers = GetNumberSet();
    if (numbers == NULL) {
        fprintf(stderr, "Failed to get number set\n");
        return 1;
    }
    printf("Random numbers: ");
    for (int i = 0; i < set_size; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");
    FreeNumberSet();
    return 0;
}