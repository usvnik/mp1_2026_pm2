
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <Windows.h>

#define N 4

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    char t[N][30] = { "картофель", "яблоки", "сыр", "сок" };
    int kod[N] = { 241, 356, 478, 592 };
    int cena[N] = { 35, 90, 250, 110 };
    int skl[N] = { 20, 12, 5, 8 };
    int kup[N] = { 0 };

    char str[512];
    char sl[100][30];

    int k;
    int rab = 1;

    printf("Товары в магазине:\n");

    for (int i = 0; i < N; i++) {
        printf("%d | %-12s | цена: %d | склад: %d\n",
            kod[i], t[i], cena[i], skl[i]);
    }

    do {
        k = 0;

        printf("\nВведите покупки (Пример: яблоки 3 сыр 2).\n");
        printf("Для завершения введите 0.\n");
        printf("Ввод: ");

        if (fgets(str, sizeof(str), stdin) == NULL) {
            rab = 0;
        }
        else if (strcmp(str, "0\n") == 0 ||
            strcmp(str, "0\r\n") == 0) {
            rab = 0;
        }
        else {
            char* p = strtok(str, " ,\n\r");

            while (p != NULL && k < 100) {
                if (strlen(p) < 30) {
                    strcpy(sl[k], p);
                    k++;
                }
                else {
                    printf("Слишком длинное слово!\n");
                    k = 0;
                    break;
                }

                p = strtok(NULL, " ,\n\r");
            }

            int tmp[N] = { 0 };
            int ok = 1;

            if (k == 0 || k % 2 != 0) {
                printf("Ошибка! Введите название и количество товара.\n");
                ok = 0;
            }

            for (int i = 0; i < k && ok; i += 2) {
                int q = 0;
                int num = 1;

                for (int j = 0; sl[i + 1][j] != '\0'; j++) {
                    if (sl[i + 1][j] < '0' ||
                        sl[i + 1][j] > '9') {
                        num = 0;
                        break;
                    }
                }

                if (!num) {
                    printf("Ошибка! Неверное количество для %s.\n", sl[i]);
                    ok = 0;
                    break;
                }

                q = atoi(sl[i + 1]);

                if (q <= 0) {
                    printf("Количество должно быть больше нуля!\n");
                    ok = 0;
                    break;
                }

                int f = -1;

                for (int j = 0; j < N; j++) {
                    if (strcmp(sl[i], t[j]) == 0) {
                        f = j;
                        break;
                    }
                }

                if (f == -1) {
                    printf("Товара %s нет в магазине!\n", sl[i]);
                    ok = 0;
                    break;
                }

                tmp[f] += q;
            }

            if (ok) {
                for (int i = 0; i < N; i++) {
                    if (tmp[i] > skl[i]) {
                        printf("Недостаточно товара %s!\n", t[i]);
                        printf("Запрошено: %d, доступно: %d.\n",
                            tmp[i], skl[i]);

                        tmp[i] = skl[i];
                    }

                    kup[i] += tmp[i];
                    skl[i] -= tmp[i];
                }

                printf("Покупки добавлены!\n");
            }
            else {
                printf("Повторите ввод.\n");
            }
        }

    } while (rab);

    printf("\n================ ЧЕК ================\n");
    printf("Код | Товар        | Кол-во | Цена | Сумма\n");

    int sum = 0;

    for (int i = 0; i < N; i++) {
        if (kup[i] > 0) {
            int s = kup[i] * cena[i];
            sum += s;

            printf("%-4d| %-13s| %-7d| %-5d| %d\n",
                kod[i], t[i], kup[i], cena[i], s);
        }
    }

    printf("--------------------------------------\n");
    printf("Общая сумма: %d руб.\n", sum);
    printf("======================================\n");

    printf("\nОстатки на складе:\n");

    for (int i = 0; i < N; i++) {
        printf("%-12s | осталось: %d\n", t[i], skl[i]);
    }

    return 0;
}
