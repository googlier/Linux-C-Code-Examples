#include <stdio.h>
#include <stdlib.h>

void* custom_malloc(size_t size) {
    void* ptr = malloc(size);
    if (ptr == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    return ptr;
}

void custom_free(void* ptr) {
    free(ptr);
}

int main() {
    int* array = (int*)custom_malloc(10 * sizeof(int));
    for (int i = 0; i < 10; i++) {
        array[i] = rand() % 100;
    }
    printf("Array elements: ");
    for (int i = 0; i < 10; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
    custom_free(array);
    return 0;
}