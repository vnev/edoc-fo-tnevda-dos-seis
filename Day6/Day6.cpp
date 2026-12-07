#include <string>
#include <fstream>
#include <cassert>
#include <vector>
#include <unordered_map>
#include <set>
#include <algorithm>
#include <map>
#include <sstream>
#include <iostream>

using namespace std;

// it is a square grid
// connections are only orthogonal
// so no matter the size, we know that the corners will always have exactly 2 connections
// if we find the distance from one corner to the next, that will be the number of columns/rows
int dfs(unordered_map<int, set<int>>& graph, const int curr_node, vector<int>& visited, const int target, const int depth) {
	for (const auto& v : visited)
		if (v == curr_node)
			return INT_MAX;

	int min_depth{ INT_MAX };
	visited.push_back(curr_node);
	vector<int> optimized_visit_path{ visited };
	
	for (const auto& n : graph[curr_node]) {
		if (n == target) {
			visited.push_back(target);
			return depth + 1;
		}
		vector<int> path{ optimized_visit_path };
		int new_dist = dfs(graph, n, path, target, depth + 1);
		if (min_depth > new_dist) {
			min_depth = new_dist;
			optimized_visit_path = path;
		}
		min_depth = min(min_depth, dfs(graph, n, path, target, depth + 1));
	}

	visited = optimized_visit_path;
	return min_depth;
}

// rows == cols since square
void getShortestPathCorner2Corner(unordered_map<int, set<int>>& graph, vector<int>& path, int& distance)
{
	vector<int> corners;
	for (const auto& p : graph)
		if (p.second.size() == 2)
			corners.push_back(p.first);
	assert(corners.size() == 4);
	
	vector<int> visited1, visited2;
	int dist1 = dfs(graph, corners[0], visited1, corners[1], 0);
	int dist2 = dfs(graph, corners[0], visited2, corners[2], 0);
	if (dist1 <= dist2) {
		path = visited1;
		distance = dist1;
	}
	else {
		path = visited2;
		distance = dist2;
	}
}

void SolvePartOne(unordered_map<int, set<int>>& graph, int& result) {
	vector<int> shortestPath;
	int shortestDistance;
	getShortestPathCorner2Corner(graph, shortestPath, shortestDistance);

	int halfway_point = shortestDistance / 2;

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