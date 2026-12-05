# Домашние задания к работе 14 (Вариант 2) #
## Условие задачи ##

<img width="1000" height="750" alt="image" src="img/Homework.png" />

Создать программу, для работы с массивом и выполнением операций в виде каждой отдельной функции 
## 1. Алгоритм и блок-схема ##

### Алгоритм ###
Алгоритм программы заключается в вводе значений массива, выводе новых значений массива по индивидуальному заданию и выполнения функций.
1. **Начало**

2. перед началом работы вводим следующие директивы для последующей работы с кодом, а также максимальную ёмкость элементов массива:
```c
#include <stdio.h> //для операций ввода-вывода
```
```c
#include <locale.h> //для настройки локали, в частности, функции setlocale
```
```c
#include <string.h> //для работы с C‑строками (массивами символов, заканчивающимися \0) и некоторыми функциями для работы с памятью.
```
```c
#include <ctype.h> //для работы с символами
```
```c
#define N 100
```

3. Объявляем Функции за телом программы:

```c
double* full_elements(double* ptr_array, int n); //ввод элементов с клавиатуры
int put_elements(double* ptr_array, int n); //вывод массива на экран
double* calc_elements(double* ptr_array, int n); //обработка: +1 к каждому элементу
double sum_elements(double* ptr_array, int begin, int end); //сумма элементов от индекса begin до end
int find_element(double* ptr_array, int n, double element); //поиск первого элемента по значению
int find_max_in_range(const double* arr, int size, int K, int M, double* max_value); //максимум на отрезке [K, M] через указатель-результат
```

4. Объявляем массив фиксированной ёмкости и переменную:

```c
double array[N];
int size;
```

5. Просим пользователя ввести размер массива и проверяем чтобы число не оказалось больше:

```c
printf_s("Введите размер массива (не более %d): ", N);

if (scanf_s("%d", &size) != 1 || size <= 0 || size > N) 
{
    printf_s("Ошибка: некорректный размер массива!\n");
    return 1;
}
```
**Размер считывается с проверкой: число должно быть в диапазоне от 1 до N. Иначе — ошибка и return 1**

6. Создаём обработку вывода текущего массива и обработанного по индивидуальному заданию массива:

```c
full_elements(array, size);

printf_s("\nИсходный массив:\n");
put_elements(array, size);

calc_elements(array, size);

printf_s("\nМассив после обработки:\n");
put_elements(array, size);
```

7. В теле программы отдельно отсылаемся на нужные нам функции и создаём для каждой из них обработчик:

```c
double sum_elements(double* ptr_array, int begin, int end)
{
    double sum = 0.0;

    for (int i = begin; i <= end; i++) 
    {
        sum += *(ptr_array + i);
    }

    return sum;
}
```
**`sum_elements` наращивает сумму по всем индексам от `begin` до `end` включительно** <br>

```c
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
```
**Считывается `target`. `find_element` линейно перебирает массив и возвращает индекс первого совпадения или -1, если элемента нет. По -1 печатается результат** <br>

```c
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
```
**`full_elements(array, size)` в цикле читает каждый элемент через `scanf_s("%lf", ptr_array + i)` — адрес i-го элемента вычисляется арифметикой указателей.** <br>
**`put_elements` печатает массив в одну строку с точностью до 2 знаков.** <br>

```c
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
```
**`put_elements` печатает массив в одну строку с точностью до 2 знаков** <br>

```c
double* calc_elements(double* ptr_array, int n)
{
    for (int i = 0; i < n; i++) 
    {
        *(ptr_array + i) += 1.0;
    }

    return ptr_array;
}
```
**`calc_elements(array, size)` проходит по всем элементам и прибавляет 1.0 к каждому `(*(ptr_array + i) += 1.0)`, затем массив выводится повторно — до и после обработки видно на экране** <br>

```c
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
```
**`size <= 0, K < 0, M >= size, K > M`), при провале — возврат 0; затем поиск максимума с записью по указателю** <br>

8. Объявляем переменные массива начального индекса и конечного для сложения диапазона индексов:

```c
int begin_idx;
int end_idx;
```

9. Просим пользователя ввести начальный и конечный индекс, и отсылаясь на нужные функции выводим значения:

```c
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
```
**1. Запрашиваются `begin_idx` и `end_idx`. Проверка успешности ввода (== 2) и диапазона: `begin_idx >= 0, end_idx < size, begin_idx <= end_idx`**
**2. Если диапазон корректен**:
* `sum_elements` наращивает сумму по всем индексам от `begin` до `end` включительно
* `find_max_in_range` ищет максимум на том же отрезке: стартовое значение — `arr[K]`, затем цикл от `K + 1 до M`. Результат возвращается не через `return` числа, а через указатель `*max_value` а сама функция возвращает флаг успеха (1/0). <br>
**Ошибочный диапазон или ввод — только сообщение, без аварийного завершения** <br>

