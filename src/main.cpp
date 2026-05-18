#include <iostream>
#include <sys/sysctl.h>
#include <thread>

//Showing some of my arm-fu -- unfortunately this homebrew app runs at exception level 0 so I cannot do too much magic :(
//Souce: https://developer.arm.com/documentation/ddi0601/2021-06/AArch64-Registers/CNTPCT-EL0--Counter-timer-Physical-Count-register
static inline uint64_t get_arm64_system_tick(void) {
    uint64_t ticks;
    asm("MRS %x[data], CNTPCT_EL0" : [data] "=r" (ticks));
    return ticks;
}

//Source: https://developer.arm.com/documentation/ddi0601/2026-03/AArch64-Registers/RNDRRS--Random-Number-Full-Entropy
static inline uint64_t get_rndrrs_special_arm_register_value(void) {
    uint64_t seed;
    asm("MRS %x[data], RNDRRS" : [data] "=r" (seed));
    return seed;
}

bool is_hardware_random_supported(void) {
    int is_feat_rng_set{0};
    size_t size = sizeof(is_feat_rng_set);
    if (-1 == sysctlbyname("hw.optional.arm.FEAT_RNG", &is_feat_rng_set, &size, nullptr, 0)) {
        return false;
    }
    return is_feat_rng_set == 1;
}


int main(int arguments_size, char **arguments) {
    uint64_t ticks_since_last_reset = get_arm64_system_tick();
    std::cout << "Hola manzana!" << std::endl 
        << "CNTPCT_EL0=" << ticks_since_last_reset << " ticks since last CPU reset..." << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(1));
    uint64_t difference = (get_arm64_system_tick() - ticks_since_last_reset);
    double cpu_frequency = ((1000 * difference) / (1000000000.0));
    std::cout << "Estimated CPU speed based on ARM assembly magic: " << cpu_frequency << " Ghz" << std::endl;
    std::cout << ((difference) / 60.0 / 60.0 / 24.0 )  << " days since last reboot" << std::endl;
    std::cout << "This ARM MAC supports FEAT_RNG? " << (is_hardware_random_supported() ? "yes" : "no") << std::endl;
    //std::cout << "RNDRRS gave out the following hardware entropy seed: " << get_rndrrs_special_arm_register_value() << std::endl; 
    return 0;
}