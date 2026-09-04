#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCE 1

typedef struct {
    int data;
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance[MAX_INSTANCE];
    static int created = 0;
    if (!created) {
        created = 1;
        instance[0].data = 0;
        instance[0].count = 0;
    }
    return &instance[0];
}

void setData(int value) {
    Singleton* instance = getInstance();
    instance->data = value;
    instance->count++;
}

int getData() {
    Singleton* instance = getInstance();
    return instance->data;
}

int getCount() {
    Singleton* instance = getInstance();
    return instance->count;
}

int main() {
    srand(time(0));

    int values[10];
    for (int i = 0; i < 10; i++) {
        values[i] = rand() % 100;
        setData(values[i]);
    }

    printf("Data: %d\n", getData());
    printf("Count: %d\n", getCount());

    return 0;
}