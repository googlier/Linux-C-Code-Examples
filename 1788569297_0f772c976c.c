#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* createArray(int size);
void* copyArray(void* source, int size);
void* concatArrays(void* array1, void* array2, int size1, int size2);
void destroyArray(void* array);

int main() {
    srand(time(0));
    int size1 = rand() % SIZE + 1;
    int size2 = rand() % SIZE + 1;

    void* array1 = createArray(size1);
    void* array2 = createArray(size2);
    void* array3 = concatArrays(array1, array2, size1, size2);

    printf("Original Arrays:\n");
    for (int i = 0; i < size1; i++) {
        printf("%d ", ((int*)array1)[i]);
    }
    printf("\n");
    for (int i = 0; i < size2; i++) {
        printf("%d ", ((int*)array2)[i]);
    }
    printf("\n");

    printf("Concatenated Array:\n");
    for (int i = 0; i < size1 + size2; i++) {
        printf("%d ", ((int*)array3)[i]);
    }
    printf("\n");

    destroyArray(array1);
    destroyArray(array2);
    destroyArray(array3);

    return 0;
}

void* createArray(int size) {
    return malloc(size * sizeof(int));
}

void* copyArray(void* source, int size) {
    void* dest = malloc(size * sizeof(int));
    memcpy(dest, source, size * sizeof(int));
    return dest;
}

void* concatArrays(void* array1, void* array2, int size1, int size2) {
    void* array3 = malloc((size1 + size2) * sizeof(int));
    memcpy(array3, array1, size1 * sizeof(int));
    memcpy(array3 + size1, array2, size2 * sizeof(int));
    return array3;
}

void destroyArray(void* array) {
    free(array);
}