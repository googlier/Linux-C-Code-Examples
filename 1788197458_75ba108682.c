#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

static Singleton *instance[MAX_INSTANCES] = {NULL};
static int instance_count = 0;

Singleton* get_instance() {
    if (instance_count < MAX_INSTANCES) {
        instance[instance_count] = (Singleton*)malloc(sizeof(Singleton));
        instance[instance_count]->data = rand() % 100;
        instance_count++;
    }
    return instance[0];
}

void free_instance(Singleton* s) {
    for (int i = 0; i < instance_count; i++) {
        if (instance[i] == s) {
            free(instance[i]);
            instance[i] = NULL;
            instance_count--;
            break;
        }
    }
}

// Problem: Implement a function to calculate the sum of elements in an array using a singleton instance to store the sum.

int main() {
    srand(time(0));

    Singleton* s = get_instance();

    int arr[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int sum = 0;

    for (int i = 0; i < 10; i++) {
        sum += arr[i];
    }

    s->data = sum;

    printf("Sum of array elements: %d\n", s->data);

    free_instance(s);

    return 0;
}