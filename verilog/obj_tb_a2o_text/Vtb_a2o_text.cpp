// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Model implementation (design independent parts)

#include "Vtb_a2o_text__pch.h"

//============================================================
// Constructors

Vtb_a2o_text::Vtb_a2o_text(VerilatedContext* _vcontextp__, const char* _vcname__)
    : VerilatedModel{*_vcontextp__}
    , vlSymsp{new Vtb_a2o_text__Syms(contextp(), _vcname__, this)}
    , rootp{&(vlSymsp->TOP)}
{
    // Register model with the context
    contextp()->addModel(this);
}

Vtb_a2o_text::Vtb_a2o_text(const char* _vcname__)
    : Vtb_a2o_text(Verilated::threadContextp(), _vcname__)
{
}

//============================================================
// Destructor

Vtb_a2o_text::~Vtb_a2o_text() {
    delete vlSymsp;
}

//============================================================
// Evaluation function

#ifdef VL_DEBUG
void Vtb_a2o_text___024root___eval_debug_assertions(Vtb_a2o_text___024root* vlSelf);
#endif  // VL_DEBUG
void Vtb_a2o_text___024root___eval_static(Vtb_a2o_text___024root* vlSelf);
void Vtb_a2o_text___024root___eval_initial(Vtb_a2o_text___024root* vlSelf);
void Vtb_a2o_text___024root___eval_settle(Vtb_a2o_text___024root* vlSelf);
void Vtb_a2o_text___024root___eval(Vtb_a2o_text___024root* vlSelf);

void Vtb_a2o_text::eval_step() {
    VL_DEBUG_IF(VL_DBG_MSGF("+++++TOP Evaluate Vtb_a2o_text::eval_step\n"); );
#ifdef VL_DEBUG
    // Debug assertions
    Vtb_a2o_text___024root___eval_debug_assertions(&(vlSymsp->TOP));
#endif  // VL_DEBUG
    vlSymsp->__Vm_deleter.deleteAll();
    if (VL_UNLIKELY(!vlSymsp->__Vm_didInit)) {
        VL_DEBUG_IF(VL_DBG_MSGF("+ Initial\n"););
        Vtb_a2o_text___024root___eval_static(&(vlSymsp->TOP));
        Vtb_a2o_text___024root___eval_initial(&(vlSymsp->TOP));
        Vtb_a2o_text___024root___eval_settle(&(vlSymsp->TOP));
        vlSymsp->__Vm_didInit = true;
    }
    VL_DEBUG_IF(VL_DBG_MSGF("+ Eval\n"););
    Vtb_a2o_text___024root___eval(&(vlSymsp->TOP));
    // Evaluate cleanup
    Verilated::endOfEval(vlSymsp->__Vm_evalMsgQp);
}

//============================================================
// Events and timing
bool Vtb_a2o_text::eventsPending() { return !vlSymsp->TOP.__VdlySched.empty() && !contextp()->gotFinish(); }

uint64_t Vtb_a2o_text::nextTimeSlot() { return vlSymsp->TOP.__VdlySched.nextTimeSlot(); }

//============================================================
// Utilities

const char* Vtb_a2o_text::name() const {
    return vlSymsp->name();
}

//============================================================
// Invoke final blocks

void Vtb_a2o_text___024root___eval_final(Vtb_a2o_text___024root* vlSelf);

VL_ATTR_COLD void Vtb_a2o_text::final() {
    contextp()->executingFinal(true);
    Vtb_a2o_text___024root___eval_final(&(vlSymsp->TOP));
    contextp()->executingFinal(false);
}

//============================================================
// Implementations of abstract methods from VerilatedModel

const char* Vtb_a2o_text::hierName() const { return vlSymsp->name(); }
const char* Vtb_a2o_text::modelName() const { return "Vtb_a2o_text"; }
unsigned Vtb_a2o_text::threads() const { return 1; }
void Vtb_a2o_text::prepareClone() const { contextp()->prepareClone(); }
void Vtb_a2o_text::atClone() const {
    contextp()->threadPoolpOnClone();
}
