#include <iostream>

//Showing some of my arm-fu -- unfortunately this homebrew app runs at exception level 0 so I cannot do too much magic :(
//Souce: https://developer.arm.com/documentation/ddi0601/2021-06/AArch64-Registers/CNTPCT-EL0--Counter-timer-Physical-Count-register
static inline volatile uint64_t get_arm64_system_tick(void) {
    uint64_t ticks;
    __asm__ __volatile__ ("MRS %x[data], CNTPCT_EL0" : [data] "=r" (ticks));
    return ticks;
}

//Source: https://developer.arm.com/documentation/ddi0601/2026-03/AArch64-Registers/RNDRRS--Random-Number-Full-Entropy
static inline volatile uint64_t get_rndrrs_special_arm_register_value(void) {
    uint64_t seed;
    __asm__ __volatile__ ("MRS %x[data], RNDRRS" : [data] "=r" (seed));
    return seed;
}


int main(int arguments_size, char **arguments) {
    std::cout << "Hola manzana!" << std::endl 
        << "CNTPCT_EL0=" << get_arm64_system_tick() << std::endl;
        //<< "ARM Hardware Entropy Value: " << get_rndrrs_special_arm_register_value() << std::endl;

    return 0;
}