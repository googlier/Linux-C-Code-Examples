#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
struct Logger {
    static struct Logger* instance;
    void log(const char* message) {
        printf("Log: %s\n", message);
    }
    Logger() {}
private:
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;
};
struct Logger* Logger::instance = nullptr;

struct Logger* get_logger() {
    if (Logger::instance == nullptr) {
        Logger::instance = new Logger();
    }
    return Logger::instance;
}

void usage(int argc, char* argv[]) {
    printf("Usage: %s <operation> <value>\n", argv[0]);
    printf("Operations: add, subtract, multiply, divide\n");
    exit(1);
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        usage(argc, argv);
    }

    get_logger()->log("Starting program");

    const char* operation = argv[1];
    int value = atoi(argv[2]);

    if (strcmp(operation, "add") == 0) {
        printf("Result: %d + %d = %d\n", value, value, value + value);
    } else if (strcmp(operation, "subtract") == 0) {
        printf("Result: %d - %d = %d\n", value, value, value - value);
    } else if (strcmp(operation, "multiply") == 0) {
        printf("Result: %d * %d = %d\n", value, value, value * value);
    } else if (strcmp(operation, "divide") == 0) {
        if (value == 0) {
            get_logger()->log("Error: Division by zero");
            printf("Result: Error: Division by zero\n");
        } else {
            printf("Result: %d / %d = %d\n", value, value, value / value);
        }
    } else {
        usage(argc, argv);
    }

    get_logger()->log("Ending program");

    return 0;
}