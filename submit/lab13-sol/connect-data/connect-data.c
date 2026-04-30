#include "connect-data.h"

#include <stdio.h>

void loop(void *mem_) {
  ConnectData *mem = mem_;
  int prev = mem->in;
  mem->out = prev;

  while(1) {
	  int curr = mem->in;
	  if(curr != prev) {
		  mem->out = curr;
		  prev = curr;
	  }
  }
}
