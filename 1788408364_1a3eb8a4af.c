#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100

typedef struct {
    char *data;
} String;

String* create_string(const char *str) {
    String *s = (String *)malloc(sizeof(String));
    s->data = strdup(str);
    return s;
}

void destroy_string(String *s) {
    free(s->data);
    free(s);
}

void reverse_string(String *s) {
    int len = strlen(s->data);
    char *tmp = (char *)malloc((len + 1) * sizeof(char));
    for (int i = 0; i < len; i++) {
        tmp[i] = s->data[len - 1 - i];
    }
    tmp[len] = '\0';
    free(s->data);
    s->data = tmp;
}

int main() {
    srand(time(NULL));
    int length = rand() % MAX_LENGTH + 1;
    char *input = (char *)malloc(length * sizeof(char));
    for (int i = 0; i < length; i++) {
        input[i] = 'a' + rand() % 26;
    }
    input[length] = '\0';

    String *s = create_string(input);
    reverse_string(s);
    printf("Original: %s\n", s->data);
    printf("Reversed: %s\n", s->data);
    destroy_string(s);
    free(input);

    return 0;
}