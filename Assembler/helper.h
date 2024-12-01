#include <string>
#include <algorithm> 
#include <cctype>
#include <limits>
#include <vector>

/// <summary>
/// This function removes spaces, new lines, etc... from a string.
/// </summary>
/// <param name="s">:	The string</param>
/// <returns>The new trimmed string</returns>
std::string trim(std::string& s);

std::string toUpper(std::string input);

std::string toLower(std::string input);

void toUpperRef(std::string& input);

void toLowerRef(std::string& input);

bool can1Byte(int num);

bool can2Bytes(int num);

bool can4Bytes(int num);

bool can8Bytes(long long num);

std::vector<unsigned char> convertToBytes(int value, int sizeInBytes);

template <typename T>
bool vectorFind(std::vector<T> vec, T item)
{
    return std::find(vec.begin(), vec.end(), item) != vec.end();
}

std::vector<double> numbersInString(std::string input);