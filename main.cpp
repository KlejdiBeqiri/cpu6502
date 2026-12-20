#include <iostream>
#include <cstdint>

constexpr uint8_t FLAG_C = 1 << 0;
constexpr uint8_t FLAG_Z = 1 << 1;
constexpr uint8_t FLAG_I = 1 << 2;
constexpr uint8_t FLAG_D = 1 << 3;
constexpr uint8_t FLAG_B = 1 << 4;
constexpr uint8_t FLAG_V = 1 << 6;
constexpr uint8_t FLAG_N = 1 << 7;

struct CPU {
    uint8_t A, X, Y;  //registers
    uint8_t PS; //processor status
    uint8_t SP; //stack pointer
    uint16_t PC;  //program counter

    uint8_t memory[64 * 1024];

    uint8_t fetch() {
        uint8_t temp = memory[PC];
        PC++;
        return temp;
    }

    void step() {
        switch (fetch()) {
            case 0xA9:
                A = fetch();
                setZN(A);
                break;
            case 0xA5:
                A = memory[fetch()];
                setZN(A);
                break;
            case 0xA2:
                X = fetch();
                setZN(X);
                break;
            case 0xA0:
                Y = fetch();
                setZN(Y);
                break;
            case 0xB5: {
                A = memory[static_cast<uint8_t>(fetch() + X)];
                setZN(A);
                break;
            }
            case 0xAD:
                A = memory[wordAddress()];
                setZN(A);
                break;
            case 0xBD:
                A = memory[static_cast<uint16_t>(wordAddress() + X)];
                setZN(A);
                break;
            case 0xB9:
                A = memory[static_cast<uint16_t>(wordAddress() + Y)];
                setZN(A);
                break;
            case 0xA1: {
                uint8_t temp = fetch() + X;
                A = memory[memory[static_cast<uint8_t>(temp + 1)] << 8 | memory[temp]];
                setZN(A);
                break;
            }
            case 0xB1: {
                uint16_t temp = fetch();
                temp = memory[temp] | memory[static_cast<uint8_t>(temp + 1)] << 8;
                temp += Y;
                A = memory[temp];
                setZN(A);
                break;
            }
            default:
                break;
        }
    }

    uint16_t wordAddress() {
        uint16_t address = fetch();
        address |= fetch() << 8;
        return address;
    }

    void setZN(uint8_t myRegister) {
        PS &= ~(FLAG_Z | FLAG_N);
        if (myRegister == 0) PS = PS | FLAG_Z;
        if (myRegister & 0x80) PS = PS | FLAG_N;
    }
};

int main() {
    CPU cpu{};

    return 0;
}