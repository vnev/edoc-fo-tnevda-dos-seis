// Day2.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <fstream>
#include <string>
#include <cassert>
#include <unordered_map>

// since we know that the signal itself always follows a strong ordering
// ROYGBV
// we can use this to our advantage, by anchoring all distance calculations
// to calculations from the starting character, R
// Solve(...) does this by looking at the previously encountered character,
// and finding the distance between that character and the current one, relative to R

using namespace std;

void SolvePartOne(const string_view input, long long& result)
{
	const unordered_map<char, int> distancesFromR{
		{'r', 0},
		{'o', 1},
		{'y', 2},
		{'g', 3},
		{'b', 4},
		{'v', 5}
	};
	const unordered_map<char, int> distancesToR{
		{'r', 6},
		{'o', 5},
		{'y', 4},
		{'g', 3},
		{'b', 2},
		{'v', 1}
	};
	// if we just keep track of the distances _from_ R,
	// we know that the distance from any one node _x_ to another _y_
	// is the absolute value of the distance of r-to-x minus r-to-y

	char prevChar{ 'r' };
	
	for (int i = 0; i < input.length(); ++i)
	{
		const char c{ input[i] };
		if (distancesToR.at(c) >= distancesToR.at(prevChar) || distancesFromR.at(c) <= distancesFromR.at(prevChar))
			result += distancesToR.at(prevChar) + distancesFromR.at(c);
		else result += static_cast<long long>(abs(distancesFromR.at(c) - distancesFromR.at(prevChar)));

		prevChar = c;
	}
}

void SolvePartTwo(const string_view input, long long& result)
{
	unordered_map<char, int> colorCount{ {'r', 0}, {'o', 0}, {'y', 0}, {'g', 0}, {'b', 0}, {'v', 0} };
	for (const char c : input)
	{
		colorCount[c] += 1;
	}

	const string_view max_distances{ "rvbgyo" }; // following the same pattern from round 1, this is the most optimal framework for the rearrangement of any input string. each character would be present the number of times it was found in the input string, in this order
	string input_for_part_one{ "" };

	for (const char c : max_distances)
	{
		while (colorCount[c] != 0)
		{
			input_for_part_one += c;
			--colorCount[c];
		}
	}

	cout << "Rearranged " << input << " to: " << input_for_part_one << endl;
	SolvePartOne(input_for_part_one, result);
}

int main()
{
#ifdef _DEBUG
	const string filename{ "example.txt" };
	const string pt2_filename{ "example_pt2.txt" };
#else
	const string filename{ "input.txt" };
#endif

	fstream fs{ filename };
	assert(fs.is_open());

	string line;
	long long result{ 0ll };

	std::cout << "PART ONE" << endl << "====================================" << endl;
	while (getline(fs, line) && line.length() > 0)
	{
		SolvePartOne(line, result);
		std::cout << "Result for input (" << line << "): " << result << endl;
	}
	std::cout << endl << endl;
	
#ifdef _DEBUG
	fs.close();
	fs.open(pt2_filename);
	assert(fs.is_open());
#else
	fs.close();
	fs.open(filename);
	assert(fs.is_open());
#endif

	result = 0ll;
	std::cout << "PART TWO" << endl << "====================================" << endl;
	while (getline(fs, line) && line.length() > 0)
	{
		SolvePartTwo(line, result);
		std::cout << "Result for input (" << line << "): " << result << endl;
	}
	fs.close();

	return 0;
}
