#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define SingletonInstance static Singleton* _instance = NULL; \
                        static Singleton* getInstance() { \
                            if(_instance == NULL) { \
                                _instance = new Singleton(); \
                            } \
                            return _instance; \
                        }

class Singleton {
    SingletonInstance
    int data;
    Singleton() : data(rand() % 100) {}
    ~Singleton() {}
    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;
public:
    int getData() { return data; }
};

int main() {
    srand(time(0));
    Singleton* singleton = Singleton::getInstance();
    printf("Singleton Data: %d\n", singleton->getData());
    return 0;
}