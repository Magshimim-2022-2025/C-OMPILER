#include <vector>
#include <bitset>
#include <iostream>
#include <string>
#include <algorithm> 
#include <cctype>
#include <limits>
#include <map>
#include <fstream>
#include <map>

#define byte std::bitset<8>



template <typename T>
std::vector<byte> convertToBytes(const T& value, int sizeInBytes = 0)
{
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
        return bytes;
    }

    std::memset(bytes.data(), 0, sizeInBytes);
    std::memcpy(bytes.data() + sizeInBytes - sizeof(T), &value, sizeof(T));

    return bytes;
}

int main(void)
{
    std::vector<byte> bytes = convertToBytes((long)10l, 4);

    for(byte bit : bytes)
    {
        std::cout << bit << std::endl;
    }

    return 0;
}