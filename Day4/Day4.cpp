// Day4.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <string>
#include <fstream>
#include <cassert>
#include <vector>

using namespace std;

void Solve(const vector<string_view>& input, int& result)
{

}

int main()
{
#ifdef _DEBUG
	const string filename{ "example.txt" };
#else
	const string filename{ "input.txt" };
#endif
	fstream fs{ filename };
	assert(fs.is_open());

	vector<string_view> input;
	string line;
	while (getline(fs, line) && line.length() > 0)
	{
		input.push_back(line);
	}

	int result{ 0 };
	Solve(input, result);

	return 0;
}
