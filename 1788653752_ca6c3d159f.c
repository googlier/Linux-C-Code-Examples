#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
struct Singleton {
    static Singleton* getInstance() {
        static Singleton instance;
        return &instance;
    }
    int data;
    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;
    Singleton() : data(0) {}
};

int main() {
    srand(time(NULL));
    Singleton* instance = Singleton::getInstance();
    instance->data = rand() % 100;
    printf("Random data: %d\n", instance->data);
    return 0;
}