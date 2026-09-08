#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define SingletonClass(type) \
typedef struct { \
    type data; \
} type##Singleton; \
type##Singleton* type##GetInstance() { \
    static type##Singleton instance; \
    return &instance; \
}

SingletonClass(MyClass)

void setMyClassData(int data) {
    MyClassSingleton* instance = MyClassGetInstance();
    instance->data = data;
}

int getMyClassData() {
    MyClassSingleton* instance = MyClassGetInstance();
    return instance->data;
}

int main() {
    srand(time(NULL));
    int randomData = rand() % 100;
    setMyClassData(randomData);
    printf("Random Data: %d\n", getMyClassData());
    return 0;
}