#ifndef CMSIS_HELPER_H_
#define CMSIS_HELPER_H_

#define FILL_REG(REG, BITS, VAL) {						\
	REG &= ~BITS;										\
	REG |= ((VAL << BITS##_Pos) & BITS);				\
}
         

#endif  /* CMSIS_HELPER_H_ */
