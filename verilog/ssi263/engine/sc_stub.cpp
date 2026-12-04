// Verilator 5.050: verilated.o references sc_time_stamp() even without
// --timing. --binary builds get a generated stub; a --cc --exe build with a
// C++ main must supply one. The engine_replay driver never uses Verilog
// timing events (plain eval loop), so a constant stub is correct.
double sc_time_stamp() { return 0.0; }
