#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* factory_method(char type) {
    if(type == 'A') {
        int* arr = malloc(sizeof(int) * SIZE);
        for(int i = 0; i < SIZE; i++) {
            arr[i] = rand() % 100;
        }
        return arr;
    } else if(type == 'B') {
        double* arr = malloc(sizeof(double) * SIZE);
        for(int i = 0; i < SIZE; i++) {
            arr[i] = (double)rand() / RAND_MAX * 100;
        }
        return arr;
    }
    return NULL;
}

void display(void* data, int type) {
    if(type == 'A') {
        int* arr = (int*)data;
        for(int i = 0; i < SIZE; i++) {
            printf("%d ", arr[i]);
        }
    } else if(type == 'B') {
        double* arr = (double*)data;
        for(int i = 0; i < SIZE; i++) {
            printf("%.2f ", arr[i]);
        }
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    char type = rand() % 2 ? 'A' : 'B';
    void* data = factory_method(type);
    display(data, type);
    free(data);
    return 0;
}