#include <array>
#include <fstream>
#include <iostream>
#include <ostream>

constexpr int n_letters = 6;
std::array<unsigned char, n_letters> letters{'o', 'y', 'g', 'b', 'v', 'r'};

int main(int argc, char **argv) {
	if (argc <= 1) {
		std::cerr << "Need input file" << std::endl;
		return 1;
	}
	int count[255] {0};

	std::ifstream f(argv[1]);
	std::string s;
	getline(f, s);

	for (unsigned char c: s) {
		count[c]++;
	}

	for (auto it = letters.rbegin(); it != letters.rend(); it++) {
		while (count[*it] > 0) {
			// std::cout << *it;
			count[*it]--;
		}
	}

	std::cout << std::endl;

	return 0;
}


