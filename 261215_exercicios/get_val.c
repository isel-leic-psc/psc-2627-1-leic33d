#include <stddef.h>

struct data { short flags:6; short length:10; short vals[]; };

struct info { double ref; struct data **data; int valid; };

short get_val(struct info *items[], size_t item_idx, size_t data_idx, size_t val_idx);

struct data data = {.vals = {27}};

struct data *data_ptr[] = {&data};

struct info info = {.data = data_ptr};

struct info *info_ptr[] = {&info};

int main()
{
	get_val(info_ptr, 0, 0, 0);
}
