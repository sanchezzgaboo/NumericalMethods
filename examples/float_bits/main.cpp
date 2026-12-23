#include <bitset>
#include <cstdint>
#include <iostream>
#include <string>

// Prints the sign, exponent and mantissa bits of a float (IEEE 754)
void convert_to_bin(){
    float num;
    std::cout << "Enter a floating-point number: ";
    if (!(std::cin >> num)) {
        std::cerr << "Invalid input. Please enter a valid float.\n";
        return;
    }

    // Use a union to share memory between float and uint32_t
    union {
        float f;
        uint32_t u;
    } value;

    value.f = num;

    // Convert to binary string
    std::bitset<32> bits(value.u);

    // Extract IEEE 754 components
    std::string sign     = bits[31] ? "1" : "0";
    std::string exponent = bits.to_string().substr(1, 8);
    std::string mantissa = bits.to_string().substr(9);

    std::cout << "\nIEEE 754 representation of " << num << ":\n";
    std::cout << "Sign bit     : " << sign << "\n";
    std::cout << "Exponent bits: " << exponent << "\n";
    std::cout << "Mantissa bits: " << mantissa << "\n";
    std::cout << "Full binary  : " << bits << "\n";

}

int main(){
    convert_to_bin();
    return 0;
}
