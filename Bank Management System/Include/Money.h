
#ifndef BANK_MONEY_H
#define BANK_MONEY_H

#include <cstdint>
#include <string>

namespace Money
{
    enum class ParseStatus
    {
        MONEY_PARSE_SUCCESS,
        MONEY_PARSE_EMPTY_INPUT,
        MONEY_PARSE_INVALID_FORMAT,
        MONEY_PARSE_TOO_MANY_DECIMAL_PLACES,
        MONEY_PARSE_OVERFLOW
    };

    ParseStatus ParseRupeesToPaise(
        const std::string& input,
        int64_t& amountInPaise
    );
}

#endif
