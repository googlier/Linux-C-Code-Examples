#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

struct Singleton {
    int data;
    struct Singleton *instance;
};

struct Singleton* getInstance() {
    static struct Singleton instance;
    if(instance.instance == NULL) {
        instance.instance = &instance;
        instance.data = rand() % 100;
    }
    return instance.instance;
}

int main() {
    srand(time(0));
    struct Singleton *singleton1 = getInstance();
    struct Singleton *singleton2 = getInstance();

    if(singleton1 == singleton2) {
        printf("Both variables point to the same instance\n");
    } else {
        printf("Both variables point to different instances\n");
    }

    printf("Data in singleton: %d\n", singleton1->data);

    return 0;
}