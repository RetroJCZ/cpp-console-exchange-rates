#include <iostream>
#include <iomanip>
#include <windows.h>

using namespace std;

#include "exchange_rate.h"
#include "file_reader.h"
#include "constants.h"
#include "filter.h"

void output(exchange_rate* element)
{
    cout << "Банк............: " << element->bank << '\n';
    cout << "Адрес отделения.: " << element->address << '\n';
    cout << fixed << setprecision(2);
    cout << "Покупка.........: " << element->buy << '\n';
    cout << "Продажа.........: " << element->sell << '\n';
    cout << '\n';
}

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    cout << "Лабораторная работа №8. GIT\n";
    cout << "Вариант №4. Курсы валюты\n";
    cout << "Автор: Ясинский Никита\n";
    cout << "Группа: 01\n\n";
    exchange_rate* rates[MAX_FILE_ROWS_COUNT];
    int size;
    try
    {
        read("data.txt", rates, size);
        cout << "***** Курсы валюты *****\n\n";
        for (int i = 0; i < size; i++)
        {
            output(rates[i]);
        }

        bool (*checks[])(exchange_rate*) = { check_exchange_rate_by_bank, check_exchange_rate_by_sell };
        int item;
        cout << "Выберите способ фильтрации:\n";
        cout << "1) отделения банка \"Беларусбанк\"\n";
        cout << "2) отделения с продажей меньше 2,5\n";
        cout << "Ваш выбор: ";
        cin >> item;
        cout << '\n';
        if (cin && item >= 1 && item <= 2)
        {
            int result_size;
            exchange_rate** result = filter(rates, size, checks[item - 1], result_size);
            for (int i = 0; i < result_size; i++)
            {
                output(result[i]);
            }
            if (result_size == 0)
            {
                cout << "Записи не найдены\n";
            }
            delete[] result;
        }
        else
        {
            cout << "Неверный пункт меню\n";
        }

        for (int i = 0; i < size; i++)
        {
            delete rates[i];
        }
    }
    catch (const char* error)
    {
        cout << error << '\n';
    }
    return 0;
}