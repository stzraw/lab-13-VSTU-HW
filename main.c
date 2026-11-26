#include <stdio.h>
#include <locale.h>
#include <string.h>
#include <ctype.h>

#define MAXSTR 150

int vverh(char *s);
int dopolni(char *s, int targetlen);
int obmen2(char *s);
int bukvmezhdu(char *s);

int main()
{
    int choice;
    char name[50];
    char greeting[MAXSTR];
    char str[MAXSTR];

    setlocale(LC_ALL, ".UTF8");


    do
    {
        printf("\n===== ЛАБОРАТОРНАЯ РАБОТА (СТРОКИ) =====\n");
        printf("1 - Задание 1 (Приветствие, верхний регистр, длина 40)\n");
        printf("2 - Задание 2, п.3 (Обмен первых двух букв имени)\n");
        printf("3 - Задание 3 / ДЗ (Буквы после первого и до последнего слова)\n");
        printf("0 - Выход\n");
        printf("Выберите пункт: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("\nПожалуйста, введите ваше имя: ");
                scanf("%49s", name);

                strcpy(greeting, "Привет, ");
                strcat(greeting, name);
                printf("1.1: %s\n", greeting);

                vverh(name);
                strcpy(greeting, "Привет, ");
                strcat(greeting, name);
                printf("1.2: %s\n", greeting);

                dopolni(greeting, 40);
                printf("1.3: %s\n", greeting);
                break;

            case 2:
                printf("\nПожалуйста, введите ваше имя: ");
                scanf("%49s", name);

                obmen2(name);
                strcpy(greeting, "Привет, ");
                strcat(greeting, name);
                strcat(greeting, "!");
                printf("Результат: %s\n", greeting);
                break;

            case 3:
                while (getchar() != '\n')
                {
                }
                printf("\nВведите строку (слова через пробел): ");
                fgets(str, MAXSTR, stdin);
                printf("Букв после первого и до последнего слова: %d\n", bukvmezhdu(str));
                break;

            case 0:
                printf("Завершение работы.\n");
                break;

            default:
                printf("Ошибка: неверный пункт меню.\n");
                break;
        }
    } while (choice != 0);
    return 0;
}

int vverh(char *s)
{
    unsigned char c1, c2;

    while (*s != '\0')
    {
        c1 = (unsigned char)*s;
        if (c1 < 128)
        {
            *s = (char)toupper(c1);
            s++;
        }
        else if ((c1 == 0xD0 || c1 == 0xD1) && *(s + 1) != '\0')
        {
            c2 = (unsigned char)*(s + 1);
            if (c1 == 0xD0 && c2 >= 0xB0 && c2 <= 0xBF)
            {
                *(s + 1) = (char)(c2 - 0x20);
            }
            else if (c1 == 0xD1 && c2 >= 0x80 && c2 <= 0x8F)
            {
                *s = (char)0xD0;
                *(s + 1) = (char)(c2 + 0x20);
            }
            else if (c1 == 0xD1 && c2 == 0x91)
            {
                *s = (char)0xD0;
                *(s + 1) = (char)0x81;
            }
            s += 2;
        }
        else
        {
            s++;
        }
    }
    return 0;
}

int dopolni(char *s, int targetlen)
{
    char *p;
    int vislen;

    p = s;
    vislen = 0;
    while (*p != '\0')
    {
        if (((unsigned char)*p & 0xC0) != 0x80)
        {
            vislen++;
        }
        p++;
    }
    while (vislen < targetlen && p - s < MAXSTR - 1)
    {
        *p++ = '!';
        vislen++;
    }
    *p = '\0';
    return 0;
}

int obmen2(char *s)
{
    int l1, l2, i;
    char tmp[2];

    if (*s == '\0')
    {
        return 0;
    }
    l1 = ((unsigned char)s[0] >= 0xC0) ? 2 : 1;
    if (s[l1] == '\0')
    {
        return 0;
    }
    l2 = ((unsigned char)s[l1] >= 0xC0) ? 2 : 1;
    for (i = 0; i < l1; i++)
    {
        tmp[i] = s[i];
    }
    for (i = 0; i < l2; i++)
    {
        s[i] = s[l1 + i];
    }
    for (i = 0; i < l1; i++)
    {
        s[l2 + i] = tmp[i];
    }
    return 0;
}

int bukvmezhdu(char *s)
{
    char *end;
    unsigned char c;
    int cnt;

    while (*s == ' ' || *s == '\t' || *s == '\n')
    {
        s++;
    }
    while (*s != '\0' && *s != ' ' && *s != '\t' && *s != '\n')
    {
        s++;
    }

    end = s + strlen(s);
    while (end > s && (*(end - 1) == ' ' || *(end - 1) == '\t' || *(end - 1) == '\n'))
    {
        end--;
    }
    while (end > s && *(end - 1) != ' ' && *(end - 1) != '\t' && *(end - 1) != '\n')
    {
        end--;
    }

    cnt = 0;
    while (s < end)
    {
        c = (unsigned char)*s;
        if (isalpha(c))
        {
            cnt++;
            s++;
        }
        else if ((c == 0xD0 || c == 0xD1) && s + 1 < end)
        {
            cnt++;
            s += 2;
        }
        else
        {
            s++;
        }
    }
    return cnt;
}