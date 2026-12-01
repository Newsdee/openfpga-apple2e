// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_a2o_game.h for the primary calling header

#include "Vtb_a2o_game__pch.h"

VL_ATTR_COLD void Vtb_a2o_game___024root___eval_static__TOP(Vtb_a2o_game___024root* vlSelf);
void Vtb_a2o_game___024root___timing_ready(Vtb_a2o_game___024root* vlSelf);

VL_ATTR_COLD void Vtb_a2o_game___024root___eval_static(Vtb_a2o_game___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_game___024root___eval_static\n"); );
    Vtb_a2o_game__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_a2o_game___024root___eval_static__TOP(vlSelf);
    vlSelfRef.__VactTriggered[1U] = (1ULL | vlSelfRef.__VactTriggered[1U]);
    vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_game__DOT__clk__0 = 0U;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_game__DOT__virtual_event__0 = 0U;
    Vtb_a2o_game___024root___timing_ready(vlSelf);
    do {
        vlSelfRef.__VactTriggeredAcc[vlSelfRef.__Vi] 
            = vlSelfRef.__VactTriggered[vlSelfRef.__Vi];
        vlSelfRef.__Vi = ((IData)(1U) + vlSelfRef.__Vi);
    } while ((1U >= vlSelfRef.__Vi));
}

VL_ATTR_COLD void Vtb_a2o_game___024root___eval_static__TOP(Vtb_a2o_game___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_game___024root___eval_static__TOP\n"); );
    Vtb_a2o_game__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_a2o_game__DOT__clk = 0U;
    vlSelfRef.tb_a2o_game__DOT__reset = 1U;
    vlSelfRef.tb_a2o_game__DOT__joystick = 0U;
    vlSelfRef.tb_a2o_game__DOT__en_r = 0U;
    vlSelfRef.tb_a2o_game__DOT__en_set = 0U;
    vlSelfRef.tb_a2o_game__DOT__profile_valid = 0U;
    vlSelfRef.tb_a2o_game__DOT__page_count = 0U;
    vlSelfRef.tb_a2o_game__DOT__cache_valid = 0U;
    vlSelfRef.tb_a2o_game__DOT__cmd_count_r = 1U;
    vlSelfRef.tb_a2o_game__DOT__cmd_key_b[0U] = 0U;
    vlSelfRef.tb_a2o_game__DOT__cmd_key_b[1U] = 0U;
    vlSelfRef.tb_a2o_game__DOT__cmd_key_b[2U] = 0U;
    vlSelfRef.tb_a2o_game__DOT__cmd_key2_b[0U] = 0U;
    vlSelfRef.tb_a2o_game__DOT__cmd_key2_b[1U] = 0U;
    vlSelfRef.tb_a2o_game__DOT__cmd_key2_b[2U] = 0U;
    vlSelfRef.tb_a2o_game__DOT__nfail = 0U;
    vlSelfRef.tb_a2o_game__DOT__ncheck = 0U;
    vlSelfRef.tb_a2o_game__DOT__ev_count = 0U;
    vlSelfRef.tb_a2o_game__DOT__press_n = 0U;
    vlSelfRef.tb_a2o_game__DOT__p0 = 0U;
    vlSelfRef.tb_a2o_game__DOT__e0 = 0U;
    vlSelfRef.tb_a2o_game__DOT__t = 0U;
    vlSelfRef.tb_a2o_game__DOT__goto_cmd__Vstatic__g = 0U;
    vlSelfRef.tb_a2o_game__DOT__game_goto_cmd__Vstatic__g = 0U;
    vlSelfRef.tb_a2o_game__DOT__unnamedblk1__DOT__e0 = 0U;
    vlSelfRef.tb_a2o_game__DOT__game__DOT__np = 0U;
    vlSelfRef.tb_a2o_game__DOT__game__DOT__multipage = 0U;
    vlSelfRef.tb_a2o_game__DOT__game__DOT__pending = 0U;
    vlSelfRef.tb_a2o_game__DOT__game__DOT__saved_page = 0U;
    vlSelfRef.tb_a2o_game__DOT__game__DOT__have_profile = 0U;
    vlSelfRef.tb_a2o_game__DOT__game__DOT__seq = 0U;
    vlSelfRef.tb_a2o_game__DOT__game__DOT__gap_cnt = 0U;
    vlSelfRef.tb_a2o_game__DOT__game__DOT__rel_cnt = 0U;
    vlSelfRef.tb_a2o_game__DOT__game__DOT__k2_q = 0U;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__filtered_ps2_key = 0U;
    vlSelfRef.tb_a2o_game__DOT__active = 0U;
    vlSelfRef.tb_a2o_game__DOT__commands_page = 0U;
    vlSelfRef.tb_a2o_game__DOT__selected_row = 1U;
    vlSelfRef.tb_a2o_game__DOT__selected_col = 1U;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__shift_latched = 0U;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__control_latched = 0U;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__caps_latched = 1U;
    vlSelfRef.tb_a2o_game__DOT__enabled_toggle = 0U;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__open_apple = 0U;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__closed_apple = 0U;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__overlay_top = 0U;
    vlSelfRef.tb_a2o_game__DOT__virtual_event = 0U;
    vlSelfRef.tb_a2o_game__DOT__virtual_pressed = 0U;
    vlSelfRef.tb_a2o_game__DOT__virtual_code = 0U;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__raw_toggle = 0U;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__virtual_key_down = 0U;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__reset_counter = 0U;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__hold_counter = 0U;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__command = 0U;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__game_page = 0U;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__saved_game = 0U;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__joystick_buttons_d = 0U;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__virtual_key_source = 0U;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__enabled_d = 0U;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__saved_row = 1U;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__saved_col = 1U;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__physical_left_shift = 0U;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__physical_right_shift = 0U;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__physical_control = 0U;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__ms_divider = 0U;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__direction = 0U;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__first_step_done = 0U;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__repeat_active = 0U;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__hold_elapsed_ms = 0U;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__step_elapsed_ms = 0U;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__repeat_stage = 0U;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__snapped = 0U;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_repeat_active = 0U;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_hold_elapsed_ms = 0U;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_step_elapsed_ms = 0U;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_repeat_stage = 0U;
}

