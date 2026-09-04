#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int data;
} SingletonObject;

static SingletonObject* instance[MAX_OBJECTS] = {NULL};
static int count = 0;

SingletonObject* getInstance() {
    if (count < MAX_OBJECTS) {
        if (instance[count] == NULL) {
            instance[count] = (SingletonObject*)malloc(sizeof(SingletonObject));
            instance[count]->data = rand();
        }
        return instance[count++];
    }
    return NULL;
}

void freeInstances() {
    for (int i = 0; i < count; i++) {
        if (instance[i] != NULL) {
            free(instance[i]);
        }
    }
}

// Problem: Generate 5 random numbers between 1 and 100, ensure no duplicates

int main() {
    srand(time(0));
    int numbers[5];
    int found;
    int i, j;

    for (i = 0; i < 5; i++) {
        do {
            found = 0;
            numbers[i] = rand() % 100 + 1;
            for (j = 0; j < i; j++) {
                if (numbers[i] == numbers[j]) {
                    found = 1;
                    break;
                }
            }
        } while (found);
    }

    for (i = 0; i < 5; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");

    freeInstances();
    return 0;
}