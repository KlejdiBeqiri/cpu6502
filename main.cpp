#include <iostream>
#include <cstdint>

constexpr uint8_t FLAG_C = 1 << 0;
constexpr uint8_t FLAG_Z = 1 << 1;
constexpr uint8_t FLAG_I = 1 << 2;
constexpr uint8_t FLAG_D = 1 << 3;
constexpr uint8_t FLAG_B = 1 << 4;
constexpr uint8_t FLAG_U = 1 << 5;
constexpr uint8_t FLAG_V = 1 << 6;
constexpr uint8_t FLAG_N = 1 << 7;

constexpr uint16_t STACK_BASE = 0x0100;

struct CPU {
    uint8_t A, X, Y;  //registers
    uint8_t PS; //processor status
    uint8_t SP; //stack pointer
    uint16_t PC;  //program counter

    uint8_t memory[64 * 1024];

    uint8_t fetch() {
        const uint8_t temp = memory[PC];
        PC++;
        return temp;
    }

    void step() {
        uint8_t opcode = fetch();
        switch (opcode) {
            case 0xA9:
                LD(IMM(), A);
                break;
            case 0xA5:
                LD(ZPG(), A);
                break;
            case 0xB5:
                LD(ZPX(), A);
                break;
            case 0xAD:
                LD(ABS(), A);
                break;
            case 0xBD:
                LD(ABX(), A);
                break;
            case 0xB9:
                LD(ABY(), A);
                break;
            case 0xA1:
                LD(INX(), A);
                break;
            case 0xB1:
                LD(INY(), A);
                break;
            case 0xA2:
                LD(IMM(), X);
                break;
            case 0xA6:
                LD(ZPG(), X);
                break;
            case 0xB6:
                LD(ZPY(), X);
                break;
            case 0xAE:
                LD(ABS(), X);
                break;
            case 0xBE:
                LD(ABY(), X);
                break;
            case 0xA0:
                LD(IMM(), Y);
                break;
            case 0xA4:
                LD(ZPG(), Y);
                break;
            case 0xB4:
                LD(ZPX(), Y);
                break;
            case 0xAC:
                LD(ABS(), Y);
                break;
            case 0xBC:
                LD(ABX(), Y);
                break;
            case 0x85:
                STR(ZPG(), A);
                break;
            case 0x95:
                STR(ZPX(), A);
                break;
            case 0x8D:
                STR(ABS(), A);
                break;
            case 0x9D:
                STR(ABX(), A);
                break;
            case 0x99:
                STR(ABY(), A);
                break;
            case 0x81:
                STR(INX(), A);
                break;
            case 0x91:
                STR(INY(), A);
                break;
            case 0x86:
                STR(ZPG(), X);
                break;
            case 0x96:
                STR(ZPY(), X);
                break;
            case 0x8E:
                STR(ABS(), X);
                break;
            case 0x84:
                STR(ZPG(), Y);
                break;
            case 0x94:
                STR(ZPX(), Y);
                break;
            case 0x8C:
                STR(ABS(), Y);
                break;
            case 0xAA:
                TA(X, A);
                break;
            case 0xA8:
                TA(Y, A);
                break;
            case 0xBA:
                TA(X, SP);
                break;
            case 0x8A:
                TA(A, X);
                break;
            case 0x9A:
                TXS(SP, X);
                break;
            case 0x98:
                TA(A, Y);
                break;
            case 0x48: // PHA
                push(A);
                break;
            case 0x08: // PHP
                push(PS | FLAG_B | FLAG_U);
                break;
            case 0x68: // PLA
                A = pull();
                setZN(A);
                break;
            case 0x28: { // PLP
                uint8_t pulled = pull();
                PS = (PS & (FLAG_B | FLAG_U)) | (pulled & ~(FLAG_B | FLAG_U));
                break;
            }
            case 0x29:
                AND(memory[IMM()]);
                break;
            case 0x25:
                AND(memory[ZPG()]);
                break;
            case 0x35:
                AND(memory[ZPX()]);
                break;
            case 0x2D:
                AND(memory[ABS()]);
                break;
            case 0x3D:
                AND(memory[ABX()]);
                break;
            case 0x39:
                AND(memory[ABY()]);
                break;
            case 0x21:
                AND(memory[INX()]);
                break;
            case 0x31:
                AND(memory[INY()]);
                break;
            case 0x49:
                EOR(memory[IMM()]);
                break;
            case 0x45:
                EOR(memory[ZPG()]);
                break;
            case 0x55:
                EOR(memory[ZPX()]);
                break;
            case 0x4D:
                EOR(memory[ABS()]);
                break;
            case 0x5D:
                EOR(memory[ABX()]);
                break;
            case 0x59:
                EOR(memory[ABY()]);
                break;
            case 0x41:
                EOR(memory[INX()]);
                break;
            case 0x51:
                EOR(memory[INY()]);
                break;
            case 0x09:
                ORA(memory[IMM()]);
                break;
            case 0x05:
                ORA(memory[ZPG()]);
                break;
            case 0x15:
                ORA(memory[ZPX()]);
                break;
            case 0x0D:
                ORA(memory[ABS()]);
                break;
            case 0x1D:
                ORA(memory[ABX()]);
                break;
            case 0x19:
                ORA(memory[ABY()]);
                break;
            case 0x01:
                ORA(memory[INX()]);
                break;
            case 0x11:
                ORA(memory[INY()]);
                break;
            case 0x24:
                BIT(memory[ZPG()]);
                break;
            case 0x2C:
                BIT(memory[ABS()]);
                break;
            default:
                std::cerr << "Unknown opcode 0x" << std::hex << (int)opcode
                          << " at 0x" << (int)static_cast<uint16_t>(PC - 1)
                          << std::dec << "\n";
                break;
        }
    }

