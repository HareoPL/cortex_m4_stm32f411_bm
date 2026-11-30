.syntax unified     /* jednorodna nowoczesna skladnia asm */
.cpu cortex-m4
.thumb              /* zbior instukcji  */

.global _start      /* dyrektywa global - zewnetrzna funkcja, symbole */

.section .text              /* sekcja text - dyrektywa, informujem asm, linker ma byc umieszczony w sekcji text (skompilowany kod zrodlowy) */
.type _start, %function     /* informujemy ze _start jest funkcja */

_start:                     /* zaczyna sie symbol, funkcja */
loop:
    b loop                  /* skok do etykiety loop */

.section .isr_vector,"a",%progbits        /* o resecie mcu dla cortex-m decyduje pierwsze 8 bajtow pamieci flash, w skrypcie linkera napiszemy aby ta sekcja ladowala na pierwszych bajtach pamieci flash  */
.word _estack                             /* ten kawalek ma rozmiar 1 word czyli 4 bajty */
.word _start                              /* jak wskazniki w jezyku c, adres, miejsce w pamieci. nastapi skok do funkcji _start  */
