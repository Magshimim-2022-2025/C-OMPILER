#pragma once

#include <algorithm>
#include <deque>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

namespace Helper
{
	static std::string stringTrim ( const std::string& str )
	{
		const size_t first = str.find_first_not_of ( " \t\n\r\f\v" );
		const size_t last = str.find_last_not_of ( " \t\n\r\f\v" );
		return ( first == std::string::npos ) ? "" : str.substr ( first, last - first + 1 );
	}

	static bool stringContains ( const std::string& str, const char ch ) { return str.find ( ch ) != std::string::npos; }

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

	template <typename T>
	static bool vectorFind ( const std::deque<T> vec, const T val, const size_t i = 0 ) { return std::find ( vec.begin () + i, vec.end (), val ) != vec.end (); }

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

	static std::deque<std::string> wordsInString ( const std::string& str )
	{
		std::stringstream ss ( str );
		std::deque<std::string> words;
		std::string word;

		while ( ss >> word )
			words.push_back ( word );

		return words;
	}

	static std::string wordsToString ( const std::deque<std::string>& words )
	{
		std::string str;

		for ( const std::string& word : words )
			str += word + " ";

		return str;
	}
}
