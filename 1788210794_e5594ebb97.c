#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Logger {
    static Logger* instance;
    static Logger* getInstance() {
        if (instance == NULL) {
            instance = new Logger();
        }
        return instance;
    }
    void log(const char* message) {
        printf("%s\n", message);
    }
    Logger(const Logger&) = delete;
    void operator=(const Logger&) = delete;
    ~Logger() {}
private:
    Logger() {}
};
Logger* Logger::instance = NULL;

void processRequest(int requestID) {
    Logger* logger = Logger::getInstance();
    logger->log("Processing request: ");
    logger->log("Request ID: ");
    printf("%d\n", requestID);
    logger->log("Request processed");
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 5; ++i) {
        processRequest(rand() % 100);
    }
    return 0;
}