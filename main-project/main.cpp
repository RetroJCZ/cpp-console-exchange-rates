#include <iostream>
#include <iomanip>
#include <windows.h>

using namespace std;

#include "exchange_rate.h"
#include "file_reader.h"
#include "constants.h"
#include "filter.h"
#include "sort.h"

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
        void (*sorts[])(exchange_rate * [], int, int (*)(exchange_rate*, exchange_rate*)) = { bubble_sort, merge_sort };
        int (*compares[])(exchange_rate*, exchange_rate*) = { compare_by_difference, compare_by_bank_and_address };

        int item;
        cout << "Выберите действие:\n";
        cout << "1) отделения банка \"Беларусбанк\"\n";
        cout << "2) отделения с продажей меньше 2,5\n";
        cout << "3) сортировка\n";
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
        else if (cin && item == 3)
        {
            int method;
            int criterion;
            cout << "Метод сортировки:\n1) обменом\n2) слиянием\nВаш выбор: ";
            cin >> method;
            cout << "Критерий:\n1) по убыванию разницы продажи и покупки\n2) по банку и адресу\nВаш выбор: ";
            cin >> criterion;
            cout << '\n';
            if (cin && method >= 1 && method <= 2 && criterion >= 1 && criterion <= 2)
            {
                auto sort_function = sorts[method - 1];
                auto compare_function = compares[criterion - 1];
                sort_function(rates, size, compare_function);
                for (int i = 0; i < size; i++)
                {
                    output(rates[i]);
                }
            }
            else
            {
                cout << "Неверный пункт меню\n";
            }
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