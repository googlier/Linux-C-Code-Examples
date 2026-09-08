#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define SINGLETON_INSTANCE static Singleton* instance = NULL
#define GET_INSTANCE if(instance == NULL) {instance = new Singleton();} return instance

class Singleton {
    private:
        int data;
        Singleton() {data = rand() % 100;}
    public:
        static Singleton* getInstance();
        int getData();
};

Singleton* Singleton::getInstance() {
    SINGLETON_INSTANCE;
}

int Singleton::getData() {
    return data;
}

int main() {
    srand(time(0));
    Singleton* singleton = Singleton::getInstance();
    printf("Random number from Singleton: %d\n", singleton->getData());
    return 0;
}