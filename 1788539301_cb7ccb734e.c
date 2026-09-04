#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX 100
int shared_resource[MAX];
int current_size = 0;

int* getInstance() {
    static int* instance = NULL;
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int) * MAX);
        current_size = 0;
    }
    return instance;
}

void addResource(int value) {
    if (current_size < MAX) {
        shared_resource[current_size++] = value;
    }
}

int getResource(int index) {
    if (index >= 0 && index < current_size) {
        return shared_resource[index];
    }
    return -1;
}

int main() {
    srand(time(NULL));

    int* resource = getInstance();
    addResource(rand() % 100);
    addResource(rand() % 100);
    addResource(rand() % 100);

    printf("Resource 0: %d\n", getResource(0));
    printf("Resource 1: %d\n", getResource(1));
    printf("Resource 2: %d\n", getResource(2));

    return 0;
}