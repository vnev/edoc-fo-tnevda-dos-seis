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

// it is a square grid
// connections are only orthogonal
// so no matter the size, we know that the corners will always have exactly 2 connections
// if we find the distance from one corner to the next, that will be the number of columns/rows
int dfs(unordered_map<int, set<int>>& graph, const int curr_node, set<int>& visited, const int target, const int depth) {
	int min_depth{ INT_MAX };
	if (visited.contains(curr_node))
		return min_depth;
	visited.insert(curr_node);
	
	for (const auto& n : graph[curr_node]) {
		if (n == target)
			return depth + 1;
		min_depth = min(min_depth, dfs(graph, n, visited, target, depth + 1));
	}

	return min_depth;
}

void SolvePartOne(unordered_map<int, set<int>>& graph, int& result) {
	vector<int> corners;
	for (const auto& p : graph)
		if (p.second.size() == 2)
			corners.push_back(p.first);
	
	assert(corners.size() == 4);
	set<int> visited1, visited2;
	const int distance = min(dfs(graph, corners[0], visited1, corners[1], 0), dfs(graph, corners[0], visited2, corners[2], 0));
	cout << "Number of rows in square: " << distance << endl;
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

	unordered_map<int, set<int>> graph{};

	int result{ 0 };
	string input;
	while (getline(fs, input)) {
		assert(input.length() > 0);
		const auto hyphen_loc = input.find('-');
		const auto from = stoi(input.substr(0, hyphen_loc));
		if (!graph.contains(from)) {
			graph[from] = set<int>();
		}

		string temp{ "" };
		for (auto i = hyphen_loc + 1; i < input.length(); ++i) {
			if (input[i] == ',' || i == input.length()-1) {
				if (i == input.length() - 1)
					temp += input[i];
				graph[from].insert(stoi(temp));
				if (graph.contains(stoi(temp)))
					graph[stoi(temp)].insert(from);
				else
					graph[stoi(temp)] = set<int>{ from };
				temp.clear();
				continue;
			}
			temp += input[i];
		}
	}

	SolvePartOne(graph, result);
	cout << "Part 1 result: " << result << endl;

	return 0;
}