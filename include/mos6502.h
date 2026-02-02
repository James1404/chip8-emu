#ifndef MOS6502_H
#define MOS6502_H

#include "common.h"

typedef enum Status {
    STATUS_FLAG_NEGATIVE  = 1 << 0,
    STATUS_FLAG_OVERFLOW  = 1 << 1,
    STATUS_FLAG_BREAK     = 1 << 2,
    STATUS_FLAG_DECIMAl   = 1 << 3,
    STATUS_FLAG_INTERRUPT = 1 << 4,
    STATUS_FLAG_ZERO      = 1 << 5,
    STATUS_FLAG_CARRY     = 1 << 6,
} Status;

#define STATUS_SET(v, flag) (v) |= (flag)
#define STATUS_CLEAR(v, flag) (v) &= (flag)
#define STATUS_TOGGLE(v, flag) (v) ^= (flag)
#define STATUS_GET(v, flag) ((v >> flag) & 1)

typedef struct mos6502 {
    u8 a, x, y;
    u8 sp;
    u8 status;
    u16 pc;
} mos6502;

mos6502 mos6502_make(void);
void mos6502_free(mos6502* cpu);

void mos6502_load(mos6502* cpu, const char* path);

/* typedef enum Opcode { */
/*     OPCODE_BRK     = 0x00, */
/*     OPCODE_BPL_REL = 0x10, */
/*     OPCODE_JSR_ABS = 0x20, */
/*     OPCODE_BMI_REL = 0x30, */
/*     OPCODE_RTI     = 0x40, */
/*     OPCODE_BVC_REL = 0x50, */
/*     OPCODE_RTS     = 0x60, */
/*     OPCODE_BVS_REL = 0x70, */
/*     // OPCODE_EMPTY_01 = 0x80, */
/*     OPCODE_BCC_REL = 0x90, */
/*     OPCODE_LDY     = 0xA0, */
/*     OPCODE_BCS_REL = 0xB0, */
/*     OPCODE_CPY     = 0xC0, */
/*     OPCODE_BNE_REL = 0xD0, */
/*     OPCODE_CPX     = 0xE0, */
/*     OPCODE_BEQ_REL = 0xF0, */

/*     OPCODE_ORA_X_IND = 0x01, */
/*     OPCODE_ORA_IND_Y = 0x11, */
/*     OPCODE_AND_X_IND = 0x21, */
/*     OPCODE_AND_IND_Y = 0x31, */
/*     OPCODE_EOR_X_IND = 0x41, */
/*     OPCODE_EOR_IND_Y = 0x51, */
/*     OPCODE_ADC_X_IND = 0x61, */
/*     OPCODE_ADC_IND_Y = 0x71, */
/*     OPCODE_STA_X_IND = 0x81, */
/*     OPCODE_STA_IND_Y = 0x91, */
/*     OPCODE_LDA_X_IND = 0xA1, */
/*     OPCODE_LDA_IND_Y = 0xB1, */
/*     OPCODE_CMP_X_IND = 0xC1, */
/*     OPCODE_CMP_IND_Y = 0xD1, */
/*     OPCODE_SBC_X_IND = 0xE1, */
/*     OPCODE_SBC_IND_Y = 0xF1, */

/*     // OPCODE_EMPTY_02 = 0x02, */
/*     // OPCODE_EMPTY_03 = 0x12, */
/*     // OPCODE_EMPTY_04 = 0x22, */
/*     // OPCODE_EMPTY_05 = 0x32, */
/*     // OPCODE_EMPTY_06 = 0x42, */
/*     // OPCODE_EMPTY_07 = 0x52, */
/*     // OPCODE_EMPTY_08 = 0x62, */
/*     // OPCODE_EMPTY_09 = 0x72, */
/*     // OPCODE_EMPTY_10 = 0x82, */
/*     // OPCODE_EMPTY_11 = 0x92, */
/*     OPCODE_LDX = 0xA2, */
/*     // OPCODE_EMPTY_12 = 0xB2, */
/*     // OPCODE_EMPTY_13 = 0xC2, */
/*     // OPCODE_EMPTY_14 = 0xD2, */
/*     // OPCODE_EMPTY_15 = 0xE2, */
/*     // OPCODE_EMPTY_16 = 0xF2, */

