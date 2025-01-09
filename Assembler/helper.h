#include "Globals.hpp"

#include <iostream>
#include <string>
#include <algorithm> 
#include <cctype>
#include <limits>
#include <vector>

namespace Helper
{
    void debugPrint(std::string title, std::string message);

    std::string trim(std::string& s);

    std::string toUpper(std::string input);

    std::string toLower(std::string input);

    void toUpperRef(std::string& input);

    void toLowerRef(std::string& input);

    bool can1Byte(int num);

    bool can2Bytes(int num);

    bool can4Bytes(int num);

    bool can8Bytes(long long num);

    bool isNumber(std::string str);

    std::string replaceAll(std::string& str, const std::string& from, const std::string& to);

    bool isRegister(std::string str);

    template <typename T>
    std::vector<byte> convertToBytes(const T& value, int sizeInBytes = 4)
    {
        std::vector<byte> bytes;

        for (int i = sizeInBytes - 1; i >= 0; --i)
            bytes.push_back(std::bitset<8>(value >> (i * 8) & 0xFF));

        return bytes;
    }

    template <typename T>
    bool vectorFind(std::vector<T> vec, T item)
    {
        return std::find(vec.begin(), vec.end(), item) != vec.end();
    }

    std::vector<double> numbersInString(std::string input);

    int findIndexOfSymbol(std::string name, const std::map<std::string, CoffSymbol>& syms);
}