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
			// if (map[i][j] != '#') continue;
			
			// The idea: if we have a square with corners in the side of a big square

			for (size_t side = 1; side < std::min(height - i, width - j); side++) {
				for (size_t skew = 0; skew < side; skew++) {

					// Four corners of an inscribed square
					if (map[i][j + skew] == '#' 
						&& map[i  + side - skew][j] == '#'
						&& map[i + skew][j + side] == '#'
						&& map[i + side][j + side - skew] == '#')
						count++;

				}

			}
		}
	}

	std::cout << "Count: " << count << std::endl;

	return 0;
}
