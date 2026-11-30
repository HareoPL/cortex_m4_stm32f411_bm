.syntax unified     /* jednorodna nowoczesna skladnia asm */
.cpu cortex-m4
.thumb              /* zbior instukcji  */

.global main                         /* skok do etykiety loop */
.global _start

/* init .bss .data*/
.word _sidata;
.word _sdata;
.word _edata;
.word _sbss;
.word _ebss;

.section .text                      /* sekcja text - dyrektywa, informujem asm, linker ma byc umieszczony w sekcji text (skompilowany kod zrodlowy) */
.type Reset_Handler, %function      /* informujemy ze _start jest funkcja */

Reset_Handler:                      /* zaczyna sie symbol, funkcja */
ldr sp, =_estack                    /* ladowanie wskaznika stosu*/
bl _start                           /*bl instrukcja skoku do _start w tym przypadku. w tej funkcji inicjowane sa zmienne globalne   */

.section .isr_vector,"a",%progbits        /* o resecie mcu dla cortex-m decyduje pierwsze 8 bajtow pamieci flash, w skrypcie linkera napiszemy aby ta sekcja ladowala na pierwszych bajtach pamieci flash  */
.word _estack                             /* ten kawalek ma rozmiar 1 word czyli 4 bajty */
.word Reset_Handler                              /* jak wskazniki w jezyku c, adres, miejsce w pamieci. nastapi skok do funkcji main  */
