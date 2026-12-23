#ifndef SORT_H
#define SORT_H

#include "exchange_rate.h"

void bubble_sort(exchange_rate* array[], int size, int (*compare)(exchange_rate*, exchange_rate*));

void merge_sort(exchange_rate* array[], int size, int (*compare)(exchange_rate*, exchange_rate*));

int compare_by_difference(exchange_rate* first, exchange_rate* second);

int compare_by_bank_and_address(exchange_rate* first, exchange_rate* second);

#endif