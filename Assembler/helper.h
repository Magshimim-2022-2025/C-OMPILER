#include <algorithm> 
#include <functional> 
#include <cctype>
#include <locale>

/// <summary>
/// This function removes spaces, new lines, etc... from a string.
/// </summary>
/// <param name="s">:	The string</param>
/// <returns>The new trimmed string</returns>
std::string trim(std::string& s);