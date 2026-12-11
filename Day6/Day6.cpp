#include <string>
#include <fstream>
#include <cassert>
#include <vector>
#include <unordered_map>
#include <set>
#include <algorithm>
#include <map>
#include <sstream>
#include <optional>
#include <climits>
#include <deque>
#include <iostream>

using namespace std;

// rows == cols since square
const vector<int> get_corners(unordered_map<int, set<int>>& graph) {
	vector<int> corners{};
	for (const auto& light : graph)
		if (light.second.size() == 2)
			corners.push_back(light.first);

	return corners;
}

optional<vector<int>> get_shortest_path(
	unordered_map<int, set<int>>& graph,
	const int from,
	const int target,
	const bool edges_only = false
) {
	deque<int> visit_queue{ from };
	deque<int> result{};
	unordered_map<int, int> parent_map{ { from, -1 } };
	while (!visit_queue.empty()) {
		const int to_visit = visit_queue.front();
		visit_queue.pop_front();
		for (const auto& node : graph[to_visit]) {
			if (parent_map.contains(node))
				continue;
			parent_map[node] = to_visit;
			if (edges_only && graph[node].size() > 3)
				continue;
			if (node == target) {
				auto temp = node;
				while (temp != -1) {
					result.push_front(temp);
					temp = parent_map[temp];
				}
				return vector<int>(result.begin(), result.end());
			}
			visit_queue.push_back(node);
		}
	}

	return nullopt;
}



void SolvePartOne(unordered_map<int, set<int>>& graph, int& result) {
	vector<int> corners{ get_corners(graph) };
	const int top_left = corners[0];
	corners.erase(corners.begin()); // remove top left from the pool, helps with selection

	int bottom_right = -1;
	vector<int> path_to_bottom_right{};
	vector<int>::iterator it;
	for (int i = 0; i < corners.size(); ++i) {
		const auto corner = corners[i];
		vector<int> path{ get_shortest_path(graph, top_left, corner, true).value_or({}) };
		if (path.size() > path_to_bottom_right.size()) {
			bottom_right = corner;
			path_to_bottom_right = path;
			it = corners.begin() + i;
		}
	}
	corners.erase(it); // remove bottom right from the pool
	assert(bottom_right != -1);
	assert(path_to_bottom_right.size() > 0);
	
	// we can use the other two points interchangeably between top_right and bottom_left since it is a square
	const int top_right = corners[0], bottom_left = corners[1];
	const vector<int> top_edge{ get_shortest_path(graph, top_left, top_right, true).value_or({}) };
	const vector<int> bottom_edge{ get_shortest_path(graph, bottom_left, bottom_right, true).value_or({}) };
	assert(top_edge.size() > 0);
	assert(bottom_edge.size() > 0);

	const int top_edge_midpoint = top_edge[top_edge.size() / 2];
	const int bottom_edge_midpoint = bottom_edge[bottom_edge.size() / 2];

	const vector<int> shortest_path_between_midpoints{ get_shortest_path(graph, top_edge_midpoint, bottom_edge_midpoint, false /* allow internal nodes this time */).value_or({}) };
	assert(shortest_path_between_midpoints.size() > 0);
	result = shortest_path_between_midpoints[shortest_path_between_midpoints.size() / 2];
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

				if (graph.contains(from))
					graph[from].insert(stoi(temp));
				else
					graph[from] = set<int>{ stoi(temp) };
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
