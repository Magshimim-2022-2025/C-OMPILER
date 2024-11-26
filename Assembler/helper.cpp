#include "helper.h"

std::string trim(std::string& s) {
    s.erase(s.begin(), std::find_if(s.begin(), s.end(), [](unsigned char ch) {
        return !std::isspace(ch);
    }));
    s.erase(std::find_if(s.rbegin(), s.rend(), [](unsigned char ch) {
        return !std::isspace(ch);
    }).base(), s.end());
    return s;
}

std::string toUpper(std::string input)
{
    std::string output;

    for (char ch : input)
    {
        output += toupper(ch);
    }
    return output;
}

bool can1Byte(int num)
{
    return num >= std::numeric_limits<int8_t>::min() && num <= std::numeric_limits<int8_t>::max();
}

bool can2Bytes(int num)
{
    return num >= std::numeric_limits<int16_t>::min() && num <= std::numeric_limits<int16_t>::max();
}

bool can4Bytes(int num)
{
    return num >= std::numeric_limits<int32_t>::min() && num <= std::numeric_limits<int32_t>::max();
}

bool can8Bytes(long long num)
{
    return num >= std::numeric_limits<int64_t>::min() && num <= std::numeric_limits<int64_t>::max();
}