#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE Singleton* getInstance() { static Singleton instance; return &instance; }

struct Singleton {
    int data;
    SINGLETON_INSTANCE
    void setData(int value) { data = value; }
    int getData() { return data; }
} instance;

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    getInstance()->setData(randomValue);
    printf("Random Value Stored in Singleton: %d\n", getInstance()->getData());
    return 0;
}