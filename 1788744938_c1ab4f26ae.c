#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

void* createArray(int size, int type) {
    void* array;
    if (type == 0) {
        array = malloc(size * sizeof(int));
        for (int i = 0; i < size; i++) {
            ((int*)array)[i] = rand() % 100;
        }
    } else if (type == 1) {
        array = malloc(size * sizeof(float));
        for (int i = 0; i < size; i++) {
            ((float*)array)[i] = (float)rand() / RAND_MAX * 100;
        }
    } else if (type == 2) {
        array = malloc(size * sizeof(char));
        for (int i = 0; i < size; i++) {
            ((char*)array)[i] = 'a' + rand() % 26;
        }
    }
    return array;
}

void printArray(void* array, int size, int type) {
    if (type == 0) {
        for (int i = 0; i < size; i++) {
            printf("%d ", ((int*)array)[i]);
        }
    } else if (type == 1) {
        for (int i = 0; i < size; i++) {
            printf("%.2f ", ((float*)array)[i]);
        }
    } else if (type == 2) {
        for (int i = 0; i < size; i++) {
            printf("%c ", ((char*)array)[i]);
        }
    }
    printf("\n");
}

int main() {
    srand(time(0));
    int size = rand() % MAX_SIZE + 1;
    int type = rand() % 3;
    void* array = createArray(size, type);
    printArray(array, size, type);
    free(array);
    return 0;
}