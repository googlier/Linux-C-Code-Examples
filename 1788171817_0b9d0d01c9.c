#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

void* factory(const char* type) {
    if (strcmp(type, "ARRAY") == 0) {
        return malloc(sizeof(int) * ARRAY_SIZE);
    } else if (strcmp(type, "STRING") == 0) {
        return malloc(100 * sizeof(char));
    }
    return NULL;
}

void dispose(void* obj) {
    free(obj);
}

int main() {
    srand(time(NULL));
    int* arr = factory("ARRAY");
    char* str = factory("STRING");

    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    strcpy(str, "Hello, World!");

    printf("Array Element 0: %d\n", arr[0]);
    printf("String: %s\n", str);

    dispose(arr);
    dispose(str);

    return 0;
}