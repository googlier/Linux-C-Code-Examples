#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SingletonInstance static Singleton& GetInstance()
#define SingletonDelete delete instance
#define SingletonDefine(classname) \
    private: \
        static classname* instance; \
        classname() {} \
        ~classname() {} \
    public: \
        static classname* GetInstance() \
        { \
            if (instance == NULL) \
            { \
                instance = new classname; \
                static atexit(SingletonDelete); \
            } \
            return instance; \
        } \
    protected: \
        classname(const classname&); \
        classname& operator=(const classname&); \
SingletonDefine(Singleton)

class Singleton {
public:
    void DoSomething() {
        printf("Singleton instance is doing something!\n");
    }
};

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 10 + 1;
    if (randomNumber <= 5) {
        SingletonInstance->DoSomething();
    } else {
        printf("Not doing anything!\n");
    }
    return 0;
}