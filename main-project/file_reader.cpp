#include "file_reader.h"
#include "constants.h"

#include <fstream>

void read(const char* file_name, exchange_rate* array[], int& size)
{
    std::ifstream file(file_name);
    if (file.is_open())
    {
        size = 0;
        char bank[MAX_STRING_SIZE];
        while (size < MAX_FILE_ROWS_COUNT && file >> bank)
        {
            exchange_rate* item = new exchange_rate;
            strcpy_s(item->bank, bank);
            file >> item->buy;
            file >> item->sell;
            file.get(); // чтение лишнего символа пробела
            file.getline(item->address, MAX_STRING_SIZE);
            array[size++] = item;
        }
        file.close();
    }
    else
    {
        throw "Ошибка открытия файла";
    }
}