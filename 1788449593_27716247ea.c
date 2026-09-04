#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *elements;
    int size;
} RandomArray;

RandomArray *create_random_array() {
    RandomArray *ra = (RandomArray *)malloc(sizeof(RandomArray));
    ra->elements = (int *)malloc(sizeof(int) * ARRAY_SIZE);
    ra->size = ARRAY_SIZE;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        ra->elements[i] = rand() % 1000;
    }
    return ra;
}

void shuffle_array(RandomArray *ra) {
    for (int i = ra->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = ra->elements[i];
        ra->elements[i] = ra->elements[j];
        ra->elements[j] = temp;
    }
}

int find_max(RandomArray *ra) {
    int max = ra->elements[0];
    for (int i = 1; i < ra->size; i++) {
        if (ra->elements[i] > max) {
            max = ra->elements[i];
        }
    }
    return max;
}

int main() {
    srand(time(0));
    RandomArray *ra = create_random_array();
    shuffle_array(ra);
    int max = find_max(ra);
    printf("Max element: %d\n", max);
    free(ra->elements);
    free(ra);
    return 0;
}