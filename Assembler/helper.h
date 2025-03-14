#pragma once

#include "Globals.hpp"

#include <iostream>
#include <string>
#include <algorithm> 
#include <cctype>
#include <limits>
#include <vector>

class Helper
{
    public:
        static void debugPrint(std::string title, std::string message);

        static std::string trim(std::string& s);

        static std::string toUpper(std::string input);

        static std::string toLower(std::string input);

        static void toUpperRef(std::string& input);

        static void toLowerRef(std::string& input);

        static bool can1Byte(int num);

        static bool can2Bytes(int num);

        static bool can4Bytes(int num);

        static bool can8Bytes(long long num);

        static bool isNumber(std::string str);

        static std::string replaceAll(std::string& str, const std::string& from, const std::string& to);

        static bool isRegister(std::string str);

        template <typename T>
        static std::vector<byte> convertToBytes(const T& value, int sizeInBytes = 0)
        {
            if (sizeInBytes == 1)
                return { value };

            std::vector<byte> bytes(sizeInBytes);

            auto min = [](size_t a, size_t b)
            {
                return a < b ? a : b;
            };

            if (sizeInBytes == 0 || sizeof(T) <= sizeInBytes)
            {
                sizeInBytes = min(sizeInBytes, sizeof(T));
                std::memcpy(bytes.data(), &value, sizeInBytes);
                return bytes;
            }

            std::memset(bytes.data(), 0, sizeInBytes);
            std::memcpy(bytes.data() + sizeInBytes - sizeof(T), &value, sizeof(T));

            return bytes;
        }

        static std::string bytesToString(std::vector<byte> bytes)
        {
            std::string str;

            for (size_t i = bytes.size(); i > 0; i--)
                str.push_back(static_cast<char>(bytes[i - 1].to_ulong()));

            return str;
        }

        template <typename T>
        static bool vectorFind(std::vector<T> vec, T item)
        {
            return std::find(vec.begin(), vec.end(), item) != vec.end();
        }

        static std::vector<double> numbersInString(std::string input);

        static uint findIndexOfSymbol(std::string name, const std::map<std::string, CoffSymbol>& syms);
};