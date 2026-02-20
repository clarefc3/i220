#include "morse.h"

#include <assert.h>
#include <ctype.h>
#include <limits.h>
#include <stddef.h>
#include <string.h>

typedef struct {
  char c;
  const char *code;
} TextMorse;

//<https://en.wikipedia.org/wiki/Morse_code#/media/File:International_Morse_Code.svg>
static const TextMorse char_codes[] = {
  { 'A', ".-" },
  { 'B', "-..." },
  { 'C', "-.-." },
  { 'D', "-.." },
  { 'E', "." },
  { 'F', "..-." },
  { 'G', "--." },
  { 'H', "...." },
  { 'I', ".." },
  { 'J', ".---" },
  { 'K', "-.-" },
  { 'L', ".-.." },
  { 'M', "--" },
  { 'N', "-." },
  { 'O', "---" },
  { 'P', ".--." },
  { 'Q', "--.-" },
  { 'R', ".-." },
  { 'S', "..." },
  { 'T', "-" },
  { 'U', "..-" },
  { 'V', "...-" },
  { 'W', ".--" },
  { 'X', "-..-" },
  { 'Y', "-.--" },
  { 'Z', "--.." },

  { '1', ".----" },
  { '2', "..---" },
  { '3', "...--" },
  { '4', "....-" },
  { '5', "....." },
  { '6', "-...." },
  { '7', "--..." },
  { '8', "---.." },
  { '9', "----." },
  { '0', "-----" },

  { '\0', ".-.-." }, //AR Prosign indicating End-of-message
                     //<https://en.wikipedia.org/wiki/Prosigns_for_Morse_code>
};


/** Return NUL-terminated morse code string (like "..--") for char
 *  c. Returns NULL if there is no code for c.
 */
static const char *
char_to_morse(Byte c) {
  for (int i = 0; i < sizeof(char_codes)/sizeof(char_codes[0]); i++) {
    if (char_codes[i].c == c) return char_codes[i].code;
  }
  return NULL;
}


/** Given a NUL-terminated morse code string (like "..--") for a
    single char, return the corresponding char. Returns < 0 if code is
    invalid.
 */
static int
morse_to_char(const char *code) {
  for (int i = 0; i < sizeof(char_codes)/sizeof(char_codes[0]); i++) {
    if (strcmp(char_codes[i].code, code) == 0) return char_codes[i].c;
  }
  return -1;
}

#include "inlines.h"

/** Given an array of Bytes, a bit index is the offset of a bit
 *  in the array (with MSB having offset 0).
 *
 *  Given a bytes[] array and some bitOffset, and assuming that
 *  BITS_PER_BYTE is 8, then (bitOffset >> 3) represents the index of
 *  the byte within bytes[] and (bitOffset & 0x7) gives the bit-index
 *  within the byte (MSB represented by bit-index 0) and .
 *
 *  For example, given array a[] = {0xB1, 0xC7} which is
 *  { 0b1011_0001, 0b1100_0111 } we have the following:
 *
 *     Bit-Offset   Value
 *        0           1
 *        1           0
 *        2           1
 *        3           1
 *        4           0
 *        5           0
 *        6           0
 *        7           1
 *        8           1
 *        9           1
 *       10           0
 *       11           0
 *       12           0
 *       13           1
 *       14           1
 *       15           1
 *
 */


/** Return a mask for a Byte with the single bit at bitIndex set to 1,
 *  all other bits set to 0.  Note that bitIndex == 0 represents the
 *  MSB, bitIndex == 1 represents the next significant bit and so on.
 *
 *  For example, if bitIndex == 0, then it should return 0x80 if
 *  BITS_PER_BYTE == 8 but 0x8000 if BITS_PER_BYTE == 16.  If bitIndex
 *  == 2, then it should return 0x20 if BITS_PER_BYTE == 8 but 0x2000
 *  if BITS_PER_BYTE == 16. Note that the code should work for any
 *  value of BITS_PER_BYTE.
 */
static inline unsigned
byte_bit_mask(unsigned bitIndex)
{
  if (BITS_PER_BYTE == 8) {
	unsigned int i = 0b10000000;
	i = (i >> bitIndex); 
	return (0x00 | i); 
  }
  if (BITS_PER_BYTE == 16) { 
	unsigned int i = 0b1000000000000000; 
	i = (i >> bitIndex); 
	return (0x0000 | i); 
  }
  return 0;
}

