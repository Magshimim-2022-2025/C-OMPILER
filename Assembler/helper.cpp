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

// kudos to https://stackoverflow.com/a/3418285 for writing this, why tf isn't this the default replace function smh
std::string Helper::replaceAll(std::string& str, const std::string& from, const std::string& to)
{
    if (from.empty() || from == "")
        return "";

    int start_pos = 0;
    
    while ((start_pos = str.find(from, start_pos)) != std::string::npos) {
        str.replace(start_pos, from.length(), to);
        start_pos += to.length(); // In case 'to' contains 'from', like replacing 'x' with 'yx'
    }

    return str; // useless, changes it anyways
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
    std::vector<byte> bitsets(4);

    if (sizeInBytes == 0)
    {
        if (Helper::can1Byte(value))
            return { byte(value) };

        else if (Helper::can4Bytes(value))
            sizeInBytes = 4;
    }

    if (sizeInBytes == 1)
        return { byte(value) };

    if (sizeInBytes == 2)
        sizeInBytes = 4;

    if (sizeInBytes == 4)
    {
        bitsets[0] = std::bitset<8>(value & 0xFF);
        bitsets[1] = std::bitset<8>((value >> 8) & 0xFF);
        bitsets[2] = std::bitset<8>((value >> 16) & 0xFF);
        bitsets[3] = std::bitset<8>((value >> 24) & 0xFF);
    }

    return bitsets;

}

int Helper::findIndexOfSymbol(std::string name, const std::map<std::string, CoffSymbol>& syms)
{
    int i = 0;

    for(const std::pair<std::string, CoffSymbol> pair : syms)
    {
        if(pair.first == name)
        {
            return i;
        }

        i++;
    }

    return -1;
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