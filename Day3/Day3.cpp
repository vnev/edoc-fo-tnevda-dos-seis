// Day3.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <fstream>
#include <string>
#include <cassert>
#include <vector>
#include <deque>
#include <tuple>

using namespace std;

void SolvePartOne(const vector<vector<bool>> &forest, int& result)
{
	// I think the basic idea here is
	// for each line
	// find all the trees and the distance between them
	// so . . . # . . # # . .  # .
	//    0 1 2 3 4 5 6 7 8 9 10 11
	// will have 6 square combinations we need to look for across all rows
	// [3,6], [3,7], [3,10], [6,7], [6,10], [7,10]
	// since 3 and 6 are 2 columns apart
	// we would need to go down 2 rows and look for trees there in the same configuration
	// and so on for each possible combination

	result = 0;

	for (int tr = 0; tr < forest.size(); ++tr)
	{
		for (int tc = 0; tc < forest[tr].size(); ++tc)
		{
			if (!forest[tr][tc])
				continue;
			for (int temp = tc + 1; temp < forest[tr].size(); ++temp)
			{
				if (forest[tr][temp])
				{
					// check if we actually have trees further down to do a square check with
					const int targetRow = tr + (temp - tc);
					if (targetRow < forest.size())
					{
						if (forest[targetRow][temp] && forest[targetRow][tc])
							++result;
					}
				}
			}
		}
	}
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
	while (getline(fs, line))
	{
#ifdef _DEBUG
		if (line == "\n" || line.length() == 0)
		{
			int result{ 0 };
			SolvePartOne(forest, result);
			cout << "PUZZLE OUTCOME -- " << result << endl;
			forest.clear();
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
	}

#ifdef _DEBUG
	int result{ 0 };
	SolvePartOne(forest, result);
	cout << "PUZZLE OUTCOME -- " << result << endl;
	forest.clear();
#endif

#ifndef _DEBUG
	int result{ 0 };
	SolvePartOne(forest, result);
	cout << "Result: " << result << endl;
#endif

	SolvePartTwo();

	return 0;
}