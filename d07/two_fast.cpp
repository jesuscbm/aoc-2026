#include <array>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <vector>
#include <unordered_map>

uint64_t get_tag(std::string s)
{
	uint64_t ret = 0, i = 0;
	for (char c : s) {
		ret |= ((uint64_t)c << i);
		i += 8;
	}
	return ret;
}

std::vector<std::vector<double>> matrix(1024, std::vector(1024, 0.0));
std::vector<std::vector<double>> bb(1024, std::vector(2, 0.0));

int main(int argc, char **argv)
{
	if (argc <= 1) {
		std::cerr << "Need input file" << std::endl;
		return 1;
	}
	std::ifstream f(argv[1]);
	std::string s;

	std::unordered_map<uint64_t, int> cols;

	size_t height = 0;
	while (std::getline(f, s)) {
		char x[8]{ 0 }, y[8]{ 0 }, z[8]{ 0 };
		long a, b;
		if (sscanf(s.c_str(), "%7s is at %ld,%ld", x, &a, &b) == 3) {
			uint64_t tag_x = get_tag(x);
			cols.try_emplace(tag_x, cols.size());
			
			// X = (a,b)
			matrix[height][cols[tag_x]] = 1;
			bb[height][0] = a;
			bb[height][1] = b;
		} else if (sscanf(s.c_str(), "%7s is between %7s and %7s", x, y, z) == 3) {
			uint64_t tag_x = get_tag(x);
			uint64_t tag_y = get_tag(y);
			uint64_t tag_z = get_tag(z);
			cols.try_emplace(tag_x, cols.size());
			cols.try_emplace(tag_y, cols.size());
			cols.try_emplace(tag_z, cols.size());

			// 2X - Y - Z = (0,0)
			matrix[height][cols[tag_x]] = 2;
			matrix[height][cols[tag_y]] = -1;
			matrix[height][cols[tag_z]] = -1;
			bb[height][0] = 0;
			bb[height][1] = 0;
		} else if (sscanf(s.c_str(), "%7s is %ld,%ld from %7s", x, &a, &b, y) == 4) {
			uint64_t tag_x = get_tag(x);
			uint64_t tag_y = get_tag(y);
			cols.try_emplace(tag_x, cols.size());
			cols.try_emplace(tag_y, cols.size());

			// X - Y = (a,b)
			matrix[height][cols[tag_x]] = 1;
			matrix[height][cols[tag_y]] = -1;
			bb[height][0] = a;
			bb[height][1] = b;
		}
		height++;
	}
	size_t width = cols.size();

	size_t col_x = cols.at(get_tag("X"));
	size_t row_x = 0;

	// Left of row, all is done. 
	size_t row = 0;
	for (size_t c = 0; c < width && row < height; c++) {
		if (col_x == c)
			row_x = row;
		// Pick a non-zero
		bool found_nonzero = false;
		for(size_t r = row; r < height; r++) {
			if (fabs(matrix[r][c]) > 1e-12) {
				std::swap(matrix[row], matrix[r]);
				std::swap(bb[row], bb[r]);
				found_nonzero = true;
				break;
			}
		}
		if (!found_nonzero)
			continue;

		// Normalize the row
		double inv = 1 / matrix[row][c];
		for(size_t cc = 0; cc < width; cc++) {
			matrix[row][cc] *= inv;
		}
		bb[row][0] *= inv;
		bb[row][1] *= inv;

		// Eliminate non-zeros 
		for(size_t r = 0; r < height; r++) {
			if (r == row)
				continue;
			double multiplier = matrix[r][c];
			if (!multiplier)
				continue;
			for (size_t cc = c; cc < width; cc++) {
				matrix[r][cc] -= multiplier * matrix[row][cc];
			}
			bb[r][0] -= multiplier * bb[row][0];
			bb[r][1] -= multiplier * bb[row][1]; 
		}

		row++;
	}

	std::cout << bb[row_x][0] << "," << bb[row_x][1] << std::endl;

	return 0;
}
