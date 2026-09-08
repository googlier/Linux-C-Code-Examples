#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int count;
} Set;

void initSet(Set *set) {
    set->count = 0;
}

void addElement(Set *set, int element) {
    if (set->count < SIZE) {
        set->data[set->count++] = element;
    }
}

void printSet(Set *set) {
    for (int i = 0; i < set->count; i++) {
        printf("%d ", set->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Set set;
    initSet(&set);

    for (int i = 0; i < 15; i++) {
        addElement(&set, rand() % 100);
    }

    printSet(&set);

    return 0;
}