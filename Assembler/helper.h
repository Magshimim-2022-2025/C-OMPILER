#include <algorithm> 
#include <functional> 
#include <cctype>
#include <locale>
#include <limits>

/// <summary>
/// This function removes spaces, new lines, etc... from a string.
/// </summary>
/// <param name="s">:	The string</param>
/// <returns>The new trimmed string</returns>
std::string trim(std::string& s);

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