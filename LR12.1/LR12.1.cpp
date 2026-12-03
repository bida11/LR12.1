// Умова (Варіант 1): Сформувати файл даних із символів, переписати в інший файл
// ті символи, що входять у слово "інформатика", та вивести вміст результуючого файлу.

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <wchar.h>
#include <stdlib.h>
#include <locale.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#endif

int isTarget(wchar_t ch);
int createFile(const char* name, const wchar_t* text);
int filterFile(const char* from, const char* to);
void printFile(const char* name);

#ifndef UNIT_TEST
int main(void)
{
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    if (!setlocale(LC_ALL, ".UTF8")) return 1;
#else
    if (!setlocale(LC_ALL, "C.UTF-8"))
        setlocale(LC_ALL, "");
#endif

    char from[100], to[100], text[500];
    wchar_t wide[500];

    printf("Source and result file names: ");
    if (scanf("%99s %99s", from, to) != 2 ||
        strcmp(from, to) == 0) return 1;

    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}

    printf("Enter text: ");
    if (!fgets(text, sizeof(text), stdin)) return 1;
    text[strcspn(text, "\n")] = 0;

    if (mbstowcs(wide, text, 500) == (size_t)-1)
        return 1;

    if (!createFile(from, wide)) return 1;

    int count = filterFile(from, to);
    if (count < 0) return 1;

    printf("Result: ");
    printFile(to);
    printf("Count: %d\n", count);

    return 0;
}
#endif

// One binary component is one wide character.
// "\u0456\u043D\u0444\u043E\u0440\u043C\u0430\u0442\u0438\u043A\u0430" == L"інформатика"
int isTarget(wchar_t ch)
{
    const wchar_t* target = L"\u0456\u043D\u0444\u043E\u0440\u043C\u0430\u0442\u0438\u043A\u0430informatika";
    return ch != 0 && wcschr(target, ch) != NULL;
}

int createFile(const char* name, const wchar_t* text)
{
    FILE* f = NULL;
    if (fopen_s(&f, name, "wb") != 0 || !f) return 0;

    while (*text)
    {
        if (fwrite(text++, sizeof(wchar_t), 1, f) != 1)
        {
            fclose(f);
            return 0;
        }
    }

    return fclose(f) == 0;
}

int filterFile(const char* from, const char* to)
{
    FILE* f = NULL;
    if (fopen_s(&f, from, "rb") != 0 || !f) return -1;

    FILE* g = NULL;
    if (fopen_s(&g, to, "wb") != 0 || !g)
    {
        fclose(f);
        return -1;
    }

    wchar_t ch;
    int count = 0;

    while (fread(&ch, sizeof(ch), 1, f) == 1)
    {
        if (isTarget(ch))
        {
            if (fwrite(&ch, sizeof(ch), 1, g) != 1)
            {
                count = -1;
                break;
            }
            count++;
        }
    }

    if (ferror(f)) count = -1;

    fclose(f);
    if (fclose(g) != 0) count = -1;

    return count;
}

void printFile(const char* name)
{
    FILE* f = NULL;
    if (fopen_s(&f, name, "rb") != 0 || !f) return;

    wchar_t ch;
    while (fread(&ch, sizeof(ch), 1, f) == 1)
        printf("%lc", ch);

    printf("\n");
    fclose(f);
}