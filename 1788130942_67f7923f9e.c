```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

static Singleton* instance[MAX_INSTANCES] = {NULL};
static int instance_count = 0;

Singleton* getInstance(int data) {
    if (instance_count < MAX_INSTANCES) {
        instance[instance_count++] = (Singleton*)malloc(sizeof(Singleton));
        instance[instance_count - 1]->data = data;
    }
    return instance[instance_count - 1];
}

// Problem: Generate and print a random number between 1 and 100
int main() {
    srand(time(0));
    int random_number = rand() % 100 + 1;
    Singleton* singleton = getInstance(random_number);
    printf("Random Number: %d\n", singleton->data);
    return 0;
}
```