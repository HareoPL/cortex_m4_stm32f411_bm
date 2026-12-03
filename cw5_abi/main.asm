
main.o:     file format elf32-littlearm


Disassembly of section .text:

00000000 <add>:
   0:	b480      	push	{r7}
   2:	b085      	sub	sp, #20
   4:	af00      	add	r7, sp, #0
   6:	6078      	str	r0, [r7, #4]
   8:	6039      	str	r1, [r7, #0]
   a:	687a      	ldr	r2, [r7, #4]
   c:	683b      	ldr	r3, [r7, #0]
   e:	4413      	add	r3, r2
  10:	60fb      	str	r3, [r7, #12]
  12:	68fb      	ldr	r3, [r7, #12]
  14:	4618      	mov	r0, r3
  16:	3714      	adds	r7, #20
  18:	46bd      	mov	sp, r7
  1a:	bc80      	pop	{r7}
  1c:	4770      	bx	lr

0000001e <main>:
  1e:	b580      	push	{r7, lr}
  20:	b084      	sub	sp, #16
  22:	af00      	add	r7, sp, #0
  24:	f64d 63ad 	movw	r3, #57005	@ 0xdead
  28:	60fb      	str	r3, [r7, #12]
  2a:	f64b 63ef 	movw	r3, #48879	@ 0xbeef
  2e:	60bb      	str	r3, [r7, #8]
  30:	68b9      	ldr	r1, [r7, #8]
  32:	68f8      	ldr	r0, [r7, #12]
  34:	f7ff fffe 	bl	0 <add>
  38:	4603      	mov	r3, r0
  3a:	607b      	str	r3, [r7, #4]
  3c:	68fb      	ldr	r3, [r7, #12]
  3e:	3301      	adds	r3, #1
  40:	60fb      	str	r3, [r7, #12]
  42:	68bb      	ldr	r3, [r7, #8]
  44:	3301      	adds	r3, #1
  46:	60bb      	str	r3, [r7, #8]
  48:	68b9      	ldr	r1, [r7, #8]
  4a:	68f8      	ldr	r0, [r7, #12]
  4c:	f7ff fffe 	bl	0 <add>
  50:	4603      	mov	r3, r0
  52:	607b      	str	r3, [r7, #4]
  54:	e7fe      	b.n	54 <main+0x36>
