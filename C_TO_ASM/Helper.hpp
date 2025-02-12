#pragma once

#include <algorithm>
#include <deque>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

namespace Helper
{
	/// <summary>
	/// A function which returns a trimmed string.
	/// </summary>
	/// <param name="str">The string to trim</param>
	/// <returns>The trimmed string</returns>
	static std::string stringTrim ( const std::string& str )
	{
		const size_t first = str.find_first_not_of ( " \t\n\r\f\v" );
		const size_t last = str.find_last_not_of ( " \t\n\r\f\v" );
		return ( first == std::string::npos ) ? "" : str.substr ( first, last - first + 1 );
	}

	/// <summary>
	/// A function which returns whether a character is in a string.
	/// </summary>
	/// <param name="str">The string</param>
	/// <param name="ch">The search char</param>
	/// <returns></returns>
	static bool stringContains ( const std::string& str, const char ch ) { return str.find ( ch ) != std::string::npos; }

	/// <summary>
	/// A functions which prints a given vector.
	/// </summary>
	/// <param name="vec">The vector</param>
	/// <param name="newLine">Whether to print the vector cells with a new line as seperator</param>
	/// <param name="colour">The colour of the print</param>
	template <typename T>
	static void vectorPrint ( const std::deque<T> vec, const bool newLine = false, const std::string& colour = "\033[0m" )
	{
		if ( vec.empty () )
		{
			std::cout << "[ Empty ]" << std::endl;
			return;
		}

		std::cout << colour << "[" << std::endl;

		for ( size_t i = 0; i < vec.size () - 1; i++ )
		{
			if ( newLine )
				std::cout << "\t" << vec[i] << std::endl;

			else
				std::cout << vec[i] << ", ";
		}

		if ( newLine )
			std::cout << "\t";

		std::cout << vec[vec.size () - 1] << std::endl;
		std::cout << "]\033[0m" << std::endl;
	}

	/// <summary>
	/// A function which returns whether a given value exists in a given vector in a given range.
	/// </summary>
	/// <param name="vec">The vector</param>
	/// <param name="val">The value to check</param>
	/// <param name="i">The start index</param>
	/// <returns>Whether the given value exists in the given vector in the given range</returns>
	template <typename T>
	static bool vectorFind ( const std::deque<T> vec, const T val, const size_t i = 0 ) { return std::find ( vec.begin () + i, vec.end (), val ) != vec.end (); }

	/// <summary>
	/// A function which returns file's content.
	/// </summary>
	/// <param name="path">The file's path</param>
	/// <returns>The file's content</returns>
	static std::string fileReader ( const std::string& path )
	{
		std::ifstream file ( path );

		if ( !file.is_open () )
			throw std::runtime_error ( "Couldn't find file in " + path );

		std::string lines, line;

		while ( std::getline ( file, line ) )
			lines += line + '\n';

		file.close ();

		return lines;
	}

	/// <summary>
	/// A function which returns file's content as vector if its lines.
	/// </summary>
	/// <param name="path">The file's path</param>
	/// <returns>The file's content as a vector of its lines</returns>
	static std::deque<std::string> fileReaderLines ( const std::string& path )
	{
		std::ifstream file ( path );

		if ( !file.is_open () )
			throw std::runtime_error ( "Couldn't find file in " + path );

		std::deque<std::string> lines;
		std::string line;

		while ( std::getline ( file, line ) )
			lines.push_back ( line );

		file.close ();

		return lines;
	}

	/// <summary>
	/// A function which returns all the words in a given string.
	/// </summary>
	/// <param name="str">The string</param>
	/// <returns>The words in the given string</returns>
	static std::deque<std::string> wordsInString ( const std::string& str )
	{
		std::stringstream ss ( str );
		std::deque<std::string> words;
		std::string word;

		while ( ss >> word )
			words.push_back ( word );

		return words;
	}

	/// <summary>
	/// A function which converts vector of string to string;
	/// </summary>
	/// <param name="words">A vector of string</param>
	/// <returns>The new string from the vector</returns>
	static std::string wordsToString ( const std::deque<std::string>& words )
	{
		std::string str;

		for ( const std::string& word : words )
			str += word + " ";

		return str;
	}
}
