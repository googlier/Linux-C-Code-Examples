#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SingletonClass(class_name) \
class_name* instance = NULL; \
class_name* getInstance() { \
    if (instance == NULL) { \
        instance = (class_name*)malloc(sizeof(class_name)); \
        if (instance == NULL) { \
            fprintf(stderr, "Memory allocation failed\n"); \
            exit(EXIT_FAILURE); \
        } \
        instance->init(); \
    } \
    return instance; \
}

class_name* getInstance();

class_name { \
public: \
    virtual void init() {} \
    virtual void doSomething() = 0; \
};

class_name1 : public class_name { \
public: \
    void doSomething() override { \
        printf("Class 1 is doing something\n"); \
    } \
};

class_name2 : public class_name { \
public: \
    void doSomething() override { \
        printf("Class 2 is doing something\n"); \
    } \
};

int main() { \
    srand(time(NULL)); \
    class_name* obj; \
    int choice = rand() % 2; \
    if (choice == 0) { \
        obj = getInstance(); \
    } else { \
        obj = getInstance(); \
    } \
    obj->doSomething(); \
    return 0; \
}