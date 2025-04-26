// utils.h
#ifndef UTILS_H
#define UTILS_H

#include <cstdint>
#include <string>
#include <unordered_map>

#define ui32 uint32_t
#define i32 int32_t
#define ui16 uint16_t

struct ID_EX;

namespace utils {
    bool checkIntOverflow(const ui32, const ui32, const ui32);
    void jumpOffset(ui32 instruction, ui32& pc);
    ui32 jumpOffsetPipeline(ID_EX id_ex);
    ui32 sign_extend(const ui16& imm);

    void syscall_read_string(ui32* mem, ui32* reg);
    void syscall_open_file(ui32* mem, ui32* reg, std::unordered_map<i32, std::string>&);
    void syscall_read_file(ui32* mem, ui32* reg, std::unordered_map<i32, std::string>&);
    void syscall_write_file(ui32* mem, ui32* reg, std::unordered_map<i32, std::string>&);
    void syscall_close_file(std::unordered_map<i32, std::string>&);
    void syscall_exit_status(ui32* reg, bool halt);

    std::string get_general_register(ui32 reg);
    std::string get_opcode(const uint8_t, const uint8_t);
}

#endif
