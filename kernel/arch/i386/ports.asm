global ioport_in
global ioport_out

ioport_in:
	mov edx, [esp + 4]
	xor eax, eax
	in al, dx
	ret

ioport_out:
	mov edx, [esp + 4]
	mov eax, [esp + 8]

	out dx, al

	ret
