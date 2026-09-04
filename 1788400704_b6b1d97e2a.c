#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int *elements;
    int size;
} Set;

Set* createSet(int size) {
    Set* set = (Set*)malloc(sizeof(Set));
    set->elements = (int*)malloc(size * sizeof(int));
    set->size = size;
    for (int i = 0; i < size; i++) {
        set->elements[i] = i;
    }
    return set;
}

void shuffleSet(Set* set) {
    srand(time(NULL));
    for (int i = set->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = set->elements[i];
        set->elements[i] = set->elements[j];
        set->elements[j] = temp;
    }
}

int main() {
    Set* set = createSet(10);
    shuffleSet(set);
    for (int i = 0; i < set->size; i++) {
        printf("%d ", set->elements[i]);
    }
    free(set->elements);
    free(set);
    return 0;
}