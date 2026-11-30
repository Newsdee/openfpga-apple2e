// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_a2o_game.h for the primary calling header

#include "Vtb_a2o_game__pch.h"

void Vtb_a2o_game___024root___nba_comb__TOP__0(Vtb_a2o_game___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_game___024root___nba_comb__TOP__0\n"); );
    Vtb_a2o_game__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__joystick_fire_released 
        = (1U & ((~ ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                     >> 4U)) & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__joystick_buttons_d)));
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__joystick_fire_pressed 
        = (1U & ((~ (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__joystick_buttons_d)) 
                 & ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                    >> 4U)));
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_pressed 
        = ((IData)(vlSelfRef.tb_a2o_game__DOT__active) 
           & ((~ ((IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__joystick_buttons_d) 
                  >> 1U)) & ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                             >> 5U)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_2 = ((0x37edU 
                                                 == (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__ms_divider)) 
                                                & ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                                                   >> 5U));
    vlSelfRef.tb_a2o_game__DOT__game__DOT__ncell = vlSelfRef.tb_a2o_game__DOT__gcell;
    if ((9U > (IData)(vlSelfRef.tb_a2o_game__DOT__gcell))) {
        if (vlSelfRef.tb_a2o_game__DOT__cache_valid) {
            if (vlSelfRef.tb_a2o_game__DOT__game_nav_right) {
                vlSelfRef.tb_a2o_game__DOT__game__DOT__ncell 
                    = (0x0000000fU & ((2U > (0x0000000fU 
                                             & VL_MODDIV_III(4, (IData)(vlSelfRef.tb_a2o_game__DOT__gcell), (IData)(3U))))
                                       ? (((0x0000000fU 
                                            & ((IData)(1U) 
                                               + (IData)(vlSelfRef.tb_a2o_game__DOT__gcell))) 
                                           < (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__np))
                                           ? ((IData)(1U) 
                                              + (IData)(vlSelfRef.tb_a2o_game__DOT__gcell))
                                           : ((IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__multipage)
                                               ? 9U
                                               : 0x0bU))
                                       : (((IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__multipage) 
                                           & ((IData)(vlSelfRef.tb_a2o_game__DOT__gcell) 
                                              < (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__np)))
                                           ? (IData)(vlSelfRef.tb_a2o_game__DOT__gcell)
                                           : (((0x0000000fU 
                                                & ((IData)(3U) 
                                                   + (IData)(vlSelfRef.tb_a2o_game__DOT__gcell))) 
                                               < (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__np))
                                               ? ((IData)(3U) 
                                                  + (IData)(vlSelfRef.tb_a2o_game__DOT__gcell))
                                               : ((IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__multipage)
                                                   ? 9U
                                                   : 0x0bU)))));
            } else if (vlSelfRef.tb_a2o_game__DOT__game_nav_left) {
                vlSelfRef.tb_a2o_game__DOT__game__DOT__ncell 
                    = (0x0000000fU & ((0U < (0x0000000fU 
                                             & VL_MODDIV_III(4, (IData)(vlSelfRef.tb_a2o_game__DOT__gcell), (IData)(3U))))
                                       ? ((IData)(vlSelfRef.tb_a2o_game__DOT__gcell) 
                                          - (IData)(1U))
                                       : (((IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__multipage) 
                                           & ((IData)(vlSelfRef.tb_a2o_game__DOT__gcell) 
                                              < (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__np)))
                                           ? (IData)(vlSelfRef.tb_a2o_game__DOT__gcell)
                                           : ((0U < 
                                               (0x0000000fU 
                                                & VL_DIV_III(4, (IData)(vlSelfRef.tb_a2o_game__DOT__gcell), (IData)(3U))))
                                               ? ((
                                                   (0x0000000fU 
                                                    & ((IData)(vlSelfRef.tb_a2o_game__DOT__gcell) 
                                                       - (IData)(3U))) 
                                                   < (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__np))
                                                   ? 
                                                  ((IData)(vlSelfRef.tb_a2o_game__DOT__gcell) 
                                                   - (IData)(3U))
                                                   : 0x0bU)
                                               : 0x0bU))));
            } else if (((IData)(vlSelfRef.tb_a2o_game__DOT__game_active) 
                        & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_down))) {
                vlSelfRef.tb_a2o_game__DOT__game__DOT__ncell 
                    = (0x0000000fU & ((2U > (0x0000000fU 
                                             & VL_DIV_III(4, (IData)(vlSelfRef.tb_a2o_game__DOT__gcell), (IData)(3U))))
                                       ? (((0x0000000fU 
                                            & ((IData)(3U) 
                                               + (IData)(vlSelfRef.tb_a2o_game__DOT__gcell))) 
                                           < (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__np))
                                           ? ((IData)(3U) 
                                              + (IData)(vlSelfRef.tb_a2o_game__DOT__gcell))
                                           : ((0U != 
                                               (0x0000000fU 
                                                & VL_MODDIV_III(4, (IData)(vlSelfRef.tb_a2o_game__DOT__gcell), (IData)(3U))))
                                               ? ((IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__multipage)
                                                   ? 0x0aU
                                                   : 0x0bU)
                                               : ((IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__multipage)
                                                   ? 9U
                                                   : 0x0bU)))
                                       : ((0U != (0x0000000fU 
                                                  & VL_MODDIV_III(4, (IData)(vlSelfRef.tb_a2o_game__DOT__gcell), (IData)(3U))))
                                           ? ((IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__multipage)
                                               ? 0x0aU
                                               : 0x0bU)
                                           : ((IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__multipage)
                                               ? 9U
                                               : 0x0bU))));
            } else if (vlSelfRef.tb_a2o_game__DOT__game_nav_up) {
                vlSelfRef.tb_a2o_game__DOT__game__DOT__ncell 
                    = ((0U < (0x0000000fU & VL_DIV_III(4, (IData)(vlSelfRef.tb_a2o_game__DOT__gcell), (IData)(3U))))
                        ? (0x0000000fU & ((IData)(vlSelfRef.tb_a2o_game__DOT__gcell) 
                                          - (IData)(3U)))
                        : 0x0000000bU);
            }
        }
    } else if (vlSelfRef.tb_a2o_game__DOT__game_nav_left) {
        vlSelfRef.tb_a2o_game__DOT__game__DOT__ncell 
            = ((9U == (IData)(vlSelfRef.tb_a2o_game__DOT__gcell))
                ? 9U : ((0x0aU == (IData)(vlSelfRef.tb_a2o_game__DOT__gcell))
                         ? 9U : 0x0aU));
    } else if (vlSelfRef.tb_a2o_game__DOT__game_nav_right) {
        vlSelfRef.tb_a2o_game__DOT__game__DOT__ncell 
            = ((0x0aU == (IData)(vlSelfRef.tb_a2o_game__DOT__gcell))
                ? 0x0aU : ((9U == (IData)(vlSelfRef.tb_a2o_game__DOT__gcell))
                            ? 0x0aU : 9U));
    } else if (((IData)(vlSelfRef.tb_a2o_game__DOT__game_nav_up) 
                & (IData)(vlSelfRef.tb_a2o_game__DOT__cache_valid))) {
        if ((0x0bU == (IData)(vlSelfRef.tb_a2o_game__DOT__gcell))) {
            vlSelfRef.tb_a2o_game__DOT__game__DOT__ncell = 0U;
        } else if ((0U < (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__np))) {
            vlSelfRef.tb_a2o_game__DOT__game__DOT__ncell 
                = (0x0000000fU & ((IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__np) 
                                  - (IData)(1U)));
        }
    }
    vlSelfRef.tb_a2o_game__DOT__game_confirm_pressed 
        = ((IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__joystick_fire_pressed) 
           & (IData)(vlSelfRef.tb_a2o_game__DOT__game_active));
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_first_repeat_due 
        = ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_2) 
           & ((~ (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_repeat_active)) 
              & (0x000001f4U <= ((IData)(1U) + vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_hold_elapsed_ms))));
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_repeat_due 
        = ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_2) 
           & ((IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_repeat_active) 
              & (((IData)(1U) + vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_step_elapsed_ms) 
                 >= ((3U == (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__effective_back_repeat_stage))
                      ? 0x00000032U : ((2U == (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__effective_back_repeat_stage))
                                        ? 0x0000005aU
                                        : 0x000000a0U)))));
}

