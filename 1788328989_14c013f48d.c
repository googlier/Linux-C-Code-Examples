#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* create_array(int size, int type) {
    void* array;
    if (type == 0)
        array = (int*)malloc(size * sizeof(int));
    else if (type == 1)
        array = (char*)malloc(size * sizeof(char));
    else if (type == 2)
        array = (double*)malloc(size * sizeof(double));
    else
        return NULL;
    for (int i = 0; i < size; i++) {
        if (type == 0)
            ((int*)array)[i] = rand() % 100;
        else if (type == 1)
            ((char*)array)[i] = 'A' + rand() % 26;
        else if (type == 2)
            ((double*)array)[i] = (double)rand() / RAND_MAX * 100;
    }
    return array;
}

void print_array(void* array, int size, int type) {
    for (int i = 0; i < size; i++) {
        if (type == 0)
            printf("%d ", ((int*)array)[i]);
        else if (type == 1)
            printf("%c ", ((char*)array)[i]);
        else if (type == 2)
            printf("%.2f ", ((double*)array)[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    int choice = rand() % 3;
    void* my_array = create_array(SIZE, choice);
    if (my_array != NULL) {
        printf("Array created with random values:\n");
        print_array(my_array, SIZE, choice);
        free(my_array);
    } else {
        printf("Invalid type chosen\n");
    }
    return 0;
}