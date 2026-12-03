// Day3.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <fstream>
#include <string>
#include <cassert>
#include <vector>

using namespace std;

void SolvePartOne(const vector<vector<bool>> &forest, int& result)
{
	// I think the basic idea here is
	// for each line 
}

void SolvePartTwo()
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

	vector<vector<bool>> forest{};
	string line;
	int line_ctr{ 1 };
	while (getline(fs, line))
	{
#ifdef _DEBUG
		int expected_result{ 0 };
		if (line == "\n")
			continue;
		if (line.find(".") == string::npos)
		{
			// line contains expected result, parse and store it
			expected_result = stoi(line);
			continue;
		}
#endif
		vector<bool> tree_line(line.length(), false);
		for (int i = 0; i < line.length(); ++i)
		{
			if (line[i] == '#')
				tree_line[i] = true;
		}
		forest.push_back(tree_line);
		int result{ 0 };
		SolvePartOne(forest, result);
		cout << "PUZZLE " << line_ctr << " OUTCOME -- Expected: " << expected_result << ", Result: " << result << endl;
	}

	SolvePartTwo();

	return 0;
}