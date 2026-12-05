#include <algorithm>
#include <fstream>
#include <functional>
#include <iostream>
#include <queue>
#include <string>
#include <vector>
#include <unordered_map>

int main(int argc, char **argv) {
	if (argc <= 1) {
		std::cerr << "Need input file" << std::endl;
		return 1;
	}

	std::ifstream in(argv[1]);
	std::string s;
	std::unordered_map<int, int> counts;
	std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, std::greater<>> pq; // 3 least common

	while (std::getline(in, s)) {
		int n = std::stoi(s);
		auto it = counts.find(n);
		if (it==counts.end())
			counts[n] = 1;
		else
			counts[n]++;
	}

	for (auto &pair: counts) {
		pq.push({pair.second, pair.first});
	}

	int n1, n2, n3;

	n1 = pq.top().second;
	pq.pop();
	n2 = pq.top().second;
	pq.pop();
	n3 = pq.top().second;



	std::cout << n1 << ", " << n2 << ", " << n3 << std::endl;
	std::cout << n1*n2*n3 << std::endl;
}