void Vtb_a2o_game___024root___timing_ready(Vtb_a2o_game___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_game___024root___timing_ready\n"); );
    Vtb_a2o_game__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1ULL & vlSelfRef.__VactTriggered[0U])) {
        vlSelfRef.__VtrigSched_h4359e607__0.ready("@(posedge tb_a2o_game.clk)");
    }
    if ((4ULL & vlSelfRef.__VactTriggered[1U])) {
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready("@(negedge tb_a2o_game.clk)");
    }
}

void Vtb_a2o_game___024root___timing_resume(Vtb_a2o_game___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_game___024root___timing_resume\n"); );
    Vtb_a2o_game__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VtrigSched_h4359e607__0.moveToResumeQueue(
                                                          "@(posedge tb_a2o_game.clk)");
    vlSelfRef.__VtrigSched_h4359e6c6__0.moveToResumeQueue(
                                                          "@(negedge tb_a2o_game.clk)");
    vlSelfRef.__VtrigSched_h4359e607__0.resume("@(posedge tb_a2o_game.clk)");
    vlSelfRef.__VtrigSched_h4359e6c6__0.resume("@(negedge tb_a2o_game.clk)");
    if ((2ULL & vlSelfRef.__VactTriggered[1U])) {
        vlSelfRef.__VdlySched.resume();
    }
}

