#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

#define LIMIT 15
#define N 7
#define GAMES 22

void initMatrix(int m[N][N]);
void showMatrix(int m[N][N]);
void makeTranspose(int a[N][N], int t[N][N]);
int sumNegRow5(int m[N][N]);
int countColPairs(int m[N][N]);
void findMaxCoords(int m[N][N], int* row, int* col);
int footballPoints(int score[2][GAMES]);

int main(void)
{
    setlocale(LC_ALL, ".UTF-8");
    srand((unsigned int)time(NULL));

    printf("ЗАДАНИЕ 1\n");
    int matr[LIMIT][LIMIT];
    int r, c;

    printf("Введите количество строк и столбцов (от 1 до %d): ", LIMIT);
    scanf("%d %d", &r, &c);

    if (r < 1 || r > LIMIT || c < 1 || c > LIMIT)
    {
        printf("Ошибка: размеры должны быть от 1 до %d.\n", LIMIT);
        return 1;
    }

    for (int i = 0; i < r; i++)
    {
        for (int j = 0; j < c; j++)
        {
            matr[i][j] = j * 1000 + i;
        }
    }

    printf("\n      ");
    for (int j = 0; j < c; j++)
    {
        printf("%6d", j);
    }
    printf("\n");

    for (int i = 0; i < r; i++)
    {
        printf("%3d | ", i);
        for (int j = 0; j < c; j++)
        {
            printf("%6d", matr[i][j]);
        }
        printf("\n");
    }

    printf("\nЭлемент в левом нижнем углу matr[%d][0] = %d\n", r - 1, matr[r - 1][0]);

    int rowNum;
    printf("Введите индекс строки для поиска минимума (0..%d): ", r - 1);
    scanf("%d", &rowNum);
    if (rowNum >= 0 && rowNum < r)
    {
        int minEl = matr[rowNum][0];
        for (int j = 1; j < c; j++)
        {
            if (matr[rowNum][j] < minEl)
            {
                minEl = matr[rowNum][j];
            }
        }
        printf("Минимум в строке %d: %d\n", rowNum, minEl);
    }
    else
    {
        printf("Неверный индекс строки.\n");
    }

    int colNum;
    printf("Введите индекс столбца для поиска максимума (0..%d): ", c - 1);
    scanf("%d", &colNum);
    if (colNum >= 0 && colNum < c)
    {
        int maxEl = matr[0][colNum];
        for (int i = 1; i < r; i++)
        {
            if (matr[i][colNum] > maxEl)
            {
                maxEl = matr[i][colNum];
            }
        }
        printf("Максимум в столбце %d: %d\n", colNum, maxEl);
    }
    else
    {
        printf("Неверный индекс столбца.\n");
    }

    int target, isFound = 0;
    printf("Введите значение для поиска на главной диагонали: ");
    scanf("%d", &target);

    for (int i = 0; i < r && i < c; i++)
    {
        if (matr[i][i] == target)
        {
            printf("Значение найдено в ячейке [%d][%d]\n", i, i);
            isFound = 1;
        }
    }
    if (isFound == 0)
    {
        printf("На главной диагонали такого значения нет.\n");
    }

    printf("\nЗАДАНИЕ 2\n");
    int B[N][N], T[N][N];

    initMatrix(B);
    printf("Исходная матрица 7x7:\n");
    showMatrix(B);

    makeTranspose(B, T);
    printf("\nТранспонированная матрица 7x7:\n");
    showMatrix(T);

    printf("\nСумма отрицательных элементов 5-й строки: %d\n", sumNegRow5(B));
    printf("Число пар одинаковых соседей в столбцах: %d\n", countColPairs(B));

    int maxRow, maxCol;
    findMaxCoords(B, &maxRow, &maxCol);
    printf("Максимум (%d) находится в строке %d, столбце %d\n",
        B[maxRow][maxCol], maxRow, maxCol);

    printf("\nЗАДАНИЕ 3 (Вариант 21)\n");
    int score[2][GAMES];

    for (int j = 0; j < GAMES; j++)
    {
        score[0][j] = rand() % 6;
        score[1][j] = rand() % 6;
    }

    printf("Игра:      ");
    for (int j = 0; j < GAMES; j++) printf("%3d", j + 1);
    printf("\nЗабито:    ");
    for (int j = 0; j < GAMES; j++) printf("%3d", score[0][j]);
    printf("\nПропущено: ");
    for (int j = 0; j < GAMES; j++) printf("%3d", score[1][j]);
    printf("\n");

    int points = footballPoints(score);
    printf("\nОбщее количество очков команды: %d\n", points);

    return 0;
}

void initMatrix(int m[N][N])
{
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            m[i][j] = rand() % 21 - 10;
        }
    }
}

void showMatrix(int m[N][N])
{
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            printf("%4d", m[i][j]);
        }
        printf("\n");
    }
}

void makeTranspose(int a[N][N], int t[N][N])
{
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            t[j][i] = a[i][j];
        }
    }
}

int sumNegRow5(int m[N][N])
{
    int sum = 0;
    for (int j = 0; j < N; j++)
    {
        if (m[4][j] < 0)
        {
            sum += m[4][j];
        }
    }
    return sum;
}

int countColPairs(int m[N][N])
{
    int count = 0;
    for (int j = 0; j < N; j++)
    {
        for (int i = 0; i < N - 1; i++)
        {
            if (m[i][j] == m[i + 1][j])
            {
                count++;
            }
        }
    }
    return count;
}

void findMaxCoords(int m[N][N], int* row, int* col)
{
    int maxEl = m[0][0];
    *row = 0;
    *col = 0;

    for (int j = 0; j < N; j++)
    {
        for (int i = 0; i < N; i++)
        {
            if (m[i][j] > maxEl || (m[i][j] == maxEl && i > *row))
            {
                maxEl = m[i][j];
                *row = i;
                *col = j;
            }
        }
    }
}

int footballPoints(int score[2][GAMES])
{
    int total = 0;
    for (int j = 0; j < GAMES; j++)
    {
        if (score[0][j] > score[1][j])
        {
            total += 3;
        }
        else if (score[0][j] == score[1][j])
        {
            total += 1;
        }
    }
    return total;
}