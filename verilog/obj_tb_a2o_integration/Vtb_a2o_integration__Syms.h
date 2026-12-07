// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Symbol table internal header
//
// Internal details; most calling programs do not need this header,
// unless using verilator public meta comments.

#ifndef VERILATED_VTB_A2O_INTEGRATION__SYMS_H_
#define VERILATED_VTB_A2O_INTEGRATION__SYMS_H_  // guard

#include "verilated.h"

// INCLUDE MODEL CLASS

#include "Vtb_a2o_integration.h"

// INCLUDE MODULE CLASSES
#include "Vtb_a2o_integration___024root.h"

// SYMS CLASS (contains all model state)
class alignas(VL_CACHE_LINE_BYTES) Vtb_a2o_integration__Syms final : public VerilatedSyms {
  public:
    // INTERNAL STATE
    Vtb_a2o_integration* const __Vm_modelp;
    VlDeleter __Vm_deleter;
    bool __Vm_didInit = false;

    // MODULE INSTANCE STATE
    Vtb_a2o_integration___024root  TOP;

    // CONSTRUCTORS
    Vtb_a2o_integration__Syms(VerilatedContext* contextp, const char* namep, Vtb_a2o_integration* modelp);
    ~Vtb_a2o_integration__Syms();

    // METHODS
    const char* name() const { return TOP.vlNamep; }
};

#endif  // guard
