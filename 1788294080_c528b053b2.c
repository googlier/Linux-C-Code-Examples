#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
#define MAX_USERS 10

typedef struct User {
    int id;
    char name[50];
} User;

typedef struct UserService {
    User* users[MAX_USERS];
    int userCount;
} UserService;

UserService* userService = NULL;

UserService* get_user_service() {
    if (userService == NULL) {
        userService = (UserService*)malloc(sizeof(UserService));
        userService->userCount = 0;
    }
    return userService;
}

void add_user(User* user) {
    if (userService->userCount < MAX_USERS) {
        userService->users[userService->userCount++] = user;
    }
}

void remove_user(int id) {
    for (int i = 0; i < userService->userCount; i++) {
        if (userService->users[i]->id == id) {
            for (int j = i; j < userService->userCount - 1; j++) {
                userService->users[j] = userService->users[j + 1];
            }
            userService->userCount--;
            return;
        }
    }
}

int main() {
    srand(time(0));

    UserService* userService = get_user_service();

    for (int i = 0; i < MAX_INSTANCES; i++) {
        User* user = (User*)malloc(sizeof(User));
        user->id = rand() % 100;
        snprintf(user->name, sizeof(user->name), "User%d", user->id);
        add_user(user);
    }

    printf("Users in the system:\n");
    for (int i = 0; i < userService->userCount; i++) {
        printf("ID: %d, Name: %s\n", userService->users[i]->id, userService->users[i]->name);
    }

    for (int i = 0; i < userService->userCount / 2; i++) {
        remove_user(userService->users[0]->id);
    }

    printf("Users remaining in the system:\n");
    for (int i = 0; i < userService->userCount; i++) {
        printf("ID: %d, Name: %s\n", userService->users[i]->id, userService->users[i]->name);
    }

    for (int i = 0; i < userService->userCount; i++) {
        free(userService->users[i]);
    }

    free(userService);

    return 0;
}