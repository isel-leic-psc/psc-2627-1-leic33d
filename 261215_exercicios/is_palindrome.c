
char to_lower(char c)
{
	if (c >= 'A' && c <= 'Z')
		return c + 'a' - 'A';
	return c;
}

bool is_palindrome(const char *str)
{
	const char *left = str, *right;
	while (*str++ != '0')
		right++;
	--right;
	
	while (left < right && to_lower(*left) == to_lower(*right))
		left++, right--;
	return left >= right;
}
