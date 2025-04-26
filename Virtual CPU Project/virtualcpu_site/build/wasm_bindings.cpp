#include <emscripten.h>
#include <string>
#include <vector>
#include <sstream>
#include <iostream>
#include "virtual_cpu.h"
#include "Assembler.h"

/*
emcc Assembler.cpp control_unit.cpp flags.cpp utils.cpp virtual_cpu.cpp wasm_bindings.cpp ^
-s WASM=1 ^
-s EXCEPTION_CATCHING_ALLOWED="['1']" ^
-s EXPORTED_FUNCTIONS="['_load_program','_run_program','_debug','_get_register_value','_get_memory_value','_get_stack_value','_get_pc','_get_log_output']" ^
-s EXPORTED_RUNTIME_METHODS="['ccall','cwrap']" ^
-s TOTAL_MEMORY=2147483648 ^
-s ALLOW_MEMORY_GROWTH=1 ^
-o virtualcpu.js

emcc Assembler.cpp control_unit.cpp flags.cpp utils.cpp virtual_cpu.cpp wasm_bindings.cpp ^
-s WASM=1 ^
-s EXCEPTION_CATCHING_ALLOWED="['1']" ^
-s EXPORTED_FUNCTIONS="['_load_program','_run_program','_debug','_get_register_value','_get_log_output']" ^
-s EXPORTED_RUNTIME_METHODS="['ccall','cwrap']" ^
-s ALLOW_MEMORY_GROWTH=1 ^
-o virtualcpu.js

emcc Assembler.cpp control_unit.cpp flags.cpp utils.cpp virtual_cpu.cpp wasm_bindings.cpp ^
-s WASM=1 ^
-s EXCEPTION_CATCHING_ALLOWED="['1']" ^
-s EXPORTED_FUNCTIONS="['_load_program','_run_program', '_step', '_is_halted', '_debug','_get_register_value','_get_log_output', '_get_instruction_string', '_reset_cpu', '_get_cycles', '_get_stalled_cycles', '_display_pipeline', '_get_register_for_display']" ^
-s EXPORTED_RUNTIME_METHODS="['ccall','cwrap']" ^
-s ALLOW_MEMORY_GROWTH=1 ^
-s ASSERTIONS=2 ^
-s SAFE_HEAP=1 ^
-s EXIT_RUNTIME=1 ^
-o virtualcpu.js

*/

static CPU cpu;
static std::stringstream log_stream;

extern "C" {


EMSCRIPTEN_KEEPALIVE
void load_program(const char* input) {
    std::string code(input);
    std::cout << input << std::endl;
    std::vector<uint32_t> program_binary;
    Assembler assembler(code,"\n");
    
    int fail = assembler.encodeInstructions(program_binary);
    std::cout << "Calling Assembler" << std::endl;

    // debugging
    for (auto i : program_binary){
        std::cout << i << std::endl;
    }

    if (fail != -1){
        log_stream.str("");
        log_stream << "Assembler failed to encode instructions.\n";
        std::cout << "Assembler failed to encode instructions.\n";
        return;
    }
    
    cpu.loadProgram(program_binary);
    log_stream.str("");
    log_stream << "Program loaded with " << program_binary.size() << " instructions\n";
    std::cout << "Program loaded with " << program_binary.size() << " instructions\n";
    
    // temp (manually fill mem)
    char message[] = "Hello World\0";
    memcpy(cpu.memory+31, message, sizeof(message)); 
    char message2[] = "Registers are not equal\0";
    memcpy(cpu.memory + 40, message2, sizeof(message2));
    char message1[] = "Registers are equal\0";
    memcpy(cpu.memory + 50, message1, sizeof(message1));

}

EMSCRIPTEN_KEEPALIVE
void run_program() {
    // log_stream << "Execution started...\n";
    cpu.run_pipeline();
    // temp
    log_stream << cpu.temp << std::endl;
    log_stream << "Execution finished.\n";
}

EMSCRIPTEN_KEEPALIVE
void debug() {
    log_stream << "Debug started...\n";
    cpu.debug_pipeline();
}

EMSCRIPTEN_KEEPALIVE
int get_register_value(int index) {
    return cpu.registers[index]; 
}

EMSCRIPTEN_KEEPALIVE
const char* get_register_for_display(uint32_t reg){
    static std::string name;
    name = utils::get_general_register(reg);
    return name.c_str();
}


EMSCRIPTEN_KEEPALIVE
int get_memory_value(int index) {
    return cpu.memory[index]; // assumes you have CPU::getMemoryWord
}

EMSCRIPTEN_KEEPALIVE
int get_stack_value(int index) {
    return cpu.memory[(STACK_MEMORY_BOUND-8)+index]; // optional, or slice out of memory if needed
}

EMSCRIPTEN_KEEPALIVE
int get_pc() {
    return cpu.pc;
}

EMSCRIPTEN_KEEPALIVE
int get_cycles() {
    return cpu.cycles;
}

EMSCRIPTEN_KEEPALIVE
int get_stalled_cycles() {
    return cpu.stalled_cycles;
}

EMSCRIPTEN_KEEPALIVE
const char* display_pipeline() {
    static std::string result;

    // auto check_NOP = [](uint32_t code, uint32_t code1) -> std::string {
    //     return (code == 0) ? "NOP" : utils::get_opcode(code,code1);
    // };

    result = "| " + utils::get_opcode((cpu.if_id.instruction >> 26),(cpu.if_id.instruction & 0x3F)) + " |" +
             "| " + utils::get_opcode(cpu.id_ex.opcode, cpu.id_ex.function_opcode) + " |" +
             "| " + utils::get_opcode(cpu.ex_mem.opcode, cpu.ex_mem.function_opcode) + " |" +
             "| " + utils::get_opcode(cpu.mem_wb.opcode,cpu.mem_wb.function_opcode) + " |" +
             "| " + utils::get_opcode(cpu.wb_display.opcode, cpu.wb_display.function_opcode) + " |";

    return result.c_str();
}

// EMSCRIPTEN_KEEPALIVE
// const char* display_pipeline_registers() {
//     cpu.display_pipeline_registers();
// }

EMSCRIPTEN_KEEPALIVE
const char* get_instruction_string() {
    std::string result = utils::get_opcode((cpu.if_id.instruction >> 26),(cpu.if_id.instruction & 0x3F));
    // if (result == "0"){
    //     result = "NOP";
    // }
    return result.c_str();
}

EMSCRIPTEN_KEEPALIVE
const char* get_log_output() {
    return log_stream.str().c_str();
}

EMSCRIPTEN_KEEPALIVE
void step() {
    if (!cpu.halted) {
        cpu.WB();
        cpu.mem();
        cpu.execute();
        cpu.decode();
        cpu.fetch_pipeline();
        cpu.cycles++;

        // Optional display output (can be removed or logged to JS if needed)
        cpu.display_general_registers();
        cpu.display_memory(STACK_MEMORY_BOUND - 10, STACK_MEMORY_BOUND);
        cpu.display_pipeline_registers();
        cpu.display_pipeline();
    }
}

EMSCRIPTEN_KEEPALIVE
bool is_halted() {
    return cpu.halted;
}

EMSCRIPTEN_KEEPALIVE
void reset_cpu(){
    cpu.reset();
    log_stream.str("");
    log_stream.clear();

    // Update JavaScript UI immediately
    std::string log = log_stream.str();
    EM_ASM_({
        document.getElementById("log-text").textContent = UTF8ToString($0);
    }, log.c_str());  // Pass the log to JavaScript to update the UI
}

} // extern "C"
