#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern implementation
struct Singleton {
    static struct Singleton* instance;
    int data;
    Singleton(int val) : data(val) {}
};
struct Singleton* Singleton::instance = nullptr;

struct Singleton* getSingletonInstance(int val) {
    if (Singleton::instance == nullptr) {
        Singleton::instance = new Singleton(val);
    }
    return Singleton::instance;
}

int main() {
    srand(time(0));
    int randomValue = rand() % 100;
    struct Singleton* singleton = getSingletonInstance(randomValue);
    printf("Singleton instance data: %d\n", singleton->data);
    return 0;
}