/*     // OPCODE_EMPTY_17 = 0x03, */
/*     // OPCODE_EMPTY_18 = 0x13, */
/*     // OPCODE_EMPTY_19 = 0x23, */
/*     // OPCODE_EMPTY_20 = 0x33, */
/*     // OPCODE_EMPTY_21 = 0x43, */
/*     // OPCODE_EMPTY_22 = 0x53, */
/*     // OPCODE_EMPTY_23 = 0x63, */
/*     // OPCODE_EMPTY_24 = 0x73, */
/*     // OPCODE_EMPTY_25 = 0x83, */
/*     // OPCODE_EMPTY_26 = 0x93, */
/*     // OPCODE_EMPTY_27 = 0xA3, */
/*     // OPCODE_EMPTY_28 = 0xB3, */
/*     // OPCODE_EMPTY_29 = 0xC3, */
/*     // OPCODE_EMPTY_30 = 0xD3, */
/*     // OPCODE_EMPTY_31 = 0xE3, */
/*     // OPCODE_EMPTY_32 = 0xF3, */

/*     // OPCODE_EMPTY_33  = 0x04, */
/*     // OPCODE_EMPTY_34  = 0x14, */
/*     OPCODE_BIT_ZPG = 0x24, */
/*     // OPCODE_EMPTY_35  = 0x34, */
/*     // OPCODE_EMPTY_36  = 0x44, */
/*     // OPCODE_EMPTY_37  = 0x54, */
/*     // OPCODE_EMPTY_38  = 0x64, */
/*     // OPCODE_EMPTY_39  = 0x74, */
/*     OPCODE_STY_ZPG   = 0x84, */
/*     OPCODE_STY_ZPG_X = 0x94, */
/*     OPCODE_LDY_ZPG   = 0xA4, */
/*     OPCODE_LDY_ZPG_X = 0xB4, */
/*     OPCODE_CPY_ZPG   = 0xC4, */
/*     // OPCODE_EMPTY_40  = 0xD4, */
/*     OPCODE_CPX_ZPG = 0xE4, */
/*     // OPCODE_EMPTY_41  = 0xF4, */

/*     OPCODE_ORA_ZPG   = 0x05, */
/*     OPCODE_ORA_ZPG_X = 0x15, */
/*     OPCODE_AND_ZPG   = 0x25, */
/*     OPCODE_AND_ZPG_X = 0x35, */
/*     OPCODE_EOR_ZPG   = 0x45, */
/*     OPCODE_EOR_ZPG_X = 0x55, */
/*     OPCODE_ADC_ZPG   = 0x65, */
/*     OPCODE_ADC_ZPG_X = 0x75, */
/*     OPCODE_STA_ZPG   = 0x85, */
/*     OPCODE_STA_ZPG_X = 0x95, */
/*     OPCODE_LDA_ZPG   = 0xA5, */
/*     OPCODE_LDA_ZPG_X = 0xB5, */
/*     OPCODE_CMP_ZPG   = 0xC5, */
/*     OPCODE_CMP_ZPG_X = 0xD5, */
/*     OPCODE_SBC_ZPG   = 0xE5, */
/*     OPCODE_SBC_ZPG_X = 0xF5, */

/*     OPCODE_ASL_ZPG   = 0x06, */
/*     OPCODE_ASL_ZPG_X = 0x16, */
/*     OPCODE_ROL_ZPG   = 0x26, */
/*     OPCODE_ROL_ZPG_X = 0x36, */
/*     OPCODE_LSR_ZPG   = 0x46, */
/*     OPCODE_LSR_ZPG_X = 0x56, */
/*     OPCODE_ROR_ZPG   = 0x66, */
/*     OPCODE_ROR_ZPG_X = 0x76, */
/*     OPCODE_STX_ZPG   = 0x86, */
/*     OPCODE_STX_ZPG_X = 0x96, */
/*     OPCODE_LDX_ZPG   = 0xA6, */
/*     OPCODE_LDX_ZPG_X = 0xB6, */
/*     OPCODE_DEC_ZPG   = 0xC6, */
/*     OPCODE_DEC_ZPG_X = 0xD6, */
/*     OPCODE_INC_ZPG   = 0xE6, */
/*     OPCODE_INC_ZPG_X = 0xF6, */

