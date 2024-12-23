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
    std::vector<byte> convertToBytes(const T& value, int sizeInBytes = 0)
    {

        std::cout << "the value passed to the function is " << value << std::endl;

        std::vector<byte> bytes(sizeInBytes);

        if(sizeInBytes == 1)
        {
            return { value };
        }
        
        auto min = [](size_t a, size_t b)
        {
            return a < b ? a : b;
        };

        if (sizeInBytes == 0 || sizeof(T) <= sizeInBytes) {

            sizeInBytes = min(sizeInBytes, sizeof(T));
            std::memcpy(bytes.data(), &value, sizeInBytes);

            // the tempest of fixes
            if(value < 0 && value > -255)
            {
                for(int i = 0; i < 3; i++)
                {
                    bytes[1 + i] = 255;
                }
            }
            return bytes;
        }

        std::memset(bytes.data(), 0, sizeInBytes);
        std::memcpy(bytes.data() + sizeInBytes - sizeof(T), &value, sizeof(T));
        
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