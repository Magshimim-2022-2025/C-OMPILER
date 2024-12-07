#include "helper.h"

void Helper::debugPrint(std::string title, std::string message)
{
    if (Globals::DEBUG)
        std::cout << "\033[33m" << title << "\033[0m:\t" << message << std::endl;
}

std::string Helper::trim(std::string& s) {
    s.erase(s.begin(), std::find_if(s.begin(), s.end(), [](unsigned char ch) {
        return !std::isspace(ch);
        }));
    s.erase(std::find_if(s.rbegin(), s.rend(), [](unsigned char ch) {
        return !std::isspace(ch);
        }).base(), s.end());
    return s;
}

std::string Helper::toUpper(std::string input)
{
    Helper::toUpperRef(input);
    return input;
}

std::string Helper::toLower(std::string input)
{
    Helper::toLowerRef(input);
    return input;
}

void Helper::toUpperRef(std::string& input)
{
    std::transform(input.begin(), input.end(), input.begin(), [](unsigned char c) { return std::toupper(c); });
}

void Helper::toLowerRef(std::string& input)
{
    std::transform(input.begin(), input.end(), input.begin(), [](unsigned char c) { return std::tolower(c); });
}

bool Helper::can1Byte(int num)
{
    return num >= std::numeric_limits<int8_t>::min() && num <= std::numeric_limits<int8_t>::max();
}

bool Helper::can2Bytes(int num)
{
    return num >= std::numeric_limits<int16_t>::min() && num <= std::numeric_limits<int16_t>::max();
}

bool Helper::can4Bytes(int num)
{
    return num >= std::numeric_limits<int32_t>::min() && num <= std::numeric_limits<int32_t>::max();
}

bool Helper::can8Bytes(long long num)
{
    return num >= std::numeric_limits<int64_t>::min() && num <= std::numeric_limits<int64_t>::max();
}

bool Helper::isNumber(std::string str)
{
    if (str.starts_with('-'))
        str = str.substr(1);

    for (char c : str)
        if (!std::isdigit(c))
            return false;

    return !str.empty();
}

bool Helper::isRegister(std::string str)
{
    return Globals::registers.find(str) != Globals::registers.end();
}

std::vector<byte> Helper::convertToBytes(int value, int sizeInBytes)
{
    std::vector<byte> bitsets;

    if (sizeInBytes == 0)
    {
        if (Helper::can1Byte(value))
            sizeInBytes = 1;

        else if (Helper::can2Bytes(value))
            sizeInBytes = 2;

        else if (Helper::can4Bytes(value))
            sizeInBytes = 4;
    }

    for (int i = 0; i < sizeInBytes; ++i)
    {
        bitsets.push_back(byte(value & 0xFF));
        value >>= 8;
    }

    return bitsets;

}

std::vector<double> Helper::numbersInString(std::string input)
{
    std::vector<double> numbers;

    std::string currentNumber = "";

    bool wasPoint = false;

    for (const auto& ch : input)
    {
        if (isdigit(ch))
            currentNumber += ch;

        else if (ch == '.' && !wasPoint)
        {
            currentNumber += ch;
            wasPoint = true;
        }

        else
        {
            if (ch == '.' && wasPoint)
                currentNumber.pop_back();

            numbers.push_back(std::stod(currentNumber));
            currentNumber = "";
            wasPoint = false;
        }
    }

    return numbers;
}