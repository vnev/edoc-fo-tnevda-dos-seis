// Day3.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <fstream>
#include <string>
#include <cassert>
#include <vector>
#include <deque>
#include <algorithm>
#include <set>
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

void SolvePartTwo(const vector<vector<bool>> &forest, int& result)
{
	// what if, from a given point (x, y), we only ever go right or down in the search space
	// and we now compute the diagonal distance between two encountered 
	// so, every point we see in the outer loop is a candidate for being the top-left corner of the square
	// the next candidate will be a top-right corner.
	// 
	// once we know the distance between the top-left and top-right points,
	// we can compute the bottom left and bottom-right and bottom-left corners, inverting the distance to get the two other candidate points.
	// if both points are marked true in {forest}, we have a square.

	const auto gridSize{ forest.size() };

	const auto check_in_range = [&forest](initializer_list<int> values) -> bool {
		bool result = true;
		for_each(values.begin(), values.end(), [&](int value) -> void {
			result = result && (value >= 0 && value < forest.size());
		});
		return result;
	};

	for (int top_left_r = 0; top_left_r < gridSize; ++top_left_r) // fix a top left corner of the square
	{
		for (int top_left_c = 0; top_left_c < gridSize; ++top_left_c)
		{
			if (!forest[top_left_r][top_left_c])
				continue;
			
			for (int top_right_r = top_left_r + 1; top_right_r < gridSize; ++top_right_r)
			{
				for (int top_right_c = top_left_c + 1; top_right_c < gridSize; ++top_right_c)
				{
					if (!forest[top_right_r][top_right_c])
						continue;

					// top left and top right found
					const auto top_left{ make_pair(top_left_r, top_left_c) };
					const auto top_right{ make_pair(top_right_r, top_right_c) };
					const int row_dist = (top_right_r - top_left_r);
					const int col_dist = (top_right_c - top_left_c);

					const pair<int, int> bottom_left{top_left_r + col_dist, top_left_c - row_dist };
					const pair<int, int> bottom_right{top_right_r + col_dist, top_right_c - row_dist };

					if (check_in_range({ bottom_left.first, bottom_left.second, bottom_right.first, bottom_right.second }) &&
						forest[bottom_left.first][bottom_left.second] && forest[bottom_right.first][bottom_right.second])
						++result;
				}
			}
		}
	}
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
			cout << "Part 1 Result -- " << result << endl;
			SolvePartTwo(forest, result);
			cout << "Part 2 Result -- " << result << endl;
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
	cout << "Part 1 Result -- " << result << endl;

	int result2{ 0 };
	SolvePartTwo(forest, result2);
	cout << "Part 2 Result -- " << result2 << ", Combined: " << result2 + result << endl;
#else
	int result{ 0 };
	SolvePartOne(forest, result);
	cout << "Part 1 Result -- " << result << endl;

	int result2{ 0 };
	SolvePartTwo(forest, result2);
	cout << "Part 2 Result -- Standalone: " << result2 << ", Combined: " << (result2+result) << endl;
#endif

	return 0;
}