    void LD(uint16_t address, uint8_t &myRegister) {
        myRegister = memory[address];
        setZN(myRegister);
    }

    void TA(uint8_t &target, uint8_t source) {
        target = source;
        setZN(target);
    }

    void TXS(uint8_t &target, uint8_t source) {
        target = source;
    }

    void STR(const uint16_t address, const uint8_t &myRegister) {
        memory[address] = myRegister;
    }

    void push(uint8_t value) {
        memory[static_cast<uint16_t>(STACK_BASE + SP)] = value;
        SP--;
    }

    uint8_t pull() {
        SP++;
        return memory[static_cast<uint16_t>(STACK_BASE + SP)];
    }

    void AND(uint8_t memoryContent) {
        A = A & memoryContent;
        setZN(A);
    }

    void EOR(uint8_t memoryContent) {
        A = A ^ memoryContent;
        setZN(A);
    }

    void ORA(uint8_t memoryContent) {
        A = A | memoryContent;
        setZN(A);
    }

    void BIT(uint8_t memoryContent) {
        PS &= ~(FLAG_V | FLAG_N | FLAG_Z);
        PS = PS | (memoryContent & 0b11000000);

        if ((A & memoryContent) == 0) {
            PS |= FLAG_Z;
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

    uint16_t IMM() {
        uint16_t address = PC;
        PC++;
        return address;
    }

    uint16_t ZPG() {
        return fetch();
    }

    uint16_t ZPX() {
        return static_cast<uint8_t>(fetch() + X);
    }

    uint16_t ZPY() {
        return static_cast<uint8_t>(fetch() + Y);
    }

    uint16_t ABS() {
        return wordAddress();
    }

    uint16_t ABX() {
        return static_cast<uint16_t>(wordAddress() + X);
    }

    uint16_t ABY() {
        return static_cast<uint16_t>(wordAddress() + Y);
    }

    uint16_t INX() {
        uint8_t temp = fetch() + X;
        return memory[static_cast<uint8_t>(temp + 1)] << 8 | memory[temp];
    }

    uint16_t INY() {
        uint16_t temp = fetch();
        temp = memory[temp] | memory[static_cast<uint8_t>(temp + 1)] << 8;
        temp += Y;
        return temp;
    }
};

int main() {
    CPU cpu{};

    return 0;
}