#ifndef FILTER_H
#define FILTER_H

#include "exchange_rate.h"

exchange_rate** filter(exchange_rate* array[], int size, bool (*check)(exchange_rate* element), int& result_size);

bool check_exchange_rate_by_bank(exchange_rate* element);

bool check_exchange_rate_by_sell(exchange_rate* element);

#endif