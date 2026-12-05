#include <stdio.h>
#include <string.h>
#include <locale.h>
#include <ctype.h>
#include <windows.h>
#define N 100


int main()
{
    setlocale(LC_ALL, ".UTF-8");
    MassiveHomeWork();
    return 0;
}

double* full_elements(double* ptr_array, int n);
int put_elements(double* ptr_array, int n);
double* calc_elements(double* ptr_array, int n);
double sum_elements(double* ptr_array, int begin, int end);
int find_element(double* ptr_array, int n, double element);
int find_max_in_range(const double* arr, int size, int K, int M, double* max_value);

int MassiveHomeWork()
{
    double array[N];
    int size;

    puts("Домашнее задание\n");
    printf_s("Введите размер массива (не более %d): ", N);

    if (scanf_s("%d", &size) != 1 || size <= 0 || size > N) 
    {
        printf_s("Ошибка: некорректный размер массива!\n");
        return 1;
    }

    full_elements(array, size);

    printf_s("\nИсходный массив:\n");
    put_elements(array, size);

    calc_elements(array, size);

    printf_s("\nМассив после обработки:\n");
    put_elements(array, size);

    int begin_idx;
    int end_idx;

    printf_s("\nВведите начальный и конечный индексы (от 0 до %d): ", size - 1);

    if (scanf_s("%d %d", &begin_idx, &end_idx) == 2) 
    {
        if (begin_idx >= 0 && end_idx < size && begin_idx <= end_idx) 
        {
            double total_sum = sum_elements(array, begin_idx, end_idx);
            printf_s("Сумма элементов с индекса %d по %d равна: %.2lf\n", begin_idx, end_idx, total_sum);

            double max_value;
            if (find_max_in_range(array, size, begin_idx, end_idx, &max_value)) 
            {
                printf_s("Максимум на отрезке [%d, %d]: %.2lf\n", begin_idx, end_idx, max_value);
            }
        }
        else 
        {
            printf_s("Ошибка: неверный диапазон индексов!\n");
        }
    }
    else 
    {
        printf_s("Ошибка: нужно ввести два целых числа.\n");
    }

    double target;
    printf_s("\nВведите значение элемента для поиска: ");

    if (scanf_s("%lf", &target) == 1) 
    {
        int index = find_element(array, size, target);

        if (index != -1) 
        {
            printf_s("Элемент %.2lf найден! Его индекс: %d\n", target, index);
        }
        else 
        {
            printf_s("Элемент %.2lf не найден в массиве.\n", target);
        }
    }

    return 0;
}

double sum_elements(double* ptr_array, int begin, int end)
{
    double sum = 0.0;

    for (int i = begin; i <= end; i++) 
    {
        sum += *(ptr_array + i);
    }

    return sum;
}

int find_element(double* ptr_array, int n, double element)
{
    for (int i = 0; i < n; i++) 
    {
        if (*(ptr_array + i) == element) 
        {
            return i;
        }
    }

    return -1;
}

double* full_elements(double* ptr_array, int n)
{
    printf_s("Введите %d элементов массива (типа double):\n", n);

    for (int i = 0; i < n; i++) 
    {
        printf_s("Элемент [%d] = ", i);
        scanf_s("%lf", ptr_array + i);
    }

    return ptr_array;
}

int put_elements(double* ptr_array, int n)
{
    printf_s("Содержимое массива: ");

    for (int i = 0; i < n; i++) 
    {
        printf_s("%.2lf ", *(ptr_array + i));
    }

    printf_s("\n");
    return 0;
}

double* calc_elements(double* ptr_array, int n)
{
    for (int i = 0; i < n; i++) 
    {
        *(ptr_array + i) += 1.0;
    }

    return ptr_array;
}

int find_max_in_range(const double* arr, int size, int K, int M, double* max_value)
{
    if (arr == NULL || max_value == NULL ||
        size <= 0 || K < 0 || M >= size || K > M) 
    {
        return 0;
    }

    *max_value = arr[K];

    for (int i = K + 1; i <= M; i++) 
    {
        if (arr[i] > *max_value) 
        {
            *max_value = arr[i];
        }
    }

    return 1;
}