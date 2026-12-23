#include <iostream>
#include <windows.h>

using namespace std;

#include "exchange_rate.h"
#include "file_reader.h"
#include "constants.h"

int main()
{
    //setlocale(LC_ALL, "Russian");
    SetConsoleOutputCP(CP_UTF8);
    cout << "Лабораторная работа №8. GIT\n";
    cout << "Вариант №4. Курсы валюты\n";
    cout << "Автор: Ясинский Никита\n\n";
    exchange_rate* rates[MAX_FILE_ROWS_COUNT];
    int size;
    try
    {
        read("data.txt", rates, size);
        for (int i = 0; i < size; i++)
        {
            cout << rates[i]->bank << '\n';
            cout << rates[i]->buy << '\n';
            cout << rates[i]->sell << '\n';
            cout << rates[i]->address << '\n';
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
    return 0;
}