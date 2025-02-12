#pragma once

#include "Globals.hpp"

class Preprocessor
{
	public:
		/// <summary>
		/// A function which preprocess the input file's.
		/// </summary>
		/// <param name="lines">The input file's lines</param>
		/// <returns>The preprocessed lines</returns>
		static std::deque<std::string> preparse ( std::deque<std::string> lines );

	private:
		/// <summary>
		/// A function which checks whether a string can be a macro.
		/// </summary>
		/// <param name="str">The macro's name</param>
		/// <param name="pos">The start position</param>
		/// <returns></returns>
		static bool canBeMacro ( const std::string& str, size_t pos );

		/// <summary>
		/// A function which replaces a macro with its value.
		/// </summary>
		/// <param name="line">The current line</param>
		/// <param name="name">The name of the macro</param>
		/// <param name="value">The replacement value</param>
		/// <returns>The new line</returns>
		static std::string replaceMacro ( std::string str, const std::string& name, const std::string& value );
};
