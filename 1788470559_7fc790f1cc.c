#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.count = 0;
    return &instance;
}

int addData(int value) {
    Singleton* instance = getInstance();
    if (instance->count < MAX_SIZE) {
        instance->data[instance->count++] = value;
        return 1;
    }
    return 0;
}

void displayData() {
    Singleton* instance = getInstance();
    for (int i = 0; i < instance->count; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));

    for (int i = 0; i < 20; i++) {
        int value = rand() % 100;
        if (!addData(value)) {
            printf("Data overflow\n");
            break;
        }
    }

    displayData();

    return 0;
}