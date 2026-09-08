#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton {
    int data;
    struct Singleton* instance;
} singleton_instance = {0, NULL};

struct Singleton* getInstance(int newData) {
    if (singleton_instance.instance == NULL) {
        singleton_instance.instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        singleton_instance.data = newData;
    } else {
        singleton_instance.data = newData;
    }
    return singleton_instance.instance;
}

int main() {
    srand(time(NULL));
    int randomData = rand() % 100;
    struct Singleton* singleton = getInstance(randomData);
    printf("Random Data in Singleton: %d\n", singleton->data);
    return 0;
}