/*     // OPCODE_EMPTY_42 = 0x07, */
/*     // OPCODE_EMPTY_43 = 0x17, */
/*     // OPCODE_EMPTY_44 = 0x27, */
/*     // OPCODE_EMPTY_45 = 0x37, */
/*     // OPCODE_EMPTY_46 = 0x47, */
/*     // OPCODE_EMPTY_47 = 0x57, */
/*     // OPCODE_EMPTY_48 = 0x67, */
/*     // OPCODE_EMPTY_49 = 0x77, */
/*     // OPCODE_EMPTY_50 = 0x87, */
/*     // OPCODE_EMPTY_51 = 0x97, */
/*     // OPCODE_EMPTY_52 = 0xA7, */
/*     // OPCODE_EMPTY_53 = 0xB7, */
/*     // OPCODE_EMPTY_54 = 0xC7, */
/*     // OPCODE_EMPTY_55 = 0xD7, */
/*     // OPCODE_EMPTY_56 = 0xE7, */
/*     // OPCODE_EMPTY_57 = 0xF7, */

/*     OPCODE_PHP = 0x08, */
/*     OPCODE_CLC = 0x18, */
/*     OPCODE_PLP = 0x28, */
/*     OPCODE_SEC = 0x38, */
/*     OPCODE_PHA = 0x48, */
/*     OPCODE_CLI = 0x58, */
/*     OPCODE_PLA = 0x68, */
/*     OPCODE_SEI = 0x78, */
/*     OPCODE_DEY = 0x88, */
/*     OPCODE_TYA = 0x98, */
/*     OPCODE_TAY = 0xA8, */
/*     OPCODE_CLV = 0xB8, */
/*     OPCODE_INY = 0xC8, */
/*     OPCODE_CLD = 0xD8, */
/*     OPCODE_INX = 0xE8, */
/*     OPCODE_SED = 0xF8, */

/*     OPCODE_ORA       = 0x09, */
/*     OPCODE_ORA_ABS_Y = 0x19, */
/*     OPCODE_AND       = 0x29, */
/*     OPCODE_AND_ABS_Y = 0x39, */
/*     OPCODE_EOR       = 0x49, */
/*     OPCODE_EOR_ABS_Y = 0x59, */
/*     OPCODE_ADC       = 0x69, */
/*     OPCODE_ADC_ABS_Y = 0x79, */
/*     // OPCODE_EMPTY_58  = 0x89, */
/*     OPCODE_STA_ABS_Y = 0x99, */
/*     OPCODE_LDA       = 0xA9, */
/*     OPCODE_LDA_ABS_Y = 0xB9, */
/*     OPCODE_CMP       = 0xC9, */
/*     OPCODE_CMP_ABS_Y = 0xD9, */
/*     OPCODE_SBC       = 0xE9, */
/*     OPCODE_SBC_ABS_Y = 0xF9, */

/*     OPCODE_ASL = 0x0A, */
/*     // OPCODE_EMPTY_59 = 0x1A, */
/*     OPCODE_ROL = 0x2A, */
/*     // OPCODE_EMPTY_60 = 0x3A, */
/*     OPCODE_LSR = 0x4A, */
/*     // OPCODE_EMPTY_61 = 0x5A, */
/*     OPCODE_ROR = 0x6A, */
/*     // OPCODE_EMPTY_62 = 0x7A, */
/*     OPCODE_TXA = 0x8A, */
/*     OPCODE_TXS = 0x9A, */
/*     OPCODE_TAX = 0xAA, */
/*     OPCODE_TSX = 0xBA, */
/*     OPCODE_DEX = 0xCA, */
/*     // OPCODE_EMPTY_63 = 0xDA, */
/*     OPCODE_NOP = 0xEA, */
/*     // OPCODE_EMPTY_64 = 0xFA, */

