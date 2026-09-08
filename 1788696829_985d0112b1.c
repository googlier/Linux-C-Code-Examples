#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Design pattern: Singleton
static int* sharedData = NULL;

int* getSharedData() {
    if (sharedData == NULL) {
        sharedData = (int*)malloc(SIZE * sizeof(int));
        for (int i = 0; i < SIZE; i++) {
            sharedData[i] = rand() % 100;
        }
    }
    return sharedData;
}

int main() {
    srand(time(0));
    int* data = getSharedData();
    printf("Random data: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");
    free(data);
    return 0;
}