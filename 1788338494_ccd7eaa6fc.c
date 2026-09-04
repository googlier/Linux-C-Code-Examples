#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE Singleton::GetInstance()

class Singleton {
private:
    static Singleton* instance;
    Singleton() {}
public:
    static Singleton* GetInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }
    void PrintMessage() {
        printf("Hello, I am a Singleton!\n");
    }
};

// Factory Design Pattern
#define CREATE_OBJECT(type) Factory::Create(type)

enum ObjectType {
    OBJ_SINGLETON,
    OBJ_NONE
};

class Object {
public:
    virtual void Use() = 0;
    virtual ~Object() {}
};

class SingletonObject : public Object {
public:
    void Use() {
        INSTANCE.PrintMessage();
    }
};

class Factory {
public:
    static Object* Create(ObjectType type) {
        switch (type) {
            case OBJ_SINGLETON:
                return new SingletonObject();
            default:
                return NULL;
        }
    }
};

int main() {
    srand(time(NULL));
    ObjectType type = (ObjectType)(rand() % 2);
    Object* obj = CREATE_OBJECT(type);
    if (obj != NULL) {
        obj->Use();
        delete obj;
    }
    return 0;
}