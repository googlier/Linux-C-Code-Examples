#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;
static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

struct Singleton {
    int data;
};

struct Singleton* getInstance(int data) {
    if (instance == NULL) {
        pthread_mutex_lock(&mutex);
        if (instance == NULL) {
            instance = (struct Singleton*)malloc(sizeof(struct Singleton));
            instance->data = data;
        }
        pthread_mutex_unlock(&mutex);
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int randomData = rand() % 100;
    struct Singleton* singleton = getInstance(randomData);
    printf("Singleton Data: %d\n", singleton->data);
    return 0;
}