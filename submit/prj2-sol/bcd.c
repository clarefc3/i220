#include "bcd.h"

#include <assert.h>
#include <ctype.h>
#include <limits.h>
#include <stdio.h>

enum {
  BCD_MASK = (1 << BCD_BITS) - 1,
};

// define utility functions here
int get_bcd_digit(Bcd num, int index) { 
	//each digit is represented by 4 bits so 
	//shift right by 4 times the index needed
	//this situates the needed digit to the least significant 
	//byte, but to get rid of all the other digits to the left, 
	//must & it with 0xf to just get last digit 
	return (num >> (index * 4)) & 0xf; 
} 

void set_bcd_digit(Bcd *num, int index, unsigned newDigit) { 
	if (newDigit < 0 || newDigit > 9) { 
		return; 
	}
	else { 
		Bcd mask = (Bcd)0xf << (index * 4); //creates mask to zero out target digit 
		*num &= ~mask; //makes target digit all 0s 
		*num |= ((Bcd)(newDigit & 0xf) << (index * 4)); 
		//shifts newDigit(first making sure only 4 bits by 
		//&ing it with 1111, then shifting it to target index byte 
		//then or this with a pointer to num to change the digit 
	}

}

//remove this line when the project is complete
//enum { TODO_ERR = -1 };

/** Set *bcd to BCD encoding of binary (which has normal binary
 * representation).
 *
 *  Examples: binary_to_bcd(0xc) => 0x12;
 *            binary_to_bcd(0xff) => 0x255
 *
 *  Return OVERFLOW_ERR if binary is too big for the Bcd type,
 *  otherwise return NO_ERR. Note that *bcd is undefined if the return
 *  value is not NO_ERR.
 */
BcdError
binary_to_bcd(Binary value, Bcd *bcd)
{
	if (sizeof(value) > sizeof(bcd)) { 
		return OVERFLOW_ERR; 
	}
	else { 
		*bcd = 0; 
		
		unsigned index = 0; //index for bcd digits 
		while (value > 0) { //repeats until value is 0 or less
			unsigned digit = value % 10; //takes least significant digit
			//of value by getting the remainder of dividing 
			//by 10(bc decimal is base 10) 
			set_bcd_digit(bcd, index, digit); //set targeted index of bcd to digit
			index++; //increment index for changing bcd 
			value /= 10; //divide value by 10 for next iteration 
				     //to get next digit 
		}
		if (index > MAX_BCD_DIGITS) { 
			return OVERFLOW_ERR; 
		}
		else { 
			return NO_ERR; 
		}
	}
}

/** Set *binary to binary encoding of BCD value bcd.
 *
 *  Examples: bcd_to_binary(0x12) => 0xc;
 *            bcd_to_binary(0x255) => 0xff
 *
 *  Returns BAD_VALUE_ERR if bcd contains a bad BCD digit, otherwise
 *  return NO_ERR.  Cannot overflow since Binary can represent larger
 *  values than Bcd.  Note that *binary is undefined if the return
 *  value is not NO_ERR.
 */
BcdError
bcd_to_binary(Bcd bcd, Binary *binary)
{
	*binary = 0; // clear binary  
	for (int i = MAX_BCD_DIGITS - 1; i >= 0; i--) { //start at the MSB 
							//and work to the right
		unsigned digit = get_bcd_digit(bcd, i); //get digit at index 
		if (digit > 9) { //if digit is out of bounds
			return BAD_VALUE_ERR; //return error 
		}
		
		*binary = (*binary * 10) + digit; 
			//multiplying binary by 10 essentially left shifts 
			////binary in a similar way to bit twiddling left shift,
			//but instead of a base 2, its base 10 
			////then add the digit from the bcd index 
	}
	return NO_ERR; //return no error
}

/** Set *bcd to BCD encoding of decimal number corresponding to string
 *  s.  Behavior undefined on overflow.  If p != NULL, sets *p to
 *  point to first non-digit char in s (as done for strtol()).
 *
 *  Return OVERFLOW_ERR if the number represented by s is too big for
 *  the Bcd type, otherwise return NO_ERR.  Note that *p and *bcd are
 *  undefined if the return value is not NO_ERR.
 */
BcdError
str_to_bcd(const char *s, const char **p, Bcd *bcd)
{
	int numDigits = 0; 
	*bcd = 0; 
	while((*s <= '9') && (*s >= '0')) {
		if (numDigits > MAX_BCD_DIGITS) {
			return OVERFLOW_ERR;
		}
		int d = *s - '0'; //gets digit from the character 
		*bcd = *bcd << 4; //shift bcd left by 4 bits(one digit) 
		set_bcd_digit(bcd, 0, d); //set LSB of bcd with digit 
		s++; //increment pointer to next character in string 
		numDigits++; //increment numDigits to watch for overflow
	}
	if (numDigits > MAX_BCD_DIGITS) { 
		return OVERFLOW_ERR; 
	}
	if (p != NULL) {
		*p = s; //point to first non-digit char in s
	}
	return NO_ERR;
}

