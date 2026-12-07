// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_a2o_visual.h for the primary calling header

#include "Vtb_a2o_visual__pch.h"

void Vtb_a2o_visual___024root___timing_ready(Vtb_a2o_visual___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_visual___024root___timing_ready\n"); );
    Vtb_a2o_visual__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1ULL & vlSelfRef.__VactTriggered[1U])) {
        vlSelfRef.__VtrigSched_ha5254729__0.ready("@(negedge tb_a2o_visual.clk)");
    }
}

void Vtb_a2o_visual___024root___timing_resume(Vtb_a2o_visual___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_visual___024root___timing_resume\n"); );
    Vtb_a2o_visual__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VtrigSched_ha5254729__0.moveToResumeQueue(
                                                          "@(negedge tb_a2o_visual.clk)");
    vlSelfRef.__VtrigSched_ha5254729__0.resume("@(negedge tb_a2o_visual.clk)");
    if ((2ULL & vlSelfRef.__VactTriggered[1U])) {
        vlSelfRef.__VdlySched.resume();
    }
}

void Vtb_a2o_visual___024root___trigger_orInto__act_vec_ext(VlUnpacked<QData/*63:0*/, 3> &out, const VlUnpacked<QData/*63:0*/, 2> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_visual___024root___trigger_orInto__act_vec_ext\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = (out[n] | in[n]);
        n = ((IData)(1U) + n);
    } while ((1U >= n));
}

void Vtb_a2o_visual___024root___trigger_orInto__act_ext_vec(VlUnpacked<QData/*63:0*/, 2> &out, const VlUnpacked<QData/*63:0*/, 3> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_visual___024root___trigger_orInto__act_ext_vec\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = (out[n] | in[n]);
        n = ((IData)(1U) + n);
    } while ((1U >= n));
}

void Vtb_a2o_visual___024root___eval_triggers_ext__act(Vtb_a2o_visual___024root* vlSelf, const VlUnpacked<QData/*63:0*/, 2> &latched);
#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_a2o_visual___024root___dump_triggers__act_ext(const VlUnpacked<QData/*63:0*/, 3> &ext, const std::string &tag);
#endif  // VL_DEBUG
bool Vtb_a2o_visual___024root___trigger_anySet__act_ext(const VlUnpacked<QData/*63:0*/, 3> &in);
void Vtb_a2o_visual___024root___act_sequent__TOP__1(Vtb_a2o_visual___024root* vlSelf);
void Vtb_a2o_visual___024root___act_sequent__TOP__2(Vtb_a2o_visual___024root* vlSelf);

bool Vtb_a2o_visual___024root___eval_phase__act(Vtb_a2o_visual___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_visual___024root___eval_phase__act\n"); );
    Vtb_a2o_visual__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VactExecute;
    // Body
    {
        // Inlined CFunc: _eval_triggers_vec__act
        vlSelfRef.__VactTriggered[0U] = (QData)((IData)(
                                                        ((IData)(vlSelfRef.tb_a2o_visual__DOT__clk) 
                                                         & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_visual__DOT__clk__0)))));
        vlSelfRef.__VactTriggered[1U] = (QData)((IData)(
                                                        ((vlSelfRef.__VdlySched.awaitingCurrentTime() 
                                                          << 1U) 
                                                         | ((~ (IData)(vlSelfRef.tb_a2o_visual__DOT__clk)) 
                                                            & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_visual__DOT__clk__0)))));
        vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_visual__DOT__clk__0 
            = vlSelfRef.tb_a2o_visual__DOT__clk;
    }
    Vtb_a2o_visual___024root___timing_ready(vlSelf);
    Vtb_a2o_visual___024root___trigger_orInto__act_vec_ext(vlSelfRef.__VactTriggered, vlSelfRef.__VactTriggeredAcc);
    Vtb_a2o_visual___024root___eval_triggers_ext__act(vlSelf, vlSelfRef.__VnbaTriggered);
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_a2o_visual___024root___dump_triggers__act_ext(vlSelfRef.__VactTriggered, "act"s);
    }