/*     // OPCODE_EMPTY_65 = 0x0B, */
/*     // OPCODE_EMPTY_66 = 0x1B, */
/*     // OPCODE_EMPTY_67 = 0x2B, */
/*     // OPCODE_EMPTY_68 = 0x3B, */
/*     // OPCODE_EMPTY_69 = 0x4B, */
/*     // OPCODE_EMPTY_70 = 0x5B, */
/*     // OPCODE_EMPTY_71 = 0x6B, */
/*     // OPCODE_EMPTY_72 = 0x7B, */
/*     // OPCODE_EMPTY_73 = 0x8B, */
/*     // OPCODE_EMPTY_74 = 0x9B, */
/*     // OPCODE_EMPTY_75 = 0xAB, */
/*     // OPCODE_EMPTY_76 = 0xBB, */
/*     // OPCODE_EMPTY_77 = 0xCB, */
/*     // OPCODE_EMPTY_78 = 0xDB, */
/*     // OPCODE_EMPTY_79 = 0xEB, */
/*     // OPCODE_EMPTY_80 = 0xFB, */

/*     // OPCODE_EMPTY_81  = 0x0C, */
/*     // OPCODE_EMPTY_82  = 0x1C, */
/*     OPCODE_BIT_ABS = 0x2C, */
/*     // OPCODE_EMPTY_83  = 0x3C, */
/*     OPCODE_JMP_ABS = 0x4C, */
/*     // OPCODE_EMPTY_84  = 0x5C, */
/*     OPCODE_JMP_IND = 0x6C, */
/*     // OPCODE_EMPTY_85  = 0x7C, */
/*     OPCODE_STY_ABS = 0x8C, */
/*     // OPCODE_EMPTY_86  = 0x9C, */
/*     OPCODE_LDY_ABS   = 0xAC, */
/*     OPCODE_LDY_ABS_X = 0xBC, */
/*     OPCODE_CPY_ABS   = 0xCC, */
/*     // OPCODE_EMPTY_87  = 0xDC, */
/*     OPCODE_CPX_ABS = 0xEC, */
/*     // OPCODE_EMPTY_88  = 0xFC, */

/*     OPCODE_ORA_ABS   = 0x0D, */
/*     OPCODE_ORA_ABS_X = 0x1D, */
/*     OPCODE_AND_ABS   = 0x2D, */
/*     OPCODE_AND_ABS_X = 0x3D, */
/*     OPCODE_EOR_ABS   = 0x4D, */
/*     OPCODE_EOR_ABS_X = 0x5D, */
/*     OPCODE_ADC_ABS   = 0x6D, */
/*     OPCODE_ADC_ABS_X = 0x7D, */
/*     OPCODE_STA_ABS   = 0x8D, */
/*     OPCODE_STA_ABS_X = 0x9D, */
/*     OPCODE_LDA_ABS   = 0xAD, */
/*     OPCODE_LDA_ABS_X = 0xBD, */
/*     OPCODE_CMP_ABS   = 0xCD, */
/*     OPCODE_CMP_ABS_X = 0xDD, */
/*     OPCODE_SBC_ABS   = 0xED, */
/*     OPCODE_SBC_ABS_X = 0xFD, */

/*     OPCODE_ASL_ABS   = 0x0E, */
/*     OPCODE_ASL_ABS_X = 0x1E, */
/*     OPCODE_ROL_ABS   = 0x2E, */
/*     OPCODE_ROL_ABS_X = 0x3E, */
/*     OPCODE_LSR_ABS   = 0x4E, */
/*     OPCODE_LSR_ABS_X = 0x5E, */
/*     OPCODE_ROR_ABS   = 0x6E, */
/*     OPCODE_ROR_ABS_X = 0x7E, */
/*     OPCODE_STX_ABS   = 0x8E, */
/*     // OPCODE_EMPTY_89  = 0x9E, */
/*     OPCODE_LDX_ABS   = 0xAE, */
/*     OPCODE_LDX_ABS_Y = 0xBE, */
/*     OPCODE_DEC_ABS   = 0xCE, */
/*     OPCODE_DEC_ABS_X = 0xDE, */
/*     OPCODE_INC_ABS   = 0xEE, */
/*     OPCODE_INC_ABS_X = 0xFE, */

