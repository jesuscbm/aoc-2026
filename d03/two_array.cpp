#include <cstdint>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#define MAX_SIZE 2048*2048

uint8_t trees[MAX_SIZE]{0};

int main(int argc, char **argv) {
	if (argc <= 1) {
		std::cerr << "Need input file" << std::endl;
		return 1;
	}
	std::ifstream f(argv[1]);
	std::string s;
	std::vector<std::pair<int, int>> tree_coords;

	int row = 0;
	int width = 0;
	while (std::getline(f, s)) {
		if (!width)
			width = s.size();
		for (int column = 0; column < width; column++) {
			if (s[column] == '#') {
				tree_coords.emplace_back(row, column);
				trees[row*width+column] = 1;
			}
		}
		row++;
	}

	const int height = row;
	int count = 0;

	int n_trees = tree_coords.size();

	// Iterate over pairs of trees
	for (int i = 0; i + 1 < n_trees; i++) {
		for (int j = i + 1; j < n_trees; j++) {
			auto [r1, c1] = tree_coords[i];
			auto [r2, c2] = tree_coords[j];
			if (c2 > c1) continue; // only take the top-to-left edge
			// The side vector is (r2-r1, c2-c1). If we apply its perpendicular to the corners, we get the other 2 corners.
			int corner_r = r1 - c2 + c1;
			int corner_c = c1 - r1 + r2;
			if (corner_r >= height || corner_c < 0 || corner_c >= width)
				continue;
			if (!trees[corner_r * width + corner_c])
				continue;

			corner_r = r2 - c2 + c1;
			corner_c = c2 - r1 + r2;
			if (corner_r >= height || corner_c < 0 || corner_c >= width)
				continue;
			if (!trees[corner_r * width + corner_c])
				continue;
			count++;
		}
	}

	std::cout << "Count: " << count << std::endl;

	return 0;
}