#endif
    Vtb_a2o_visual___024root___trigger_orInto__act_ext_vec(vlSelfRef.__VnbaTriggered, vlSelfRef.__VactTriggered);
    __VactExecute = Vtb_a2o_visual___024root___trigger_anySet__act_ext(vlSelfRef.__VactTriggered);
    if (__VactExecute) {
        vlSelfRef.__VactTriggeredAcc.fill(0ULL);
        Vtb_a2o_visual___024root___timing_resume(vlSelf);
        {
            // Inlined CFunc: _eval_act
            if ((1ULL & vlSelfRef.__VactTriggered[2U])) {
                {
                    // Inlined CFunc: _act_sequent__TOP__0
                    vlSelfRef.__Vdly__tb_a2o_visual__DOT__dut__DOT__source_x 
                        = vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x;
                    vlSelfRef.__Vdly__tb_a2o_visual__DOT__dut__DOT__video_y 
                        = vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y;
                    vlSelfRef.__Vdly__tb_a2o_visual__DOT__font_data 
                        = vlSelfRef.tb_a2o_visual__DOT__font_data;
                }
            }
            if ((1ULL & vlSelfRef.__VactTriggered[1U])) {
                Vtb_a2o_visual___024root___act_sequent__TOP__1(vlSelf);
            }
            if ((1ULL & vlSelfRef.__VactTriggered[0U])) {
                Vtb_a2o_visual___024root___act_sequent__TOP__2(vlSelf);
            }
            if ((1ULL & vlSelfRef.__VactTriggered[2U])) {
                {
                    // Inlined CFunc: _act_sequent__TOP__3
                    vlSelfRef.__Vdly__tb_a2o_visual__DOT__dut__DOT__hblank_d 
                        = vlSelfRef.tb_a2o_visual__DOT__dut__DOT__hblank_d;
                }
            }
            if ((1ULL & vlSelfRef.__VactTriggered[0U])) {
                {
                    // Inlined CFunc: _act_sequent__TOP__4
                    vlSelfRef.__Vdly__tb_a2o_visual__DOT__dut__DOT__hblank_d 
                        = vlSelfRef.tb_a2o_visual__DOT__hblank;
                }
            }
        }
    }
    return (__VactExecute);
}

bool Vtb_a2o_visual___024root___trigger_anySet__act_ext(const VlUnpacked<QData/*63:0*/, 3> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_visual___024root___trigger_anySet__act_ext\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        if (in[n]) {
            return (1U);
        }
        n = ((IData)(1U) + n);
    } while ((3U > n));
    return (0U);
}

bool Vtb_a2o_visual___024root___eval_phase__inact(Vtb_a2o_visual___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_visual___024root___eval_phase__inact\n"); );
    Vtb_a2o_visual__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VinactExecute;
    // Body
    __VinactExecute = vlSelfRef.__VdlySched.awaitingZeroDelay();
    if (__VinactExecute) {
        vlSelfRef.__VdlySched.resumeZeroDelay();
    }
    return (__VinactExecute);
}

void Vtb_a2o_visual___024root___trigger_clear__act(VlUnpacked<QData/*63:0*/, 2> &out) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_visual___024root___trigger_clear__act\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = 0ULL;
        n = ((IData)(1U) + n);
    } while ((2U > n));
}

bool Vtb_a2o_visual___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 2> &in);
void Vtb_a2o_visual___024root___nba_sequent__TOP__0(Vtb_a2o_visual___024root* vlSelf);
void Vtb_a2o_visual___024root___nba_comb__TOP__0(Vtb_a2o_visual___024root* vlSelf);

