#include <memory>
#include <verilated.h>
#include "Vtop.h"
#include <cassert>
#include <csignal>
#include <unistd.h>

// Using unique_ptr is similar to
// "VerilatedContext* contextp = new VerilatedContext" then deleting at end.
const std::unique_ptr<VerilatedContext> contextp{new VerilatedContext};

void handle_sigint(int) {
  contextp->gotFinish(true);
}

int main(int argc, char** argv) {
  // Create logs/ directory in case we have traces to put under it
  Verilated::mkdir("build/logs");

  // Set debug level, 0 is off, 9 is highest presently used
  contextp->debug(0);

  // Randomization reset policy
  contextp->randReset(2);

  // Verilator must compute traced signals
  contextp->traceEverOn(true);

  // Pass arguments so Verilated code can see them, e.g. $value$plusargs
  // This needs to be called before you create any model
  contextp->commandArgs(argc, argv);

  // Construct the Verilated model, from Vtop.h generated from Verilating "top.v".
  // Using unique_ptr is similar to "Vtop* top = new Vtop" then deleting at end.
  // "TOP" will be the hierarchical name of the module.
  const std::unique_ptr<Vtop> top{new Vtop{contextp.get(), "TOP"}};

  // listening Ctrl+C
  signal(SIGINT, handle_sigint);

  while (!contextp->gotFinish()) {
    contextp->timeInc(1);

    int a = rand() & 1;
    int b = rand() & 1;

    top->a = a;
    top->b = b;

    top->eval();

    VL_PRINTF("a = %d, b = %d, f = %d\n", a, b, top->f);

    assert(top->f == (a ^ b));

    usleep(500000);
  }

  // Final model cleanup
  top->final();

  // Coverage analysis (calling write only after the test is known to pass)
#if VM_COVERAGE
  Verilated::mkdir("build/logs");
  contextp->coveragep()->write("build/logs/coverage.dat");
#endif

  // Return good completion status
  // Don't use exit() or destructor won't get called
  return 0;
}