void Vtb_a2o_game___024root___trigger_orInto__act_vec_ext(VlUnpacked<QData/*63:0*/, 3> &out, const VlUnpacked<QData/*63:0*/, 2> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_game___024root___trigger_orInto__act_vec_ext\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = (out[n] | in[n]);
        n = ((IData)(1U) + n);
    } while ((1U >= n));
}

void Vtb_a2o_game___024root___trigger_orInto__act_ext_vec(VlUnpacked<QData/*63:0*/, 2> &out, const VlUnpacked<QData/*63:0*/, 3> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_game___024root___trigger_orInto__act_ext_vec\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = (out[n] | in[n]);
        n = ((IData)(1U) + n);
    } while ((1U >= n));
}

void Vtb_a2o_game___024root___eval_triggers_ext__act(Vtb_a2o_game___024root* vlSelf, const VlUnpacked<QData/*63:0*/, 2> &latched);
#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_a2o_game___024root___dump_triggers__act_ext(const VlUnpacked<QData/*63:0*/, 3> &ext, const std::string &tag);
#endif  // VL_DEBUG
bool Vtb_a2o_game___024root___trigger_anySet__act_ext(const VlUnpacked<QData/*63:0*/, 3> &in);
void Vtb_a2o_game___024root___eval_act(Vtb_a2o_game___024root* vlSelf);

bool Vtb_a2o_game___024root___eval_phase__act(Vtb_a2o_game___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_game___024root___eval_phase__act\n"); );
    Vtb_a2o_game__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VactExecute;
    // Body
    {
        // Inlined CFunc: _eval_triggers_vec__act
        vlSelfRef.__VactTriggered[0U] = (QData)((IData)(
                                                        ((IData)(vlSelfRef.tb_a2o_game__DOT__clk) 
                                                         & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_game__DOT__clk__0)))));
        vlSelfRef.__VactTriggered[1U] = (QData)((IData)(
                                                        ((((~ (IData)(vlSelfRef.tb_a2o_game__DOT__clk)) 
                                                           & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_game__DOT__clk__0)) 
                                                          << 2U) 
                                                         | ((vlSelfRef.__VdlySched.awaitingCurrentTime() 
                                                             << 1U) 
                                                            | ((IData)(vlSelfRef.tb_a2o_game__DOT__virtual_event) 
                                                               != (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_game__DOT__virtual_event__0))))));
        vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_game__DOT__clk__0 
            = vlSelfRef.tb_a2o_game__DOT__clk;
        vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_game__DOT__virtual_event__0 
            = vlSelfRef.tb_a2o_game__DOT__virtual_event;
    }
    Vtb_a2o_game___024root___timing_ready(vlSelf);
    Vtb_a2o_game___024root___trigger_orInto__act_vec_ext(vlSelfRef.__VactTriggered, vlSelfRef.__VactTriggeredAcc);
    Vtb_a2o_game___024root___eval_triggers_ext__act(vlSelf, vlSelfRef.__VnbaTriggered);
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_a2o_game___024root___dump_triggers__act_ext(vlSelfRef.__VactTriggered, "act"s);
    }
