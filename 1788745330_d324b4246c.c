#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

void* createObject() {
    return malloc(sizeof(int) * ARRAY_SIZE);
}

void initializeObject(void* obj) {
    int* array = (int*)obj;
    for(int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }
}

void displayObject(void* obj) {
    int* array = (int*)obj;
    for(int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

void freeObject(void* obj) {
    free(obj);
}

int main() {
    srand(time(NULL));
    void* myObject = createObject();
    initializeObject(myObject);
    displayObject(myObject);
    freeObject(myObject);
    return 0;
}