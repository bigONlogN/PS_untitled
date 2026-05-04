#include <iostream>
#include <climits>
using namespace std;

int main() {
    std::cout << "음수 정수의 2의 보수 표현" << std::endl;
    std::cout << "-----------------------" << std::endl;
    // int 타입의 비트 수를 동적으로 가져옴
    const int bits = sizeof(int) * CHAR_BIT;

    for (int i = 2; i >= -10; --i) {
        // std::bitset을 사용하여 2진수 비트 표현을 출력
        std::bitset<bits> binary_representation(i);
        std::cout << "정수 " << i << ": " << binary_representation << std::endl;
    }
    std::cout << "정수 INT_MAX" << ": " << bitset<bits>(INT_MAX) << std::endl;
    std::cout << "정수 INT_MIN" << ": " << bitset<bits>(INT_MIN) << std::endl;
    return 0;
}
