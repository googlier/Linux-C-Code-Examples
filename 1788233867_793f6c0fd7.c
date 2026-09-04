#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* create(int size, int (*creator)(void*), void (*destructor)(void*)){
    void* arr = malloc(size * sizeof(int));
    if(arr == NULL){
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    for(int i = 0; i < size; i++){
        arr[i] = creator(NULL);
    }
    return arr;
}

void delete(void* arr, void (*destructor)(void*), int size){
    for(int i = 0; i < size; i++){
        destructor(&arr[i]);
    }
    free(arr);
}

int creator(void* data){
    int* ptr = (int*)data;
    if(ptr == NULL){
        return rand() % 100;
    }
    return *ptr + 1;
}

void destructor(void* data){
    int* ptr = (int*)data;
    if(ptr != NULL){
        *ptr = 0;
    }
}

int main(){
    srand(time(NULL));
    int* arr = (int*)create(SIZE, creator, destructor);
    printf("Array elements: ");
    for(int i = 0; i < SIZE; i++){
        printf("%d ", arr[i]);
    }
    printf("\n");
    delete(arr, destructor, SIZE);
    return 0;
}