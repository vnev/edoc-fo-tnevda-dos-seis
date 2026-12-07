// Day4.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <string>
#include <fstream>
#include <cassert>
#include <vector>
#include <unordered_map>
#include <set>
#include <algorithm>
#include <sstream>
#include <iostream>


using namespace std;

static void parseCommand(const string& command, int& into) {
	const auto isDivide = command.find('/');
	const auto isMultiply = command.find('*');
	const auto isOctal = command == "oct";
	const auto isBackspace = command == "bksp";
	const auto isReassign = command.find("->");

	if (isDivide != string::npos) {
		int divideBy = stoi(command.substr(isDivide + 1));
		into /= divideBy;
	}
	else if (isMultiply != string::npos) {
		int multiplyBy = stoi(command.substr(isMultiply + 1));
		into *= multiplyBy;
	}
	else if (isReassign != string::npos) {
		const auto from{ command.substr(0, isReassign) };
		const auto to{ command.substr(isReassign + 2) };
		string into_as_str{ to_string(into) };
		size_t pos{ 0 };
		while ((pos = into_as_str.find(from, pos)) != string::npos) {
			into_as_str.replace(pos, from.length(), to);
		}
		into = stoi(into_as_str);
	}
	else if (isOctal) {
		stringstream ss{};
		ss << std::oct << into;
		into = stoi(ss.str());
	}
	else if (isBackspace)
		into /= 10;
	else
		into = into*10 + stoi(command);
}

void SolvePartOne(const vector<string>& commands, int& result)
{
	set<int> possibilities{0};
	for (int i = 0; i < commands.size()*3; ++i) {
		set<int> pos_copy{ possibilities };
		for (const auto& possibility : possibilities) {
			for (const auto& command : commands) {
				int r{ possibility };
				parseCommand(command, r);
				if (r <= 9999)
					pos_copy.insert(r);
			}
		}
		possibilities.merge(pos_copy);
	}

	for_each(possibilities.begin(), possibilities.end(), [&](const auto& possibility) {
		result += possibility;
	});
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

	vector<string> commands;
	string line;
	getline(fs, line);
	assert(line.length() > 0);

	string temp{ "" };
	for (int i = 0; i < line.length(); ++i) {
		if (line[i] == ' ' || i == line.length() - 1) {
			// trim square brackets
			temp.erase(temp.begin());
			if (i != line.length()-1)
				temp.erase(temp.end()-1);
			commands.push_back(temp);
			temp.clear();
			continue;
		}
		temp += line[i];
	}

	int result{ 0 };
	SolvePartOne(commands, result);
	cout << "Part 1 result: " << result << endl;

	return 0;
}
