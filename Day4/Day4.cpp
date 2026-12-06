// Day4.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <string>
#include <fstream>
#include <cassert>
#include <vector>
#include <unordered_map>
#include <set>
#include <algorithm>

using namespace std;

bool solve(const string& line, const int index)
{
	// up to the current index {index}, we build a vector which stores the character at each position i up until (not including) {index}
	vector<char> tracker;
	for (int i = 0; i < index; ++i)
		tracker.push_back(line[i]);

	// starting at index, now go through the input string and replace any ? in tracker with the next encountered character
	// everything tracked by {curr_idx} is modulo'd with {tracker.size()}, so as to keep the relative indexes alike
	// example: at tracker of size 4, we try to fit every 4 characters into the pattern tracked by tracker.
	// if we have a ? in tracker where a character from the input string should go, we replace it with the character
	// upon finding the first mismatch, we fail and return to SolvePartOne, where it continues with the next larger sized pattern
	int i, curr_idx;
	for (i = index; i < line.length(); ++i) {
		curr_idx = i % tracker.size();
		if (line[i] == '?')
			continue;
		auto& curr = tracker[curr_idx];
		if (curr == '?') {
			tracker[curr_idx] = line[i]; continue;
		}
		if (curr != line[i])
			return false;
	}
	return true;
}

void SolvePartOne(const vector<string>& input, int& result)
{
	for (const auto& line : input) {
		for (int i = 1; i <= line.length(); ++i) {
			if (solve(line, i)) {
				result += (i);
				cout << line << " -- " << i << endl;
				break;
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

	vector<string> input;
	string line;
	while (getline(fs, line) && line.length() > 0) {
		input.push_back(line);
	}

	int result{ 0 };
	SolvePartOne(input, result);
	cout << "Part 1 result: " << result << endl;

	string part_two_input{ "" };
	for_each(input.begin(), input.end(), [&](const string& s) -> void {
		part_two_input += s;
	});

	result = 0;
	SolvePartOne(vector<string>{part_two_input}, result);
	cout << "Part 2 result: " << result << endl;

	return 0;
}
