#include <systemc.h>

SC_MODULE(Adder) {
    sc_in<int> a;
    sc_in<int> b;
    sc_out<int> sum;

    void do_add() {
        sum.write(a.read() + b.read());
    }

    SC_CTOR(Adder) {
        SC_METHOD(do_add);
        sensitive << a << b;
    }
};

int sc_main(int argc, char* argv[]) {
    sc_signal<int> sig_a, sig_b, sig_sum;

    Adder adder("adder");
    adder.a(sig_a);
    adder.b(sig_b);
    adder.sum(sig_sum);

    sig_a.write(5);
    sig_b.write(3);

    std::cout << "SystemC Example: Simple Adder" << std::endl;
    std::cout << "Input a: " << sig_a.read() << std::endl;
    std::cout << "Input b: " << sig_b.read() << std::endl;

    sc_start();

    std::cout << "Output sum: " << sig_sum.read() << std::endl;
    std::cout << "Expected: 8 (5 + 3)" << std::endl;

    if (sig_sum.read() == 8) {
        std::cout << "TEST PASSED!" << std::endl;
        return 0;
    } else {
        std::cout << "TEST FAILED!" << std::endl;
        return 1;
    }
}
