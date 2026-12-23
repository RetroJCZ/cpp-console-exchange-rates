#ifndef EXCHANGE_RATE_H
#define EXCHANGE_RATE_H

#include "constants.h"

struct exchange_rate
{
    char bank[MAX_STRING_SIZE];
    double buy;
    double sell;
    char address[MAX_STRING_SIZE];
};

#endif