#endif
    Vtb_a2o_game___024root___trigger_orInto__act_ext_vec(vlSelfRef.__VnbaTriggered, vlSelfRef.__VactTriggered);
    __VactExecute = Vtb_a2o_game___024root___trigger_anySet__act_ext(vlSelfRef.__VactTriggered);
    if (__VactExecute) {
        vlSelfRef.__VactTriggeredAcc.fill(0ULL);
        Vtb_a2o_game___024root___timing_resume(vlSelf);
        Vtb_a2o_game___024root___eval_act(vlSelf);
    }
    return (__VactExecute);
}

bool Vtb_a2o_game___024root___trigger_anySet__act_ext(const VlUnpacked<QData/*63:0*/, 3> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_game___024root___trigger_anySet__act_ext\n"); );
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

bool Vtb_a2o_game___024root___eval_phase__inact(Vtb_a2o_game___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_game___024root___eval_phase__inact\n"); );
    Vtb_a2o_game__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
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

void Vtb_a2o_game___024root___trigger_clear__act(VlUnpacked<QData/*63:0*/, 2> &out) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_game___024root___trigger_clear__act\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = 0ULL;
        n = ((IData)(1U) + n);
    } while ((2U > n));
}

bool Vtb_a2o_game___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 2> &in);
void Vtb_a2o_game___024root___nba_sequent__TOP__0(Vtb_a2o_game___024root* vlSelf);