/*     // OPCODE_EMPTY_90  = 0x0F, */
/*     // OPCODE_EMPTY_91  = 0x1F, */
/*     // OPCODE_EMPTY_92  = 0x2F, */
/*     // OPCODE_EMPTY_93  = 0x3F, */
/*     // OPCODE_EMPTY_94  = 0x4F, */
/*     // OPCODE_EMPTY_95  = 0x5F, */
/*     // OPCODE_EMPTY_96  = 0x6F, */
/*     // OPCODE_EMPTY_97  = 0x7F, */
/*     // OPCODE_EMPTY_98  = 0x8F, */
/*     // OPCODE_EMPTY_99  = 0x9F, */
/*     // OPCODE_EMPTY_100 = 0xAF, */
/*     // OPCODE_EMPTY_101 = 0xBF, */
/*     // OPCODE_EMPTY_102 = 0xCF, */
/*     // OPCODE_EMPTY_103 = 0xDF, */
/*     // OPCODE_EMPTY_104 = 0xEF, */
/*     // OPCODE_EMPTY_105 = 0xFF, */
/* } Opcode; */

typedef enum Opcode {
    OPCODE_ADC,
    OPCODE_AND,
    OPCODE_ASL,
    OPCODE_BCC,
    OPCODE_BCS,
    OPCODE_BEQ,
    OPCODE_BIT,
    OPCODE_BMI,
    OPCODE_BNE,
    OPCODE_BPL,
    OPCODE_BRK,
    OPCODE_BVC,
    OPCODE_BVS,
    OPCODE_CLC,
    OPCODE_CLD,
    OPCODE_CLI,
    OPCODE_CLV,
    OPCODE_CMP,
    OPCODE_CPX,
    OPCODE_CPY,
    OPCODE_DEC,
    OPCODE_DEX,
    OPCODE_DEY,
    OPCODE_EOR,
    OPCODE_INC,
    OPCODE_INX,
    OPCODE_INY,
    OPCODE_JMP,
    OPCODE_JSR,
    OPCODE_LDA,
    OPCODE_LDX,
    OPCODE_LDY,
    OPCODE_LSR,
    OPCODE_NOPCODE,
    OPCODE_ORA,
    OPCODE_PHA,
    OPCODE_PHP,
    OPCODE_PLA,
    OPCODE_PLP,
    OPCODE_ROL,
    OPCODE_ROR,
    OPCODE_RTI,
    OPCODE_RTS,
    OPCODE_SBC,
    OPCODE_SEC,
    OPCODE_SED,
    OPCODE_SEI,
    OPCODE_STA,
    OPCODE_STX,
    OPCODE_STY,
    OPCODE_TAX,
    OPCODE_TAY,
    OPCODE_TSX,
    OPCODE_TXA,
    OPCODE_TXS,
    OPCODE_TYA,
} Opcode;

typedef enum AddressingMode {
    ADDRESSING_MODE_NONE,
    ADDRESSING_MODE_IMMEDIATE,
    ADDRESSING_MODE_ZERO_PAGE,
    ADDRESSING_MODE_ZERO_PAGE_X,
    ADDRESSING_MODE_ABSOLUTE,
    ADDRESSING_MODE_ABSOLUTE_X,
    ADDRESSING_MODE_ABSOLUTE_Y,
    ADDRESSING_MODE_INDIRECT_X,
    ADDRESSING_MODE_INDIRECT_Y,
} AddressingMode;

typedef struct Instruction {
    Opcode opcode;
    AddressingMode mode;
} Instruction;

#endif
