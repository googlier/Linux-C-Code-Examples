```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1
typedef struct {
    int data;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton instance[MAX_INSTANCE];
    static int count = 0;
    if (count < MAX_INSTANCE) {
        instance[count].data = value;
        count++;
    }
    return instance;
}

// Factory Design Pattern
typedef struct {
    void (*create)(void);
} Factory;

void createSingleton(void) {
    Singleton* singleton = getInstance(42);
    printf("Singleton Data: %d\n", singleton->data);
}

Factory factory = {createSingleton};

int main() {
    srand(time(NULL));
    int choice = rand() % 2;
    if (choice == 0) {
        factory.create();
    } else {
        Singleton* singleton = getInstance(100);
        printf("Singleton Data: %d\n", singleton->data);
    }
    return 0;
}
```