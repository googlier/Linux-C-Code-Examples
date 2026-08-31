#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
#define SINGLETON_INSTANCE static Singleton* instance = NULL
#define GET_INSTANCE if (instance == NULL) instance = new Singleton();
#define DELETE_INSTANCE delete instance

class Singleton {
private:
    int data;
    Singleton() : data(rand()) {}
    ~Singleton() {}
public:
    static Singleton* getInstance() {
        GET_INSTANCE
        return instance;
    }
    int getData() const { return data; }
};

int main() {
    srand(time(NULL));

    int arr[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; ++i) {
        arr[i] = rand() % 100;
    }

    int max = arr[0];
    for (int i = 1; i < ARRAY_SIZE; ++i) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }

    printf("Max value: %d\n", max);

    Singleton* singletonInstance = Singleton::getInstance();
    printf("Singleton data: %d\n", singletonInstance->getData());

    DELETE_INSTANCE

    return 0;
}