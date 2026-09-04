#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10
typedef struct Singleton {
    int value;
    struct Singleton *next;
} Singleton;

Singleton *singleton[MAX_OBJECTS] = {NULL};
int count = 0;

Singleton* getInstance() {
    if (count < MAX_OBJECTS) {
        if (singleton[count] == NULL) {
            singleton[count] = (Singleton*)malloc(sizeof(Singleton));
            singleton[count]->value = rand() % 100;
            singleton[count]->next = NULL;
        }
        count++;
        return singleton[count - 1];
    }
    return NULL;
}

// Problem: Generate a list of random numbers and find the maximum using Singleton Pattern
int main() {
    srand(time(NULL));
    Singleton *instance = getInstance();
    if (instance != NULL) {
        int n = instance->value;
        int arr[n];
        for (int i = 0; i < n; i++) {
            arr[i] = rand() % 1000;
        }
        int max = arr[0];
        for (int i = 1; i < n; i++) {
            if (arr[i] > max) {
                max = arr[i];
            }
        }
        printf("Maximum: %d\n", max);
    } else {
        printf("Maximum: Not enough objects available\n");
    }
    return 0;
}