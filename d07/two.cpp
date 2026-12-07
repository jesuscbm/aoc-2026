#include <Eigen/Sparse>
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

struct Equation {
	std::vector<std::pair<int, double>> lhs;
	std::pair<double, double> rhs;
};

int main(int argc, char **argv)
{
	if (argc <= 1) {
		std::cerr << "Need input file" << std::endl;
		return 1;
	}
	std::ifstream f(argv[1]);
	std::string s;

	std::unordered_map<uint64_t, int> cols;
	// {(a,b),(c,d)} stored as {a,b,c,d} so that Eigen::Map can turn it into a matrix
	std::vector<double> rhs;	
	std::vector<Eigen::Triplet<double>> triplets;

	int height = 0;
	while (std::getline(f, s)) {
		char x[8]{ 0 }, y[8]{ 0 }, z[8]{ 0 };
		long a, b;
		if (sscanf(s.c_str(), "%7s is at %ld,%ld", x, &a, &b) == 3) {
			uint64_t tag_x = get_tag(x);
			cols.try_emplace(tag_x, cols.size());
			// X = (a,b)
			triplets.push_back({ height, cols[tag_x], 1 });
			rhs.push_back(a);
			rhs.push_back(b);
		} else if (sscanf(s.c_str(), "%7s is between %7s and %7s", x, y, z) == 3) {
			uint64_t tag_x = get_tag(x);
			uint64_t tag_y = get_tag(y);
			uint64_t tag_z = get_tag(z);
			cols.try_emplace(tag_x, cols.size());
			cols.try_emplace(tag_y, cols.size());
			cols.try_emplace(tag_z, cols.size());

			// 2X - Y - Z = (0,0)
			triplets.push_back({ height, cols[tag_x], 2 });
			triplets.push_back({ height, cols[tag_y], -1 });
			triplets.push_back({ height, cols[tag_z], -1 });
			rhs.push_back(0);
			rhs.push_back(0);
		} else if (sscanf(s.c_str(), "%7s is %ld,%ld from %7s", x, &a, &b, y) == 4) {
			uint64_t tag_x = get_tag(x);
			uint64_t tag_y = get_tag(y);
			cols.try_emplace(tag_x, cols.size());
			cols.try_emplace(tag_y, cols.size());

			// X - Y = (a,b)
			triplets.push_back({ height, cols[tag_x], 1 });
			triplets.push_back({ height, cols[tag_y], -1 });
			rhs.push_back(a);
			rhs.push_back(b);
		}
		height++;
	}

	Eigen::SparseMatrix<double> A(height, cols.size());
	Eigen::Map<const Eigen::Matrix<double, Eigen::Dynamic, 2, Eigen::RowMajor>> B(rhs.data(),
																				  height, 2);
	A.setFromTriplets(triplets.begin(), triplets.end());

	Eigen::SparseQR<Eigen::SparseMatrix<double>, Eigen::COLAMDOrdering<int>> solver;
	solver.compute(A);
	Eigen::MatrixXd X = solver.solve(B);

	int col_x = cols.at(get_tag("X"));

	std::cout << X(col_x, 0) << "," << X(col_x, 1) << std::endl;

	return 0;
}