bool Vtb_a2o_game___024root___eval_phase__nba(Vtb_a2o_game___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_game___024root___eval_phase__nba\n"); );
    Vtb_a2o_game__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = Vtb_a2o_game___024root___trigger_anySet__act(vlSelfRef.__VnbaTriggered);
    if (__VnbaExecute) {
        {
            // Inlined CFunc: _eval_nba
            if ((1ULL & vlSelfRef.__VnbaTriggered[0U])) {
                Vtb_a2o_game___024root___nba_sequent__TOP__0(vlSelf);
            }
            if (((6ULL & vlSelfRef.__VnbaTriggered[1U]) 
                 | (1ULL & vlSelfRef.__VnbaTriggered[0U]))) {
                Vtb_a2o_game___024root___nba_comb__TOP__0(vlSelf);
            }
        }
        Vtb_a2o_game___024root___trigger_clear__act(vlSelfRef.__VnbaTriggered);
    }
    return (__VnbaExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_a2o_game___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 2> &triggers, const std::string &tag);
#endif  // VL_DEBUG

void Vtb_a2o_game___024root___eval(Vtb_a2o_game___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_game___024root___eval\n"); );
    Vtb_a2o_game__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ __VnbaIterCount;
    // Body
    __VnbaIterCount = 0U;
    do {
        if (VL_UNLIKELY(((0x00002710U < __VnbaIterCount)))) {
#ifdef VL_DEBUG
            Vtb_a2o_game___024root___dump_triggers__act(vlSelfRef.__VnbaTriggered, "nba"s);
#endif
            VL_FATAL_MT("verilog/tb\\tb_a2o_game.sv", 6, "", "DIDNOTCONVERGE: NBA region did not converge after '--converge-limit' of 10000 tries");
        }
        __VnbaIterCount = ((IData)(1U) + __VnbaIterCount);
        vlSelfRef.__VinactIterCount = 0U;
        do {
            if (VL_UNLIKELY(((0x00002710U < vlSelfRef.__VinactIterCount)))) {
                VL_FATAL_MT("verilog/tb\\tb_a2o_game.sv", 6, "", "DIDNOTCONVERGE: Inactive region did not converge after '--converge-limit' of 10000 tries");
            }
            vlSelfRef.__VinactIterCount = ((IData)(1U) 
                                           + vlSelfRef.__VinactIterCount);
            vlSelfRef.__VactIterCount = 0U;
            do {
                if (VL_UNLIKELY(((0x00002710U < vlSelfRef.__VactIterCount)))) {
#ifdef VL_DEBUG
                    Vtb_a2o_game___024root___dump_triggers__act_ext(vlSelfRef.__VactTriggered, "act"s);
#endif
                    VL_FATAL_MT("verilog/tb\\tb_a2o_game.sv", 6, "", "DIDNOTCONVERGE: Active region did not converge after '--converge-limit' of 10000 tries");
                }
                vlSelfRef.__VactIterCount = ((IData)(1U) 
                                             + vlSelfRef.__VactIterCount);
                vlSelfRef.__VactPhaseResult = Vtb_a2o_game___024root___eval_phase__act(vlSelf);
            } while (vlSelfRef.__VactPhaseResult);
            vlSelfRef.__VinactPhaseResult = Vtb_a2o_game___024root___eval_phase__inact(vlSelf);
        } while (vlSelfRef.__VinactPhaseResult);
        vlSelfRef.__VnbaPhaseResult = Vtb_a2o_game___024root___eval_phase__nba(vlSelf);
    } while (vlSelfRef.__VnbaPhaseResult);
}

void Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(Vtb_a2o_game___024root* vlSelf, const char* __VeventDescription) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0\n"); );
    Vtb_a2o_game__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    VlUnpacked<QData/*63:0*/, 2> __VTmp;
    // Body
    __VTmp[0U] = (QData)((IData)(((IData)(vlSelfRef.tb_a2o_game__DOT__clk) 
                                  & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_game__DOT__clk__0)))));
    __VTmp[1U] = (QData)((IData)((((~ (IData)(vlSelfRef.tb_a2o_game__DOT__clk)) 
                                   & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_game__DOT__clk__0)) 
                                  << 2U)));
    vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_game__DOT__clk__0 
        = vlSelfRef.tb_a2o_game__DOT__clk;
    if ((1ULL & __VTmp[0U])) {
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
    }
    if ((4ULL & __VTmp[1U])) {
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
    }
    vlSelfRef.__VactTriggeredAcc[0U] = (vlSelfRef.__VactTriggeredAcc[0U] 
                                        | __VTmp[0U]);
    vlSelfRef.__VactTriggeredAcc[1U] = (vlSelfRef.__VactTriggeredAcc[1U] 
                                        | __VTmp[1U]);
}

void Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(Vtb_a2o_game___024root* vlSelf, const char* __VeventDescription) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0\n"); );
    Vtb_a2o_game__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    VlUnpacked<QData/*63:0*/, 2> __VTmp;
    // Body
    __VTmp[0U] = (QData)((IData)(((IData)(vlSelfRef.tb_a2o_game__DOT__clk) 
                                  & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_game__DOT__clk__0)))));
    __VTmp[1U] = (QData)((IData)((((~ (IData)(vlSelfRef.tb_a2o_game__DOT__clk)) 
                                   & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_game__DOT__clk__0)) 
                                  << 2U)));
    vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_game__DOT__clk__0 
        = vlSelfRef.tb_a2o_game__DOT__clk;
    if ((1ULL & __VTmp[0U])) {
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
    }
    if ((4ULL & __VTmp[1U])) {
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e6c6__0.ready(__VeventDescription);
    }
    vlSelfRef.__VactTriggeredAcc[0U] = (vlSelfRef.__VactTriggeredAcc[0U] 
                                        | __VTmp[0U]);
    vlSelfRef.__VactTriggeredAcc[1U] = (vlSelfRef.__VactTriggeredAcc[1U] 
                                        | __VTmp[1U]);
}

#ifdef VL_DEBUG
void Vtb_a2o_game___024root___eval_debug_assertions(Vtb_a2o_game___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_game___024root___eval_debug_assertions\n"); );
    Vtb_a2o_game__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}
#endif  // VL_DEBUG
