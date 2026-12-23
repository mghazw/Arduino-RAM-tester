#define maskA 0x55
#define maskCL 0xaa
#define maskD 0x80
#define maskG 0x02
#define maskB 0x0a
const uint8_t tableA[16] = {
    0b00000000,
    0b00000001,
    0b00000100, 
    0b00000101, 
    0b00010000,
    0b00010001,
    0b00010100,
    0b00010101,
    0b01000000,
    0b01000001,
    0b01000100,
    0b01000101,
    0b01010000,
    0b01010001,
    0b01010100,
    0b01010101 
};
const uint8_t tableCL[16] = {
    0b00000000,
    0b10000000,
    0b00100000,
    0b10100000,
    0b00001000,
    0b10001000,
    0b00101000,
    0b10101000,
    0b00000010,
    0b10000010,
    0b00100010,
    0b10100010,
    0b00001010,
    0b10001010,
    0b00101010,
    0b10101010
};
const uint8_t tableD[2] = {
    0b00000000,
    0b10000000
};
const uint8_t tableG[2] = {
    0b00000000,
    0b00000010
};
const uint8_t tableB[4] = {
    0b00000000,
    0b00001000,
    0b00000010,
    0b00001010
};
 
class RAMP{
    private:
    public:
        uint16_t faultCount;
        uint8_t payload;
        void loadPayload(){
            PORTF = this->payload;
        }
        void writeall(){
            DDRF = 0xff;
            this->payload = 0;
            for (uint8_t high = 0; high < 128; high++){
                PORTD = (PORTD & ~maskD) | tableD[(high)  & 0x01];
                PORTG = (PORTG & ~maskG) | tableG[((high) >> 1)  & 0x01];
                PORTL = (PORTL & ~maskCL) | tableCL[((high) >> 2)  & 0x0f];
                PORTB = (PORTB & ~maskB) | tableB[((high) >> 6)  & 0x01];
                for (uint8_t mid = 0; mid < 16; mid++) {        
                    PORTC = tableCL[mid];
                    for (uint8_t low = 0; low < 16; low++) {
                        PORTA = tableA[low];
                        PORTF = this->payload;
                        PORTK = 0b00000100; 
                        this->payload = (this->payload < 250)? this->payload + 1 : 0; 
                        PORTK = 0b00000110;     
                    }
                }
            }
            PORTK = 0b00000111;  //all off 
        }
        void readall(){
            this->faultCount = 0;
            this->payload = 0;
            DDRF = 0x00;
            PORTF = 0xFF;
            PORTK = 0b00000010;
            for (uint8_t high = 0; high < 128; high++){
                PORTD = (PORTD & ~maskD) | tableD[(high)  & 0x01];
                PORTG = (PORTG & ~maskG) | tableG[((high) >> 1)  & 0x01];
                PORTL = (PORTL & ~maskCL) | tableCL[((high) >> 2)  & 0x0f];
                PORTB = (PORTB & ~maskB) | tableB[((high) >> 6)  & 0x01];
                for (uint8_t mid = 0; mid < 16; mid++) {        
                    PORTC = tableCL[mid];
                    for (uint8_t low = 0; low < 16; low++) {
                        PORTA = tableA[low];
                        __asm__ __volatile__("nop\n\tnop\n\t");
                        if(PINF != payload) this->faultCount++;
                        this->payload = (this->payload < 250)? this->payload + 1 : 0;
                    }
                }
            }
            PORTK = 0b00000111;  //all off 
            Serial.print(faultCount);
            Serial.println(" faults out of 32768 tested");
        }
};
void setup(){
    Serial.begin(115200);
    
    //sets all of port F to output 
    PORTK = 0x07;
    DDRK = 0x07;
    //lowest bit first
    DDRA = 0b01010101; //sets 22,24,26,28 output 
    DDRC = 0b10101010; //sets 36,34,32,30 output 
    DDRD |= 0b10000000; //sets 38 output, didnt want to accidentally mess with serial stuff
    DDRG |= 0b00000010; //sets 40 output
    DDRL = 0b10101010; //sets 48,46,44,42 output
    DDRB = 0b00001010; //sets 50 and 52 output
    Serial.println("This program is designed to diagnose ram issues with the 62256");
    Serial.println("This program is intended to be exhaustive, testing every single bit");
    RAMP ramp;
    ramp.writeall();
    ramp.readall();
}
 
void loop(){
}