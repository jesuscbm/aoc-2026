#include <algorithm>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

int main(int argc, char **argv) {
	if (argc <= 1) {
		std::cerr << "Need input file" << std::endl;
		return 1;
	}
	std::ifstream f(argv[1]);
	std::vector<std::vector<char>> map;
	std::string s;

	while (std::getline(f, s)) {
		map.emplace_back(s.begin(), s.end());
	}

	if (map.empty()) return 1;

	size_t height = map.size(), width = map[0].size();
	size_t count = 0;

	for (size_t i = 0; i < height; i++) {
		for (size_t j = 0; j < width; j++) {
			if (map[i][j] != '#') continue;

			for (size_t offset = 1; offset < std::min(height - i, width - j); offset++) {
				if (map[i][j + offset] == '#' && map[i + offset][j] == '#'
					&& map[i + offset][j + offset] == '#')
					count++;
			}
		}
	}

	std::cout << "Count: " << count << std::endl;

	return 0;
}
