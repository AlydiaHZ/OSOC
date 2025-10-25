#include <nvboard.h>
#include <Vtop.h>
#include <csignal>

VerilatedContext* contextp = NULL;
Vtop* top = NULL;

void nvboard_bind_all_pins(TOP_NAME* top);


// 监听 Ctrl+C
void handle_sigint(int) {
  contextp->gotFinish(true);
}

// 初始化 Verilator
void init_verilator(int argc, char** argv) {
  contextp = new VerilatedContext();
  top = new Vtop();
  Verilated::mkdir("build/logs");
  contextp->debug(0);
  contextp->randReset(2);
  contextp->traceEverOn(true);
  Verilated::commandArgs(argc, argv);
}

static void single_cycle() {
  top->clk = 0; top->eval();
  top->clk = 1; top->eval();
}

void reset(int n) {
  top->rst = 1;
  while (n-- > 0) single_cycle();
  top->rst = 0;
}

int main(int argc, char** argv) {
  init_verilator(argc, argv);

  nvboard_bind_all_pins(top);
  nvboard_init();

  signal(SIGINT, handle_sigint);

  reset(10); // 复位10个周期
  while (!contextp->gotFinish()) {
    contextp->timeInc(1);
    nvboard_update();
    single_cycle();
  }

  top->final();

#if VM_COVERAGE
  Verilated::mkdir("build/logs");
  contextp->coveragep()->write("build/logs/coverage.dat");
#endif

  return 0;
}
