// what the stack looks like when we push, after calling isr
typedef struct {
	unsigned int gs, fs, es, ds;
	unsigned int edi, esi, ebp, esp, ebx, edx, ecx, eax;
	unsigned int int_no, error_code;
	unsigned int eip, cs, eflags, useresp, ss;   
} regs_t;

typedef regs_t stack_frame;
