#include "sort.h"

#include <cmath>
#include <cstring>

void bubble_sort(exchange_rate* array[], int size, int (*compare)(exchange_rate*, exchange_rate*))
{
    for (int i = 0; i < size - 1; i++)
    {
        for (int j = 0; j < size - 1 - i; j++)
        {
            if (compare(array[j], array[j + 1]) > 0)
            {
                exchange_rate* tmp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = tmp;
            }
        }
    }
}

void merge_sort(exchange_rate* array[], int size, int (*compare)(exchange_rate*, exchange_rate*))
{
    if (size < 2)
    {
        return;
    }
    int middle = size / 2;
    merge_sort(array, middle, compare);
    merge_sort(array + middle, size - middle, compare);

    exchange_rate** result = new exchange_rate * [size];
    int left = 0;
    int right = middle;
    for (int i = 0; i < size; i++)
    {
        if (right >= size || (left < middle && compare(array[left], array[right]) <= 0))
        {
            result[i] = array[left++];
        }
        else
        {
            result[i] = array[right++];
        }
    }
    for (int i = 0; i < size; i++)
    {
        array[i] = result[i];
    }
    delete[] result;
}

// по убыванию разницы между продажей и покупкой
int compare_by_difference(exchange_rate* first, exchange_rate* second)
{
    double a = first->sell - first->buy;
    double b = second->sell - second->buy;
    if (fabs(a - b) < 1e-9)
    {
        return 0;
    }
    return a > b ? -1 : 1;
}

// по возрастанию названия банка, затем адреса
int compare_by_bank_and_address(exchange_rate* first, exchange_rate* second)
{
    int result = strcmp(first->bank, second->bank);
    if (result == 0)
    {
        result = strcmp(first->address, second->address);
    }
    return result;
}