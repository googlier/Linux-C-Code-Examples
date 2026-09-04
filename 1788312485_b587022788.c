#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define GET_SINGLETON_INSTANCE(cls) \
    ((cls*)cls::getInstance())

class Logger {
private:
    static Logger* instance;
    FILE* file;
    Logger() {
        file = fopen("log.txt", "w");
    }
    ~Logger() {
        fclose(file);
    }
public:
    static Logger* getInstance() {
        if (!instance) {
            instance = new Logger();
        }
        return instance;
    }
    void log(const char* message) {
        fprintf(file, "%s\n", message);
    }
};
Logger* Logger::instance = NULL;

void printRandomNumber() {
    int randomNumber = rand() % 100;
    Logger::getInstance()->log("Random Number Generated: %d", randomNumber);
}

int main() {
    srand(time(0));
    for (int i = 0; i < 5; i++) {
        printRandomNumber();
    }
    return 0;
}