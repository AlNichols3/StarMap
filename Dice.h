#pragma once
#include <random>
class dice {
public:
	dice() = default;
	~dice() = default;
	static std::mt19937 gen;
	static std::uniform_int_distribution<unsigned short> d3;
	static std::uniform_int_distribution<unsigned short> d6;
	static std::uniform_int_distribution<unsigned short> d10;
	static std::uniform_int_distribution<unsigned short> d100;
	static inline unsigned short D3_1() { return d3(gen); }
	static inline unsigned short D1() { return d6(gen); }
	static inline unsigned short D2() { return d6(gen) + d6(gen); }
	static inline unsigned short D3() { return d6(gen) + d6(gen) + d6(gen); }
	static inline unsigned short D4() { return d6(gen) + d6(gen) + d6(gen) + d6(gen); }
	static inline unsigned short D10_1() { return d10(gen); }
	static inline unsigned short D100_1() { return d100(gen); }
	static unsigned short DN0(int n);
};