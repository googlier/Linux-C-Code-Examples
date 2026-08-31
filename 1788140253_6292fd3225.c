```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define MAX_INSTANCES 1

static struct Singleton* instance = NULL;
static int instance_count = 0;

struct Singleton {
    int data;
};

struct Singleton* getSingleton() {
    if (instance_count < MAX_INSTANCES) {
        if (instance == NULL) {
            instance = (struct Singleton*)malloc(sizeof(struct Singleton));
            if (instance == NULL) {
                printf("Memory allocation failed\n");
                exit(1);
            }
            instance->data = rand() % 100;
        }
        instance_count++;
    } else {
        printf("Singleton instance limit reached\n");
    }
    return instance;
}

void destroySingleton() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
        instance_count = 0;
    }
}

int main() {
    srand(time(NULL));
    struct Singleton* singleton1 = getSingleton();
    struct Singleton* singleton2 = getSingleton();
    printf("Singleton 1 data: %d\n", singleton1->data);
    printf("Singleton 2 data: %d\n", singleton2->data);
    if (singleton1 == singleton2) {
        printf("Singletons are the same instance\n");
    } else {
        printf("Singletons are different instances\n");
    }
    destroySingleton();
    return 0;
}
```