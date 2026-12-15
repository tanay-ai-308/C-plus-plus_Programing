
#include "Money.h"

#include <limits>
#include <cstddef>

namespace Money
{
    ParseStatus ParseRupeesToPaise(
        const std::string& input,
        int64_t& amountInPaise
    )
    {
        if (input.empty())
        {
            return ParseStatus::MONEY_PARSE_EMPTY_INPUT;
        }

        size_t decimalPosition = input.find('.');

        if (decimalPosition != std::string::npos &&
            input.find('.', decimalPosition + 1) != std::string::npos)
        {
            return ParseStatus::MONEY_PARSE_INVALID_FORMAT;
        }

        std::string rupeesPart;
        std::string paisePart;

        if (decimalPosition == std::string::npos)
        {
            rupeesPart = input;
        }
        else
        {
            rupeesPart = input.substr(0, decimalPosition);
            paisePart = input.substr(decimalPosition + 1);
        }

        if (rupeesPart.empty())
        {
            return ParseStatus::MONEY_PARSE_INVALID_FORMAT;
        }

        if (decimalPosition != std::string::npos &&
            paisePart.empty())
        {
            return ParseStatus::MONEY_PARSE_INVALID_FORMAT;
        }

        if (paisePart.length() > 2)
        {
            return ParseStatus::MONEY_PARSE_TOO_MANY_DECIMAL_PLACES;
        }

        uint64_t rupees = 0;

        const uint64_t MAX_RUPEES =
            static_cast<uint64_t>(
                (std::numeric_limits<int64_t>::max)()
            ) / 100;

        for (char ch : rupeesPart)
        {
            if (ch < '0' || ch > '9')
            {
                return ParseStatus::MONEY_PARSE_INVALID_FORMAT;
            }

            uint64_t digit = ch - '0';

            if (rupees > (MAX_RUPEES - digit) / 10)
            {
                return ParseStatus::MONEY_PARSE_OVERFLOW;
            }

            rupees = rupees * 10 + digit;
        }

        uint64_t paise = 0;

        for (char ch : paisePart)
        {
            if (ch < '0' || ch > '9')
            {
                return ParseStatus::MONEY_PARSE_INVALID_FORMAT;
            }

            paise = paise * 10 + (ch - '0');
        }

        if (paisePart.length() == 1)
        {
            paise *= 10;
        }

        const uint64_t MAX_AMOUNT =
            static_cast<uint64_t>(
                (std::numeric_limits<int64_t>::max)()
            );

        if (rupees == MAX_RUPEES &&
            paise > MAX_AMOUNT % 100)
        {
            return ParseStatus::MONEY_PARSE_OVERFLOW;
        }

        uint64_t totalPaise = rupees * 100 + paise;

        amountInPaise = static_cast<int64_t>(totalPaise);

        return ParseStatus::MONEY_PARSE_SUCCESS;
    }
}
