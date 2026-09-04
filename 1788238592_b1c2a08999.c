#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE static Singleton* _instance = NULL;
#define GET_INSTANCE static Singleton* getInstance() { return _instance; }
#define CREATE_INSTANCE static Singleton* createInstance() { if (_instance == NULL) _instance = new Singleton(); return _instance; }
#define DELETE_INSTANCE static void deleteInstance() { if (_instance != NULL) { delete _instance; _instance = NULL; } }
class Singleton {
    SINGLETON_INSTANCE
public:
    CREATE_INSTANCE
    DELETE_INSTANCE
    void doSomething() { printf("Singleton is doing something\n"); }
private:
    Singleton() {}
};

// Factory Design Pattern
#define FACTORY_INSTANCE static Factory* _instance = NULL;
#define GET_FACTORY static Factory* getInstance() { return _instance; }
#define CREATE_FACTORY static Factory* createInstance() { if (_instance == NULL) _instance = new Factory(); return _instance; }
#define DELETE_FACTORY static void deleteFactory() { if (_instance != NULL) { delete _instance; _instance = NULL; } }
class Factory {
    FACTORY_INSTANCE
public:
    CREATE_FACTORY
    DELETE_FACTORY
    Singleton* createSingleton() { return new Singleton(); }
private:
    Factory() {}
};

int main() {
    srand(time(NULL));
    int pattern = rand() % 2;

    if (pattern == 0) {
        Singleton* singleton = Singleton::getInstance();
        singleton->doSomething();
        Singleton::deleteInstance();
    } else {
        Factory* factory = Factory::getInstance();
        Singleton* singleton = factory->createSingleton();
        singleton->doSomething();
        delete singleton;
        Factory::deleteFactory();
    }

    return 0;
}