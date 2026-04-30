#include "scan-keys.h"

#include <ctype.h>
#include <stdio.h>

#include <unistd.h>

void loop(void *mem_) {
	ScanKeys *mem = mem_;
	static char keypad[4][3] = {
		{'1', '2', '3'},
		{'4', '5', '6'}, 
		{'7', '8', '9'}, 
		{'*', '0', '#'}
	};
	do {
		pause();
		int row = __builtin_ctz(mem->row);
		int col = __builtin_ctz(mem->col);
		mem->out = keypad[row][col];
	}
	while(1);
}