/** Convert bcd to a NUL-terminated string in buf[] without any
 *  non-significant leading zeros.  Never write more than buf_size
 *  characters into buf.
 *
 *  Returns BAD_VALUE_ERR if bcd contains a BCD digit which is greater
 *  than 9, OVERFLOW_ERR if buf_size is not large enough for all
 *  digits and '\0' NUL, otherwise return NO_ERR.  Note that the
 *  contents of buf[] are undefined if the return value is
 *  not NO_ERR.
 *
 *  If return value is not BAD_VALUE_ERR and len != NULL, then set
 *  *len to the number of characters needed to write bcd (excluding
 *  the NUL character used to terminate strings).
 */
BcdError
bcd_to_str(Bcd bcd, char buf[], size_t buf_size, int *len)
{
	int numDigits = 0;
	
	for (int bcdIndex = 0; bcdIndex < MAX_BCD_DIGITS; bcdIndex++) { 
		unsigned digit = get_bcd_digit(bcd, bcdIndex);
		if (digit > 9) {
			return BAD_VALUE_ERR;
		}
		else {
			numDigits++; 
		}
	}
	if (len != NULL) {
	       if (bcd == 0) {
			*len = 1; 
	       }
	       else { 
		       *len = numDigits; 
	       }
	}
	if ((numDigits + 1) > buf_size) {
		return OVERFLOW_ERR;
	}
	snprintf(buf, buf_size, "%" BCD_FORMAT_MODIFIER "x", bcd); 
	return NO_ERR; 
}

/** Set *sum to the BCD representation of the sum of BCD int's n and n.
 *
 *  Returns BAD_VALUE_ERR if n or m contains a BCD digit which is
 *  greater than 9, OVERFLOW_ERR on overflow, otherwise return NO_ERR.
 *  Note that *sum is undefined if the return value is not NO_ERR.
 */
BcdError
bcd_add(Bcd n, Bcd m, Bcd *sum)
{
	int currentCarry = 0; 
	for (int bcdIndex = 0; bcdIndex < MAX_BCD_DIGITS; bcdIndex++) { 
		unsigned nDigit = get_bcd_digit(n, bcdIndex); 
		unsigned mDigit = get_bcd_digit(m, bcdIndex); 
		if ((nDigit > 9) || (mDigit > 9)) { 
			return BAD_VALUE_ERR; 
		}
		else { 
			int partsum = nDigit + mDigit + currentCarry; 
			set_bcd_digit(sum, bcdIndex, partsum % 10);
			currentCarry = partsum / 10; 
			if ((bcdIndex == MAX_BCD_DIGITS - 1) && (currentCarry != 0)) { 
					return OVERFLOW_ERR; 
			}
		}
	}
	return NO_ERR; 

}

/** Set *bcd to the BCD representation of the result of multiplying 
 *  Bcd value n by BCD digit bcd_digit (in [0, 9]). 
 *
 *  Return BAD_VALUE_ERR if n or bcd_digit contains a BCD digit which
 *  is greater than 9, OVERFLOW_ERR on overflow, otherwise return
 *  NO_ERR. 
 */
static BcdError bcd_multiply_digit(Bcd n, unsigned bcd_digit, Bcd *bcd) {
	//check bcd_digit has a valid digit 
	if (bcd_digit > 9) {
		return BAD_VALUE_ERR; 
	}
	//check each digit in n is a digit 
	for (int i = 0; i < MAX_BCD_DIGITS; i++) {
		if (get_bcd_digit(n, i) > 9) {
			return BAD_VALUE_ERR; 
		}
	}
	int currentCarry = 0; 
	for (int i = 0; i < MAX_BCD_DIGITS; i++) {
		unsigned nDigit = get_bcd_digit(n, i); 
		int partProduct = (nDigit * bcd_digit) + currentCarry; 
		set_bcd_digit(bcd, i, partProduct % 10); 
		currentCarry = partProduct / 10; 
		if ((i == MAX_BCD_DIGITS - 1) && (currentCarry != 0)) { 
			return OVERFLOW_ERR; 
		}
	}
	return NO_ERR; 
}

/** Set *prod to the BCD representation of the product of BCD int's n and m.
 *
 *  Returns BAD_VALUE_ERR if n or m contains a BCD digit which is
 *  greater than 9, OVERFLOW_ERR on overflow, otherwise return NO_ERR.
 *  Note that *prod is undefined if the return value is not NO_ERR.
 */
BcdError
bcd_multiply(Bcd n, Bcd m, Bcd *prod)
{
	Bcd prevProd = 0; 
	Bcd *prevPoint = &prevProd; 
	Bcd partProd = 0;
	Bcd *partPoint = &partProd; 

	for (int i = 0; i < MAX_BCD_DIGITS; i++) {
		unsigned nDigit = get_bcd_digit(n, i); 
		unsigned mDigit = get_bcd_digit(m, i); 
		if ((nDigit > 9) || (mDigit > 9)) {
			return BAD_VALUE_ERR; 
		}
		else {
			if (i == 0) {
				if (bcd_multiply_digit(n, mDigit, prevPoint) == OVERFLOW_ERR) { 
					return OVERFLOW_ERR;
				}
			}
			else {
				if (bcd_multiply_digit(n, mDigit, partPoint) == OVERFLOW_ERR) { 
					return OVERFLOW_ERR; 
				}
				bcd_add(prevProd, (partProd << 4), prevPoint);
			}
		}
	}
	*prod = prevProd;
	return NO_ERR; 
}
