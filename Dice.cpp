#include "Dice.h"


std::random_device rd;
std::mt19937 dice::gen(rd());
std::uniform_int_distribution<unsigned short> dice::d3(1, 3);
std::uniform_int_distribution<unsigned short> dice::d6(1, 6);
std::uniform_int_distribution<unsigned short> dice::d10(1, 10);
std::uniform_int_distribution<unsigned short> dice::d100(1, 100);
unsigned short dice::DN0(int n) {
	std::uniform_int_distribution<unsigned short> dn(0, n - 1);
	return dn(gen);
}