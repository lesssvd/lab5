#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "match.h"

// Загрузка из файла при старте
Node* load_file(const char *filename) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) return NULL; // Если файла еще нет, возвращаем пустой список

    Node *head = NULL;
    Match temp;

    // Читаем строки вида: Футбол Спартак-ЦСКА 3
    while (fscanf(f, "%49s %49s %d", temp.sport, temp.teams, &temp.goals) == 3) {
        Node *new_node = (Node*)malloc(sizeof(Node));
        new_node->data = temp;
        new_node->next = head; // Добавляем в начало списка (так проще всего)
        head = new_node;
    }

    fclose(f);
    return head;
}

// Сохранение в файл перед выходом
void save_file(Node *head, const char *filename) {
    FILE *f = fopen(filename, "w");
    if (f == NULL) {
        printf("Ошибка открытия файла!\n");
        return;
    }

    Node *curr = head;
    while (curr != NULL) {
        fprintf(f, "%s %s %d\n", curr->data.sport, curr->data.teams, curr->data.goals);
        curr = curr->next;
    }

    fclose(f);
    printf("База сохранена.\n");
}

// 1. Вывод всех матчей
void print_all(Node *head) {
    if (head == NULL) {
        printf("Список пуст.\n");
        return;
    }

    Node *curr = head;
    int num = 1;
    printf("\n--- Список матчей ---\n");
    while (curr != NULL) {
        printf("%d. [%s] %s | Голов/очков: %d\n", 
               num, curr->data.sport, curr->data.teams, curr->data.goals);
        curr = curr->next;
        num++;
    }
}

// 2. Поиск по 2 параметрам (по виду спорта или по количеству голов)
void search_match(Node *head) {
    int type;
    printf("Искать по: 1 - Виду спорта, 2 - Количеству голов: ");
    scanf("%d", &type);

    Node *curr = head;
    int found = 0;

    if (type == 1) {
        char target[50];
        printf("Введите вид спорта: ");
        scanf("%49s", target);

        while (curr != NULL) {
            if (strcmp(curr->data.sport, target) == 0) {
                printf("Найдено: [%s] %s (Голов: %d)\n", 
                       curr->data.sport, curr->data.teams, curr->data.goals);
                found = 1;
            }
            curr = curr->next;
        }
    } else if (type == 2) {
        int target_goals;
        printf("Введите точное количество голов: ");
        scanf("%d", &target_goals);

        while (curr != NULL) {
            if (curr->data.goals == target_goals) {
                printf("Найдено: [%s] %s (Голов: %d)\n", 
                       curr->data.sport, curr->data.teams, curr->data.goals);
                found = 1;
            }
            curr = curr->next;
        }
    }

    if (!found) printf("Ничего не найдено.\n");
}

// 3. Добавление нового матча
Node* add_match(Node *head) {
    Node *new_node = (Node*)malloc(sizeof(Node));

    printf("Вид спорта (одним словом): ");
    scanf("%49s", new_node->data.sport);
    printf("Команды (через тире, без пробелов): ");
    scanf("%49s", new_node->data.teams);
    printf("Всего голов/очков (число): ");
    scanf("%d", &new_node->data.goals);

    new_node->next = head; // Вставляем в начало списка
    printf("Матч добавлен!\n");
    return new_node;
}

// 4. Удаление по номеру
Node* delete_match(Node *head) {
    if (head == NULL) {
        printf("Список пуст.\n");
        return NULL;
    }

    print_all(head);
    int num;
    printf("Введите номер для удаления: ");
    scanf("%d", &num);

    if (num == 1) {
        Node *temp = head;
        head = head->next;
        free(temp);
        printf("Удалено.\n");
        return head;
    }

    Node *curr = head;
    for (int i = 1; curr != NULL && i < num - 1; i++) {
        curr = curr->next;
    }

    if (curr == NULL || curr->next == NULL) {
        printf("Неверный номер.\n");
        return head;
    }

    Node *to_delete = curr->next;
    curr->next = to_delete->next;
    free(to_delete);
    printf("Удалено.\n");
    return head;
}

// 5. Редактирование по номеру
void edit_match(Node *head) {
    if (head == NULL) {
        printf("Список пуст.\n");
        return;
    }

    print_all(head);
    int num;
    printf("Введите номер для редактирования: ");
    scanf("%d", &num);

    Node *curr = head;
    for (int i = 1; curr != NULL && i < num; i++) {
        curr = curr->next;
    }

    if (curr == NULL || num < 1) {
        printf("Неверный номер.\n");
        return;
    }

    printf("Новый вид спорта: ");
    scanf("%49s", curr->data.sport);
    printf("Новые команды (без пробелов): ");
    scanf("%49s", curr->data.teams);
    printf("Новое количество голов: ");
    scanf("%d", &curr->data.goals);
    printf("Изменено!\n");
}

// Освобождение памяти при выходе
void free_list(Node *head) {
    while (head != NULL) {
        Node *temp = head;
        head = head->next;
        free(temp);
    }
}
