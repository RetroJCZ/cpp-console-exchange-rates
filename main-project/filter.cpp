#include "filter.h"

#include <cstring>

exchange_rate** filter(exchange_rate* array[], int size, bool (*check)(exchange_rate* element), int& result_size)
{
    exchange_rate** result = new exchange_rate * [size];
    result_size = 0;
    for (int i = 0; i < size; i++)
    {
        if (check(array[i]))
        {
            result[result_size++] = array[i];
        }
    }
    return result;
}

bool check_exchange_rate_by_bank(exchange_rate* element)
{
    return strcmp(element->bank, "Беларусбанк") == 0;
}

bool check_exchange_rate_by_sell(exchange_rate* element)
{
    return element->sell < 2.5;
}