/*
void get_word(char **begin, char **end);

size_t find_word_bigger(char *string, char **word)
			rdi, r12         rsi, r13
{
	char *begin = string, *end;
	      stack            stack[8]
	size_t bigger = 0;
	       r15
	while (true) {
		get_word(&begin, &end);
		if (begin == end)
			break;
		if (end ‐ begin > bigger) {
			bigger = end ‐ begin;
			*word = begin;
		}
		begin = end;
	}
	return bigger;
}
*/

find_word_bigger:
	push	%r12
	push	%r13
	push	%r15
	sub	$16, %rsp
	mov	%rdi, %r12
	mov	%rsi, %r13
	mov	%r12, (%rsp)
	mov	$0, %r15
while:
	lea	(%rsp), %rdi
	lea	8(%rsp), %rsi
	call	get_word
	mov	8(%rsp), %rax
	cmp	%rax, (%rsp)
	je	while_break
	sub	(%rsp), %rax
	cmp	%rax, %r15
	jae	if_end
	mov	%rax, %r15
	mov	(%rsp), %rax
	mov	%rax, (%r13)
if_end:
	mov	8(%rsp), %rax
	mov	%rax, (%rsp)
	jmp	while
while_break:
	add	$16, %rsp
	mov	%r15, %rax
	pop	%r15
	pop	%r13
	pop	%r12
	ret
