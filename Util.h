#include <string>
#include <vector>
#pragma once

using namespace std;

namespace util {

	string trim(const string& s);
	string toLower(string s);
	string toUpper(string s);
	vector<string> split(const string& line, char delim);

	// Strict parsers: throw invalid_argument on bad input.
	int parseInt(const string& s, const string& what);
	double parseDouble(const string& s, const string& what);

	// Text fields must be non-empty and must not contain '|' or line breaks.
	void checkText(const string& s, const string& what);

}