/** Given a power-of-2 powerOf2, return log2(powerOf2) */
static inline unsigned
get_log2_power_of_2(unsigned powerOf2)
{
  int count = 0; 
  for (unsigned int i = 1; i != powerOf2; i <<= 1) { 
	  count++; 
  }
  return count;
}

/** Given a bitOffset return the bitIndex part of the bitOffset. */
static inline unsigned
get_bit_index(unsigned bitOffset)
{
  return bitOffset & (BITS_PER_BYTE - 1);
}

/** Given a bitOffset return the byte offset part of the bitOffset */
static inline unsigned
get_byte_offset(unsigned bitOffset)
{
  return bitOffset >>= (get_log2_power_of_2(BITS_PER_BYTE));
}

/** Return bit at offset bitOffset in array[]; i.e., return
 *  (bits(array))[bitOffset]
 */
static inline unsigned
get_bit_at_offset(const Byte array[], unsigned bitOffset)
{
  if ((array[get_byte_offset(bitOffset)] & (byte_bit_mask(get_bit_index(bitOffset)))) != 0) { 
	return 1; 
  }
  else { 
	return 0; 
  }
}

/** Set bit selected by bitOffset in array to bit. */
static inline void
set_bit_at_offset(Byte array[], unsigned bitOffset, unsigned bit)
{
  if ((bit == 0) && (get_bit_at_offset(array, bitOffset) == 1)) {
	array[get_byte_offset(bitOffset)] ^= (byte_bit_mask(get_bit_index(bitOffset))); 
  }
  else if ((bit == 1) && (get_bit_at_offset(array, bitOffset) == 0)) { 
	array[get_byte_offset(bitOffset)] |= (byte_bit_mask(get_bit_index(bitOffset))); 
  }
}

/** Set count bits in array[] starting at bitOffset to bit.  Return
 *  bit-offset one beyond last bit set.
 */
static inline unsigned
set_bits_at_offset(Byte array[], unsigned bitOffset,
                   unsigned bit, unsigned count)
{ 
  unsigned int i = bitOffset + count; 
  while (bitOffset < i) { 
	set_bit_at_offset(array, bitOffset, bit); 
	bitOffset++; 
  }
  return i;
}

/** Return count of run of identical bits starting at bitOffset
 *  in bytes[nBytes].
 *  Returns 0 when bitOffset outside bytes[nBytes].
 */
static inline unsigned
run_length(const Byte bytes[], unsigned nBytes, unsigned bitOffset)
{
  if (bitOffset >= (nBytes * BITS_PER_BYTE)) { 
	return 0; 
  }
  else { 
	unsigned int count = 0; 
	unsigned int bit = get_bit_at_offset(bytes, bitOffset); 
	for (unsigned int i = bitOffset; ((i < (nBytes * BITS_PER_BYTE)) && (get_bit_at_offset(bytes, i) == bit)); i++) { 
		count += 1; 
	}
	return count;
  }
}



/** Convert text[nText] into a binary encoding of morse code in
 *  morse[].  It is assumed that array morse[] is initially all zero
 *  and is large enough to represent the morse code for all characters
 *  in text[].  The result in morse[] should be terminated by the
 *  morse prosign AR.  Any sequence of non-alphanumeric characters in
 *  text[] should be treated as a *single* inter-word space.  Leading
 *  non alphanumeric characters in text are ignored.
 *
 *  Returns count of number of bytes used within morse[].
 */
