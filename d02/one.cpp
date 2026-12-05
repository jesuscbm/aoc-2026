#include <array>
#include <fstream>
#include <iostream>

constexpr int n_letters = 6;
std::array<unsigned char, n_letters> letters{'r', 'o', 'y', 'g', 'b', 'v'};

int main(int argc, char **argv) {
	if (argc <= 1) {
		std::cerr << "Need input file" << std::endl;
		return 1;
	}
	int distance[255][255];

	for (size_t i = 0; i < n_letters; i++) {
		unsigned char a = letters[i];
		distance[a][a] = n_letters;
		for (size_t j = i + 1; j < n_letters; j++) {
			unsigned char b = letters[j];
			distance[a][b] = j - i;
			distance[b][a] = n_letters - (j - i);
		}
	}

	std::ifstream f(argv[1]);
	size_t ret = 0;
	std::string s;
	getline(f, s);

	unsigned char current = 'r';
	for (unsigned char c: s) {
		ret += distance[current][c];
		// std::cout << "Distance from " << current << " to " << c << " is " << distance[current][c] << " so ret is " << ret << std::endl;
		current = c;	
	}

	std::cout << "Total distance: " << ret << std::endl;

	return 0;
}


