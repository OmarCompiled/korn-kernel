global _memset_asm
global _memcpy_asm

_memcpy_asm: ;; no need to save reg state
	mov edi, [esp+4] ; dest
	mov esi, [esp+8] ; src
	mov ecx, [esp+12]; size
	rep movsb ;; repition defined in ecx
	ret

_memset_asm:
	mov edi, [esp+4] ; dest
	mov eax, [esp+8] ; value
	mov ecx, [esp+12]; size
	rep stosb ;; moves eax, to ES:DI
	ret
