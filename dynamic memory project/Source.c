#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define SM 40
#define MAX_LEN 256

void KeyInput(char* s[], char* res[], int* count);
void FileInput(char* s[], char* res[], int* count);
double GetAvgWordLen(unsigned char* str);
void CheckFor(char* s[], char* res[], int* count);
void Print(char* s[], char* res[], int* count);
void FreeMemory(char* s[], char* res[]);

int main() {
    system("chcp 1251");
    char** sentences = (char**)calloc(SM, sizeof(char*));
    char** longWordSentences = (char**)calloc(SM, sizeof(char*));
    int n = 0;
    int choice = -1;
    void (*MenuFuncs[])(char* [], char* [], int*) = { KeyInput, FileInput, CheckFor, Print };
    while (choice != 0) {
        printf("Виберіть що хочете викликати:\n1-Запис з клавіатури\n2-Виклик запиту з файлу\n3-Обрахунок середньої довжини слова у реченні\n4-Вивід речення\n");
        scanf("%d", &choice);
        if (choice >= 1 && choice <= 4) {
            MenuFuncs[choice - 1](sentences, longWordSentences, &n);
        }
    }
    FreeMemory(sentences, longWordSentences);
    return 0;
}

void KeyInput(char* s[], char* res[], int* count) {
    char buffer[MAX_LEN];
    int num_to_add;

    printf("Скільки речень хочете ввести: ");
    scanf("%d", &num_to_add);

    while (getchar() != '\n');

    for (int i = 0; i < num_to_add; i++) {
        if (*count >= SM) {
            printf("Масив заповнено!\n");
            break;
        }

        printf("Введіть речення: ");
        fgets(buffer, MAX_LEN, stdin);
        buffer[strcspn(buffer, "\n")] = 0;

        s[*count] = (char*)malloc(MAX_LEN * sizeof(char));
        strcpy(s[*count], buffer);


        s[*count] = (char*)realloc(s[*count], (strlen(buffer) + 1) * sizeof(char));

        (*count)++;
    }
}

void FileInput(char* s[], char* res[], int* count) {
    FILE* f;
    char buffer[MAX_LEN];
    *count = 0;
    f = fopen("data.txt", "r");
    if (f == NULL) {
        printf("Помилка\n");
        return;
    }
    while (fgets(buffer, MAX_LEN, f) && *count < SM) {
        buffer[strcspn(buffer, "\n")] = 0;
        s[*count] = (char*)malloc((strlen(buffer) + 1) * sizeof(char));
        strcpy(s[*count], buffer);
        (*count)++;
    }
    fclose(f);
}

double GetAvgWordLen(unsigned char* str) {
    int letterCount = 0;
    int wordCount = 0;
    int inWord = 0;
    double result = 0.0;
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] != ' ' && str[i] != '.' && str[i] != ',' && str[i] != '\n') {
            letterCount++;
            if (inWord == 0) {
                wordCount++;
                inWord = 1;
            }
        }
        else {
            inWord = 0;
        }
    }
    if (wordCount > 0) {
        result = (double)letterCount / wordCount;
    }
    return result;
}

void CheckFor(char* s[], char* res[], int* count) {
    double avg;
    int j = 0;
    for (int i = 0;i < *count; i++) {
        if (s[i] == NULL) {
            continue;
        }
        avg = GetAvgWordLen((unsigned char*)s[i]);
        if (avg >= 6) {
            res[j] = s[i];
            s[i] = NULL;
            j++;
        }
    }
}

void Print(char* s[], char* res[], int* count) {
    printf("Всі речення:\n");
    for (int i = 0;i < SM;i++) {
        if (s[i] == NULL) {
            continue;
        }
        printf("%s\n", s[i]);
    }
    printf("Довгі речення:\n");
    for (int i = 0;i < SM;i++) {
        if (res[i] == NULL) {
            continue;
        }
        printf("%s\n", res[i]);
    }
}

void FreeMemory(char* s[], char* res[]) {
    for (int i = 0; i < SM; i++) {
        free(s[i]);
        free(res[i]);
    }
    free(s);
    free(res);
    printf("\n[Система]: Пам'ять успішно очищена.\n");
}