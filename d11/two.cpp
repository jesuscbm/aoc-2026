#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

struct Instruction {
	long n;				 // Number in the operation
	long comp;			 // Number to compare (if any)
	bool n_first : 1;	 // Is this number - acc?
	bool condition : 1;	 // Do we have a condition?
	bool lt : 1;		 // Is the condition <?

	long eval(long acc) const
	{
		if (condition) {
			if (lt) {
				if (acc < comp) return (n_first) ? n - acc : acc + n;
			} else {
				if (acc > comp) return (n_first) ? n - acc : acc + n;
			}
		} else {
			return (n_first) ? n - acc : acc + n;
		}
		return acc;
	}

	long eval_inverse(long acc) const
	{  // Ignoring condition
		return (n_first) ? n - acc : acc - n;
	}

	bool eval_condition(long acc) const
	{
		if (condition) {
			if (lt) {
				if (acc < comp) return true;
			} else {
				if (acc > comp) return true;
			}
		}
		return false;
	}
};

struct Range {	// Closed range [start,end]
	long long start, end;
	long multiplicity{ 1 };	 // How many merges

	void apply(const Instruction &in)
	{  // Condition must be checked before!
		start = (in.n_first) ? (long long)in.n - start : start + (long long)in.n;
		end = (in.n_first) ? (long long)in.n - end : end + (long long)in.n;
		if (start > end) std::swap(start, end);
	}

	bool contains(long n) { return start <= n && end >= n; }

	Range split(const Instruction &in)
	{
		// This range becomes the higher, returns the lower one
		long cutoff = in.comp;
		long aux = start;
		start = cutoff + ((in.lt) ? 0 : 1);
		return { aux, cutoff - ((in.lt) ? 1 : 0), multiplicity };
	}
};

int main(int argc, char **argv)
{
	if (argc <= 1) {
		std::cerr << "Need at least one input argument\n";
		return 1;
	}
	std::ifstream f(argv[1]);
	std::string s;
	std::vector<Instruction> instructions;

	while (std::getline(f, s)) {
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
		} else {  // something - acc (if ...)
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

	std::vector<Range> ranges;

	ranges.push_back({ -1000000000000000000LL, 1000000000000000000LL });

	for (Instruction &in : instructions) {
		if (!in.condition) {
			std::for_each(ranges.begin(), ranges.end(), [&in](auto &r) { r.apply(in); });
			continue;
		}

		std::vector<Range> new_ranges;
		for (Range &r : ranges) {
			if (!r.contains(in.comp) || (in.lt && r.start == in.comp)
				|| (!in.lt && r.end == in.comp)) {
				if ((in.lt && r.end < in.comp) || (!in.lt && r.start > in.comp)) r.apply(in);
				continue;
			}
			Range new_r = r.split(in);
			if (in.lt && new_r.end < in.comp) {
				new_r.apply(in);
			} else {
				r.apply(in);
			}

			new_ranges.push_back(new_r);
		}

		for (Range &nr : new_ranges) {
			bool merged = false;
			for (Range &r : ranges) {
				if (r.start == nr.start && r.end == nr.end) {
					r.multiplicity += nr.multiplicity;
					merged = true;
					break;
				}
			}
			if (merged) continue;
			ranges.push_back(nr);
		}
	}

	unsigned long count = 0;
	for (Range &r : ranges) {
		if (r.contains(2026)) count += r.multiplicity;
	}

	std::cout << "Total: " << count << std::endl;
}
