#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Logger {
    static Logger* getInstance() {
        if (instance == NULL) {
            instance = new Logger();
        }
        return instance;
    }
    void log(const char* message) {
        printf("%s\n", message);
    }
private:
    static Logger* instance;
    Logger() {}
};

Logger* Logger::instance = NULL;

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 100;
    Logger::getInstance()->log("Generated random number: ");
    Logger::getInstance()->log(randomNumber);
    return 0;
}