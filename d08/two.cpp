#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <string>

int main(int argc, char **argv)
{
	if (argc <= 1) {
		std::cerr << "Need input file" << std::endl;
		return 1;
	}
	std::ifstream f(argv[1]);
	std::string s;
	uint64_t start, len;
	char buf[50];

	std::getline(f, s);
	sscanf(s.data(), "Seed: %s", buf);
	std::string seed(buf);

	std::getline(f, s);
	sscanf(s.data(), "Password start: %lu", &start);
	start += 100000000000000;	// Per the problem statement

	std::getline(f, s);
	sscanf(s.data(), "Password length: %lu", &len);

	// std::cout << "Seed: " << seed << " Start: " << start << " Length: " << len << std::endl;

	size_t size = seed.size();
	std::string password;
	password.reserve(len);

	for(size_t i = start - 1; i < start - 1 + len; i++) {
		long n = 0;
		size_t reference = i, aux = size, increment = 1, offset = 0;

		while (reference >= size) {
			n = 0, aux = size, increment = 1;
			while (aux <= reference) {
				n++;
				aux += increment;
				increment++;
			}
			offset = reference - (n * n - n)/2 - size;
			reference = 2 * n - 2 - offset;
		}

		password.push_back(seed[reference]);
	}

	std::cout << "Pass password word: " << password << std::endl;


	return 0;
}
