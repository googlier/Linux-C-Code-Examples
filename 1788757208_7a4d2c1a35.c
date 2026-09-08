#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int *instance = NULL;

int* getInstance() {
    if(instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = 0;
    }
    return instance;
}

void incrementInstance() {
    int *inst = getInstance();
    (*inst)++;
}

void printInstance() {
    int *inst = getInstance();
    printf("Instance value: %d\n", *inst);
}

int main() {
    srand(time(NULL));
    int operations = rand() % 10 + 1;

    for(int i = 0; i < operations; i++) {
        if(rand() % 2 == 0) {
            incrementInstance();
        } else {
            printInstance();
        }
    }

    free(instance);
    return 0;
}