VL_ATTR_COLD void Vtb_a2o_game___024root___eval_final(Vtb_a2o_game___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_game___024root___eval_final\n"); );
    Vtb_a2o_game__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_a2o_game___024root___dump_triggers__stl(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Vtb_a2o_game___024root___eval_phase__stl(Vtb_a2o_game___024root* vlSelf);

VL_ATTR_COLD void Vtb_a2o_game___024root___eval_settle(Vtb_a2o_game___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_game___024root___eval_settle\n"); );
    Vtb_a2o_game__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ __VstlIterCount;
    // Body
    __VstlIterCount = 0U;
    vlSelfRef.__VstlFirstIteration = 1U;
    do {
        if (VL_UNLIKELY(((0x00002710U < __VstlIterCount)))) {
#ifdef VL_DEBUG
            Vtb_a2o_game___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
#endif
            VL_FATAL_MT("verilog/tb\\tb_a2o_game.sv", 6, "", "DIDNOTCONVERGE: Settle region did not converge after '--converge-limit' of 10000 tries");
        }
        __VstlIterCount = ((IData)(1U) + __VstlIterCount);
        vlSelfRef.__VstlPhaseResult = Vtb_a2o_game___024root___eval_phase__stl(vlSelf);
        vlSelfRef.__VstlFirstIteration = 0U;
    } while (vlSelfRef.__VstlPhaseResult);
}

VL_ATTR_COLD bool Vtb_a2o_game___024root___trigger_anySet__stl(const VlUnpacked<QData/*63:0*/, 1> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_a2o_game___024root___dump_triggers__stl(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_game___024root___dump_triggers__stl\n"); );
    // Body
    if ((1U & (~ (IData)(Vtb_a2o_game___024root___trigger_anySet__stl(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: Internal 'stl' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD bool Vtb_a2o_game___024root___trigger_anySet__stl(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_game___024root___trigger_anySet__stl\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        if (in[n]) {
            return (1U);
        }
        n = ((IData)(1U) + n);
    } while ((1U > n));
    return (0U);
}

VL_ATTR_COLD void Vtb_a2o_game___024root___stl_sequent__TOP__0(Vtb_a2o_game___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_game___024root___stl_sequent__TOP__0\n"); );
    Vtb_a2o_game__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ tb_a2o_game__DOT__dut__DOT__navigation_step;
    tb_a2o_game__DOT__dut__DOT__navigation_step = 0;
    CData/*2:0*/ tb_a2o_game__DOT__dut__DOT__navigation_direction;
    tb_a2o_game__DOT__dut__DOT__navigation_direction = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_0;
    __VdfgRegularize_h6e95ff9d_0_0 = 0;
    // Body
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__new_event 
        = vlSelfRef.tb_a2o_game__DOT__dut__DOT__raw_toggle;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__next_hold_elapsed_ms 
        = ((IData)(1U) + vlSelfRef.tb_a2o_game__DOT__dut__DOT__hold_elapsed_ms);
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__next_step_elapsed_ms 
        = ((IData)(1U) + vlSelfRef.tb_a2o_game__DOT__dut__DOT__step_elapsed_ms);
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__next_back_hold_elapsed_ms 
        = ((IData)(1U) + vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_hold_elapsed_ms);
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__next_back_step_elapsed_ms 
        = ((IData)(1U) + vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_step_elapsed_ms);
    vlSelfRef.tb_a2o_game__DOT__game__DOT__gcell_col 
        = (0x0000000fU & VL_MODDIV_III(4, (IData)(vlSelfRef.tb_a2o_game__DOT__gcell), (IData)(3U)));
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__joystick_fire_released 
        = (1U & ((~ ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                     >> 4U)) & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__joystick_buttons_d)));
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__control_active 
        = ((IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__control_latched) 
           | (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__physical_control));
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_pressed 
        = ((IData)(vlSelfRef.tb_a2o_game__DOT__active) 
           & ((~ ((IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__joystick_buttons_d) 
                  >> 1U)) & ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                             >> 5U)));
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__shift_active 
        = ((IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__shift_latched) 
           | ((IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__physical_left_shift) 
              | (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__physical_right_shift)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_1 = (((IData)(vlSelfRef.tb_a2o_game__DOT__gcell) 
                                                 & (- (IData)(
                                                              (9U 
                                                               > (IData)(vlSelfRef.tb_a2o_game__DOT__gcell))))) 
                                                << 3U);
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__joystick_fire_pressed 
        = (1U & ((~ (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__joystick_buttons_d)) 
                 & ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                    >> 4U)));
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__effective_back_repeat_stage 
        = (3U & (((0x00000384U <= ((IData)(1U) + vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_hold_elapsed_ms))
                   ? 2U : (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_repeat_stage)) 
                 | (- (IData)((0x00000640U <= ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_hold_elapsed_ms))))));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_3 = ((0x37edU 
                                                 == (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__ms_divider)) 
                                                & ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                                                   >> 5U));
    vlSelfRef.tb_a2o_game__DOT__game__DOT__can_page_fwd 
        = ((1U < (IData)(vlSelfRef.tb_a2o_game__DOT__page_count)) 
           & ((0x0000000fU & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__saved_page))) 
              < (IData)(vlSelfRef.tb_a2o_game__DOT__page_count)));
    vlSelfRef.tb_a2o_game__DOT__game_active = ((IData)(vlSelfRef.tb_a2o_game__DOT__active) 
                                               & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__game_page));
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__effective_repeat_stage 
        = (3U & (((0x00000384U <= ((IData)(1U) + vlSelfRef.tb_a2o_game__DOT__dut__DOT__hold_elapsed_ms))
                   ? 2U : (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__repeat_stage)) 
                 | (- (IData)((0x00000640U <= ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_game__DOT__dut__DOT__hold_elapsed_ms))))));
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__directions 
        = ((0U != (0x0000000fU & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick)))
            ? (0x0000000fU & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick))
            : 0U);
    vlSelfRef.tb_a2o_game__DOT__game__DOT__cmd_key2_sel 
        = (0x000000ffU & ((((0U == (0x0000001fU & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_1)))
                             ? 0U : (vlSelfRef.tb_a2o_game__DOT__cmd_key2_b
                                     [(((IData)(7U) 
                                        + (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_1)) 
                                       >> 5U)] << ((IData)(0x00000020U) 
                                                   - 
                                                   (0x0000001fU 
                                                    & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_1))))) 
                           | (vlSelfRef.tb_a2o_game__DOT__cmd_key2_b
                              [((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_1) 
                                >> 5U)] >> (0x0000001fU 
                                            & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_1)))) 
                          & (- (IData)((0x47U >= (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_1))))));
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_first_repeat_due 
        = ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_3) 
           & ((~ (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_repeat_active)) 
              & (0x000001f4U <= ((IData)(1U) + vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_hold_elapsed_ms))));
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_repeat_due 
        = ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_3) 
           & ((IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_repeat_active) 
              & (((IData)(1U) + vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_step_elapsed_ms) 
                 >= ((3U == (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__effective_back_repeat_stage))
                      ? 0x00000032U : ((2U == (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__effective_back_repeat_stage))
                                        ? 0x0000005aU
                                        : 0x000000a0U)))));
    vlSelfRef.tb_a2o_game__DOT__game_confirm_pressed 
        = ((IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__joystick_fire_pressed) 
           & (IData)(vlSelfRef.tb_a2o_game__DOT__game_active));
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__next_direction 
        = ((1U & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__directions))
            ? 1U : ((2U & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__directions))
                     ? 2U : ((4U & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__directions))
                              ? 3U : (4U & (- (IData)(
                                                      (1U 
                                                       & ((IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__directions) 
                                                          >> 3U))))))));
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__locked_direction_held 
        = (1U & ((4U & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__direction))
                  ? (IData)(((0U == (3U & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__direction))) 
                             & ((IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__directions) 
                                >> 3U))) : ((2U & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__direction))
                                             ? ((1U 
                                                 & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__direction))
                                                 ? 
                                                ((IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__directions) 
                                                 >> 2U)
                                                 : 
                                                ((IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__directions) 
                                                 >> 1U))
                                             : ((IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__directions) 
                                                & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__direction)))));
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__direction_press 
        = ((IData)(vlSelfRef.tb_a2o_game__DOT__active) 
           & ((0U != (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__next_direction)) 
              & ((~ (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__locked_direction_held)) 
                 | (0U == (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__direction)))));
    __VdfgRegularize_h6e95ff9d_0_0 = ((0x37edU == (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__ms_divider)) 
                                      & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__locked_direction_held));
    tb_a2o_game__DOT__dut__DOT__navigation_direction 
        = ((IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__direction_press)
            ? (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__next_direction)
            : (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__direction));
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_snap_due 
        = ((IData)(__VdfgRegularize_h6e95ff9d_0_0) 
           & ((~ (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__snapped)) 
              & (0x00000898U <= ((IData)(1U) + vlSelfRef.tb_a2o_game__DOT__dut__DOT__hold_elapsed_ms))));
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_first_repeat_due 
        = ((IData)(__VdfgRegularize_h6e95ff9d_0_0) 
           & ((IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__first_step_done) 
              & ((~ (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__repeat_active)) 
                 & (0x000001f4U <= ((IData)(1U) + vlSelfRef.tb_a2o_game__DOT__dut__DOT__hold_elapsed_ms)))));
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_repeat_due 
        = ((IData)(__VdfgRegularize_h6e95ff9d_0_0) 
           & ((IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__repeat_active) 
              & ((IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__first_step_done) 
                 & ((~ (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__snapped)) 
                    & (((IData)(1U) + vlSelfRef.tb_a2o_game__DOT__dut__DOT__step_elapsed_ms) 
                       >= ((3U == (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__effective_repeat_stage))
                            ? 0x00000032U : ((2U == (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__effective_repeat_stage))
                                              ? 0x0000005aU
                                              : 0x000000a0U)))))));
    tb_a2o_game__DOT__dut__DOT__navigation_step = ((IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__direction_press) 
                                                   | ((IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_snap_due) 
                                                      | ((IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_repeat_due) 
                                                         | (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_first_repeat_due))));
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_down 
        = ((3U == (IData)(tb_a2o_game__DOT__dut__DOT__navigation_direction)) 
           & (IData)(tb_a2o_game__DOT__dut__DOT__navigation_step));
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_right 
        = ((1U == (IData)(tb_a2o_game__DOT__dut__DOT__navigation_direction)) 
           & (IData)(tb_a2o_game__DOT__dut__DOT__navigation_step));
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_left 
        = ((2U == (IData)(tb_a2o_game__DOT__dut__DOT__navigation_direction)) 
           & (IData)(tb_a2o_game__DOT__dut__DOT__navigation_step));
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_up 
        = ((4U == (IData)(tb_a2o_game__DOT__dut__DOT__navigation_direction)) 
           & (IData)(tb_a2o_game__DOT__dut__DOT__navigation_step));
    vlSelfRef.tb_a2o_game__DOT__game_nav_right = ((IData)(vlSelfRef.tb_a2o_game__DOT__game_active) 
                                                  & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_right));
    vlSelfRef.tb_a2o_game__DOT__game_nav_left = ((IData)(vlSelfRef.tb_a2o_game__DOT__game_active) 
                                                 & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_left));
    vlSelfRef.tb_a2o_game__DOT__game_nav_up = ((IData)(vlSelfRef.tb_a2o_game__DOT__game_active) 
                                               & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_up));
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
                                               : 0x0aU))
                                       : ((((IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__multipage) 
                                            & ((IData)(vlSelfRef.tb_a2o_game__DOT__gcell) 
                                               < (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__np))) 
                                           & (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__can_page_fwd))
                                           ? ((2U == (IData)(vlSelfRef.tb_a2o_game__DOT__gcell))
                                               ? 0U
                                               : ((5U 
                                                   == (IData)(vlSelfRef.tb_a2o_game__DOT__gcell))
                                                   ? 3U
                                                   : 6U))
                                           : (((0x0000000fU 
                                                & ((IData)(3U) 
                                                   + (IData)(vlSelfRef.tb_a2o_game__DOT__gcell))) 
                                               < (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__np))
                                               ? ((IData)(3U) 
                                                  + (IData)(vlSelfRef.tb_a2o_game__DOT__gcell))
                                               : ((IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__multipage)
                                                   ? 9U
                                                   : 0x0aU)))));
            } else if (vlSelfRef.tb_a2o_game__DOT__game_nav_left) {
                vlSelfRef.tb_a2o_game__DOT__game__DOT__ncell 
                    = (0x0000000fU & ((0U < (0x0000000fU 
                                             & VL_MODDIV_III(4, (IData)(vlSelfRef.tb_a2o_game__DOT__gcell), (IData)(3U))))
                                       ? ((IData)(vlSelfRef.tb_a2o_game__DOT__gcell) 
                                          - (IData)(1U))
                                       : ((((IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__multipage) 
                                            & ((IData)(vlSelfRef.tb_a2o_game__DOT__gcell) 
                                               < (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__np))) 
                                           & (0U != (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__saved_page)))
                                           ? ((0U == (IData)(vlSelfRef.tb_a2o_game__DOT__gcell))
                                               ? 2U
                                               : ((3U 
                                                   == (IData)(vlSelfRef.tb_a2o_game__DOT__gcell))
                                                   ? 5U
                                                   : 8U))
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
                                                   : 0x0aU)
                                               : 0x0aU))));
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
                                           : ((0U == 
                                               (0x0000000fU 
                                                & VL_MODDIV_III(4, (IData)(vlSelfRef.tb_a2o_game__DOT__gcell), (IData)(3U))))
                                               ? 9U
                                               : ((2U 
                                                   == 
                                                   (0x0000000fU 
                                                    & VL_MODDIV_III(4, (IData)(vlSelfRef.tb_a2o_game__DOT__gcell), (IData)(3U))))
                                                   ? 0x0bU
                                                   : 0x0aU)))
                                       : ((0U == (0x0000000fU 
                                                  & VL_MODDIV_III(4, (IData)(vlSelfRef.tb_a2o_game__DOT__gcell), (IData)(3U))))
                                           ? 9U : (
                                                   (2U 
                                                    == 
                                                    (0x0000000fU 
                                                     & VL_MODDIV_III(4, (IData)(vlSelfRef.tb_a2o_game__DOT__gcell), (IData)(3U))))
                                                    ? 0x0bU
                                                    : 0x0aU))));
            } else if (vlSelfRef.tb_a2o_game__DOT__game_nav_up) {
                vlSelfRef.tb_a2o_game__DOT__game__DOT__ncell 
                    = ((0U < (0x0000000fU & VL_DIV_III(4, (IData)(vlSelfRef.tb_a2o_game__DOT__gcell), (IData)(3U))))
                        ? (0x0000000fU & ((IData)(vlSelfRef.tb_a2o_game__DOT__gcell) 
                                          - (IData)(3U)))
                        : 0x0000000aU);
            }
        }
    } else if (vlSelfRef.tb_a2o_game__DOT__game_nav_left) {
        if ((0x0bU == (IData)(vlSelfRef.tb_a2o_game__DOT__gcell))) {
            vlSelfRef.tb_a2o_game__DOT__game__DOT__ncell = 0x0aU;
        } else if ((0x0aU == (IData)(vlSelfRef.tb_a2o_game__DOT__gcell))) {
            vlSelfRef.tb_a2o_game__DOT__game__DOT__ncell = 9U;
        }
    } else if (vlSelfRef.tb_a2o_game__DOT__game_nav_right) {
        if ((9U == (IData)(vlSelfRef.tb_a2o_game__DOT__gcell))) {
            vlSelfRef.tb_a2o_game__DOT__game__DOT__ncell = 0x0aU;
        } else if ((0x0aU == (IData)(vlSelfRef.tb_a2o_game__DOT__gcell))) {
            vlSelfRef.tb_a2o_game__DOT__game__DOT__ncell = 0x0bU;
        }
    } else if (((IData)(vlSelfRef.tb_a2o_game__DOT__game_nav_up) 
                & (IData)(vlSelfRef.tb_a2o_game__DOT__cache_valid))) {
        if ((0U < (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__np))) {
            vlSelfRef.tb_a2o_game__DOT__game__DOT__ncell 
                = (0x0000000fU & ((IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__np) 
                                  - (IData)(1U)));
        }
    }
}

