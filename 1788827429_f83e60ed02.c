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
    static int instance_count = 0;
    if (instance_count < MAX_INSTANCE) {
        instance[instance_count].data = rand() % 100;
        instance[instance_count].count = 1;
        instance_count++;
    }
    return &instance[0];
}

void updateData(int newData) {
    Singleton* instance = getInstance();
    instance->data = newData;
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
    srand(time(NULL));
    
    updateData(42);
    printf("Data: %d, Count: %d\n", getData(), getCount());
    
    updateData(100);
    printf("Data: %d, Count: %d\n", getData(), getCount());
    
    return 0;
}