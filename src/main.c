#include <stdio.h>
#include <math.h>
#include <stdint.h>

#define BITS_16 0xFFFF

//INDUSTRY STANDARD
// int32_t (your Q16.16) for everything inside modulator, filter, dac, upconverter, pa, lna, downconverter, adc, and demodulator.

// int64_t for the intermediate multiply/accumulate steps inside those blocks.

// uint32_t / uint8_t only for the raw packed bitstream, bitmasks, and phase accumulator / buffer indices.


// Using Q16.16 math, first 16 bits are integeres, last 16 bits are decimals, 
// together makes 32 bits when adding but makes 64 bits when multiplying, so 
// need to sotre value in 64 bit variable first and then move it to 32 bit to truncate it. 

int main()
{
    // 1.50 = 1 + 0.50 (0x8000 is 32768 / 65536)
    //shift 1 into upper 16 bits: 0x00010000
    //0x8000 = 32768-> which is half of 65536 so this represents 0.5
    //OR them to make a = 0x00018000
    uint32_t a = (1u << 16) | 0x8000u;// a = 1.5

    // 2.75 = 2 + 0.75 (0xC000 is 49152 / 65536)
    uint32_t b = (2u << 16) | 0xC000u;// b = 2.75

    //adds a and b as bits
    uint32_t sum = a + b;

    uint32_t int_part  = sum >> 16; //first 16 bits are the integer part
    uint32_t frac_part = sum & 0xFFFFu; //last 16 bits are the decimal part

    printf("Raw hex:  0x%08X\n", sum);
    printf("Integer:  %u\n", int_part);
    printf("Fraction: %u / 65536 (%.4f)\n", frac_part, (double)frac_part / 65536.0);
    printf("Unsigned Output: %u", sum);

    return 0;
}