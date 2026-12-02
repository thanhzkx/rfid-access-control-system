#include <stdio.h>

#include "RFID.h"
#define SDA PC1
#define SCL PC0
#define SCL_CLOCK 100000L           // T?n s? SCL 100kHz
#define LCD_I2C_ADDR (0x27 << 1)     // ??a ch? I2C c?a LCD (0x27) d?ch tr?i 1 bit
#define LCD_BACKLIGHT 0x08           // M? ?? b?t ??n n?n LCD
#define ENABLE 0b00000100            // M? t?n hi?u ENABLE
bool uid1 = 0;
bool uid2 = 0;
bool uid3 = 0;
void I2C_Init() {
	TWSR = 0x00;                               // Ch?n pre-scaler l? 1
	TWBR = 0x20;     // ??t bit rate
	TWCR = (1 << TWEN);                        // K?ch ho?t I2C (TWI)
}

void I2C_Start() {
	TWCR = (1 << TWINT) | (1 << TWSTA) | (1 << TWEN); // G?i t?n hi?u START
	while (!(TWCR & (1 << TWINT)));                   // Ch? START ho?n th?nh
}

void I2C_Stop() {
	TWCR = (1 << TWINT) | (1 << TWSTO) | (1 << TWEN); // G?i t?n hi?u STOP
}

void I2C_Write(uint8_t lcd) {
	TWDR = lcd;
	TWCR = (1 << TWINT) | (1 << TWEN);         // Ghi d? li?u
	while (!(TWCR & (1 << TWINT)));            // Ch? ghi ho?n t?t
}

void LCD_Send(uint8_t lcd) {
	I2C_Write(lcd | ENABLE | LCD_BACKLIGHT);  // G?i t?n hi?u ENABLE
	_delay_us(1);
	I2C_Write((lcd & ~ENABLE) | LCD_BACKLIGHT); // G? t?n hi?u ENABLE
	_delay_us(50);
}

void LCD_SendCmd(uint8_t cmd) {
	I2C_Start();
	I2C_Write(LCD_I2C_ADDR);                   // G?i ??a ch? I2C
	LCD_Send(cmd & 0xF0);                      // G?i n?a byte cao
	LCD_Send((cmd << 4) & 0xF0);               // G?i n?a byte th?p
	I2C_Stop();
}

void LCD_SendData(uint8_t lcd) {
	I2C_Start();
	I2C_Write(LCD_I2C_ADDR);                   // G?i ??a ch? I2C
	LCD_Send((lcd & 0xF0) | 0x01);            // G?i n?a byte cao, b?t RS
	LCD_Send(((lcd << 4) & 0xF0) | 0x01);     // G?i n?a byte th?p, b?t RS
	I2C_Stop();
}

void LCD_Init() {
	_delay_ms(50);                // ??i kh?i ??ng LCD
	LCD_SendCmd(0x02);            // Chuy?n con tr? v? ??u m?n h?nh
	LCD_SendCmd(0x28);            // Ch? ?? 4-bit, 2 d?ng, font 5x7
	LCD_SendCmd(0x0C);            // B?t m?n h?nh, t?t con tr?
	LCD_SendCmd(0x06);            // T? ??ng t?ng ??a ch? sau m?i l?n ghi
	LCD_SendCmd(0x01);            // X?a m?n h?nh
	_delay_ms(2);
}

void LCD_SendString(char *a) {
	while (*a) {
		LCD_SendData(*a++);     // G?i t?ng k? t? trong chu?i
	}
}
void sendz(uint8_t c)
{
	while(bit_is_clear(UCSRA,UDRE));// doi den khi bit UDRE = 1
	UDR = c;
}
void SPI_MasterInit(void)
{
	DDRB |= (1<<SCK_PIN)|(1<<MOSI_PIN)|(1<<SS);
	//PORTB|=(1<<MISO_PIN);
	SPCR |=	(1<<SPE)|(1<<MSTR)|(1<<SPR0);
	sbi(PORTB,SS);
}