VL_ATTR_COLD bool Vtb_a2o_game___024root___eval_phase__stl(Vtb_a2o_game___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_game___024root___eval_phase__stl\n"); );
    Vtb_a2o_game__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VstlExecute;
    // Body
    {
        // Inlined CFunc: _eval_triggers_vec__stl
        vlSelfRef.__VstlTriggered[0U] = ((0xfffffffffffffffeULL 
                                          & vlSelfRef.__VstlTriggered[0U]) 
                                         | (IData)((IData)(vlSelfRef.__VstlFirstIteration)));
    }
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_a2o_game___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
    }
#endif
    __VstlExecute = Vtb_a2o_game___024root___trigger_anySet__stl(vlSelfRef.__VstlTriggered);
    if (__VstlExecute) {
        {
            // Inlined CFunc: _eval_stl
            if ((1ULL & vlSelfRef.__VstlTriggered[0U])) {
                Vtb_a2o_game___024root___stl_sequent__TOP__0(vlSelf);
            }
        }
    }
    return (__VstlExecute);
}

bool Vtb_a2o_game___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 2> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_a2o_game___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 2> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_game___024root___dump_triggers__act\n"); );
    // Body
    if ((1U & (~ (IData)(Vtb_a2o_game___024root___trigger_anySet__act(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: @(posedge tb_a2o_game.clk)\n");
    }
    if ((1U & (IData)(triggers[1U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 64 is active: @( tb_a2o_game.virtual_event)\n");
    }
    if ((1U & (IData)((triggers[1U] >> 1U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 65 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
    if ((1U & (IData)((triggers[1U] >> 2U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 66 is active: @(negedge tb_a2o_game.clk)\n");
    }
    if ((1U & (IData)((triggers[1U] >> 3U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 67 is active: @(posedge tb_a2o_game.virtual_event)\n");
    }
}
#endif  // VL_DEBUG

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_a2o_game___024root___dump_triggers__act_ext(const VlUnpacked<QData/*63:0*/, 3> &ext, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_game___024root___dump_triggers__act_ext\n"); );
    // Locals
    VlUnpacked<QData/*63:0*/, 2> vec;
    IData/*31:0*/ i;
    VlUnpacked<QData/*63:0*/, 2> pre;
    IData/*31:0*/ j;
    // Body
    i = 0U;
    do {
        vec[i] = ext[i];
        i = ((IData)(1U) + i);
    } while ((2U > i));
    Vtb_a2o_game___024root___dump_triggers__act(vec, tag);
    j = 0U;
    do {
        pre[j] = ext[j];
        j = ((IData)(1U) + j);
    } while ((1U > j));
    do {
        pre[j] = 0ULL;
        j = ((IData)(1U) + j);
    } while ((2U > j));
    Vtb_a2o_game___024root___dump_triggers__act(pre, 
                                                VL_CONCATN_NNN(tag, " pre"s));
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_a2o_game___024root___ctor_var_reset(Vtb_a2o_game___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_game___024root___ctor_var_reset\n"); );
    Vtb_a2o_game__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    const uint64_t __VscopeHash = VL_MURMUR64_HASH(vlSelf->vlNamep);
    vlSelf->tb_a2o_game__DOT__game_active = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 14016872310551572281ull);
    vlSelf->tb_a2o_game__DOT__game_nav_left = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 8905511131304135980ull);
    vlSelf->tb_a2o_game__DOT__game_nav_right = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 14235095218029070657ull);
    vlSelf->tb_a2o_game__DOT__game_nav_up = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16182035504952831977ull);
    vlSelf->tb_a2o_game__DOT__game_confirm_pressed = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15795238156624531679ull);
    vlSelf->tb_a2o_game__DOT__a2o_key = VL_SCOPED_RAND_RESET_I(7, __VscopeHash, 6041389340413793495ull);
    vlSelf->tb_a2o_game__DOT__a2o_press = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6092324261542891132ull);
    vlSelf->tb_a2o_game__DOT__a2o_release = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5573540746515947295ull);
    vlSelf->tb_a2o_game__DOT__page_idx = VL_SCOPED_RAND_RESET_I(3, __VscopeHash, 15674723347051461927ull);
    vlSelf->tb_a2o_game__DOT__gcell = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 13728829323085205383ull);
    vlSelf->tb_a2o_game__DOT__on_cmd = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16591079899488509127ull);
    vlSelf->tb_a2o_game__DOT__active = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 923688236057855847ull);
    vlSelf->tb_a2o_game__DOT__commands_page = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5433315574361156456ull);
    vlSelf->tb_a2o_game__DOT__selected_row = VL_SCOPED_RAND_RESET_I(3, __VscopeHash, 994265473967664024ull);
    vlSelf->tb_a2o_game__DOT__selected_col = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 17075811957352138043ull);
    vlSelf->tb_a2o_game__DOT__virtual_event = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 3489377560262278747ull);
    vlSelf->tb_a2o_game__DOT__virtual_pressed = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 8805802390963032394ull);
    vlSelf->tb_a2o_game__DOT__virtual_code = VL_SCOPED_RAND_RESET_I(7, __VscopeHash, 3870130680597669630ull);
    vlSelf->tb_a2o_game__DOT__enabled_toggle = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 338755087886596315ull);
    for (int __Vi0 = 0; __Vi0 < 8; ++__Vi0) {
        vlSelf->tb_a2o_game__DOT__press_code[__Vi0] = VL_SCOPED_RAND_RESET_I(7, __VscopeHash, 4222201759066615845ull);
    }
    for (int __Vi0 = 0; __Vi0 < 8; ++__Vi0) {
        vlSelf->tb_a2o_game__DOT__press_time[__Vi0] = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 13640336145175632468ull);
    }
    vlSelf->tb_a2o_game__DOT__dpad__Vstatic__b = 0;
    vlSelf->tb_a2o_game__DOT__game__DOT__can_page_fwd = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11320876504977245632ull);
    vlSelf->tb_a2o_game__DOT__game__DOT__ncell = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 7828240563075280406ull);
    vlSelf->tb_a2o_game__DOT__game__DOT__gcell_col = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 12941395349520950003ull);
    vlSelf->tb_a2o_game__DOT__game__DOT__cmd_key2_sel = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 16718344644855973684ull);
    vlSelf->tb_a2o_game__DOT__dut__DOT__shift_active = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 14564075624558776344ull);
    vlSelf->tb_a2o_game__DOT__dut__DOT__control_active = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1019961432302216659ull);
    vlSelf->tb_a2o_game__DOT__dut__DOT__new_event = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 18084477175091837862ull);
    vlSelf->tb_a2o_game__DOT__dut__DOT__joystick_fire_pressed = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11443819674208754295ull);
    vlSelf->tb_a2o_game__DOT__dut__DOT__joystick_fire_released = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9166755513337865565ull);
    vlSelf->tb_a2o_game__DOT__dut__DOT__directions = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 5389647670116753142ull);
    vlSelf->tb_a2o_game__DOT__dut__DOT__next_direction = VL_SCOPED_RAND_RESET_I(3, __VscopeHash, 6432547653099431015ull);
    vlSelf->tb_a2o_game__DOT__dut__DOT__locked_direction_held = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6806487223722438919ull);
    vlSelf->tb_a2o_game__DOT__dut__DOT__direction_press = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 10282575648038499030ull);
    vlSelf->tb_a2o_game__DOT__dut__DOT__next_hold_elapsed_ms = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 15673534985034471365ull);
    vlSelf->tb_a2o_game__DOT__dut__DOT__next_step_elapsed_ms = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 15306021034095418503ull);
    vlSelf->tb_a2o_game__DOT__dut__DOT__effective_repeat_stage = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 16784701859886541897ull);
    vlSelf->tb_a2o_game__DOT__dut__DOT__navigation_snap_due = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 14076387563188165115ull);
    vlSelf->tb_a2o_game__DOT__dut__DOT__navigation_first_repeat_due = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4806338749995596360ull);
    vlSelf->tb_a2o_game__DOT__dut__DOT__navigation_repeat_due = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17389171332720634145ull);
    vlSelf->tb_a2o_game__DOT__dut__DOT__navigation_right = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11019608856307272111ull);
    vlSelf->tb_a2o_game__DOT__dut__DOT__navigation_left = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9006595817680380653ull);
    vlSelf->tb_a2o_game__DOT__dut__DOT__navigation_down = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 3845321490898995856ull);
    vlSelf->tb_a2o_game__DOT__dut__DOT__navigation_up = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17954882987399971510ull);
    vlSelf->tb_a2o_game__DOT__dut__DOT__next_back_hold_elapsed_ms = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 6056487197446986202ull);
    vlSelf->tb_a2o_game__DOT__dut__DOT__next_back_step_elapsed_ms = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 17477628596481857464ull);
    vlSelf->tb_a2o_game__DOT__dut__DOT__effective_back_repeat_stage = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 6594405186518674571ull);
    vlSelf->tb_a2o_game__DOT__dut__DOT__back_pressed = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 7415732356385109278ull);
    vlSelf->tb_a2o_game__DOT__dut__DOT__back_first_repeat_due = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 10812458148205770350ull);
    vlSelf->tb_a2o_game__DOT__dut__DOT__back_repeat_due = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9054487754559168117ull);
    vlSelf->__VdfgRegularize_h6e95ff9d_0_1 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_3 = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__en_r = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__a2o_press = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__a2o_release = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__gcell = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__page_idx = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__on_cmd = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__game__DOT__pending = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__game__DOT__seq = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__game__DOT__saved_page = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__game__DOT__have_profile = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__a2o_key = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__game__DOT__k2_q = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__game__DOT__gap_cnt = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__game__DOT__rel_cnt = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__game__DOT__np = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__game__DOT__multipage = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__dut__DOT__raw_toggle = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__dut__DOT__enabled_d = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__enabled_toggle = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__dut__DOT__filtered_ps2_key = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__active = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__commands_page = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__dut__DOT__game_page = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__dut__DOT__saved_game = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__selected_row = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__selected_col = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__dut__DOT__saved_row = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__dut__DOT__saved_col = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__dut__DOT__shift_latched = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__dut__DOT__control_latched = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__dut__DOT__caps_latched = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__dut__DOT__open_apple = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__dut__DOT__closed_apple = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__dut__DOT__overlay_top = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__virtual_event = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__virtual_pressed = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__virtual_code = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__dut__DOT__virtual_key_down = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__dut__DOT__virtual_key_source = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__dut__DOT__reset_counter = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__dut__DOT__hold_counter = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__dut__DOT__command = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__dut__DOT__direction = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__dut__DOT__first_step_done = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__dut__DOT__repeat_active = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__dut__DOT__hold_elapsed_ms = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__dut__DOT__step_elapsed_ms = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__dut__DOT__repeat_stage = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__dut__DOT__snapped = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__dut__DOT__back_repeat_active = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__dut__DOT__back_hold_elapsed_ms = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__dut__DOT__back_step_elapsed_ms = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__dut__DOT__back_repeat_stage = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__dut__DOT__physical_left_shift = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__dut__DOT__physical_control = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__dut__DOT__joystick_buttons_d = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__dut__DOT__physical_right_shift = 0;
    vlSelf->__Vdly__tb_a2o_game__DOT__dut__DOT__ms_divider = 0;
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VstlTriggered[__Vi0] = 0;
    }
    for (int __Vi0 = 0; __Vi0 < 3; ++__Vi0) {
        vlSelf->__VactTriggered[__Vi0] = 0;
    }
    for (int __Vi0 = 0; __Vi0 < 2; ++__Vi0) {
        vlSelf->__VactTriggeredAcc[__Vi0] = 0;
    }
    vlSelf->__Vtrigprevexpr___TOP__tb_a2o_game__DOT__clk__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__tb_a2o_game__DOT__virtual_event__0 = 0;
    for (int __Vi0 = 0; __Vi0 < 2; ++__Vi0) {
        vlSelf->__VnbaTriggered[__Vi0] = 0;
    }
    vlSelf->__Vi = 0;
}
