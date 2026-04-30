#include "busy-data.h"

#include <stdio.h>

void loop(void *mem_) {
	BusyData *mem = mem_;
	int prev = mem->data;
	while(1) { 
		int curr = mem->data; 
		if (curr != prev) {
			printf("on\n"); 
			fflush(stdout);
		}
		else {
			printf("off\n");
			fflush(stdout);
		}
	}
}
