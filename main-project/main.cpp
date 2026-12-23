#include <iostream>
#include <iomanip>
#include <windows.h>

using namespace std;

#include "exchange_rate.h"
#include "file_reader.h"
#include "constants.h"

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    cout << "Лабораторная работа №8. GIT\n";
    cout << "Вариант №4. Курсы валюты\n";
    cout << "Автор: Ясинский Никита\n\n";
    exchange_rate* rates[MAX_FILE_ROWS_COUNT];
    int size;
    try
    {
        read("data.txt", rates, size);
        cout << "***** Курсы валюты *****\n\n";
        for (int i = 0; i < size; i++)
        {
            /********** вывод банка **********/
            cout << "Банк............: " << rates[i]->bank << '\n';
            /********** вывод адреса отделения **********/
            cout << "Адрес отделения.: " << rates[i]->address << '\n';
            /********** вывод курсов **********/
            cout << fixed << setprecision(2);
            cout << "Покупка.........: " << rates[i]->buy << '\n';
            cout << "Продажа.........: " << rates[i]->sell << '\n';
            cout << '\n';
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
    cout << "Laboratory work #8. GIT\n";
    cout << "Variant #4. Exchange rates\n";
    cout << "Author: Yasinski Nikita\n";
    cout << "Group: 01\n";
    return 0;
}