10. Просим пользователя ввести любое значение числа, система переберёт весь массив, и если найдёт совпадение выведет результат в виде индекса:

```c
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
```
**Считывается `target`. `find_element` линейно перебирает массив и возвращает индекс первого совпадения или -1, если элемента нет. По -1 печатается результат** <br>

11. **Конец**

---

## Блок-схема ##

<img width="1200" height="3500" alt="image" src="img/SchemaHW.png" />

[Блок-схема алгоритма программы, созданной в draw.io](https://viewer.diagrams.net/?tags=%7B%7D&lightbox=1&viewer-ui=classic&highlight=0000ff&edit=_blank&layers=1&nav=1&dark=auto#R7V1tb6M6Fv4t8yHSnQ+DsDHG/pi+zMxKe69GuivdvftlxATaoiFJl9Bpu79+jcFgDGlIG4JxXc1EYF5MwvOcc3zO8fHCu1w/3SRpvPCuF+5yAd3in3cZJeFtFq7ZziZcs4NXCwgXV+5iCRZXYEEg/3SLlovy84p/Et6Oy/ZPoLgIuklUXv/8nP/6/V9PQXTzOfzyxyP8C99+Lc6Qexb9r5++ZOH93e/bKE5ZS/RU3sIHBJU3jZ7LFs8HuGy5zURHbtPwZ/K/6umBaH1IonhXtZVN+Xab5sl9u3G13WziVd5qC7Ns+9g+7WabRq2G+/A27jT8uQrTbutfSZTfla0EBk371zi5vRM9A0zLIz/C1c/bbPuwqfpLi5M+RWH287cF9D7zvwW8rLc/lpetQ9FH9QPs7sJo+yg1dX9/8Ray7Tbfe7h5VZdxmkrvuepnAT8ff23962TxJn/77VL8Jf+W/1yiX1+zy+g/X2+ubuGnnj6qpl3+LF7TLs+2P+s3xH6ki7t8nbJNwDbZT3hfnLd+ui1Q6tyk28fVXZjlzi5nn9+Lcx7vkjz+8z5cFSc+stNY232cJes4jzPWxB6UQS7+1jRdMB6ml9t0Wxw+/HbZY/Bn7L/C5X/lFeV2ccXNdpMfe35FIYjYfvkz/QrTB0kmUM59yuXAMmi26QX/vK4uirM8fpJ+7pdfpiQI4i37gbJntn8nEYNUuHhsSARR1VZ1E7gVqSpZAcV+WHH4tr71UISxcyqQnQiLw8BY4Y2dFaZpnG65bG5DsoNXGWytC2XI9aGUy5g4qm4cZqsKAaC4667cdh3o6Y5Y0IvY+yzZ5DffdwuIU/aDX0TJL7Z5W2yyu+L/PhQir0QuR/dF+enzTyRpOdHO3raqDDkJLi7FhfwodKXG8hIgPst71n0VJ/8maVVfXFyees0/L6TH4idAP2I/wFJ8L4ZU6av1fFvpyxa/ofvHR+k89eoxGIy7DPZwm8EYtRnsCS2uD4M9q05OrE6WldpoVAtH+RJPp0gAaisSKt66RjiEZd9x1LE/u8DcPmSreIBakhAcb6JlYf6yvc12E7cR3KgMtxAy8U34kOb/DH/E6UVttQqglAbyRVoc/RZGUbK55ddBF70KhOzLZc//5jrJF7t/V8/Fd66equcq957lPYkvZeNTkkv3Ynt/S0eaOxU74kbVICLMbuP8sNkpo/3t4PUroGZxGubJr/ablxAtzuvD65BHaB7k25bpz4YalNAWNZCn2Fgl1qqrhpHjQJfA9dp9ekTps3wXr+izomX9Y5+dxN4RJDaZmyPS0Ewe1g4EwQnqjc1DAkm7y4AaQkPxRV5mXXuc1GegdVko6xvwKkoda9W9ZQCF+2y0LM4fsg1rc8exx4TtJbEGQLdtjwWKPUYCbz+vhuDu9Bgi4IT2mGdlfq/ML3ZUE26gHhAcN0wPUNXnRaEilU+vCLp9AmV4NFtNQOAgTXC3Xf942PWM6v+x2SVRPF9hv1uFm8POMuhHqjeJ7YfrQgeWn4Xb8CNr/sBv64JFcFn8G+qr4l5H6ablVfxW/HW+7W7Vee4f5/R+1TrtCAd2x6jTQM3ZEYukdQxTJuqgwveIo4r2McYVSq9AQf18tUkwhBtMzORtQvSNLdrQrkgk64uqKWSo37DdFeuRu4ULQZaswnRZHVgnUVR0rdDuWFXSJUDhuUVVOHAUEdonQdsC9CCUNBCgxCwBaqQgxMBzfNCCEvI9x4Vjy0LVAmC9miILqcW99rhX5ScmjAeYNn/ntgUwhobgXyhFi3+t8Y/ZMKDNADQ25gET846vdusbgnsg/MYndK6HP3bb9CGPl02u0qKVudRAWk7B2OOTV50i+rltOlyrffJgNH/FELc8VoQ1hPt5OQSxY6CPDEGfSUMwOYUGjoMN2MWG4snCCjSQp91ADJBB0LC5mJPkYl7zXEki5UqWyZDLKmPS4wCQcyabo9ciQbNO06yP1nmcV3y7TKqkw3MoT535+aH52jNIx/TVZB8dWGzYuNI6pF8aDkI4hUOampJvBkwbhVq2tLyW7TSZwCVOMLrLUu3VHJcloMfk9MyALYai3nMQVYB/BkcldgTQJbphc7APLfa1x75qqQSQnttfjx0adGhgTAQfiAwc6708nffy5iFNv8dpvGa/aK8vIMyy8LnMKysTyc47Mn6F6zPwXqD4ELiPAV1kJfgcJLjjKnYEBQ7yJgy6BoHybWcsvv0hkLc+3kl8vETyjfrSVHfU56Ed5lTl8+Hn41ANhJWtk9rAVm3MQG1gVW2QwDu32sDtB/AVMM9YbQxK3LVW/zG0u3/IDTP6SYD203sq6X36qazvHrmrMF0ZBl3qYd2gW08wtobHvAwP6vnTGh4UKHJ4toZHkdBnOTBHDtBgYg4E2BgOwCGQtz6bSXw2hxwwsPTTfJYS8UCrfmF1wrXI6VMS6oB0IZRy+oj+rh2FkJToZ2EZNnnbXO3SnnsI3IA6aPSJKAT6DiVKz74C4xnrFTQE7HZo/N6cOlhBvCgQqpPg9q3gnqXgBghMJLhrnBsguLEdEGg7IBheNL2eq1OOHgLJ6i8n1lzuj/sSsbGURg/1zJ/6bnuubU5GnelAoLpk6BSg31oDlKoeVXPraw5uUZrdVctkVaWoPrH/QMtBTDuXG0CsoZ/YBudObsdxpdDB+o/4Ntl8T4rVeLQ32wCC+iHV1vqZp9kGXW8qs40oMJ6x2WZD0WeS00xgzERK104YjaS0WGPGSum5SWnsTySlodrtfKU0sBHnOaC/M0sAeCg4C/oDpVtoTKAZDAo022LfEf9hD9b8bkaLcHhtbuUelSXzkb/HK/6YRTqA3mW6CyrqZ9UYFuttKj0spDoPUtmHFys9HFweohYGhmkO7EG1tiBA6rqoI6gNlziu4ktEqodmxprDTq2cA/QViwkR5HijZ+Z1u3VxXUzaAOgPmlFprtEkWTmusqIIt1Zcub387O7uc+BIl1YWj4gYDbvlQXOr9+ml1VXqB9HL4qrr+DdU9vdLjSFsGoMZhk2cfJvFZZgyQQFylPUPgY8UEJ5emXSA3+lzxpokMIsvpuK+DUAMgUPI2LjvdOsj5JiD/EGVh21k7BiyRduHH2lhKeXbPEy/7x7W/JUURg3brpNU5YzUtsPKrX1PY1k6PSvPAyUBx6MdusH9zB4C+THgOyiwa/PxpsjHW5b5bJ5ULUVM2YFl3t1VazpOq3x1nUEHpSw7KC4EfGNIQp3ornIdyxOCROtrC25DqW9X5Nj5DkxvFv7lRvFQHz8okuRAuVNLk3Nn6/UICzVbD6rCIoDaVdmv1wqwVp7eVl4nus7AdIb4Igq8TnQ9UNdZm6+lB210fZ7oJxBNhH7imlI8FQrb9b36im8SZkqsw6fvzLzIwg2j4uEpcn1Dk4F2TMtwUTzExVPwJ/uom2/X8xUrhkL9fLvQlgEeb8ReY1OrkTfREYbHxJ25thoinudgeMRPSS6t88H2ymCEy+9X7DfRiGLnWdqRuWJ0gEI1YijEExkx1DXGWQvt3OuZoB+2MAhdfDb0U6Vnc4J00M691tbX2xRjUpyvRLh1JU8wbM/AhnUZptLdqyyVGEiTrfnsbb9KBC6HFmzLvzqD91UatWjvfWXyRr8sYGhYjN3mpEiqJ/APJYecXt0Vi1ME8EC3M1Z3dsb2DHBPFQB2guRj4L4DeoMSUqCN6Otr5b1uKey6Ik9t2b12yWu5pE9tbn7uLIItavLA4UkCVYLBh+kKew6w8zA4JG00sPPE8mNWb2mst6iy+s85JmIBFwJ1edRuv/PVXJ4NsOsPfAZCRYZ25m+MhHzVL83nYhmDfWitNjOsttpPhyWr6VqcADsGHZCyNMlrTDnYzgnFkoF2IcxEvioflIs1Esl2K+/mOlrbbgR15I5+9Qw9w2bqG6nCeJgHuc1fe049BOw4Js1hJYfrPHEnoNahmLFuszPs9SeFr+bM0PHNOkyB49GGaGrKg/oEM6aATTzQnwKYug719sGxyDJzxq84QTskQI5BquDN8+pXabjbJauxqHDsMMNSp5bkSr1xzheExyYMt52wZMz1PIVwLBnAH8NyAIwkQ0ChWuGRjyn80cnQ07NJM7A8G9HXH/2FQEYvjq5Hz+MsaOCrekDtdsY0oJYG2tOgDFmo2Kc+M1bGhn83ROOrS7/MF/xixpkFv8bgLyqVdiwghn21dOIYFRuh0q05ch/Z+PgcoA8cvwP9s8j87gi8h3Izhj+08Nce/sRDHcnPZPAZJD/xOug3x+gZNGXdZofov2pmICWFyOkYvtROpEuOKvLlviZ9pMwO+SweUBT3UnNE2rkuOieKYHXoDwOyX9oNkQJjMBoNYbQtQvG6spHVChETLpYWqBgE+k0oRDYoPRODSolEM4F2FoOqUwuCfU9jQtHozaFoi/5J0O8FdCL0ez4xBv3DFt42tpxbtV5ae3G09ObAsmjl+26taAbGsTEGrV0GUIcZ+hkZNmY7TzHrQ3ciMYuoAuMZi1kbqtUf/VR1GKDxVxYDgPiOf6Db+eJevCvr3jjxevFuwr4NX/GLWx+8Km21HkZ/9VlhskxYjjNQ+eVDsJ/KQ1A+BmJtcFV/Sd1np2AIJ7JTsKt0O2N5DQfJa2OHg0KqfijF6iedRnU61ijxDZvnamvRySksga+ujwgxUUA4QtZuB/hqnzOWr4ZNgbV8eWn8eAayUArV2o1G8cWGJvXHPdMTbQAGvuuQ0ctgdbrFBJhTCMi3YUn9kV9IX3U0GPjAcUfP8+3r2Sz8DwpM2lTHSRYkHZaKWLzxspA8bBeqL6uVqlVErz4clbZIy6u8dl2tQyVKRX37qKe4vcgX49vcE6BhViNS55IFqtNLB7fAoMWwLXnnQd5jcolFueJhjBenQbFRr35RF8STV7+ocqidft5qSFYCvBmQ1cam9bc0C1+cGvEg/jkiHjhAHUuTmFNJRTDWol9j9FPqTYT+vnGWSei30W790V9IYOSr6B+9GmlBOv9QtzOGPjwC+ofWXRUJt3PgyJ5lVxcvLblqJK/6skgI49o0WSQmUevNWQG2uqOOhAGAoDqwU+MWew4iZ2GM2/yptO15iBnzx7AsAVPJoBpHuJHq42aMt/tFXnca6IzBb0P+MwA/Q11ncW4K4Tmq2vGu2xTA5lSIx7YytrmMAUGXMeOXxu5URKIQGkOXQWkCefyUt/nQFyFsI7XSInIssGoKGYg3BdFYjzzcWESWklWYLqsD6ySKiq4V1r155g8Pe/MAGq1geuqYFnQ7jBBNwhml2P/AUzO9NAhp4UHxZ5NQcdWkRCzh2bChTFnoLIapJTYGrYtsEjYmlhiIqkvaQ187VATue0OFFhIj8OeAjUEWuEnYmFpiqFXTXKQhKuB7Q4UWEqO7Ph3WEBuD6rRabJwYG90CHkC/ip9Ctr0fbEysTTruj05dIR1Q4VtUnNePoegRiDHQDxX4vaFCTz2CRbLQmNjg52TbIq+9c4bws7JXeff7Norbd+FHoyQs50/wA9UF7P3GZcv/AQ==)

---

## 2. Код программы ##

Ниже приведён код для Задания, сделанный на языке С(си).

```c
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
```

---

## 3. Результаты работы программы ##

<img width="500" height="250" alt="image" src="img/ConsoleHW.png" />

---

## 4. Информация о разработчике ##
**Четверня Данил, БТИИ-262**
