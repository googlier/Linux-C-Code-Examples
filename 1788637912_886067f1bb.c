#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define GET_SINGLETON_INSTANCE(class_name, ...) \
    class_name* GetSingletonInstance() { \
        static class_name* instance = NULL; \
        if (instance == NULL) { \
            instance = new class_name(__VA_ARGS__); \
        } \
        return instance; \
    }

class Logger {
public:
    GET_SINGLETON_INSTANCE(Logger)
    void Log(const char* message) {
        printf("%s\n", message);
    }
};

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 100;
    Logger::GetInstance()->Log("Random Number Generated: ");
    Logger::GetInstance()->Log((char*)malloc(sizeof(char) * 10));
    Logger::GetInstance()->Log("Program Ended");
    return 0;
}