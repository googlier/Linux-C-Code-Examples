#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
    Singleton(int val) : data(val) {}
    static struct Singleton* getInstance(int val) {
        if (instance == NULL) {
            instance = new Singleton(val);
        }
        return instance;
    }
};
struct Singleton* Singleton::instance = NULL;

void* randomAccessFunction(void* ptr) {
    srand(time(NULL));
    int index = rand() % SIZE;
    struct Singleton* singleton = Singleton::getInstance(index);
    return (void*)singleton->data;
}

int main() {
    pthread_t threads[SIZE];
    for (int i = 0; i < SIZE; ++i) {
        pthread_create(&threads[i], NULL, randomAccessFunction, (void*)i);
    }
    for (int i = 0; i < SIZE; ++i) {
        pthread_join(threads[i], NULL);
    }
    return 0;
}