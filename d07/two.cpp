#include <cstdint>
#include <fstream>
#include <iostream>
#include <vector>
#include <Eigen/Dense>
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
	std::vector<Equation> equations; 

	while (std::getline(f, s)) {
		char x[8]{ 0 }, y[8]{ 0 }, z[8]{ 0 };
		long a, b;
		if (sscanf(s.c_str(), "%7s is at %ld,%ld", x, &a, &b) == 3) {
			uint64_t tag_x = get_tag(x);
			cols.try_emplace(tag_x, cols.size());

			// X = (a,b)
			equations.push_back({{{cols[tag_x], 1}}, {a,b}});
		} else if (sscanf(s.c_str(), "%7s is between %7s and %7s", x, y, z) == 3) {
			uint64_t tag_x = get_tag(x);
			uint64_t tag_y = get_tag(y);
			uint64_t tag_z = get_tag(z);
			cols.try_emplace(tag_x, cols.size());
			cols.try_emplace(tag_y, cols.size());
			cols.try_emplace(tag_z, cols.size());

			// 2X - Y - Z = (0,0)
			equations.push_back({{{cols[tag_x], 2}, {cols[tag_y], -1}, {cols[tag_z], -1}}, {0,0}});
		} else if (sscanf(s.c_str(), "%7s is %ld,%ld from %7s", x, &a, &b, y) == 4) {
			uint64_t tag_x = get_tag(x);
			uint64_t tag_y = get_tag(y);
			cols.try_emplace(tag_x, cols.size());
			cols.try_emplace(tag_y, cols.size());

			// X - Y = (a,b)
			equations.push_back({{{cols[tag_x], 1}, {cols[tag_y], -1}}, {a,b}});
		}
	}

	Eigen::MatrixXd A = Eigen::MatrixXd::Zero(equations.size(), cols.size());
	Eigen::MatrixXd B(equations.size(), 2);

	for (size_t i = 0; i < equations.size(); i++) {
		Equation eq = equations[i];
		for (auto [col, coeff]: eq.lhs)
			A(i, col) += coeff;	// This aggregates different equations
		B(i, 0) = equations[i].rhs.first;
		B(i, 1) = equations[i].rhs.second;
	}

	Eigen::MatrixXd X = A.completeOrthogonalDecomposition().solve(B);

	int col_x = cols.at(get_tag("X"));

	std::cout <<  X(col_x,0) << "," << X(col_x,1) << std::endl;


	return 0;
}
