#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int data[MAX_NUM];
    int size;
} Set;

Set* createSet() {
    Set* set = (Set*)malloc(sizeof(Set));
    set->size = 0;
    return set;
}

void addElement(Set* set, int element) {
    set->data[set->size++] = element;
}

int findElement(Set* set, int element) {
    for (int i = 0; i < set->size; i++) {
        if (set->data[i] == element) {
            return 1;
        }
    }
    return 0;
}

void destroySet(Set* set) {
    free(set);
}

int main() {
    srand(time(NULL));
    Set* set = createSet();
    for (int i = 0; i < 10; i++) {
        int element = rand() % MAX_NUM;
        if (!findElement(set, element)) {
            addElement(set, element);
        }
    }

    printf("Set elements: ");
    for (int i = 0; i < set->size; i++) {
        printf("%d ", set->data[i]);
    }
    printf("\n");

    destroySet(set);
    return 0;
}