#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

struct Singleton {
    int data;
    struct Singleton* instance;
};

struct Singleton* getInstance() {
    static struct Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = 0;
        instance->instance = instance;
    }
    return instance;
}

int main() {
    srand(time(0));
    int randomData = rand() % 100;
    
    struct Singleton* singleton = getInstance();
    singleton->data = randomData;
    
    struct Singleton* singleton2 = getInstance();
    
    if (singleton == singleton2) {
        printf("Singleton works! Data: %d\n", singleton2->data);
    } else {
        printf("Singleton failed!\n");
    }

    return 0;
}