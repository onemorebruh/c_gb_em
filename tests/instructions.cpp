#include "../Registers.hpp"
#include "../CPU.hpp"
#include "../Memory.hpp"
#include "../lib/Instructions_lib.c"
#include <iostream>
#include <bitset>
using namespace std;

int main(){
    Registers& registers_test = Registers::getInstance();
    Memory&    memory_test    = Memory::getInstance();
    CPU&       cpu_test       = CPU::getInstance();

    cout << "INSTRUCTIONS" << endl;

    // ============================================================
    //  0x01 LD_BC_NN
    // ============================================================
    cout << "LD_BC_NN (basic):      ";
    registers_test.bc = 0x0000;
    LD_BC_NN(0x1234);
    if (registers_test.bc == 0x1234) cout << "PASSED" << endl;
    else cout << "FAILED (bc=0x" << hex << registers_test.bc << dec << ")" << endl;

    cout << "LD_BC_NN (FFFF):       ";
    registers_test.bc = 0x0000;
    LD_BC_NN(0xFFFF);
    if (registers_test.bc == 0xFFFF) cout << "PASSED" << endl;
    else cout << "FAILED (bc=0x" << hex << registers_test.bc << dec << ")" << endl;

    // ============================================================
    //  0x02 LD_BCP_A
    // ============================================================
    cout << "LD_BCP_A (basic):      ";
    registers_test.bc = 0xC000;
    registers_test.a  = 0x42;
    memory_test.writeByte(0xC000, 0x42);
    LD_BCP_A();
    if (memory_test.readByte(0xC000) == 0x42 && registers_test.a == 0x42) {
        cout << "PASSED" << endl;
    } else {
        cout << "FAILED (mem=0x" << hex << (int)memory_test.readByte(0xC000)
             << ", a=0x"   << (int)registers_test.a << dec << ")" << endl;
    }

    cout << "LD_BCP_A (0xFF):       ";
    registers_test.bc = 0xC001;
    registers_test.a  = 0xFF;
    memory_test.writeByte(0xC001, 0x00);
    LD_BCP_A();
    if (memory_test.readByte(0xC001) == 0xFF) cout << "PASSED" << endl;
    else cout << "FAILED (mem=0x" << hex << (int)memory_test.readByte(0xC001) << dec << ")" << endl;

    // ============================================================
    //  0x03 INC_BC
    // ============================================================
    cout << "INC_BC (basic):        ";
    registers_test.bc = 0x1234;
    INC_BC();
    if (registers_test.bc == 0x1235) cout << "PASSED" << endl;
    else cout << "FAILED (bc=0x" << hex << registers_test.bc << dec << ")" << endl;

    cout << "INC_BC (wrap):         ";
    registers_test.bc = 0xFFFF;
    INC_BC();
    if (registers_test.bc == 0x0000) cout << "PASSED" << endl;
    else cout << "FAILED (bc=0x" << hex << registers_test.bc << dec << ")" << endl;

    cout << "INC_BC (flags intact): ";
    registers_test.bc = 0x1234;
    registers_test.flags = 0x00;
    registers_test.zero_turn_on();
    registers_test.substraction_turn_on();
    registers_test.half_carry_turn_on();
    registers_test.carry_turn_on();
    INC_BC();
    if (registers_test.get_zero() == 1 && registers_test.get_substraction() == 1
        && registers_test.get_half_carry() == 1 && registers_test.get_carry() == 1) {
        cout << "PASSED" << endl;
    } else {
        cout << "FAILED (Z=" << (int)registers_test.get_zero()
             << ",N="   << (int)registers_test.get_substraction()
             << ",H="   << (int)registers_test.get_half_carry()
             << ",C="   << (int)registers_test.get_carry() << ")" << endl;
        cout << "  BUG: INC_BC must not modify flags" << endl;
    }

    // ============================================================
    //  0x04 INC_B  (same as INC_L: value, Z, H, N)
    // ============================================================
    cout << "INC_B (value):         ";
    registers_test.b = 0x12;
    INC_B();
    if (registers_test.b == 0x13) cout << "PASSED" << endl;
    else cout << "FAILED (b=0x" << hex << (int)registers_test.b << dec << ")" << endl;

    cout << "INC_B (Z flag):        ";
    registers_test.b = 0xFF;
    registers_test.flags = 0x00;
    INC_B();
    if (registers_test.b == 0x00 && registers_test.get_zero() == 1) cout << "PASSED" << endl;
    else {
        cout << "FAILED (b=0x" << hex << (int)registers_test.b
             << ", Z=" << (int)registers_test.get_zero() << dec << ")" << endl;
        cout << "  BUG: INC_B doesn't update Z flag (should be 1)" << endl;
    }

    cout << "INC_B (H flag):        ";
    registers_test.b = 0x0F;
    registers_test.flags = 0x00;
    INC_B();
    if (registers_test.b == 0x10 && registers_test.get_half_carry() == 1) cout << "PASSED" << endl;
    else {
        cout << "FAILED (b=0x" << hex << (int)registers_test.b
             << ", H=" << (int)registers_test.get_half_carry() << dec << ")" << endl;
        cout << "  BUG: INC_B doesn't set H flag on 0x0F→0x10" << endl;
    }

    cout << "INC_B (N flag):        ";
    registers_test.b = 0x12;
    registers_test.flags = 0x00;
    registers_test.substraction_turn_on();
    INC_B();
    if (registers_test.get_substraction() == 0) cout << "PASSED" << endl;
    else {
        cout << "FAILED (N=" << (int)registers_test.get_substraction() << ")" << endl;
        cout << "  BUG: INC_B must clear N flag" << endl;
    }

    // ============================================================
    //  0x05 DEC_B
    // ============================================================
    cout << "DEC_B (value):         ";
    registers_test.b = 0x12;
    DEC_B();
    if (registers_test.b == 0x11) cout << "PASSED" << endl;
    else cout << "FAILED (b=0x" << hex << (int)registers_test.b << dec << ")" << endl;

    cout << "DEC_B (Z flag):        ";
    registers_test.b = 0x01;
    registers_test.flags = 0x00;
    DEC_B();
    if (registers_test.b == 0x00 && registers_test.get_zero() == 1) cout << "PASSED" << endl;
    else {
        cout << "FAILED (b=0x" << hex << (int)registers_test.b
             << ", Z=" << (int)registers_test.get_zero() << dec << ")" << endl;
        cout << "  BUG: DEC_B doesn't update Z flag" << endl;
    }

    cout << "DEC_B (H flag):        ";
    registers_test.b = 0x10;
    registers_test.flags = 0x00;
    DEC_B();
    if (registers_test.b == 0x0F && registers_test.get_half_carry() == 1) cout << "PASSED" << endl;
    else {
        cout << "FAILED (b=0x" << hex << (int)registers_test.b
             << ", H=" << (int)registers_test.get_half_carry() << dec << ")" << endl;
        cout << "  BUG: DEC_B must set H on borrow from low nibble" << endl;
    }

    cout << "DEC_B (N flag):        ";
    registers_test.b = 0x12;
    registers_test.flags = 0x00;
    DEC_B();
    if (registers_test.get_substraction() == 1) cout << "PASSED" << endl;
    else {
        cout << "FAILED (N=" << (int)registers_test.get_substraction() << ")" << endl;
        cout << "  BUG: DEC_B must set N flag" << endl;
    }

    cout << "DEC_B (wrap):          ";
    registers_test.b = 0x00;
    registers_test.flags = 0x00;
    DEC_B();
    if (registers_test.b == 0xFF) cout << "PASSED" << endl;
    else cout << "FAILED (b=0x" << hex << (int)registers_test.b << dec << ")" << endl;

    // ============================================================
    //  0x06 LD_B_N
    // ============================================================
    cout << "LD_B_N (basic):        ";
    registers_test.b = 0x00;
    LD_B_N(0x42);
    if (registers_test.b == 0x42) cout << "PASSED" << endl;
    else cout << "FAILED (b=0x" << hex << (int)registers_test.b << dec << ")" << endl;

    cout << "LD_B_N (0xFF):         ";
    registers_test.b = 0x00;
    LD_B_N(0xFF);
    if (registers_test.b == 0xFF) cout << "PASSED" << endl;
    else cout << "FAILED (b=0x" << hex << (int)registers_test.b << dec << ")" << endl;

    // ============================================================
    //  0x07 RLCA
    // ============================================================
    cout << "RLCA (big):            ";
    registers_test.a = 0b10010110;
    registers_test.flags = 0x00;
    RLCA();
    if (registers_test.a == 0b00101101 && registers_test.get_carry() == 1
        && registers_test.get_zero() == 0 && registers_test.get_substraction() == 0
        && registers_test.get_half_carry() == 0) {
        cout << "PASSED" << endl;
    } else {
        cout << "FAILED (a=0b" << bitset<8>(registers_test.a)
             << ", C=" << (int)registers_test.get_carry() << ")" << endl;
        cout << "  BUG: RLCA rotation / flag error" << endl;
    }

    cout << "RLCA (small):          ";
    registers_test.a = 0b00110110;
    registers_test.flags = 0x00;
    RLCA();
    if (registers_test.a == 0b01101100 && registers_test.get_carry() == 0) cout << "PASSED" << endl;
    else cout << "FAILED (a=0b" << bitset<8>(registers_test.a)
              << ", C=" << (int)registers_test.get_carry() << ")" << endl;

    cout << "RLCA (Z must stay 0):  ";
    registers_test.a = 0x00;
    registers_test.flags = 0x00;
    RLCA();
    if (registers_test.a == 0x00 && registers_test.get_zero() == 0 && registers_test.get_carry() == 0) {
        cout << "PASSED" << endl;
    } else {
        cout << "FAILED (a=0x" << hex << (int)registers_test.a
             << ", Z=" << (int)registers_test.get_zero()
             << ", C=" << (int)registers_test.get_carry() << dec << ")" << endl;
        cout << "  BUG: RLCA must always clear Z (even if result is 0)" << endl;
    }

    // ============================================================
    //  0x08 LD_NNP_SP
    // ============================================================
    cout << "LD_NNP_SP (basic):     ";
    registers_test.sp = 0x1234;
    LD_NNP_SP(0xC000);
    if (memory_test.readByte(0xC000) == 0x34 && memory_test.readByte(0xC001) == 0x12) {
        cout << "PASSED" << endl;
    } else {
        cout << "FAILED (lo=0x" << hex << (int)memory_test.readByte(0xC000)
             << ", hi=0x" << (int)memory_test.readByte(0xC001) << dec << ")" << endl;
    }

    cout << "LD_NNP_SP (FFFF):      ";
    registers_test.sp = 0xFFFF;
    LD_NNP_SP(0xC002);
    if (memory_test.readByte(0xC002) == 0xFF && memory_test.readByte(0xC003) == 0xFF) {
        cout << "PASSED" << endl;
    } else {
        cout << "FAILED (lo=0x" << hex << (int)memory_test.readByte(0xC002)
             << ", hi=0x" << (int)memory_test.readByte(0xC003) << dec << ")" << endl;
    }

    // ============================================================
    //  0x09 ADD_HL_BC
    // ============================================================
    cout << "ADD_HL_BC (basic):     ";
    registers_test.hl = 0x1000; registers_test.bc = 0x0100;
    registers_test.flags = 0x00;
    ADD_HL_BC();
    if (registers_test.hl == 0x1100 && registers_test.get_half_carry() == 0
        && registers_test.get_carry() == 0 && registers_test.get_substraction() == 0) {
        cout << "PASSED" << endl;
    } else {
        cout << "FAILED (hl=0x" << hex << registers_test.hl
             << ", H=" << (int)registers_test.get_half_carry()
             << ", C=" << (int)registers_test.get_carry() << dec << ")" << endl;
    }

    cout << "ADD_HL_BC (H carry):   ";
    registers_test.hl = 0x0FFF; registers_test.bc = 0x0001;
    registers_test.flags = 0x00;
    ADD_HL_BC();
    if (registers_test.hl == 0x1000 && registers_test.get_half_carry() == 1
        && registers_test.get_carry() == 0) cout << "PASSED" << endl;
    else cout << "FAILED (hl=0x" << hex << registers_test.hl
              << ", H=" << (int)registers_test.get_half_carry() << dec << ")" << endl;

    cout << "ADD_HL_BC (C wrap):    ";
    registers_test.hl = 0xFFFF; registers_test.bc = 0x0001;
    registers_test.flags = 0x00;
    ADD_HL_BC();
    if (registers_test.hl == 0x0000 && registers_test.get_carry() == 1) cout << "PASSED" << endl;
    else cout << "FAILED (hl=0x" << hex << registers_test.hl
              << ", C=" << (int)registers_test.get_carry() << dec << ")" << endl;

    cout << "ADD_HL_BC (Z intact):  ";
    registers_test.hl = 0x1000; registers_test.bc = 0x0100;
    registers_test.flags = 0x00;
    registers_test.zero_turn_on();
    ADD_HL_BC();
    if (registers_test.get_zero() == 1) cout << "PASSED" << endl;
    else {
        cout << "FAILED (Z=" << (int)registers_test.get_zero() << ")" << endl;
        cout << "  BUG: ADD_HL must not modify Z" << endl;
    }

    // ============================================================
    //  0x0A LD_A_BCP
    // ============================================================
    cout << "LD_A_BCP (basic):      ";
    registers_test.bc = 0xC004;
    memory_test.writeByte(0xC004, 0x5A);
    registers_test.a = 0x00;
    LD_A_BCP();
    if (registers_test.a == 0x5A && registers_test.bc == 0xC004) cout << "PASSED" << endl;
    else cout << "FAILED (a=0x" << hex << (int)registers_test.a
              << ", bc=0x" << registers_test.bc << dec << ")" << endl;

    // ============================================================
    //  0x0B DEC_BC
    // ============================================================
    cout << "DEC_BC (basic):        ";
    registers_test.bc = 0x1234; DEC_BC();
    if (registers_test.bc == 0x1233) cout << "PASSED" << endl;
    else cout << "FAILED (bc=0x" << hex << registers_test.bc << dec << ")" << endl;

    cout << "DEC_BC (wrap):         ";
    registers_test.bc = 0x0000; DEC_BC();
    if (registers_test.bc == 0xFFFF) cout << "PASSED" << endl;
    else cout << "FAILED (bc=0x" << hex << registers_test.bc << dec << ")" << endl;

    // ============================================================
    //  0x0C INC_C
    // ============================================================
    cout << "INC_C (value):         ";
    registers_test.c = 0x12; INC_C();
    if (registers_test.c == 0x13) cout << "PASSED" << endl;
    else cout << "FAILED (c=0x" << hex << (int)registers_test.c << dec << ")" << endl;

    cout << "INC_C (Z flag):        ";
    registers_test.c = 0xFF; registers_test.flags = 0x00; INC_C();
    if (registers_test.c == 0x00 && registers_test.get_zero() == 1) cout << "PASSED" << endl;
    else { cout << "FAILED (c=0x" << hex << (int)registers_test.c
              << ", Z=" << (int)registers_test.get_zero() << dec << ")" << endl;
           cout << "  BUG: INC_C doesn't update Z" << endl; }

    cout << "INC_C (H flag):        ";
    registers_test.c = 0x0F; registers_test.flags = 0x00; INC_C();
    if (registers_test.c == 0x10 && registers_test.get_half_carry() == 1) cout << "PASSED" << endl;
    else { cout << "FAILED (c=0x" << hex << (int)registers_test.c
              << ", H=" << (int)registers_test.get_half_carry() << dec << ")" << endl;
           cout << "  BUG: INC_C doesn't set H" << endl; }

    cout << "INC_C (N flag):        ";
    registers_test.c = 0x12; registers_test.flags = 0x00;
    registers_test.substraction_turn_on(); INC_C();
    if (registers_test.get_substraction() == 0) cout << "PASSED" << endl;
    else { cout << "FAILED (N=" << (int)registers_test.get_substraction() << ")" << endl;
           cout << "  BUG: INC_C must clear N" << endl; }

    // ============================================================
    //  0x0D DEC_C
    // ============================================================
    cout << "DEC_C (value):         ";
    registers_test.c = 0x12; DEC_C();
    if (registers_test.c == 0x11) cout << "PASSED" << endl;
    else cout << "FAILED (c=0x" << hex << (int)registers_test.c << dec << ")" << endl;

    cout << "DEC_C (Z flag):        ";
    registers_test.c = 0x01; registers_test.flags = 0x00; DEC_C();
    if (registers_test.c == 0x00 && registers_test.get_zero() == 1) cout << "PASSED" << endl;
    else { cout << "FAILED (c=0x" << hex << (int)registers_test.c
              << ", Z=" << (int)registers_test.get_zero() << dec << ")" << endl;
           cout << "  BUG: DEC_C doesn't update Z" << endl; }

    cout << "DEC_C (H flag):        ";
    registers_test.c = 0x10; registers_test.flags = 0x00; DEC_C();
    if (registers_test.c == 0x0F && registers_test.get_half_carry() == 1) cout << "PASSED" << endl;
    else { cout << "FAILED (c=0x" << hex << (int)registers_test.c
              << ", H=" << (int)registers_test.get_half_carry() << dec << ")" << endl;
           cout << "  BUG: DEC_C doesn't set H on borrow" << endl; }

    cout << "DEC_C (N flag):        ";
    registers_test.c = 0x12; registers_test.flags = 0x00; DEC_C();
    if (registers_test.get_substraction() == 1) cout << "PASSED" << endl;
    else { cout << "FAILED (N=" << (int)registers_test.get_substraction() << ")" << endl;
           cout << "  BUG: DEC_C must set N" << endl; }

    cout << "DEC_C (wrap):          ";
    registers_test.c = 0x00; registers_test.flags = 0x00; DEC_C();
    if (registers_test.c == 0xFF) cout << "PASSED" << endl;
    else cout << "FAILED (c=0x" << hex << (int)registers_test.c << dec << ")" << endl;

    // ============================================================
    //  0x0E LD_C_N
    // ============================================================
    cout << "LD_C_N (basic):        ";
    registers_test.c = 0x00; LD_C_N(0x42);
    if (registers_test.c == 0x42) cout << "PASSED" << endl;
    else cout << "FAILED (c=0x" << hex << (int)registers_test.c << dec << ")" << endl;

    cout << "LD_C_N (0xFF):         ";
    registers_test.c = 0x00; LD_C_N(0xFF);
    if (registers_test.c == 0xFF) cout << "PASSED" << endl;
    else cout << "FAILED (c=0x" << hex << (int)registers_test.c << dec << ")" << endl;

    // ============================================================
    //  0x0F RRCA
    // ============================================================
    cout << "RRCA (big):            ";
    registers_test.a = 0b10010110; registers_test.flags = 0x00; RRCA();
    if (registers_test.a == 0b01001011 && registers_test.get_carry() == 0
        && registers_test.get_zero() == 0) cout << "PASSED" << endl;
    else cout << "FAILED (a=0b" << bitset<8>(registers_test.a)
              << ", C=" << (int)registers_test.get_carry() << ")" << endl;

    cout << "RRCA (small):          ";
    registers_test.a = 0b00110110; registers_test.flags = 0x00; RRCA();
    if (registers_test.a == 0b00011011 && registers_test.get_carry() == 0) cout << "PASSED" << endl;
    else cout << "FAILED (a=0b" << bitset<8>(registers_test.a) << ")" << endl;

    cout << "RRCA (C from bit0):    ";
    registers_test.a = 0b00000001; registers_test.flags = 0x00; RRCA();
    if (registers_test.a == 0b10000000 && registers_test.get_carry() == 1) cout << "PASSED" << endl;
    else cout << "FAILED (a=0b" << bitset<8>(registers_test.a)
              << ", C=" << (int)registers_test.get_carry() << ")" << endl;

    cout << "RRCA (Z must stay 0):  ";
    registers_test.a = 0x00; registers_test.flags = 0x00; RRCA();
    if (registers_test.a == 0x00 && registers_test.get_zero() == 0) cout << "PASSED" << endl;
    else { cout << "FAILED (Z=" << (int)registers_test.get_zero() << ")" << endl;
           cout << "  BUG: RRCA must always clear Z" << endl; }

    // ============================================================
    //  0x10 STOP
    // ============================================================
    cout << "STOP:                  ";
    cpu_test.stopped = false; STOP();
    if (cpu_test.stopped) cout << "PASSED" << endl;
    else cout << "FAILED (stopped=false after STOP)" << endl;

    // ============================================================
    //  0x11 LD_DE_NN
    // ============================================================
    cout << "LD_DE_NN (basic):      ";
    registers_test.de = 0x0000; LD_DE_NN(0x1234);
    if (registers_test.de == 0x1234) cout << "PASSED" << endl;
    else cout << "FAILED (de=0x" << hex << registers_test.de << dec << ")" << endl;

    cout << "LD_DE_NN (FFFF):       ";
    registers_test.de = 0x0000; LD_DE_NN(0xFFFF);
    if (registers_test.de == 0xFFFF) cout << "PASSED" << endl;
    else cout << "FAILED (de=0x" << hex << registers_test.de << dec << ")" << endl;

    // ============================================================
    //  0x12 LD_DEP_A
    // ============================================================
    cout << "LD_DEP_A (basic):      ";
    registers_test.de = 0xC005; registers_test.a = 0x5A;
    memory_test.writeByte(0xC005, 0x00); LD_DEP_A();
    if (memory_test.readByte(0xC005) == 0x5A) cout << "PASSED" << endl;
    else cout << "FAILED (mem=0x" << hex << (int)memory_test.readByte(0xC005) << dec << ")" << endl;

    // ============================================================
    //  0x13 INC_DE
    // ============================================================
    cout << "INC_DE (basic):        ";
    registers_test.de = 0x1234; INC_DE();
    if (registers_test.de == 0x1235) cout << "PASSED" << endl;
    else cout << "FAILED (de=0x" << hex << registers_test.de << dec << ")" << endl;

    cout << "INC_DE (wrap):         ";
    registers_test.de = 0xFFFF; INC_DE();
    if (registers_test.de == 0x0000) cout << "PASSED" << endl;
    else cout << "FAILED (de=0x" << hex << registers_test.de << dec << ")" << endl;

    // ============================================================
    //  0x14 INC_D
    // ============================================================
    cout << "INC_D (value):         ";
    registers_test.d = 0x12; INC_D();
    if (registers_test.d == 0x13) cout << "PASSED" << endl;
    else cout << "FAILED (d=0x" << hex << (int)registers_test.d << dec << ")" << endl;

    cout << "INC_D (Z flag):        ";
    registers_test.d = 0xFF; registers_test.flags = 0x00; INC_D();
    if (registers_test.d == 0x00 && registers_test.get_zero() == 1) cout << "PASSED" << endl;
    else { cout << "FAILED (d=0x" << hex << (int)registers_test.d
              << ", Z=" << (int)registers_test.get_zero() << dec << ")" << endl;
           cout << "  BUG: INC_D doesn't update Z" << endl; }

    cout << "INC_D (H flag):        ";
    registers_test.d = 0x0F; registers_test.flags = 0x00; INC_D();
    if (registers_test.d == 0x10 && registers_test.get_half_carry() == 1) cout << "PASSED" << endl;
    else { cout << "FAILED (d=0x" << hex << (int)registers_test.d
              << ", H=" << (int)registers_test.get_half_carry() << dec << ")" << endl;
           cout << "  BUG: INC_D doesn't set H" << endl; }

    cout << "INC_D (N flag):        ";
    registers_test.d = 0x12; registers_test.flags = 0x00;
    registers_test.substraction_turn_on(); INC_D();
    if (registers_test.get_substraction() == 0) cout << "PASSED" << endl;
    else cout << "FAILED (N=" << (int)registers_test.get_substraction() << ")" << endl;

    // ============================================================
    //  0x15 DEC_D
    // ============================================================
    cout << "DEC_D (value):         ";
    registers_test.d = 0x12; DEC_D();
    if (registers_test.d == 0x11) cout << "PASSED" << endl;
    else cout << "FAILED (d=0x" << hex << (int)registers_test.d << dec << ")" << endl;

    cout << "DEC_D (Z flag):        ";
    registers_test.d = 0x01; registers_test.flags = 0x00; DEC_D();
    if (registers_test.d == 0x00 && registers_test.get_zero() == 1) cout << "PASSED" << endl;
    else { cout << "FAILED (d=0x" << hex << (int)registers_test.d
              << ", Z=" << (int)registers_test.get_zero() << dec << ")" << endl;
           cout << "  BUG: DEC_D doesn't update Z" << endl; }

    cout << "DEC_D (H flag):        ";
    registers_test.d = 0x10; registers_test.flags = 0x00; DEC_D();
    if (registers_test.d == 0x0F && registers_test.get_half_carry() == 1) cout << "PASSED" << endl;
    else { cout << "FAILED (d=0x" << hex << (int)registers_test.d
              << ", H=" << (int)registers_test.get_half_carry() << dec << ")" << endl;
           cout << "  BUG: DEC_D doesn't set H" << endl; }

    cout << "DEC_D (N flag):        ";
    registers_test.d = 0x12; registers_test.flags = 0x00; DEC_D();
    if (registers_test.get_substraction() == 1) cout << "PASSED" << endl;
    else cout << "FAILED (N=" << (int)registers_test.get_substraction() << ")" << endl;

    cout << "DEC_D (wrap):          ";
    registers_test.d = 0x00; registers_test.flags = 0x00; DEC_D();
    if (registers_test.d == 0xFF) cout << "PASSED" << endl;
    else cout << "FAILED (d=0x" << hex << (int)registers_test.d << dec << ")" << endl;

    // ============================================================
    //  0x16 LD_D_N
    // ============================================================
    cout << "LD_D_N (basic):        ";
    registers_test.d = 0x00; LD_D_N(0x42);
    if (registers_test.d == 0x42) cout << "PASSED" << endl;
    else cout << "FAILED (d=0x" << hex << (int)registers_test.d << dec << ")" << endl;

    cout << "LD_D_N (0xFF):         ";
    registers_test.d = 0x00; LD_D_N(0xFF);
    if (registers_test.d == 0xFF) cout << "PASSED" << endl;
    else cout << "FAILED (d=0x" << hex << (int)registers_test.d << dec << ")" << endl;

    // ============================================================
    //  0x17 RLA  (rotate left through carry)
    // ============================================================
    cout << "RLA (C=0, bit7=1):     ";
    registers_test.a = 0x80; registers_test.flags = 0x00; RLA();
    if (registers_test.a == 0x00 && registers_test.get_carry() == 1
        && registers_test.get_zero() == 0) cout << "PASSED" << endl;
    else cout << "FAILED (a=0x" << hex << (int)registers_test.a
              << ", C=" << (int)registers_test.get_carry() << dec << ")" << endl;

    cout << "RLA (C=1, bit7=0):     ";
    registers_test.a = 0x00; registers_test.flags = 0x00;
    registers_test.carry_turn_on(); RLA();
    if (registers_test.a == 0x01 && registers_test.get_carry() == 0) cout << "PASSED" << endl;
    else cout << "FAILED (a=0x" << hex << (int)registers_test.a
              << ", C=" << (int)registers_test.get_carry() << dec << ")" << endl;

    cout << "RLA (C=1, bit7=1):     ";
    registers_test.a = 0x85; registers_test.flags = 0x00;
    registers_test.carry_turn_on(); RLA();
    if (registers_test.a == 0x0B && registers_test.get_carry() == 1) cout << "PASSED" << endl;
    else cout << "FAILED (a=0x" << hex << (int)registers_test.a
              << ", C=" << (int)registers_test.get_carry() << dec << ")" << endl;

    cout << "RLA (Z must stay 0):   ";
    registers_test.a = 0x00; registers_test.flags = 0x00; RLA();
    if (registers_test.a == 0x00 && registers_test.get_zero() == 0) cout << "PASSED" << endl;
    else { cout << "FAILED (Z=" << (int)registers_test.get_zero() << ")" << endl;
           cout << "  BUG: RLA must always clear Z" << endl; }

    // ============================================================
    //  0x18 JR_N
    // ============================================================
    cout << "JR_N (+5):             ";
    registers_test.pc = 0x0100; JR_N(0x05);
    if (registers_test.pc == 0x0105) cout << "PASSED" << endl;
    else cout << "FAILED (pc=0x" << hex << registers_test.pc << dec << ")" << endl;

    cout << "JR_N (-4):             ";
    registers_test.pc = 0x0100; JR_N(0xFC);
    if (registers_test.pc == 0x00FC) cout << "PASSED" << endl;
    else cout << "FAILED (pc=0x" << hex << registers_test.pc << dec << ")" << endl;

    cout << "JR_N (0):              ";
    registers_test.pc = 0x0100; JR_N(0x00);
    if (registers_test.pc == 0x0100) cout << "PASSED" << endl;
    else cout << "FAILED (pc=0x" << hex << registers_test.pc << dec << ")" << endl;

    // ============================================================
    //  0x19 ADD_HL_DE
    // ============================================================
    cout << "ADD_HL_DE (basic):     ";
    registers_test.hl = 0x1000; registers_test.de = 0x0100;
    registers_test.flags = 0x00; ADD_HL_DE();
    if (registers_test.hl == 0x1100 && registers_test.get_half_carry() == 0
        && registers_test.get_carry() == 0) cout << "PASSED" << endl;
    else cout << "FAILED (hl=0x" << hex << registers_test.hl << dec << ")" << endl;

    cout << "ADD_HL_DE (C wrap):    ";
    registers_test.hl = 0xFFFF; registers_test.de = 0x0001;
    registers_test.flags = 0x00; ADD_HL_DE();
    if (registers_test.hl == 0x0000 && registers_test.get_carry() == 1) cout << "PASSED" << endl;
    else cout << "FAILED (hl=0x" << hex << registers_test.hl
              << ", C=" << (int)registers_test.get_carry() << dec << ")" << endl;

    // ============================================================
    //  0x1A LD_A_DEP
    // ============================================================
    cout << "LD_A_DEP (basic):      ";
    registers_test.de = 0xC006;
    memory_test.writeByte(0xC006, 0x42);
    registers_test.a = 0x00; LD_A_DEP();
    if (registers_test.a == 0x42) cout << "PASSED" << endl;
    else cout << "FAILED (a=0x" << hex << (int)registers_test.a << dec << ")" << endl;

    // ============================================================
    //  0x1B DEC_DE
    // ============================================================
    cout << "DEC_DE (basic):        ";
    registers_test.de = 0x1234; DEC_DE();
    if (registers_test.de == 0x1233) cout << "PASSED" << endl;
    else cout << "FAILED (de=0x" << hex << registers_test.de << dec << ")" << endl;

    cout << "DEC_DE (wrap):         ";
    registers_test.de = 0x0000; DEC_DE();
    if (registers_test.de == 0xFFFF) cout << "PASSED" << endl;
    else cout << "FAILED (de=0x" << hex << registers_test.de << dec << ")" << endl;

    // ============================================================
    //  0x1C INC_E
    // ============================================================
    cout << "INC_E (value):         ";
    registers_test.e = 0x12; INC_E();
    if (registers_test.e == 0x13) cout << "PASSED" << endl;
    else cout << "FAILED (e=0x" << hex << (int)registers_test.e << dec << ")" << endl;

    cout << "INC_E (Z flag):        ";
    registers_test.e = 0xFF; registers_test.flags = 0x00; INC_E();
    if (registers_test.e == 0x00 && registers_test.get_zero() == 1) cout << "PASSED" << endl;
    else { cout << "FAILED (e=0x" << hex << (int)registers_test.e
              << ", Z=" << (int)registers_test.get_zero() << dec << ")" << endl;
           cout << "  BUG: INC_E doesn't update Z" << endl; }

    cout << "INC_E (H flag):        ";
    registers_test.e = 0x0F; registers_test.flags = 0x00; INC_E();
    if (registers_test.e == 0x10 && registers_test.get_half_carry() == 1) cout << "PASSED" << endl;
    else { cout << "FAILED (e=0x" << hex << (int)registers_test.e
              << ", H=" << (int)registers_test.get_half_carry() << dec << ")" << endl;
           cout << "  BUG: INC_E doesn't set H" << endl; }

    cout << "INC_E (N flag):        ";
    registers_test.e = 0x12; registers_test.flags = 0x00;
    registers_test.substraction_turn_on(); INC_E();
    if (registers_test.get_substraction() == 0) cout << "PASSED" << endl;
    else cout << "FAILED (N=" << (int)registers_test.get_substraction() << ")" << endl;

    // ============================================================
    //  0x1D DEC_E
    // ============================================================
    cout << "DEC_E (value):         ";
    registers_test.e = 0x12; DEC_E();
    if (registers_test.e == 0x11) cout << "PASSED" << endl;
    else cout << "FAILED (e=0x" << hex << (int)registers_test.e << dec << ")" << endl;

    cout << "DEC_E (Z flag):        ";
    registers_test.e = 0x01; registers_test.flags = 0x00; DEC_E();
    if (registers_test.e == 0x00 && registers_test.get_zero() == 1) cout << "PASSED" << endl;
    else { cout << "FAILED (e=0x" << hex << (int)registers_test.e
              << ", Z=" << (int)registers_test.get_zero() << dec << ")" << endl;
           cout << "  BUG: DEC_E doesn't update Z" << endl; }

    cout << "DEC_E (H flag):        ";
    registers_test.e = 0x10; registers_test.flags = 0x00; DEC_E();
    if (registers_test.e == 0x0F && registers_test.get_half_carry() == 1) cout << "PASSED" << endl;
    else { cout << "FAILED (e=0x" << hex << (int)registers_test.e
              << ", H=" << (int)registers_test.get_half_carry() << dec << ")" << endl;
           cout << "  BUG: DEC_E doesn't set H" << endl; }

    cout << "DEC_E (N flag):        ";
    registers_test.e = 0x12; registers_test.flags = 0x00; DEC_E();
    if (registers_test.get_substraction() == 1) cout << "PASSED" << endl;
    else cout << "FAILED (N=" << (int)registers_test.get_substraction() << ")" << endl;

    cout << "DEC_E (wrap):          ";
    registers_test.e = 0x00; registers_test.flags = 0x00; DEC_E();
    if (registers_test.e == 0xFF) cout << "PASSED" << endl;
    else cout << "FAILED (e=0x" << hex << (int)registers_test.e << dec << ")" << endl;

    // ============================================================
    //  0x1E LD_E_N
    // ============================================================
    cout << "LD_E_N (basic):        ";
    registers_test.e = 0x00; LD_E_N(0x42);
    if (registers_test.e == 0x42) cout << "PASSED" << endl;
    else cout << "FAILED (e=0x" << hex << (int)registers_test.e << dec << ")" << endl;

    cout << "LD_E_N (0xFF):         ";
    registers_test.e = 0x00; LD_E_N(0xFF);
    if (registers_test.e == 0xFF) cout << "PASSED" << endl;
    else cout << "FAILED (e=0x" << hex << (int)registers_test.e << dec << ")" << endl;

    // ============================================================
    //  0x1F RRA  (rotate right through carry)
    // ============================================================
    cout << "RRA (C=0, bit0=0):     ";
    registers_test.a = 0b10010110; registers_test.flags = 0x00; RRA();
    if (registers_test.a == 0b01001011 && registers_test.get_carry() == 0
        && registers_test.get_zero() == 0) cout << "PASSED" << endl;
    else cout << "FAILED (a=0b" << bitset<8>(registers_test.a)
              << ", C=" << (int)registers_test.get_carry() << ")" << endl;

    cout << "RRA (C=0, bit0=1):     ";
    registers_test.a = 0b00000001; registers_test.flags = 0x00; RRA();
    if (registers_test.a == 0x00 && registers_test.get_carry() == 1
        && registers_test.get_zero() == 0) cout << "PASSED" << endl;
    else cout << "FAILED (a=0x" << hex << (int)registers_test.a
              << ", C=" << (int)registers_test.get_carry() << dec << ")" << endl;

    cout << "RRA (C=1, bit0=0):     ";
    registers_test.a = 0x00; registers_test.flags = 0x00;
    registers_test.carry_turn_on(); RRA();
    if (registers_test.a == 0x80 && registers_test.get_carry() == 0) cout << "PASSED" << endl;
    else cout << "FAILED (a=0x" << hex << (int)registers_test.a
              << ", C=" << (int)registers_test.get_carry() << dec << ")" << endl;

    cout << "RRA (Z must stay 0):   ";
    registers_test.a = 0x00; registers_test.flags = 0x00; RRA();
    if (registers_test.get_zero() == 0) cout << "PASSED" << endl;
    else { cout << "FAILED (Z=" << (int)registers_test.get_zero() << ")" << endl;
           cout << "  BUG: RRA must always clear Z" << endl; }

    // ============================================================
    //  0x20 JR_NZ_N
    // ============================================================
    cout << "JR_NZ_N (Z=1, no):     ";
    registers_test.pc = 0x0100; registers_test.flags = 0x00;
    registers_test.zero_turn_on(); cpu_test.ticks_set(0); JR_NZ_N(0x05);
    if (registers_test.pc == 0x0100 && cpu_test.ticks_get() == 8) cout << "PASSED" << endl;
    else cout << "FAILED (pc=0x" << hex << registers_test.pc
              << ", ticks=" << dec << cpu_test.ticks_get() << ")" << endl;

    cout << "JR_NZ_N (Z=0, +5):     ";
    registers_test.pc = 0x0100; registers_test.flags = 0x00;
    cpu_test.ticks_set(0); JR_NZ_N(0x05);
    if (registers_test.pc == 0x0105 && cpu_test.ticks_get() == 12) cout << "PASSED" << endl;
    else cout << "FAILED (pc=0x" << hex << registers_test.pc
              << ", ticks=" << dec << cpu_test.ticks_get() << ")" << endl;

    cout << "JR_NZ_N (Z=0, -4):     ";
    registers_test.pc = 0x0100; registers_test.flags = 0x00;
    cpu_test.ticks_set(0); JR_NZ_N(0xFC);
    if (registers_test.pc == 0x00FC && cpu_test.ticks_get() == 12) cout << "PASSED" << endl;
    else cout << "FAILED (pc=0x" << hex << registers_test.pc
              << ", ticks=" << dec << cpu_test.ticks_get() << ")" << endl;

    // ============================================================
    //  0x21 LD_HL_NN
    // ============================================================
    cout << "LD_HL_NN (basic):      ";
    registers_test.hl = 0x0000; LD_HL_NN(0x1234);
    if (registers_test.hl == 0x1234) cout << "PASSED" << endl;
    else cout << "FAILED (hl=0x" << hex << registers_test.hl << dec << ")" << endl;

    // ============================================================
    //  0x22 LDI_HLP_A
    // ============================================================
    cout << "LDI_HLP_A (basic):     ";
    registers_test.hl = 0xC007; registers_test.a = 0x42;
    memory_test.writeByte(0xC007, 0x00); LDI_HLP_A();
    if (memory_test.readByte(0xC007) == 0x42 && registers_test.hl == 0xC008) cout << "PASSED" << endl;
    else cout << "FAILED (mem=0x" << hex << (int)memory_test.readByte(0xC007)
              << ", hl=0x" << registers_test.hl << dec << ")" << endl;

    // ============================================================
    //  0x23 INC_HL
    // ============================================================
    cout << "INC_HL (basic):        ";
    registers_test.hl = 0x1234; INC_HL();
    if (registers_test.hl == 0x1235) cout << "PASSED" << endl;
    else cout << "FAILED (hl=0x" << hex << registers_test.hl << dec << ")" << endl;

    cout << "INC_HL (wrap):         ";
    registers_test.hl = 0xFFFF; INC_HL();
    if (registers_test.hl == 0x0000) cout << "PASSED" << endl;
    else cout << "FAILED (hl=0x" << hex << registers_test.hl << dec << ")" << endl;

    // ============================================================
    //  0x24 INC_H
    // ============================================================
    cout << "INC_H (value):         ";
    registers_test.h = 0x12; registers_test.flags = 0x00; INC_H();
    if (registers_test.h == 0x13) cout << "PASSED" << endl;
    else {
        cout << "FAILED (H=0x" << hex << (int)registers_test.h
             << ", L=0x" << (int)registers_test.l << dec << ")" << endl;
        cout << "  BUG: INC_H must increment only H, not HL pair" << endl;
    }

    cout << "INC_H (Z flag):        ";
    registers_test.h = 0xFF; registers_test.flags = 0x00; INC_H();
    if (registers_test.h == 0x00 && registers_test.get_zero() == 1) cout << "PASSED" << endl;
    else { cout << "FAILED (H=0x" << hex << (int)registers_test.h
              << ", Z=" << (int)registers_test.get_zero() << dec << ")" << endl;
           cout << "  BUG: INC_H doesn't update Z" << endl; }

    cout << "INC_H (H flag):        ";
    registers_test.h = 0x0F; registers_test.flags = 0x00; INC_H();
    if (registers_test.h == 0x10 && registers_test.get_half_carry() == 1) cout << "PASSED" << endl;
    else { cout << "FAILED (H=0x" << hex << (int)registers_test.h
              << ", H=" << (int)registers_test.get_half_carry() << dec << ")" << endl;
           cout << "  BUG: INC_H doesn't set H" << endl; }

    cout << "INC_H (N flag):        ";
    registers_test.h = 0x12; registers_test.flags = 0x00;
    registers_test.substraction_turn_on(); INC_H();
    if (registers_test.get_substraction() == 0) cout << "PASSED" << endl;
    else cout << "FAILED (N=" << (int)registers_test.get_substraction() << ")" << endl;

    // ============================================================
    //  0x25 DEC_H
    // ============================================================
    cout << "DEC_H (value):         ";
    registers_test.h = 0x12; registers_test.flags = 0x00; DEC_H();
    if (registers_test.h == 0x11) cout << "PASSED" << endl;
    else {
        cout << "FAILED (H=0x" << hex << (int)registers_test.h
             << ", L=0x" << (int)registers_test.l << dec << ")" << endl;
        cout << "  BUG: DEC_H must decrement only H, not HL pair" << endl;
    }

    cout << "DEC_H (Z flag):        ";
    registers_test.hl = 0x01; registers_test.flags = 0x00; DEC_H();
    if (registers_test.h == 0x00 && registers_test.get_zero() == 1) cout << "PASSED" << endl;
    else { cout << "FAILED (H=0x" << hex << (int)registers_test.h
              << ", Z=" << (int)registers_test.get_zero() << dec << ")" << endl;
           cout << "  BUG: DEC_H doesn't update Z" << endl; }

    cout << "DEC_H (H flag):        ";
    registers_test.hl = 0x10; registers_test.flags = 0x00; DEC_H();
    if (registers_test.h == 0x0F && registers_test.get_half_carry() == 1) cout << "PASSED" << endl;
    else { cout << "FAILED (H=0x" << hex << (int)registers_test.h
              << ", H=" << (int)registers_test.get_half_carry() << dec << ")" << endl;
           cout << "  BUG: DEC_H doesn't set H" << endl; }

    cout << "DEC_H (N flag):        ";
    registers_test.hl = 0x1200; registers_test.flags = 0x00; DEC_H();
    if (registers_test.get_substraction() == 1) cout << "PASSED" << endl;
    else cout << "FAILED (N=" << (int)registers_test.get_substraction() << ")" << endl;

    cout << "DEC_H (wrap):          ";
    registers_test.hl = 0x0000; registers_test.flags = 0x00; DEC_H();
    if (registers_test.h == 0xFF) cout << "PASSED" << endl;
    else cout << "FAILED (H=0x" << hex << (int)registers_test.h << dec << ")" << endl;

    // ============================================================
    //  0x26 LD_H_N
    // ============================================================
    cout << "LD_H_N (basic):        ";
    registers_test.h = 0x00; LD_H_N(0x42);
    if (registers_test.h == 0x42) cout << "PASSED" << endl;
    else cout << "FAILED (h=0x" << hex << (int)registers_test.h << dec << ")" << endl;

    // ============================================================
    //  0x27 DAA
    // ============================================================
    cout << "DAA (no change):       ";
    registers_test.a = 0x45; registers_test.flags = 0x00; DAA();
    if (registers_test.a == 0x45) cout << "PASSED" << endl;
    else cout << "FAILED (a=0x" << hex << (int)registers_test.a << dec << ")" << endl;

    cout << "DAA (low nibble > 9):  ";
    registers_test.a = 0x1A; registers_test.flags = 0x00; DAA();
    if (registers_test.a == 0x20) cout << "PASSED" << endl;
    else cout << "FAILED (a=0x" << hex << (int)registers_test.a << dec << ")" << endl;

    cout << "DAA (half-carry):      ";
    registers_test.a = 0x11; registers_test.flags = 0x00;
    registers_test.half_carry_turn_on(); DAA();
    if (registers_test.a == 0x17) cout << "PASSED" << endl;
    else cout << "FAILED (a=0x" << hex << (int)registers_test.a << dec << ")" << endl;

    cout << "DAA (overflow):        ";
    registers_test.a = 0x9A; registers_test.flags = 0x00; DAA();
    if (registers_test.a == 0x00 && registers_test.get_carry() == 1
        && registers_test.get_zero() == 1) cout << "PASSED" << endl;
    else cout << "FAILED (a=0x" << hex << (int)registers_test.a
              << ", C=" << (int)registers_test.get_carry()
              << ", Z=" << (int)registers_test.get_zero() << dec << ")" << endl;

    cout << "DAA (sub half-carry):  ";
    registers_test.a = 0x1F; registers_test.flags = 0x00;
    registers_test.substraction_turn_on();
    registers_test.half_carry_turn_on(); DAA();
    if (registers_test.a == 0x19) cout << "PASSED" << endl;
    else cout << "FAILED (a=0x" << hex << (int)registers_test.a << dec << ")" << endl;

    cout << "DAA (sub no change):   ";
    registers_test.a = 0x09; registers_test.flags = 0x00;
    registers_test.substraction_turn_on(); DAA();
    if (registers_test.a == 0x09) cout << "PASSED" << endl;
    else cout << "FAILED (a=0x" << hex << (int)registers_test.a << dec << ")" << endl;

    // ============================================================
    //  0x28 JR_Z_N
    // ============================================================
    cout << "JR_Z_N (Z=0, no):      ";
    registers_test.pc = 0x0100; registers_test.flags = 0x00;
    cpu_test.ticks_set(0); JR_Z_N(0x05);
    if (registers_test.pc == 0x0100 && cpu_test.ticks_get() == 8) cout << "PASSED" << endl;
    else cout << "FAILED (pc=0x" << hex << registers_test.pc
              << ", ticks=" << dec << cpu_test.ticks_get() << ")" << endl;

    cout << "JR_Z_N (Z=1, +5):      ";
    registers_test.pc = 0x0100; registers_test.flags = 0x00;
    registers_test.zero_turn_on(); cpu_test.ticks_set(0); JR_Z_N(0x05);
    if (registers_test.pc == 0x0105 && cpu_test.ticks_get() == 12) cout << "PASSED" << endl;
    else cout << "FAILED (pc=0x" << hex << registers_test.pc
              << ", ticks=" << dec << cpu_test.ticks_get() << ")" << endl;

    cout << "JR_Z_N (Z=1, -4):      ";
    registers_test.pc = 0x0100; registers_test.flags = 0x00;
    registers_test.zero_turn_on(); cpu_test.ticks_set(0); JR_Z_N(0xFC);
    if (registers_test.pc == 0x00FC && cpu_test.ticks_get() == 12) cout << "PASSED" << endl;
    else cout << "FAILED (pc=0x" << hex << registers_test.pc
              << ", ticks=" << dec << cpu_test.ticks_get() << ")" << endl;

    // ============================================================
    //  0x29 ADD_HL_HL
    // ============================================================
    cout << "ADD_HL_HL (basic):     ";
    registers_test.hl = 0x1234; registers_test.flags = 0x00; ADD_HL_HL();
    if (registers_test.hl == 0x2468 && registers_test.get_carry() == 0) cout << "PASSED" << endl;
    else cout << "FAILED (hl=0x" << hex << registers_test.hl
              << ", C=" << (int)registers_test.get_carry() << dec << ")" << endl;

    cout << "ADD_HL_HL (overflow):  ";
    registers_test.hl = 0x8000; registers_test.flags = 0x00; ADD_HL_HL();
    if (registers_test.hl == 0x0000 && registers_test.get_carry() == 1) cout << "PASSED" << endl;
    else cout << "FAILED (hl=0x" << hex << registers_test.hl
              << ", C=" << (int)registers_test.get_carry() << dec << ")" << endl;

    // ============================================================
    //  0x2A LDI_A_HLP
    // ============================================================
    cout << "LDI_A_HLP (basic):     ";
    registers_test.hl = 0xC010; memory_test.writeByte(0xC010, 0x5A);
    registers_test.a = 0x00; LDI_A_HLP();
    if (registers_test.a == 0x5A && registers_test.hl == 0xC011) cout << "PASSED" << endl;
    else cout << "FAILED (a=0x" << hex << (int)registers_test.a
              << ", hl=0x" << registers_test.hl << dec << ")" << endl;

    // ============================================================
    //  0x2B DEC_HL
    // ============================================================
    cout << "DEC_HL (basic):        ";
    registers_test.hl = 0x1234; DEC_HL();
    if (registers_test.hl == 0x1233) cout << "PASSED" << endl;
    else cout << "FAILED (hl=0x" << hex << registers_test.hl << dec << ")" << endl;

    cout << "DEC_HL (wrap):         ";
    registers_test.hl = 0x0000; DEC_HL();
    if (registers_test.hl == 0xFFFF) cout << "PASSED" << endl;
    else cout << "FAILED (hl=0x" << hex << registers_test.hl << dec << ")" << endl;

    // ============================================================
    //  0x2C INC_L
    // ============================================================
    cout << "INC_L (value):         ";
    registers_test.l = 0x12; registers_test.flags = 0x00; INC_L();
    if (registers_test.l == 0x13) cout << "PASSED" << endl;
    else cout << "FAILED (l=0x" << hex << (int)registers_test.l << dec << ")" << endl;

    cout << "INC_L (Z flag):        ";
    registers_test.l = 0xFF; registers_test.flags = 0x00; INC_L();
    if (registers_test.l == 0x00 && registers_test.get_zero() == 1) cout << "PASSED" << endl;
    else { cout << "FAILED (l=0x" << hex << (int)registers_test.l
              << ", Z=" << (int)registers_test.get_zero() << dec << ")" << endl;
           cout << "  BUG: INC_L doesn't update Z" << endl; }

    cout << "INC_L (H flag):        ";
    registers_test.l = 0x0F; registers_test.flags = 0x00; INC_L();
    if (registers_test.l == 0x10 && registers_test.get_half_carry() == 1) cout << "PASSED" << endl;
    else { cout << "FAILED (l=0x" << hex << (int)registers_test.l
              << ", H=" << (int)registers_test.get_half_carry() << dec << ")" << endl;
           cout << "  BUG: INC_L doesn't set H" << endl; }

    cout << "INC_L (N flag):        ";
    registers_test.l = 0x12; registers_test.flags = 0x00;
    registers_test.substraction_turn_on(); INC_L();
    if (registers_test.get_substraction() == 0) cout << "PASSED" << endl;
    else cout << "FAILED (N=" << (int)registers_test.get_substraction() << ")" << endl;

    // ============================================================
    //  0x2D DEC_L
    // ============================================================
    cout << "DEC_L (value):         ";
    registers_test.l = 0x12; registers_test.flags = 0x00; DEC_L();
    if (registers_test.l == 0x11) cout << "PASSED" << endl;
    else cout << "FAILED (l=0x" << hex << (int)registers_test.l << dec << ")" << endl;

    cout << "DEC_L (Z flag):        ";
    registers_test.l = 0x01; registers_test.flags = 0x00; DEC_L();
    if (registers_test.l == 0x00 && registers_test.get_zero() == 1) cout << "PASSED" << endl;
    else { cout << "FAILED (l=0x" << hex << (int)registers_test.l
              << ", Z=" << (int)registers_test.get_zero() << dec << ")" << endl;
           cout << "  BUG: DEC_L doesn't update Z" << endl; }

    cout << "DEC_L (H flag):        ";
    registers_test.l = 0x10; registers_test.flags = 0x00; DEC_L();
    if (registers_test.l == 0x0F && registers_test.get_half_carry() == 1) cout << "PASSED" << endl;
    else { cout << "FAILED (l=0x" << hex << (int)registers_test.l
              << ", H=" << (int)registers_test.get_half_carry() << dec << ")" << endl;
           cout << "  BUG: DEC_L doesn't set H" << endl; }

    cout << "DEC_L (N flag):        ";
    registers_test.l = 0x12; registers_test.flags = 0x00; DEC_L();
    if (registers_test.get_substraction() == 1) cout << "PASSED" << endl;
    else cout << "FAILED (N=" << (int)registers_test.get_substraction() << ")" << endl;

    cout << "DEC_L (wrap):          ";
    registers_test.l = 0x00; registers_test.flags = 0x00; DEC_L();
    if (registers_test.l == 0xFF) cout << "PASSED" << endl;
    else cout << "FAILED (l=0x" << hex << (int)registers_test.l << dec << ")" << endl;

    // ============================================================
    //  0x2E LD_L_N
    // ============================================================
    cout << "LD_L_N (basic):        ";
    registers_test.l = 0x00; LD_L_N(0x42);
    if (registers_test.l == 0x42) cout << "PASSED" << endl;
    else cout << "FAILED (l=0x" << hex << (int)registers_test.l << dec << ")" << endl;

    // ============================================================
    //  0x2F CPL
    // ============================================================
    cout << "CPL (invert):          ";
    registers_test.a = 0xAA; registers_test.flags = 0x00; CPL();
    if (registers_test.a == 0x55) cout << "PASSED" << endl;
    else cout << "FAILED (a=0x" << hex << (int)registers_test.a << dec << ")" << endl;

    cout << "CPL (N=1, H=1):        ";
    registers_test.a = 0x00; registers_test.flags = 0x00; CPL();
    if (registers_test.get_substraction() == 1 && registers_test.get_half_carry() == 1) cout << "PASSED" << endl;
    else { cout << "FAILED (N=" << (int)registers_test.get_substraction()
              << ", H=" << (int)registers_test.get_half_carry() << ")" << endl;
           cout << "  BUG: CPL must set N=1 and H=1" << endl; }

    cout << "CPL (Z unchanged 0):   ";
    registers_test.a = 0x00; registers_test.flags = 0x00; CPL();
    if (registers_test.get_zero() == 0) cout << "PASSED" << endl;
    else { cout << "FAILED (Z=" << (int)registers_test.get_zero() << ")" << endl;
           cout << "  BUG: CPL must NOT modify Z (was 0)" << endl; }

    cout << "CPL (Z unchanged 1):   ";
    registers_test.a = 0xFF; registers_test.flags = 0x00;
    registers_test.zero_turn_on(); CPL();
    if (registers_test.a == 0x00 && registers_test.get_zero() == 1) cout << "PASSED" << endl;
    else { cout << "FAILED (a=0x" << hex << (int)registers_test.a
              << ", Z=" << (int)registers_test.get_zero() << dec << ")" << endl;
           cout << "  BUG: CPL must NOT modify Z (was 1)" << endl; }

    cout << "CPL (C unchanged 1):   ";
    registers_test.a = 0xAA; registers_test.flags = 0x00;
    registers_test.carry_turn_on(); CPL();
    if (registers_test.get_carry() == 1) cout << "PASSED" << endl;
    else { cout << "FAILED (C=" << (int)registers_test.get_carry() << ")" << endl;
           cout << "  BUG: CPL must NOT modify C" << endl; }

    return 0;
}