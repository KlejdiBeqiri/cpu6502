#include <iostream>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <memory>
#include <cstring>
#include <string>
#include <vector>
#include "json.hpp"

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
            case 0x69:
                ADC(memory[IMM()]);
                break;
            case 0x65:
                ADC(memory[ZPG()]);
                break;
            case 0x75:
                ADC(memory[ZPX()]);
                break;
            case 0x6D:
                ADC(memory[ABS()]);
                break;
            case 0x7D:
                ADC(memory[ABX()]);
                break;
            case 0x79:
                ADC(memory[ABY()]);
                break;
            case 0x61:
                ADC(memory[INX()]);
                break;
            case 0x71:
                ADC(memory[INY()]);
                break;
            case 0xE9:
                SBC(memory[IMM()]);
                break;
            case 0xE5:
                SBC(memory[ZPG()]);
                break;
            case 0xF5:
                SBC(memory[ZPX()]);
                break;
            case 0xED:
                SBC(memory[ABS()]);
                break;
            case 0xFD:
                SBC(memory[ABX()]);
                break;
            case 0xF9:
                SBC(memory[ABY()]);
                break;
            case 0xE1:
                SBC(memory[INX()]);
                break;
            case 0xF1:
                SBC(memory[INY()]);
                break;
            case 0x38:
                SEC();
                break;
            case 0xC9:
                CMP(memory[IMM()], A);
                break;
            case 0xC5:
                CMP(memory[ZPG()], A);
                break;
            case 0xD5:
                CMP(memory[ZPX()], A);
                break;
            case 0xCD:
                CMP(memory[ABS()], A);
                break;
            case 0xDD:
                CMP(memory[ABX()], A);
                break;
            case 0xD9:
                CMP(memory[ABY()], A);
                break;
            case 0xC1:
                CMP(memory[INX()], A);
                break;
            case 0xD1:
                CMP(memory[INY()], A);
                break;
            case 0xE0:
                CMP(memory[IMM()], X);
                break;
            case 0xE4:
                CMP(memory[ZPG()], X);
                break;
            case 0xEC:
                CMP(memory[ABS()], X);
                break;
            case 0xC0:
                CMP(memory[IMM()], Y);
                break;
            case 0xC4:
                CMP(memory[ZPG()], Y);
                break;
            case 0xCC:
                CMP(memory[ABS()], Y);
                break;
            case 0xE6:
                INC(memory[ZPG()]);
                break;
            case 0xF6:
                INC(memory[ZPX()]);
                break;
            case 0xEE:
                INC(memory[ABS()]);
                break;;
            case 0xFE:
                INC(memory[ABX()]);
                break;
            case 0xE8:
                INC(X);
                break;
            case 0xC8:
                INC(Y);
                break;
            case 0xC6:
                DEC(memory[ZPG()]);
                break;
            case 0xD6:
                DEC(memory[ZPX()]);
                break;
            case 0xCE:
                DEC(memory[ABS()]);
                break;
            case 0xDE:
                DEC(memory[ABX()]);
                break;
            case 0xCA:
                DEC(X);
                break;
            case 0x88:
                DEC(Y);
                break;
            case 0x0A:
                ASL(A);
                break;
            case 0x06:
                ASL(memory[ZPG()]);
                break;
            case 0x16:
                ASL(memory[ZPX()]);
                break;
            case 0x0E:
                ASL(memory[ABS()]);
                break;
            case 0x1E:
                ASL(memory[ABX()]);
                break;
            case 0x4A:
                LSR(A);
                break;
            case 0x46:
                LSR(memory[ZPG()]);
                break;
            case 0x56:
                LSR(memory[ZPX()]);
                break;
            case 0x4E:
                LSR(memory[ABS()]);
                break;
            case 0x5E:
                LSR(memory[ABX()]);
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

    void ADC(uint8_t memoryContent) {
        uint16_t temp = memoryContent + A + (PS & FLAG_C);
        PS &= ~(FLAG_C);

        if (temp > 0xFF) {
            PS |= FLAG_C;
        }

        setV(temp, memoryContent);

        A = temp;
        setZN(A);

    }

    void SBC(uint8_t memoryContent) {
        ADC(~memoryContent);
    }

    void SEC() {
        PS |= FLAG_C;
    }

    void CMP(uint8_t memoryContent, uint8_t myRegister) {
        PS &= ~(FLAG_C | FLAG_Z | FLAG_N);

        if (memoryContent == myRegister) PS |= FLAG_Z;
        if (memoryContent <= myRegister) PS |= FLAG_C;

        if ((myRegister - memoryContent) & 0b10000000) PS |= FLAG_N;
    }

    void INC(uint8_t &target) {
        target++;
        setZN(target);
    }

    void DEC(uint8_t &target) {
        target--;
        setZN(target);
    }

    void ASL(uint8_t &target) {
        PS = PS & ~FLAG_C | ((target & 0b10000000) >> 7);
        target <<= 1;
        setZN(target);
    }

    void LSR(uint8_t &target) {
        PS = PS & ~FLAG_C | (target & 0b00000001);
        target >>= 1;
        setZN(target);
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

    void setV(uint8_t result, uint8_t memoryContent) {
        PS &= ~FLAG_V;
        if ((result ^ A) & (result ^ memoryContent) & FLAG_N) {
            PS |= FLAG_V;
        }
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

using json = nlohmann::json;

// Real chips don't store B and bit 5 in the status register, so ignore them when comparing.
constexpr uint8_t PS_MASK = static_cast<uint8_t>(~(FLAG_B | FLAG_U));

void loadState(CPU &cpu, const json &s) {
    std::memset(cpu.memory, 0, sizeof(cpu.memory));
    cpu.PC = static_cast<uint16_t>(s["pc"].get<int>());
    cpu.SP = static_cast<uint8_t>(s["s"].get<int>());
    cpu.A  = static_cast<uint8_t>(s["a"].get<int>());
    cpu.X  = static_cast<uint8_t>(s["x"].get<int>());
    cpu.Y  = static_cast<uint8_t>(s["y"].get<int>());
    cpu.PS = static_cast<uint8_t>(s["p"].get<int>()) & PS_MASK;
    for (const auto &entry : s["ram"]) {
        cpu.memory[entry[0].get<int>()] = static_cast<uint8_t>(entry[1].get<int>());
    }
}

// Returns an empty string if the CPU matches the expected state, otherwise a description of the first mismatch.
std::string compareState(const CPU &cpu, const json &s) {
    auto check = [](const char *what, int got, int want) -> std::string {
        if (got == want) return "";
        return std::string(what) + ": got 0x" + [&] {
            char buf[32]; snprintf(buf, sizeof buf, "%X, expected 0x%X", got, want); return std::string(buf);
        }();
    };

    std::string err;
    if (!(err = check("PC", cpu.PC, s["pc"].get<int>())).empty()) return err;
    if (!(err = check("SP", cpu.SP, s["s"].get<int>())).empty()) return err;
    if (!(err = check("A",  cpu.A,  s["a"].get<int>())).empty()) return err;
    if (!(err = check("X",  cpu.X,  s["x"].get<int>())).empty()) return err;
    if (!(err = check("Y",  cpu.Y,  s["y"].get<int>())).empty()) return err;
    if (!(err = check("PS", cpu.PS & PS_MASK, s["p"].get<int>() & PS_MASK)).empty()) return err;

    for (const auto &entry : s["ram"]) {
        int addr = entry[0].get<int>();
        std::string what = "memory[0x" + [&] { char b[16]; snprintf(b, sizeof b, "%X", addr); return std::string(b); }() + "]";
        if (!(err = check(what.c_str(), cpu.memory[addr], entry[1].get<int>())).empty()) return err;
    }
    return "";
}

// Runs every test in one opcode file. Returns true if all passed.
bool runOpcode(CPU &cpu, const std::string &dir, const std::string &opcode) {
    std::ifstream file(dir + "/" + opcode + ".json");
    if (!file) {
        std::cout << opcode << ": file not found\n";
        return false;
    }
    json tests = json::parse(file);

    int passed = 0;
    for (const auto &t : tests) {
        loadState(cpu, t["initial"]);
        cpu.step();
        std::string err = compareState(cpu, t["final"]);
        if (err.empty()) {
            passed++;
        } else {
            std::cout << "FAIL " << opcode << "  " << t["name"].get<std::string>()
                      << "  ->  " << err << "\n";
            return false;   // stop at the first failure for this opcode
        }
    }
    std::cout << "PASS " << opcode << "  (" << passed << " tests)\n";
    return true;
}

int main() {
    auto cpu = std::make_unique<CPU>();   // 64 KB struct: keep it off the stack

    const std::string dir = "/Users/klejdibeqiri/CLionProjects/CPP projects/cpu6502/tests/nes6502/v1";
    const std::vector<std::string> opcodes = {
        // LDA
        // "a9", "a5", "b5", "ad", "bd", "b9", "a1", "b1",
        // // LDX
        // "a2", "a6", "b6", "ae", "be",
        // // LDY
        // "a0", "a4", "b4", "ac", "bc",
        // // STA
        // "85", "95", "8d", "9d", "99", "81", "91",
        // // STX, STY
        // "86", "96", "8e", "84", "94", "8c",
        // // transfers
        // "aa", "a8", "ba", "8a", "9a", "98",
        // // stack
        // "48", "08", "68", "28",
        // // AND
        // "29", "25", "35", "2d", "3d", "39", "21", "31",
        // // ORA
        // "09", "05", "15", "0d", "1d", "19", "01", "11",
        // // EOR
        // "49", "45", "55", "4d", "5d", "59", "41", "51",
        // // BIT
        // "24", "2c",
        // // ADC
        // "69", "65", "75", "6d", "7d", "79", "61", "71",
        // // SBC
        // "e9", "e5", "f5", "ed", "fd", "f9", "e1", "f1",
        // // SEC
        // "38"
        // // CMP
        // "c9", "c5", "d5", "cd", "dd", "d9", "c1", "d1"
        // // CPX
        // "e0", "e4", "ec"
        // // CPY
        // "c0", "c4", "cc"
        // // INC
        // "e6", "f6", "ee", "f6",
        // // INX
        // "e8",
        // // INY
        // "c8"
        // DEC
        // "c6", "d6", "ce", "de",
        // // DEX
        // "ca",
        // // DEY
        // "88"
        // ASL
        // "0a", "06", "16", "0e", "1e"
        // LSR
        "4a", "46", "56", "4e", "5e"
    };

    int failed = 0;
    for (const auto &op : opcodes) {
        if (!runOpcode(*cpu, dir, op)) failed++;
    }
    std::cout << (failed == 0 ? "All opcodes passed\n" : "Some opcodes failed\n");
    return 0;
}