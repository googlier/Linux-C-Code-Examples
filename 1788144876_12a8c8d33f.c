```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Problem: Generate a random number and store it in the Singleton instance. Print the number after 5 seconds.

int main() {
    srand(time(0));
    struct Singleton* singletonInstance = getInstance();
    printf("Singleton data: %d\n", singletonInstance->data);
    sleep(5);
    printf("Singleton data after 5 seconds: %d\n", singletonInstance->data);
    free(singletonInstance);
    return 0;
}
```