//UART
int uart_getc();
void uart_putc(char c);
void uart_init();

//printf
void printlng(long int val, int base);
void printptr(void *ptr);
void printf(const char *s, ...);
void panic(char *s);

//variadics (teste)
int perimetro(int lados, ...);

//memória
void memory_init();

//chamada de sistemas
void ola();
void write(char *s, int nbytes);
int sleep(int segundos);