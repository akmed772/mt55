/*
This content is under the MIT license.
Copyright (C) 2026 akm.

Written for Microsoft QuickC 2.0.
*/

#include <stdio.h>
#include <dos.h>

char META[]="Memory speed tester for IBM 5550 - Copyright (C) 2026 akm.";
int tc=0;

void interrupt far int1ch_handler(void)
{
    tc++;
    return;
}

int main(int argc, char *argv[])
{
	int ntc = 0;
	unsigned int temp, segaddr;
	unsigned int count0H, count0L, count1H, count1L;
	unsigned long count0, count1;
	void(interrupt far * org_int1ch)();
	
	count0H = 0;
	count0L = 0;
	count1H = 0;
	count1L = 0;

	if (argc != 2) {
		printf("Syntax: mt55 segaddr\n");
		exit(1);
	}
	if(sscanf(argv[1], "%x", &segaddr) == 0) {
		printf("Error: Invalid switch - %s\n", argv[1]);
		exit(1);
	}
	printf("Segaddr = %02X\n", segaddr);
	
	/* Use the 54.925 msec software timer (INT 1Ch) (PS/55 DOS only) */
	org_int1ch = _dos_getvect(0x1c);
	_dos_setvect(0x1c, int1ch_handler);
	ntc = tc;
	while (ntc == tc); /* wait for next timer 1ch tick */
	tc = 0;
	
_asm {
	mov	ax, [segaddr]
	push	es
	push	ds
	pop	es
	mov	ds, ax
	xor	bx, bx
	xor	dx, dx
next1:
	mov	cx, 1000
	mov	si, bx
	
	cli
	rep	lodsw
	sti

	inc	dx
	cmp	word ptr es:[tc], 10
	jb	next1
	mov	es:[count0L], dx
	push	es
	pop	ds
	pop	es
}
	_dos_setvect(0x1c, org_int1ch);

	ntc = tc;
/*	while (ntc == tc);
	while (tc == 1);
	
_asm {
	mov	ax, [segaddr]
	push	es
	mov	es, ax
	xor	dx, dx
next2:
	mov	cx, 100
	
	mov	word ptr es:0, ax
	rep	movsw

	inc	dx
	cmp	word ptr [tc], 0
	je	next2
	mov	[count1L], dx
	pop	es
}*/

	count0 = count0H;
	count0 <<= 16;
	count0 += (unsigned long)count0L;/*
	count1 = count1H;
	count1 <<= 16;
	count1 += (unsigned long)count1L;
	
	printf("%04X %04X, %04X %04X\n", count0H, count0L, count1H, count1L);*/
	printf("ntc = %d, Count 0 = %lu\n", ntc, count0);
	
	return 0;
}