int
text_to_morse(const Byte text[], unsigned nText, Byte morse[])
{
  unsigned int textIndex = 0; //to iterate through text array 
  unsigned int morseBitOffset = 0; //to edit morse array 
 
  while ((textIndex < nText) && (!isalnum(text[textIndex]))) { //skips non-alphanumerics
	textIndex++; 
  } 
  while (textIndex < nText) { //loops through rest of text[] 
	
	const char *code = char_to_morse(text[textIndex]); 
	if (code != NULL) {  //if char_to_morse returns something 
		int codeIndex = 0; // start at beginning of array 
		while (code[codeIndex] != '\0') { //loop until end of array (null character) 
			const char sym = code[codeIndex++]; //set sym = to first elem
			if (sym == '.') { //check if dot 
				morseBitOffset = set_bits_at_offset(morse, morseBitOffset, 1, 1);  
				morseBitOffset = set_bits_at_offset(morse, morseBitOffset, 0, 1);
			}
			else if (sym == '-') { //check if dash 
				morseBitOffset = set_bits_at_offset(morse, morseBitOffset, 1, 3); 
				morseBitOffset = set_bits_at_offset(morse, morseBitOffset, 0, 1); 
			}
		}
		morseBitOffset = set_bits_at_offset(morse, morseBitOffset, 0, 2);  //end ch
	}
	else { //if char_to_morse is null 
		morseBitOffset = set_bits_at_offset(morse, morseBitOffset, 0, 4); //end of word
		while ((textIndex < nText) && (!isalnum(text[textIndex]))) { //ignore non-alphanumerics at start of new word
			textIndex++; 
		}
	}
	textIndex++; 
	const char *code_end = char_to_morse('\0');  
	unsigned codeIndex = 0; 
	while (code_end[codeIndex] != '\0') { 
		char sym = code_end[codeIndex++]; 
		if (sym == '.') { 
			morseBitOffset = set_bits_at_offset(morse, morseBitOffset, 1, 1); 
			morseBitOffset = set_bits_at_offset(morse, morseBitOffset, 0, 1); 
		}
		else if (sym == '-') { 
			morseBitOffset = set_bits_at_offset(morse, morseBitOffset, 1, 3); 
			morseBitOffset = set_bits_at_offset(morse, morseBitOffset, 0, 1); 
		}
	}
	morseBitOffset = set_bits_at_offset(morse, morseBitOffset, 0, 2); 
  }
  return ((morseBitOffset + (BITS_PER_BYTE - 1))/BITS_PER_BYTE); //returns number of bytes in morse
}


/** Convert AR-prosign terminated binary Morse encoding in
 *  morse[nMorse] into text in text[].  It is assumed that array
 *  text[] is large enough to represent the decoding of the code in
 *  morse[].  Leading zero bits in morse[] are ignored.  Encodings
 *  representing word separators are output as a space ' ' character.
 *
 *  Returns count of number of bytes used within text[], < 0 on error.
 */
int
morse_to_text(const Byte morse[], unsigned nMorse, Byte text[])
{
  unsigned morseBitOffset = 0; 
  unsigned textIndex = 0; 
  unsigned maxBit = ((nMorse - 1)/BITS_PER_BYTE); 
  char charcode[5]; 
  while ((morseBitOffset < maxBit) && (get_bit_at_offset(morse, morseBitOffset) == 0)) { 
	  morseBitOffset++; 
  }
  while(morseBitOffset < maxBit) { 
	for (int i = 0; i < 5; i++) { //reset array for new char
		charcode[i] = '+'; 
	}
	for (int i = 0; i < 5; i++) { 
		unsigned int run = run_length(morse, nMorse, morseBitOffset); 
		unsigned int bit = get_bit_at_offset(morse, morseBitOffset); 
		if (bit == 0) { 
			if (run == 1) { 
				morseBitOffset++; 
			}
			else if (run == 3) { //end of char
				morseBitOffset += 3; 
				charcode[i] = '\0'; 
				text[textIndex] = morse_to_char(charcode); //translate char
				textIndex++; 
			}
			else if (run == 7) { //end of word (& char)
				morseBitOffset += 7; 
				charcode[i] = '\0'; 
				text[textIndex] = morse_to_char(charcode); //translate char
				textIndex++; 
				text[textIndex] = ' '; //add space 
				textIndex++; 
			}
			else if (run > 7) { //either end of phrase or error 
				morseBitOffset += run; 
				if (morseBitOffset >= maxBit) { 
					break; //exit bc phrase is over 
				}
				else { 
					return -1; //returns error 
				}
			}
			else { //if run !=1,3,7 but still < 7 
				if (morseBitOffset + run < maxBit) {
					return -1; //returns error 
				}
			}
		}
		run = run_length(morse, nMorse, morseBitOffset); 
		bit = get_bit_at_offset(morse, morseBitOffset); 
		if (bit == 1) { 
			if (run == 1) { 
	 			charcode[i] = '.'; 
  			}
  			else if (run == 3) { 
				charcode[i] = '-'; 
  			}
  			else if ((run != 1) && (run != 3)) { 
	  			return -1; 
  			}
		}
	}
  }
  return (int)(sizeof(text)); 
}
