// C Program to implement 
// Use of getc() 

#include "utils.h"
#include "uart.h"
#include "printf.h"

int
main()
{

  uart_init(DEFAULT_UART); // init the UART before we can printf
  
  char c;
  printf("Echo - type and see it echo back:\n");
  //while (1)
  for(unsigned int i=0; i<3; i++)
    {
      c = uart_getc(DEFAULT_UART);  
      printf("Printing: %c",c);
    }
  return 0;
}