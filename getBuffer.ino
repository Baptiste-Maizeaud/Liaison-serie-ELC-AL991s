char getBuffer(void)
{
char data;
while (rx_counter0==0); // attendre un caractère dans le buffer
data=rx_buffer0[rx_rd_index0++];
if (rx_rd_index0 == RX_BUFFER_SIZE0) rx_rd_index0=0;
cli();
--rx_counter0;
sei();
return data;
}