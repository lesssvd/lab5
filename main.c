#include <stdio.h>
#include <stdlib.h>
#include "match.h"

int main() {
    Node *head = load_file("matches.txt");
    int choice = -1;

    while (choice != 0) {
        printf("\n=== МЕНЮ ===\n");
        printf("1. Вывести все матчи\n");
        printf("2. Поиск матча\n");
        printf("3. Добавить матч\n");
        printf("4. Удалить матч\n");
        printf("5. Редактировать матч\n");
        printf("0. Сохранить и выйти\n");
        printf("Введите номер: ");

        if (scanf("%d", &choice) != 1) {
            printf("Ошибка: введите цифру от 0 до 5!\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice) {
            case 1: print_all(head); break;
            case 2: search_match(head); break;
            case 3: head = add_match(head); break;
            case 4: head = delete_match(head); break;
            case 5: edit_match(head); break;
            case 0:
                save_file(head, "matches.txt");
                free_list(head);
                printf("Выход из программы.\n");
                break;
            default:
                printf("Нет такого пункта.\n");
        }
    }

    return 0;
}
