#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

void* createObject(int size) {
    return malloc(size);
}

void deleteObject(void* obj) {
    free(obj);
}

int main() {
    srand(time(NULL));

    int* numbers = (int*)createObject(MAX_NUM * sizeof(int));
    for (int i = 0; i < MAX_NUM; i++) {
        numbers[i] = rand() % 100;
    }

    int max = numbers[0];
    for (int i = 1; i < MAX_NUM; i++) {
        if (numbers[i] > max) {
            max = numbers[i];
        }
    }

    printf("Max number: %d\n", max);

    deleteObject(numbers);

    return 0;
}