bool Vtb_a2o_visual___024root___eval_phase__nba(Vtb_a2o_visual___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_visual___024root___eval_phase__nba\n"); );
    Vtb_a2o_visual__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = Vtb_a2o_visual___024root___trigger_anySet__act(vlSelfRef.__VnbaTriggered);
    if (__VnbaExecute) {
        {
            // Inlined CFunc: _eval_nba
            if ((1ULL & vlSelfRef.__VnbaTriggered[0U])) {
                Vtb_a2o_visual___024root___nba_sequent__TOP__0(vlSelf);
            }
            if ((1ULL & (vlSelfRef.__VnbaTriggered[1U] 
                         | vlSelfRef.__VnbaTriggered[0U]))) {
                Vtb_a2o_visual___024root___nba_comb__TOP__0(vlSelf);
            }
        }
        Vtb_a2o_visual___024root___trigger_clear__act(vlSelfRef.__VnbaTriggered);
    }
    return (__VnbaExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_a2o_visual___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 2> &triggers, const std::string &tag);
#endif  // VL_DEBUG

void Vtb_a2o_visual___024root___eval(Vtb_a2o_visual___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_visual___024root___eval\n"); );
    Vtb_a2o_visual__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ __VnbaIterCount;
    // Body
    __VnbaIterCount = 0U;
    do {
        if (VL_UNLIKELY(((0x00002710U < __VnbaIterCount)))) {
#ifdef VL_DEBUG
            Vtb_a2o_visual___024root___dump_triggers__act(vlSelfRef.__VnbaTriggered, "nba"s);
#endif
            VL_FATAL_MT("verilog/tb\\tb_a2o_visual.sv", 47, "", "DIDNOTCONVERGE: NBA region did not converge after '--converge-limit' of 10000 tries");
        }
        __VnbaIterCount = ((IData)(1U) + __VnbaIterCount);
        vlSelfRef.__VinactIterCount = 0U;
        do {
            if (VL_UNLIKELY(((0x00002710U < vlSelfRef.__VinactIterCount)))) {
                VL_FATAL_MT("verilog/tb\\tb_a2o_visual.sv", 47, "", "DIDNOTCONVERGE: Inactive region did not converge after '--converge-limit' of 10000 tries");
            }
            vlSelfRef.__VinactIterCount = ((IData)(1U) 
                                           + vlSelfRef.__VinactIterCount);
            vlSelfRef.__VactIterCount = 0U;
            do {
                if (VL_UNLIKELY(((0x00002710U < vlSelfRef.__VactIterCount)))) {
#ifdef VL_DEBUG
                    Vtb_a2o_visual___024root___dump_triggers__act_ext(vlSelfRef.__VactTriggered, "act"s);
#endif
                    VL_FATAL_MT("verilog/tb\\tb_a2o_visual.sv", 47, "", "DIDNOTCONVERGE: Active region did not converge after '--converge-limit' of 10000 tries");
                }
                vlSelfRef.__VactIterCount = ((IData)(1U) 
                                             + vlSelfRef.__VactIterCount);
                vlSelfRef.__VactPhaseResult = Vtb_a2o_visual___024root___eval_phase__act(vlSelf);
            } while (vlSelfRef.__VactPhaseResult);
            vlSelfRef.__VinactPhaseResult = Vtb_a2o_visual___024root___eval_phase__inact(vlSelf);
        } while (vlSelfRef.__VinactPhaseResult);
        vlSelfRef.__VnbaPhaseResult = Vtb_a2o_visual___024root___eval_phase__nba(vlSelf);
    } while (vlSelfRef.__VnbaPhaseResult);
}

void Vtb_a2o_visual___024root____VbeforeTrig_ha5254729__0(Vtb_a2o_visual___024root* vlSelf, const char* __VeventDescription) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_visual___024root____VbeforeTrig_ha5254729__0\n"); );
    Vtb_a2o_visual__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    VlUnpacked<QData/*63:0*/, 2> __VTmp;
    // Body
    __VTmp[0U] = 0ULL;
    __VTmp[1U] = (QData)((IData)(((~ (IData)(vlSelfRef.tb_a2o_visual__DOT__clk)) 
                                  & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_visual__DOT__clk__0))));
    vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_visual__DOT__clk__0 
        = vlSelfRef.tb_a2o_visual__DOT__clk;
    if ((1ULL & __VTmp[1U])) {
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha5254729__0.ready(__VeventDescription);
    }
    vlSelfRef.__VactTriggeredAcc[1U] = (vlSelfRef.__VactTriggeredAcc[1U] 
                                        | __VTmp[1U]);
}

#ifdef VL_DEBUG
void Vtb_a2o_visual___024root___eval_debug_assertions(Vtb_a2o_visual___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_visual___024root___eval_debug_assertions\n"); );
    Vtb_a2o_visual__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}
#endif  // VL_DEBUG
