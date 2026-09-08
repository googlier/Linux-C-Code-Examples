#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Pattern Implementation
typedef struct {
    int data[ARRAY_SIZE];
    int count;
    int *next;
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0};
    if (instance.count == 0) {
        instance.count = ARRAY_SIZE;
        instance.next = instance.data;
    }
    return &instance;
}

void addValue(int value) {
    Singleton *instance = getInstance();
    if (instance->count > 0) {
        *instance->next = value;
        instance->next++;
        instance->count--;
    } else {
        printf("Array is full\n");
    }
}

int removeValue() {
    Singleton *instance = getInstance();
    if (instance->count < ARRAY_SIZE) {
        instance->count++;
        return *(instance->next - 1);
    } else {
        printf("Array is empty\n");
        return -1;
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 50; i++) {
        addValue(rand() % 100);
    }

    while (1) {
        printf("1. Add Value\n");
        printf("2. Remove Value\n");
        printf("3. Exit\n");
        int choice;
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                if (getInstance()->count > 0) {
                    addValue(rand() % 100);
                } else {
                    printf("Array is full\n");
                }
                break;
            case 2:
                printf("Removed value: %d\n", removeValue());
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }
    return 0;
}