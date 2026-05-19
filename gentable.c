
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

#include <stdio.h>
#include <stdlib.h>

int countones(uint8_t x) {
uint8_t m = 1;
    int cnt = 0;
    while( m ) {
        if( (m&x) != 0 ) {
            cnt++;
        }
        m<<=1;
    }
    return cnt;
}
int
main (int argc, char *argv[])
{
    printf("uint8_t paritytable[] = {\n");
    for(int i=0;i<256;i++) {
        int k = countones(i);
        k %= 2;
        printf("    %1d,   // 0b%08b = 0x%02X\n",k,i,i);
    }
    printf("};\n");
    printf("uint32_t paritytable[] = {\n");
    uint32_t m = 1;
    uint32_t p = 0;
    for(int i=0;i<256;i++) {
        int k = countones(i);
        k %= 2;
        if( k ) {
            p |= m;
        }
        m <<= 1;
        if( m == 0 ) {
            printf("    0b%032b,   // 0x%02X -> 0x%02X\n",p,i-31,i);
            m = 1;
            p = 0;
        }
    }
    printf("};\n");
    return 0;
}
