#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SingletonInstance static Singleton& GetInstance() { static Singleton instance; return instance; }
#define DeleteCopyConstruct public: Singleton(const Singleton&) = delete; private: Singleton() {}
#define DeleteAssignmentOperator public: Singleton& operator=(const Singleton&) = delete;

class Singleton {
    DeleteCopyConstruct
    DeleteAssignmentOperator
    SingletonInstance
    int data;
public:
    int GetData() { return data; }
    void SetData(int value) { data = value; }
};

// Command Design Pattern
class Command {
public:
    virtual void Execute() = 0;
};

class Command1 : public Command {
    Singleton& singleton;
public:
    Command1(Singleton& singleton) : singleton(singleton) {}
    void Execute() override { singleton.SetData(singleton.GetData() + 1); }
};

class Command2 : public Command {
    Singleton& singleton;
public:
    Command2(Singleton& singleton) : singleton(singleton) {}
    void Execute() override { singleton.SetData(singleton.GetData() - 1); }
};

int main() {
    srand(time(NULL));
    Singleton& singleton = Singleton::GetInstance();
    singleton.SetData(rand() % 100);

    Command* command = (rand() % 2 == 0) ? new Command1(singleton) : new Command2(singleton);
    command->Execute();
    delete command;

    printf("Data: %d\n", singleton.GetData());

    return 0;
}