void _SendString(char str[])
{
	int i =0;
	
	while (str[i] != 0x00)
	{
		sendz(str[i]);
		i++;
	}
}

MFRC522 abc(4,0);

int main(void)
{
	SPI_MasterInit();
	I2C_Init();                   // Kh?i t?o I2C
	LCD_Init();                   // Kh?i t?o LCD
	DDRA = 0xFF; // output
	PORTA = 0x00; // ban dau xuat 0v port A
	UBRRL = 51;                 
	UCSRC =	(1<<URSEL)|(1 << UCSZ1) | (1 << UCSZ0); // k chon UBRRch va chon mode 8bit
	UCSRB = (1 << TXEN); //EN rx,tx,ngat
	abc.begin();
	_SendString("START");
	int count = 0;
	while(1)
	{
		uint8_t status;
		uint8_t data[MAX_LEN];
				
		status = abc.requestTag(MF1_REQIDL, data);
		if (status == MI_OK) {
			_SendString("TTL");
			// B?t còi khi qu?t th?
			PORTA |= (1 << PA1); // B?t còi
			_delay_ms(500);      // Gi? còi trong 0.5 giây
			PORTA &= ~(1 << PA1); // T?t còi
			_delay_ms(500);      // gi? 0,5s
			status = abc.antiCollision(data);
			count=0;
			for (int i = 0; i < 4; i++) {
				sendz(data[i]);
				
				switch(data[i])
				{
					case 0x79:
					count++;
					break;
					
					case 0x33:
					count++;
					break;
					
					case 0x6A:
					count++;
					break;
					
					case 0x40:
					count++;
					break;
					
				}
			}
			if(count==4){
				uid1 = 1;
			}
			status = abc.antiCollision(data);
			count=0;
			for (int j = 0; j < 4; j++) {
				sendz(data[j]);
				switch(data[j])
				{
					case 0xA7:
					count++;
					break;
					
					case 0xCC:
					count++;
					break;
					
					case 0x37:
					count++;
					break;
					
					case 0xB2:
					count++;
					break;
					
				}
			}
			if(count==4){
				uid2 = 1;
			}
			status = abc.antiCollision(data);
			
			count=0;
			for (int z = 0; z < 4; z++) {
				sendz(data[z]);
				
				switch(data[z])
				{
					case 0x5F:
					count++;
					break;
					
					case 0x20:
					count++;
					break;
					
					case 0x04:
					count++;
					break;
					
					case 0x1F:
					count++;
					break;
					
				}
			}
			if(count==4){
				uid3 = 1;
			}
			if(count == 4) // co quyet dinh toan so sanh UID
			{
				sbi(PORTA,0);			// Port relay len 1
				_SendString("STOP");
				if(uid1){
					LCD_SendString("Minh Thanh");
					_delay_ms(5000);
					LCD_SendCmd(0x01);        // X?a m?n h?nh
					_delay_ms(2);             // ??i x?a ho?n t?t
					} else if(uid2){
					LCD_SendString("Thanh Son");
					_delay_ms(5000);
					LCD_SendCmd(0x01);        // X?a m?n h?nh
					_delay_ms(2);             // ??i x?a ho?n t?t
					} else if( uid3){
					LCD_SendString("Duy Dong");
					_delay_ms(5000);
					LCD_SendCmd(0x01);        // X?a m?n h?nh
					_delay_ms(2);             // ??i x?a ho?n t?t
				}
			}
			else
			{
				LCD_SendString("The Sai");
				_delay_ms(2000);
				LCD_SendCmd(0x01);        // X?a m?n h?nh
				_delay_ms(2);             // ??i x?a ho?n t?t
				count = 0;
				uid1=uid2=uid3=0;
				cbi(PORTA,0);
			}
			abc.selectTag(data);
			// Stop the tag and get ready for reading a new tag.
			abc.haltTag();
		}
			}
}