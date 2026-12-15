/*
struct data { short flags:6; short length:10; short vals[]; };

struct info { double ref; struct data **data; int valid; };

short get_val(struct info *items[], size_t item_idx, size_t data_idx, size_t val_idx)
                            rdi              rsi              rdx             rcx
{
	return items[item_idx]‐>data[data_idx]‐>vals[val_idx];
	                    r8             r9
}
*/
	data = 8
	
	vals = 2

	.text
	.global get_val
get_val:
	mov	(%rdi, %rsi, 8), %r8
	mov	data(%r8), %r9
	mov	vals(%r9, %rcx, 2), %ax
	ret
	
