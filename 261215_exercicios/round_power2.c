#include <limits.h>
#include <stdio.h>

unsigned int round_power2(unsigned int value, bool *overflow)
{
	*overflow = false;
	if (value == 0)
		return 0;
	size_t int_size = sizeof value * CHAR_BIT;
	unsigned mask;
	for (mask = 1U << (int_size - 1); (value & mask) == 0 && mask != 1; mask >>= 1)
		;
	if ((mask == (1U << (int_size - 1)) && (value & (mask - 1)) != 0)) {
		*overflow = true;
		return 0;
	}
	if ((value & (mask - 1)) != 0)
		return mask << 1;
	else
		return mask;
}

int main()
{
	bool overflow;
	unsigned int value = 22;
	printf("round_power2(%032b) == %032b\n", value, round_power2(value, &overflow));
	value = 1U << ((sizeof value * CHAR_BIT) - 1); 
	printf("round_power2(%032b) == %032b\n", value, round_power2(value, &overflow));
	printf("overflow = %b\n", overflow);
	value = (1U << ((sizeof value * CHAR_BIT) - 1)) + 1; 
	printf("round_power2(%032b) == %032b\n", value, round_power2(value, &overflow));
	printf("overflow = %b\n", overflow);
}
