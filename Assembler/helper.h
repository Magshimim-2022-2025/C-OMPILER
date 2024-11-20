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

bool can1Byte(int num);

bool can2Bytes(int num);

bool can4Bytes(int num);

bool can8Bytes(long long num);