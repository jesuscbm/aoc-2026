#include <fstream>
#include <iostream>
#include <string>
#include <vector>

struct Instruction {
	long n;		// Number in the operation
	long comp;	// Number to compare (if any)
	bool n_first: 1;	// Is this number - acc?
	bool condition: 1;	// Do we have a condition?
	bool lt: 1;			// Is the condition <?

	long eval (long acc) {
		if (condition) {
			if (lt) {
				if (acc < comp)
					return (n_first)? n - acc: acc + n;
			} else {
				if (acc > comp)
					return (n_first)? n - acc: acc + n;
			}
		} else {
			return (n_first)? n - acc: acc + n;
		}
		return acc;
	}
};

int main(int argc, char **argv) {
	if (argc <= 1) {
		std::cerr << "Need at least one input argument\n";
		return 1;
	}
	std::ifstream f(argv[1]);
	std::string s;
	std::vector<Instruction> instructions;

	while(std::getline(f,s)) {
		Instruction in;
		if (s[6] == 'a') {	// acc + something (if ...)
			in.n_first = false;
			char op;
			int got = sscanf(s.c_str(), "acc = acc + %ld if acc %c %ld", &in.n, &op, &in.comp);
			if (got == 3) {
				in.condition = true;
				in.lt = (op == '<');
			} else {
				in.condition = false;
			}
		} else {	// something - acc (if ...)
			in.n_first = true;
			char op;
			int got = sscanf(s.c_str(), "acc = %ld - acc if acc %c %ld", &in.n, &op, &in.comp);
			if (got == 3) {
				in.condition = true;
				in.lt = (op == '<');
			} else {
				in.condition = false;
			}
		}

		instructions.push_back(in);
	}

	long acc = 2026;
	for (Instruction in: instructions)
		acc = in.eval(acc);

	std::cout << "Acc: " << acc << std::endl;
}
