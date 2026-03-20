#define LED_REG_BASE         0x10000000

// Global Signal
#define RISCV_QUIT         0x00       // "NULL Char detected by led_model"; 
// RISCV Signal 
#define RISCV_START        0x80       // "Test start by RISCV";
#define RISCV_FINISH       0x81       // "Test complete by RISCV";
#define RISCV_FAIL         0x82       // "Msg code FAIL by RISCV";
#define RISCV_PASS         0x83       // "Msg code PASS by RISCV";     

void sim_start();
void sim_pass();
void sim_fail();
void sim_finish();
void print(char string_val []);
void printf(const char* fmt, ...);
