#include <iostream>
#include "include/Octal.h"

int main() {
    Octal firstNumber{'2', '3', '4'};
    Octal secondNumber{'6', '3', '4'};

    Octal thirdNumber(firstNumber.sub(secondNumber));
    thirdNumber.print(std::cout);
    return 0;
}
