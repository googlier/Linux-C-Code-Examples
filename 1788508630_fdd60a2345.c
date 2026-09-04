#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
#define MAX_INSTANCES 10

typedef struct {
    int data[MAX_INSTANCES];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int created = 0;
    if (!created) {
        instance.count = 0;
        created = 1;
    }
    return &instance;
}

void addData(int value) {
    Singleton* instance = getInstance();
    if (instance->count < MAX_INSTANCES) {
        instance->data[instance->count++] = value;
    } else {
        printf("Instance limit reached\n");
    }
}

int getData(int index) {
    Singleton* instance = getInstance();
    if (index >= 0 && index < instance->count) {
        return instance->data[index];
    } else {
        printf("Invalid index\n");
        return -1;
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 15; i++) {
        addData(rand() % 100);
    }

    for (int i = 0; i < 10; i++) {
        printf("Data at index %d: %d\n", i, getData(i));
    }

    return 0;
}