#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <Windows.h>

#define N 4

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    char t[N][30] = { "êàðòîôåëü", "ÿáëîêè", "ñûð", "ñîê" };
    int kod[N] = { 241, 356, 478, 592 };
    int cena[N] = { 35, 90, 250, 110 };
    int skl[N] = { 20, 12, 5, 8 };
    int kup[N] = { 0 };

    char str[512];
    char sl[100][30];

    int k;
    int rab = 1;

    printf("Òîâàðû â ìàãàçèíå:\n");

    for (int i = 0; i < N; i++) {
        printf("%d | %-12s | öåíà: %d | ñêëàä: %d\n",
            kod[i], t[i], cena[i], skl[i]);
    }

    do {
        k = 0;

        printf("\nÂâåäèòå ïîêóïêè (Ïðèìåð: ÿáëîêè 3 ñûð 2).\n");
        printf("Äëÿ çàâåðøåíèÿ ââåäèòå 0.\n");
        printf("Ââîä: ");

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
                    printf("Ñëèøêîì äëèííîå ñëîâî!\n");
                    k = 0;
                    break;
                }

                p = strtok(NULL, " ,\n\r");
            }

            int tmp[N] = { 0 };
            int ok = 1;

            if (k == 0 || k % 2 != 0) {
                printf("Îøèáêà! Ââåäèòå íàçâàíèå è êîëè÷åñòâî òîâàðà.\n");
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
                    printf("Îøèáêà! Íåâåðíîå êîëè÷åñòâî äëÿ %s.\n", sl[i]);
                    ok = 0;
                    break;
                }

                q = atoi(sl[i + 1]);

                if (q <= 0) {
                    printf("Êîëè÷åñòâî äîëæíî áûòü áîëüøå íóëÿ!\n");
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
                    printf("Òîâàðà %s íåò â ìàãàçèíå!\n", sl[i]);
                    ok = 0;
                    break;
                }

                tmp[f] += q;
            }

            if (ok) {
                for (int i = 0; i < N; i++) {
                    if (tmp[i] > skl[i]) {
                        printf("Íåäîñòàòî÷íî òîâàðà %s!\n", t[i]);
                        printf("Çàïðîøåíî: %d, äîñòóïíî: %d.\n",
                            tmp[i], skl[i]);

                        tmp[i] = skl[i];
                    }

                    kup[i] += tmp[i];
                    skl[i] -= tmp[i];
                }

                printf("Ïîêóïêè äîáàâëåíû!\n");
            }
            else {
                printf("Ïîâòîðèòå ââîä.\n");
            }
        }

    } while (rab);

    printf("\n================ ×ÅÊ ================\n");
    printf("Êîä | Òîâàð        | Êîë-âî | Öåíà | Ñóììà\n");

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
    printf("Îáùàÿ ñóììà: %d ðóá.\n", sum);
    printf("======================================\n");

    printf("\nÎñòàòêè íà ñêëàäå:\n");

    for (int i = 0; i < N; i++) {
        printf("%-12s | îñòàëîñü: %d\n", t[i], skl[i]);
    }

    return 0;
}
