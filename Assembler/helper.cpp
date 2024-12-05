#include "helper.h"

void debugPrint(std::string title, std::string message)
{
    if (Globals::DEBUG)
        std::cout << "\033[33m" << title << "\033[0m:\t" << message << std::endl;
}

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
    toUpperRef(input);
    return input;
}

std::string toLower(std::string input)
{
    toLowerRef(input);
    return input;
}

void toUpperRef(std::string& input)
{
    std::transform(input.begin(), input.end(), input.begin(), [](unsigned char c) { return std::toupper(c); });
}

void toLowerRef(std::string& input)
{
    std::transform(input.begin(), input.end(), input.begin(), [](unsigned char c) { return std::tolower(c); });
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

bool isNumber(std::string str)
{
    if (str.starts_with('-'))
        str = str.substr(1);

    for (char c : str)
        if (!std::isdigit(c))
            return false;

    return !str.empty();
}

bool isRegister(std::string str)
{
    return Globals::registers.find(str) != Globals::registers.end();
}

// ToDo: implement this
std::vector<byte> convertToBytes(int value, int sizeInBytes)
{
    return { (byte) value };
}

std::vector<double> numbersInString(std::string input)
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