#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VALUE 100

void* SingletonGetInstance() {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(int));
        * (int*)instance = rand() % MAX_VALUE;
    }
    return instance;
}

int SingletonGetValue() {
    void* instance = SingletonGetInstance();
    return * (int*)instance;
}

int main() {
    srand(time(NULL));
    int value1 = SingletonGetValue();
    int value2 = SingletonGetValue();
    if (value1 == value2) {
        printf("Same value\n");
    } else {
        printf("Different values\n");
    }
    return 0;
}