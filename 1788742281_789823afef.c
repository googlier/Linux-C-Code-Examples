#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_OBJECTS 100

typedef struct {
    int id;
} Object;

Object* object_pool[MAX_OBJECTS];
int object_count = 0;

Object* get_object(int id) {
    if (object_count >= MAX_OBJECTS) {
        printf("Object pool is full\n");
        return NULL;
    }
    Object* obj = (Object*)malloc(sizeof(Object));
    obj->id = id;
    object_pool[object_count++] = obj;
    return obj;
}

void free_object(Object* obj) {
    for (int i = 0; i < object_count; i++) {
        if (object_pool[i] == obj) {
            object_pool[i] = NULL;
            free(obj);
            object_count--;
            return;
        }
    }
    printf("Object not found in pool\n");
}

// Problem: Implement a function to shuffle an array of integers
void shuffle(int arr[], int n) {
    srand(time(NULL));
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

int main() {
    Object* obj1 = get_object(1);
    Object* obj2 = get_object(2);
    Object* obj3 = get_object(3);

    if (obj1 && obj2 && obj3) {
        int arr[] = {1, 2, 3, 4, 5};
        int n = sizeof(arr) / sizeof(arr[0]);
        shuffle(arr, n);

        for (int i = 0; i < n; i++) {
            printf("%d ", arr[i]);
        }
        printf("\n");

        free_object(obj1);
        free_object(obj2);
        free_object(obj3);
    }

    return 0;
}