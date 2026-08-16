#include <stdio.h>

unsigned int set_bit(unsigned int x, int j) {
    unsigned int mask = 1u << j;
    x |= mask;
    return x;
}

unsigned int clear_bit(unsigned int x, int j) {
    unsigned int mask = 1u << j;
    x &= ~mask;
    return x;
}

unsigned int toggle_bit(unsigned int x, int j) {
    unsigned int mask = 1u << j;
    x ^= mask;
    return x;
}

unsigned int test_bit(unsigned int x, int j) {
    unsigned int mask = 1u << j;
    if ( x & mask )
        return 1;
    else
        return 0;

}

int count_set_bits(unsigned int x) {
    int  count=0;
    while (x) {
        x &= x-1;
        count++;
    }
    return count;
}

void print_binary(unsigned int x) {
    int i;
    for (i=31; i>=0; i--) {
        if (x & 1u << i)
            printf("1");
        else
            printf("0");
    }
    printf("\n");
}

unsigned int get_mode(unsigned int x) {
    unsigned int mask = 7;
    return (x >>0 & mask);
}

unsigned int get_speed(unsigned int x) {
    unsigned int mask = 7;
    return (x >>3 & mask);
}

unsigned int get_temp(unsigned int x) {
    unsigned int mask = 15;
    return (x >> 6 &mask);
}
unsigned int pack_status(unsigned int mode,
                         unsigned int speed,
                         unsigned int temp) {
    unsigned int x=0;
    x = (mode &7) | ((speed &7) <<3) | ((temp &15) <<6);
    return x;
}
int main() {
    unsigned int x = 10; // 1010
    unsigned int a = 811;
    unsigned int packed = pack_status(7, 7, 15);
    printf("%d\n", set_bit(x, 0)); // 1011 -> 11
    printf("%d\n", clear_bit(x, 3)); // 0010 ->2
    printf("%d\n", toggle_bit(x, 1)); // 1000 -> 8
    printf("%d\n", test_bit(x, 2)); // 1010 -> 0
    print_binary(x);
    printf("%d\n",count_set_bits(x));
    printf("%d\n",count_set_bits(55));
    print_binary(55);
    printf("mode = %u\n", get_mode(a));
    printf("speed = %u\n", get_speed(a));
    printf("temp = %u\n", get_temp(a));
    printf("x = %u\n", pack_status(5,5,12));
    print_binary(pack_status(5,5,12));
    printf("x = %u\n", packed);
    print_binary(packed);

}