#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Singleton Pattern
struct Singleton {
    int data;
    struct Singleton *instance;
};

struct Singleton* getInstance() {
    static struct Singleton instance = {0, NULL};
    if (instance.instance == NULL) {
        instance.instance = &instance;
    }
    return instance.instance;
}

int generateRandomNumber() {
    srand(time(0));
    return rand() % MAX_NUM;
}

void useSingleton() {
    struct Singleton *singleton = getInstance();
    singleton->data = generateRandomNumber();
    printf("Singleton Data: %d\n", singleton->data);
}

int main() {
    useSingleton();
    return 0;
}