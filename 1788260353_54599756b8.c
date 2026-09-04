#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* create_pattern(void* data, int size, int pattern) {
    int* ptr = (int*)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        if (pattern == 1) {
            ptr[i] = i * 2;
        } else if (pattern == 2) {
            ptr[i] = i * i;
        } else if (pattern == 3) {
            ptr[i] = rand() % 100;
        }
    }
    return ptr;
}

void print_pattern(void* data, int size) {
    int* ptr = (int*)data;
    for (int i = 0; i < size; i++) {
        printf("%d ", ptr[i]);
    }
    printf("\n");
}

void free_pattern(void* data) {
    free(data);
}

int main() {
    srand(time(NULL));
    int pattern = rand() % 3 + 1;
    void* data = create_pattern(NULL, SIZE, pattern);
    print_pattern(data, SIZE);
    free_pattern(data);
    return 0;
}