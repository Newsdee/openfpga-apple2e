// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_a2o_integration.h for the primary calling header

#include "Vtb_a2o_integration__pch.h"

VL_ATTR_COLD void Vtb_a2o_integration___024root___eval_static__TOP(Vtb_a2o_integration___024root* vlSelf);
void Vtb_a2o_integration___024root___timing_ready(Vtb_a2o_integration___024root* vlSelf);

VL_ATTR_COLD void Vtb_a2o_integration___024root___eval_static(Vtb_a2o_integration___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_integration___024root___eval_static\n"); );
    Vtb_a2o_integration__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_a2o_integration___024root___eval_static__TOP(vlSelf);
    vlSelfRef.__VactTriggered[1U] = (1ULL | vlSelfRef.__VactTriggered[1U]);
    vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_integration__DOT__clk_m__0 = 0U;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_integration__DOT__clk_74a__0 = 0U;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_integration__DOT__virtual_event__0 = 0U;
    Vtb_a2o_integration___024root___timing_ready(vlSelf);
    do {
        vlSelfRef.__VactTriggeredAcc[vlSelfRef.__Vi] 
            = vlSelfRef.__VactTriggered[vlSelfRef.__Vi];
        vlSelfRef.__Vi = ((IData)(1U) + vlSelfRef.__Vi);
    } while ((1U >= vlSelfRef.__Vi));
}

VL_ATTR_COLD void Vtb_a2o_integration___024root___eval_static__TOP(Vtb_a2o_integration___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_integration___024root___eval_static__TOP\n"); );
    Vtb_a2o_integration__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_a2o_integration__DOT__clk_74a = 0U;
    vlSelfRef.tb_a2o_integration__DOT__clk_m = 0U;
    vlSelfRef.tb_a2o_integration__DOT__bridge_wr = 0U;
    vlSelfRef.tb_a2o_integration__DOT__bridge_addr = 0U;
    vlSelfRef.tb_a2o_integration__DOT__bridge_wr_data = 0U;
    vlSelfRef.tb_a2o_integration__DOT__slot_size = 0U;
    vlSelfRef.tb_a2o_integration__DOT__reset_m = 1U;
    vlSelfRef.tb_a2o_integration__DOT__joystick = 0U;
    vlSelfRef.tb_a2o_integration__DOT__en_r = 0U;
    vlSelfRef.tb_a2o_integration__DOT__en_set = 0U;
    vlSelfRef.tb_a2o_integration__DOT__nfail = 0U;
    vlSelfRef.tb_a2o_integration__DOT__ncheck = 0U;
    vlSelfRef.tb_a2o_integration__DOT__ev_count = 0U;
    vlSelfRef.tb_a2o_integration__DOT__unnamedblk4__DOT__e0 = 0U;
    vlSelfRef.tb_a2o_integration__DOT__unnamedblk6__DOT__j = 0U;
    vlSelfRef.tb_a2o_integration__DOT__unnamedblk7__DOT__t = 0U;
    vlSelfRef.tb_a2o_integration__DOT__unnamedblk8__DOT__e0 = 0U;
    vlSelfRef.tb_a2o_integration__DOT__unnamedblk8__DOT__t = 0U;
    vlSelfRef.tb_a2o_integration__DOT__unnamedblk9__DOT__e0 = 0U;
    vlSelfRef.tb_a2o_integration__DOT__pub_toggle = 0U;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__cap_bank = 0U;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__wr_cnt = 0U;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__cap_run = 0U;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__req_tgl = 0U;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__req_len = 0U;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__req_bank = 0U;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__prot_bank_m = 0U;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__prot_s1 = 0U;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__prot_s2 = 0U;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__req_s1 = 0U;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__req_s2 = 0U;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__ack_tgl = 0U;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sz_s1 = 0U;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sz_s2 = 0U;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sz_s3 = 0U;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__size_m = 0U;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_word = 0U;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_lane = 0U;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__byte_lane_q = 0U;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pub_bank = 0U;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_bank = 0U;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__vstate = 0U;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__cursor = 0U;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_len = 0U;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_pages = 0U;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_pi = 0U;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_ci = 0U;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_rem = 0U;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_rec_start = 0U;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_cmd_off = 0U;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_key = 0U;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_key2 = 0U;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_klen = 1U;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_ki = 0U;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_reason = 0U;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_cmd_total = 0U;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_req = 0U;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_wait = 0U;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pub_valid = 0U;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pub_pages = 0U;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__filtered_ps2_key = 0U;
    vlSelfRef.tb_a2o_integration__DOT__active = 0U;
    vlSelfRef.tb_a2o_integration__DOT__commands_page = 0U;
    vlSelfRef.tb_a2o_integration__DOT__selected_row = 1U;
    vlSelfRef.tb_a2o_integration__DOT__selected_col = 1U;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__shift_latched = 0U;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__control_latched = 0U;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__caps_latched = 1U;
    vlSelfRef.tb_a2o_integration__DOT__enabled_toggle = 0U;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__open_apple = 0U;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__closed_apple = 0U;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__overlay_top = 0U;
    vlSelfRef.tb_a2o_integration__DOT__virtual_event = 0U;
    vlSelfRef.tb_a2o_integration__DOT__virtual_pressed = 0U;
    vlSelfRef.tb_a2o_integration__DOT__virtual_code = 0U;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__raw_toggle = 0U;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__virtual_key_down = 0U;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__reset_counter = 0U;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__hold_counter = 0U;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__command = 0U;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__game_page = 0U;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__saved_game = 0U;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__joystick_buttons_d = 0U;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__virtual_key_source = 0U;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__enabled_d = 0U;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__saved_row = 1U;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__saved_col = 1U;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__physical_left_shift = 0U;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__physical_right_shift = 0U;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__physical_control = 0U;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__ms_divider = 0U;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__direction = 0U;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__first_step_done = 0U;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__repeat_active = 0U;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__hold_elapsed_ms = 0U;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__step_elapsed_ms = 0U;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__repeat_stage = 0U;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__snapped = 0U;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__back_repeat_active = 0U;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__back_hold_elapsed_ms = 0U;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__back_step_elapsed_ms = 0U;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__back_repeat_stage = 0U;
    vlSelfRef.tb_a2o_integration__DOT__game__DOT__np = 0U;
    vlSelfRef.tb_a2o_integration__DOT__game__DOT__multipage = 0U;
    vlSelfRef.tb_a2o_integration__DOT__game__DOT__pending = 0U;
    vlSelfRef.tb_a2o_integration__DOT__game__DOT__saved_page = 0U;
    vlSelfRef.tb_a2o_integration__DOT__game__DOT__have_profile = 0U;
    vlSelfRef.tb_a2o_integration__DOT__game__DOT__seq = 0U;
    vlSelfRef.tb_a2o_integration__DOT__game__DOT__gap_cnt = 0U;
    vlSelfRef.tb_a2o_integration__DOT__game__DOT__rel_cnt = 0U;
    vlSelfRef.tb_a2o_integration__DOT__game__DOT__k2_q = 0U;
    vlSelfRef.tb_a2o_integration__DOT__cache__DOT__state = 0U;
    vlSelfRef.tb_a2o_integration__DOT__cache__DOT__cached_page = 0U;
    vlSelfRef.tb_a2o_integration__DOT__cache__DOT__base = 0U;
    vlSelfRef.tb_a2o_integration__DOT__cache__DOT__nlen = 0U;
    vlSelfRef.tb_a2o_integration__DOT__cache__DOT__ni = 0U;
    vlSelfRef.tb_a2o_integration__DOT__cache__DOT__cc = 0U;
    vlSelfRef.tb_a2o_integration__DOT__cache__DOT__ci = 0U;
    vlSelfRef.tb_a2o_integration__DOT__cache__DOT__klen = 0U;
    vlSelfRef.tb_a2o_integration__DOT__cache__DOT__ki = 0U;
    vlSelfRef.tb_a2o_integration__DOT__cache__DOT__llen = 0U;
    vlSelfRef.tb_a2o_integration__DOT__cache__DOT__lj = 0U;
    vlSelfRef.tb_a2o_integration__DOT__cache__DOT__coff = 0U;
    vlSelfRef.tb_a2o_integration__DOT__cache__DOT__pt_sync = 0U;
}

VL_ATTR_COLD void Vtb_a2o_integration___024root___eval_final(Vtb_a2o_integration___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_integration___024root___eval_final\n"); );
    Vtb_a2o_integration__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_a2o_integration___024root___dump_triggers__stl(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Vtb_a2o_integration___024root___eval_phase__stl(Vtb_a2o_integration___024root* vlSelf);

VL_ATTR_COLD void Vtb_a2o_integration___024root___eval_settle(Vtb_a2o_integration___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_integration___024root___eval_settle\n"); );
    Vtb_a2o_integration__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ __VstlIterCount;
    // Body
    __VstlIterCount = 0U;
    vlSelfRef.__VstlFirstIteration = 1U;
    do {
        if (VL_UNLIKELY(((0x00002710U < __VstlIterCount)))) {
#ifdef VL_DEBUG
            Vtb_a2o_integration___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
#endif
            VL_FATAL_MT("verilog/tb\\tb_a2o_integration.sv", 33, "", "DIDNOTCONVERGE: Settle region did not converge after '--converge-limit' of 10000 tries");
        }
        __VstlIterCount = ((IData)(1U) + __VstlIterCount);
        vlSelfRef.__VstlPhaseResult = Vtb_a2o_integration___024root___eval_phase__stl(vlSelf);
        vlSelfRef.__VstlFirstIteration = 0U;
    } while (vlSelfRef.__VstlPhaseResult);
}

VL_ATTR_COLD bool Vtb_a2o_integration___024root___trigger_anySet__stl(const VlUnpacked<QData/*63:0*/, 1> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_a2o_integration___024root___dump_triggers__stl(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_integration___024root___dump_triggers__stl\n"); );
    // Body
    if ((1U & (~ (IData)(Vtb_a2o_integration___024root___trigger_anySet__stl(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: Internal 'stl' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD bool Vtb_a2o_integration___024root___trigger_anySet__stl(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_integration___024root___trigger_anySet__stl\n"); );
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

VL_ATTR_COLD void Vtb_a2o_integration___024root___stl_sequent__TOP__0(Vtb_a2o_integration___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_integration___024root___stl_sequent__TOP__0\n"); );
    Vtb_a2o_integration__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*1:0*/ tb_a2o_integration__DOT__loader__DOT__pub_lane;
    tb_a2o_integration__DOT__loader__DOT__pub_lane = 0;
    IData/*31:0*/ tb_a2o_integration__DOT__loader__DOT__pub_q;
    tb_a2o_integration__DOT__loader__DOT__pub_q = 0;
    IData/*31:0*/ tb_a2o_integration__DOT__loader__DOT__val_q;
    tb_a2o_integration__DOT__loader__DOT__val_q = 0;
    CData/*0:0*/ tb_a2o_integration__DOT__kb__DOT__navigation_step;
    tb_a2o_integration__DOT__kb__DOT__navigation_step = 0;
    CData/*2:0*/ tb_a2o_integration__DOT__kb__DOT__navigation_direction;
    tb_a2o_integration__DOT__kb__DOT__navigation_direction = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_0;
    __VdfgRegularize_h6e95ff9d_0_0 = 0;
    VlWide<3>/*95:0*/ __Vtemp_1;
    // Body
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__new_event 
        = vlSelfRef.tb_a2o_integration__DOT__kb__DOT__raw_toggle;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__next_hold_elapsed_ms 
        = ((IData)(1U) + vlSelfRef.tb_a2o_integration__DOT__kb__DOT__hold_elapsed_ms);
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__next_step_elapsed_ms 
        = ((IData)(1U) + vlSelfRef.tb_a2o_integration__DOT__kb__DOT__step_elapsed_ms);
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__next_back_hold_elapsed_ms 
        = ((IData)(1U) + vlSelfRef.tb_a2o_integration__DOT__kb__DOT__back_hold_elapsed_ms);
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__next_back_step_elapsed_ms 
        = ((IData)(1U) + vlSelfRef.tb_a2o_integration__DOT__kb__DOT__back_step_elapsed_ms);
    vlSelfRef.tb_a2o_integration__DOT__game__DOT__gcell_col 
        = (0x0000000fU & VL_MODDIV_III(4, (IData)(vlSelfRef.tb_a2o_integration__DOT__gcell), (IData)(3U)));
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__joystick_fire_released 
        = (1U & ((~ ((IData)(vlSelfRef.tb_a2o_integration__DOT__joystick) 
                     >> 4U)) & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__joystick_buttons_d)));
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__have_byte 
        = ((IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__cursor) 
           < (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_len));
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__control_active 
        = ((IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__control_latched) 
           | (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__physical_control));
    if ((0U != (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__vstate))) {
        vlSelfRef.tb_a2o_integration__DOT__loader__DOT__rd_word 
            = (0x0000007fU & (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_word));
        tb_a2o_integration__DOT__loader__DOT__pub_lane 
            = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_lane;
    } else {
        vlSelfRef.tb_a2o_integration__DOT__loader__DOT__rd_word 
            = (0x0000007fU & ((IData)(vlSelfRef.tb_a2o_integration__DOT__byte_addr) 
                              >> 2U));
        tb_a2o_integration__DOT__loader__DOT__pub_lane 
            = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__byte_lane_q;
    }
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__back_pressed 
        = ((IData)(vlSelfRef.tb_a2o_integration__DOT__active) 
           & ((~ ((IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__joystick_buttons_d) 
                  >> 1U)) & ((IData)(vlSelfRef.tb_a2o_integration__DOT__joystick) 
                             >> 5U)));
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__shift_active 
        = ((IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__shift_latched) 
           | ((IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__physical_left_shift) 
              | (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__physical_right_shift)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_1 = (((IData)(vlSelfRef.tb_a2o_integration__DOT__gcell) 
                                                 & (- (IData)(
                                                              (9U 
                                                               > (IData)(vlSelfRef.tb_a2o_integration__DOT__gcell))))) 
                                                << 3U);
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__joystick_fire_pressed 
        = (1U & ((~ (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__joystick_buttons_d)) 
                 & ((IData)(vlSelfRef.tb_a2o_integration__DOT__joystick) 
                    >> 4U)));
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__size_clamped 
        = ((0x00000200U < vlSelfRef.tb_a2o_integration__DOT__slot_size)
            ? 0x00000200U : (0x000003ffU & vlSelfRef.tb_a2o_integration__DOT__slot_size));
    tb_a2o_integration__DOT__loader__DOT__pub_q = ((IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pub_bank)
                                                    ? vlSelfRef.tb_a2o_integration__DOT__loader__DOT__b1_q
                                                    : vlSelfRef.tb_a2o_integration__DOT__loader__DOT__b0_q);
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__effective_back_repeat_stage 
        = (3U & (((0x00000384U <= ((IData)(1U) + vlSelfRef.tb_a2o_integration__DOT__kb__DOT__back_hold_elapsed_ms))
                   ? 2U : (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__back_repeat_stage)) 
                 | (- (IData)((0x00000640U <= ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_integration__DOT__kb__DOT__back_hold_elapsed_ms))))));
    tb_a2o_integration__DOT__loader__DOT__val_q = ((IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_bank)
                                                    ? vlSelfRef.tb_a2o_integration__DOT__loader__DOT__b1_q
                                                    : vlSelfRef.tb_a2o_integration__DOT__loader__DOT__b0_q);
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__win_wr 
        = ((IData)(vlSelfRef.tb_a2o_integration__DOT__bridge_wr) 
           & (0x0000f900U == (vlSelfRef.tb_a2o_integration__DOT__bridge_addr 
                              >> 9U)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_3 = ((0x37edU 
                                                 == (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__ms_divider)) 
                                                & ((IData)(vlSelfRef.tb_a2o_integration__DOT__joystick) 
                                                   >> 5U));
    vlSelfRef.tb_a2o_integration__DOT__game__DOT__can_page_fwd 
        = ((1U < (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pub_pages)) 
           & ((0x0000000fU & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__saved_page))) 
              < (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pub_pages)));
    vlSelfRef.tb_a2o_integration__DOT__game_active 
        = ((IData)(vlSelfRef.tb_a2o_integration__DOT__active) 
           & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__game_page));
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__effective_repeat_stage 
        = (3U & (((0x00000384U <= ((IData)(1U) + vlSelfRef.tb_a2o_integration__DOT__kb__DOT__hold_elapsed_ms))
                   ? 2U : (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__repeat_stage)) 
                 | (- (IData)((0x00000640U <= ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_integration__DOT__kb__DOT__hold_elapsed_ms))))));
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__directions 
        = ((0U != (0x0000000fU & (IData)(vlSelfRef.tb_a2o_integration__DOT__joystick)))
            ? (0x0000000fU & (IData)(vlSelfRef.tb_a2o_integration__DOT__joystick))
            : 0U);
    __Vtemp_1[0U] = (IData)((((QData)((IData)((((((IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__key2_mem[7U]) 
                                                  << 8U) 
                                                 | vlSelfRef.tb_a2o_integration__DOT__cache__DOT__key2_mem[6U]) 
                                                << 0x00000010U) 
                                               | (((IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__key2_mem[5U]) 
                                                   << 8U) 
                                                  | vlSelfRef.tb_a2o_integration__DOT__cache__DOT__key2_mem[4U])))) 
                              << 0x00000020U) | (QData)((IData)(
                                                                (((((IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__key2_mem[3U]) 
                                                                    << 8U) 
                                                                   | vlSelfRef.tb_a2o_integration__DOT__cache__DOT__key2_mem[2U]) 
                                                                  << 0x00000010U) 
                                                                 | (((IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__key2_mem[1U]) 
                                                                     << 8U) 
                                                                    | vlSelfRef.tb_a2o_integration__DOT__cache__DOT__key2_mem[0U]))))));
    __Vtemp_1[1U] = (IData)(((((QData)((IData)((((((IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__key2_mem[7U]) 
                                                   << 8U) 
                                                  | vlSelfRef.tb_a2o_integration__DOT__cache__DOT__key2_mem[6U]) 
                                                 << 0x00000010U) 
                                                | (((IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__key2_mem[5U]) 
                                                    << 8U) 
                                                   | vlSelfRef.tb_a2o_integration__DOT__cache__DOT__key2_mem[4U])))) 
                               << 0x00000020U) | (QData)((IData)(
                                                                 (((((IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__key2_mem[3U]) 
                                                                     << 8U) 
                                                                    | vlSelfRef.tb_a2o_integration__DOT__cache__DOT__key2_mem[2U]) 
                                                                   << 0x00000010U) 
                                                                  | (((IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__key2_mem[1U]) 
                                                                      << 8U) 
                                                                     | vlSelfRef.tb_a2o_integration__DOT__cache__DOT__key2_mem[0U]))))) 
                             >> 0x00000020U));
    __Vtemp_1[2U] = vlSelfRef.tb_a2o_integration__DOT__cache__DOT__key2_mem[8U];
    vlSelfRef.tb_a2o_integration__DOT__game__DOT__cmd_key2_sel 
        = (0x000000ffU & ((((0U == (0x0000001fU & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_1)))
                             ? 0U : (__Vtemp_1[(((IData)(7U) 
                                                 + (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_1)) 
                                                >> 5U)] 
                                     << ((IData)(0x00000020U) 
                                         - (0x0000001fU 
                                            & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_1))))) 
                           | (__Vtemp_1[((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_1) 
                                         >> 5U)] >> 
                              (0x0000001fU & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_1)))) 
                          & (- (IData)((0x47U >= (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_1))))));
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__cap_done 
        = ((IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__cap_run) 
           & ((0U != vlSelfRef.tb_a2o_integration__DOT__slot_size) 
              & ((0x00000200U >= vlSelfRef.tb_a2o_integration__DOT__slot_size) 
                 & ((IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__wr_cnt) 
                    >= (0x000000ffU & (((IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__size_clamped) 
                                        >> 2U) + (0U 
                                                  != 
                                                  (3U 
                                                   & (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__size_clamped)))))))));
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pub_byte 
        = (0x000000ffU & ((0U == (IData)(tb_a2o_integration__DOT__loader__DOT__pub_lane))
                           ? (tb_a2o_integration__DOT__loader__DOT__pub_q 
                              >> 0x00000018U) : ((1U 
                                                  == (IData)(tb_a2o_integration__DOT__loader__DOT__pub_lane))
                                                  ? 
                                                 (tb_a2o_integration__DOT__loader__DOT__pub_q 
                                                  >> 0x00000010U)
                                                  : 
                                                 ((2U 
                                                   == (IData)(tb_a2o_integration__DOT__loader__DOT__pub_lane))
                                                   ? 
                                                  (tb_a2o_integration__DOT__loader__DOT__pub_q 
                                                   >> 8U)
                                                   : tb_a2o_integration__DOT__loader__DOT__pub_q))));
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_byte 
        = (0x000000ffU & ((0U == (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_lane))
                           ? (tb_a2o_integration__DOT__loader__DOT__val_q 
                              >> 0x00000018U) : ((1U 
                                                  == (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_lane))
                                                  ? 
                                                 (tb_a2o_integration__DOT__loader__DOT__val_q 
                                                  >> 0x00000010U)
                                                  : 
                                                 ((2U 
                                                   == (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_lane))
                                                   ? 
                                                  (tb_a2o_integration__DOT__loader__DOT__val_q 
                                                   >> 8U)
                                                   : tb_a2o_integration__DOT__loader__DOT__val_q))));
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__wr_first 
        = (IData)(((0U == (0x000001fcU & vlSelfRef.tb_a2o_integration__DOT__bridge_addr)) 
                   & (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__win_wr)));
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__back_first_repeat_due 
        = ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_3) 
           & ((~ (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__back_repeat_active)) 
              & (0x000001f4U <= ((IData)(1U) + vlSelfRef.tb_a2o_integration__DOT__kb__DOT__back_hold_elapsed_ms))));
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__back_repeat_due 
        = ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_3) 
           & ((IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__back_repeat_active) 
              & (((IData)(1U) + vlSelfRef.tb_a2o_integration__DOT__kb__DOT__back_step_elapsed_ms) 
                 >= ((3U == (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__effective_back_repeat_stage))
                      ? 0x00000032U : ((2U == (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__effective_back_repeat_stage))
                                        ? 0x0000005aU
                                        : 0x000000a0U)))));
    vlSelfRef.tb_a2o_integration__DOT__game_confirm_pressed 
        = ((IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__joystick_fire_pressed) 
           & (IData)(vlSelfRef.tb_a2o_integration__DOT__game_active));
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__next_direction 
        = ((1U & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__directions))
            ? 1U : ((2U & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__directions))
                     ? 2U : ((4U & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__directions))
                              ? 3U : (4U & (- (IData)(
                                                      (1U 
                                                       & ((IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__directions) 
                                                          >> 3U))))))));
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__locked_direction_held 
        = (1U & ((4U & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__direction))
                  ? (IData)(((0U == (3U & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__direction))) 
                             & ((IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__directions) 
                                >> 3U))) : ((2U & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__direction))
                                             ? ((1U 
                                                 & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__direction))
                                                 ? 
                                                ((IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__directions) 
                                                 >> 2U)
                                                 : 
                                                ((IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__directions) 
                                                 >> 1U))
                                             : ((IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__directions) 
                                                & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__direction)))));
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__byte_ok 
        = ((0x20U <= (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_byte)) 
           & (0x7eU >= (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_byte)));
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__cap_target 
        = (1U & ((IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__wr_first)
                  ? (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__prot_s2))
                  : (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__cap_bank)));
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__direction_press 
        = ((IData)(vlSelfRef.tb_a2o_integration__DOT__active) 
           & ((0U != (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__next_direction)) 
              & ((~ (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__locked_direction_held)) 
                 | (0U == (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__direction)))));
    __VdfgRegularize_h6e95ff9d_0_0 = ((0x37edU == (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__ms_divider)) 
                                      & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__locked_direction_held));
    tb_a2o_integration__DOT__kb__DOT__navigation_direction 
        = ((IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__direction_press)
            ? (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__next_direction)
            : (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__direction));
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_snap_due 
        = ((IData)(__VdfgRegularize_h6e95ff9d_0_0) 
           & ((~ (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__snapped)) 
              & (0x00000898U <= ((IData)(1U) + vlSelfRef.tb_a2o_integration__DOT__kb__DOT__hold_elapsed_ms))));
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_first_repeat_due 
        = ((IData)(__VdfgRegularize_h6e95ff9d_0_0) 
           & ((IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__first_step_done) 
              & ((~ (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__repeat_active)) 
                 & (0x000001f4U <= ((IData)(1U) + vlSelfRef.tb_a2o_integration__DOT__kb__DOT__hold_elapsed_ms)))));
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_repeat_due 
        = ((IData)(__VdfgRegularize_h6e95ff9d_0_0) 
           & ((IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__repeat_active) 
              & ((IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__first_step_done) 
                 & ((~ (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__snapped)) 
                    & (((IData)(1U) + vlSelfRef.tb_a2o_integration__DOT__kb__DOT__step_elapsed_ms) 
                       >= ((3U == (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__effective_repeat_stage))
                            ? 0x00000032U : ((2U == (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__effective_repeat_stage))
                                              ? 0x0000005aU
                                              : 0x000000a0U)))))));
    tb_a2o_integration__DOT__kb__DOT__navigation_step 
        = ((IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__direction_press) 
           | ((IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_snap_due) 
              | ((IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_repeat_due) 
                 | (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_first_repeat_due))));
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_down 
        = ((3U == (IData)(tb_a2o_integration__DOT__kb__DOT__navigation_direction)) 
           & (IData)(tb_a2o_integration__DOT__kb__DOT__navigation_step));
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_right 
        = ((1U == (IData)(tb_a2o_integration__DOT__kb__DOT__navigation_direction)) 
           & (IData)(tb_a2o_integration__DOT__kb__DOT__navigation_step));
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_left 
        = ((2U == (IData)(tb_a2o_integration__DOT__kb__DOT__navigation_direction)) 
           & (IData)(tb_a2o_integration__DOT__kb__DOT__navigation_step));
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_up 
        = ((4U == (IData)(tb_a2o_integration__DOT__kb__DOT__navigation_direction)) 
           & (IData)(tb_a2o_integration__DOT__kb__DOT__navigation_step));
    vlSelfRef.tb_a2o_integration__DOT__game_nav_right 
        = ((IData)(vlSelfRef.tb_a2o_integration__DOT__game_active) 
           & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_right));
    vlSelfRef.tb_a2o_integration__DOT__game_nav_left 
        = ((IData)(vlSelfRef.tb_a2o_integration__DOT__game_active) 
           & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_left));
    vlSelfRef.tb_a2o_integration__DOT__game_nav_up 
        = ((IData)(vlSelfRef.tb_a2o_integration__DOT__game_active) 
           & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_up));
    vlSelfRef.tb_a2o_integration__DOT__game__DOT__ncell 
        = vlSelfRef.tb_a2o_integration__DOT__gcell;
    if ((9U > (IData)(vlSelfRef.tb_a2o_integration__DOT__gcell))) {
        if (vlSelfRef.tb_a2o_integration__DOT__cache_valid) {
            if (vlSelfRef.tb_a2o_integration__DOT__game_nav_right) {
                vlSelfRef.tb_a2o_integration__DOT__game__DOT__ncell 
                    = (0x0000000fU & ((2U > (0x0000000fU 
                                             & VL_MODDIV_III(4, (IData)(vlSelfRef.tb_a2o_integration__DOT__gcell), (IData)(3U))))
                                       ? (((0x0000000fU 
                                            & ((IData)(1U) 
                                               + (IData)(vlSelfRef.tb_a2o_integration__DOT__gcell))) 
                                           < (IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__np))
                                           ? ((IData)(1U) 
                                              + (IData)(vlSelfRef.tb_a2o_integration__DOT__gcell))
                                           : ((IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__multipage)
                                               ? 9U
                                               : 0x0aU))
                                       : ((((IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__multipage) 
                                            & ((IData)(vlSelfRef.tb_a2o_integration__DOT__gcell) 
                                               < (IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__np))) 
                                           & (IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__can_page_fwd))
                                           ? ((2U == (IData)(vlSelfRef.tb_a2o_integration__DOT__gcell))
                                               ? 0U
                                               : ((5U 
                                                   == (IData)(vlSelfRef.tb_a2o_integration__DOT__gcell))
                                                   ? 3U
                                                   : 6U))
                                           : (((0x0000000fU 
                                                & ((IData)(3U) 
                                                   + (IData)(vlSelfRef.tb_a2o_integration__DOT__gcell))) 
                                               < (IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__np))
                                               ? ((IData)(3U) 
                                                  + (IData)(vlSelfRef.tb_a2o_integration__DOT__gcell))
                                               : ((IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__multipage)
                                                   ? 9U
                                                   : 0x0aU)))));
            } else if (vlSelfRef.tb_a2o_integration__DOT__game_nav_left) {
                vlSelfRef.tb_a2o_integration__DOT__game__DOT__ncell 
                    = (0x0000000fU & ((0U < (0x0000000fU 
                                             & VL_MODDIV_III(4, (IData)(vlSelfRef.tb_a2o_integration__DOT__gcell), (IData)(3U))))
                                       ? ((IData)(vlSelfRef.tb_a2o_integration__DOT__gcell) 
                                          - (IData)(1U))
                                       : ((((IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__multipage) 
                                            & ((IData)(vlSelfRef.tb_a2o_integration__DOT__gcell) 
                                               < (IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__np))) 
                                           & (0U != (IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__saved_page)))
                                           ? ((0U == (IData)(vlSelfRef.tb_a2o_integration__DOT__gcell))
                                               ? 2U
                                               : ((3U 
                                                   == (IData)(vlSelfRef.tb_a2o_integration__DOT__gcell))
                                                   ? 5U
                                                   : 8U))
                                           : ((0U < 
                                               (0x0000000fU 
                                                & VL_DIV_III(4, (IData)(vlSelfRef.tb_a2o_integration__DOT__gcell), (IData)(3U))))
                                               ? ((
                                                   (0x0000000fU 
                                                    & ((IData)(vlSelfRef.tb_a2o_integration__DOT__gcell) 
                                                       - (IData)(3U))) 
                                                   < (IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__np))
                                                   ? 
                                                  ((IData)(vlSelfRef.tb_a2o_integration__DOT__gcell) 
                                                   - (IData)(3U))
                                                   : 0x0aU)
                                               : 0x0aU))));
            } else if (((IData)(vlSelfRef.tb_a2o_integration__DOT__game_active) 
                        & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_down))) {
                vlSelfRef.tb_a2o_integration__DOT__game__DOT__ncell 
                    = (0x0000000fU & ((2U > (0x0000000fU 
                                             & VL_DIV_III(4, (IData)(vlSelfRef.tb_a2o_integration__DOT__gcell), (IData)(3U))))
                                       ? (((0x0000000fU 
                                            & ((IData)(3U) 
                                               + (IData)(vlSelfRef.tb_a2o_integration__DOT__gcell))) 
                                           < (IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__np))
                                           ? ((IData)(3U) 
                                              + (IData)(vlSelfRef.tb_a2o_integration__DOT__gcell))
                                           : ((0U == 
                                               (0x0000000fU 
                                                & VL_MODDIV_III(4, (IData)(vlSelfRef.tb_a2o_integration__DOT__gcell), (IData)(3U))))
                                               ? 9U
                                               : ((2U 
                                                   == 
                                                   (0x0000000fU 
                                                    & VL_MODDIV_III(4, (IData)(vlSelfRef.tb_a2o_integration__DOT__gcell), (IData)(3U))))
                                                   ? 0x0bU
                                                   : 0x0aU)))
                                       : ((0U == (0x0000000fU 
                                                  & VL_MODDIV_III(4, (IData)(vlSelfRef.tb_a2o_integration__DOT__gcell), (IData)(3U))))
                                           ? 9U : (
                                                   (2U 
                                                    == 
                                                    (0x0000000fU 
                                                     & VL_MODDIV_III(4, (IData)(vlSelfRef.tb_a2o_integration__DOT__gcell), (IData)(3U))))
                                                    ? 0x0bU
                                                    : 0x0aU))));
            } else if (vlSelfRef.tb_a2o_integration__DOT__game_nav_up) {
                vlSelfRef.tb_a2o_integration__DOT__game__DOT__ncell 
                    = ((0U < (0x0000000fU & VL_DIV_III(4, (IData)(vlSelfRef.tb_a2o_integration__DOT__gcell), (IData)(3U))))
                        ? (0x0000000fU & ((IData)(vlSelfRef.tb_a2o_integration__DOT__gcell) 
                                          - (IData)(3U)))
                        : 0x0000000aU);
            }
        }
    } else if (vlSelfRef.tb_a2o_integration__DOT__game_nav_left) {
        if ((0x0bU == (IData)(vlSelfRef.tb_a2o_integration__DOT__gcell))) {
            vlSelfRef.tb_a2o_integration__DOT__game__DOT__ncell = 0x0aU;
        } else if ((0x0aU == (IData)(vlSelfRef.tb_a2o_integration__DOT__gcell))) {
            vlSelfRef.tb_a2o_integration__DOT__game__DOT__ncell = 9U;
        }
    } else if (vlSelfRef.tb_a2o_integration__DOT__game_nav_right) {
        if ((9U == (IData)(vlSelfRef.tb_a2o_integration__DOT__gcell))) {
            vlSelfRef.tb_a2o_integration__DOT__game__DOT__ncell = 0x0aU;
        } else if ((0x0aU == (IData)(vlSelfRef.tb_a2o_integration__DOT__gcell))) {
            vlSelfRef.tb_a2o_integration__DOT__game__DOT__ncell = 0x0bU;
        }
    } else if (((IData)(vlSelfRef.tb_a2o_integration__DOT__game_nav_up) 
                & (IData)(vlSelfRef.tb_a2o_integration__DOT__cache_valid))) {
        if ((0U < (IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__np))) {
            vlSelfRef.tb_a2o_integration__DOT__game__DOT__ncell 
                = (0x0000000fU & ((IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__np) 
                                  - (IData)(1U)));
        }
    }
}

VL_ATTR_COLD bool Vtb_a2o_integration___024root___eval_phase__stl(Vtb_a2o_integration___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_integration___024root___eval_phase__stl\n"); );
    Vtb_a2o_integration__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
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
        Vtb_a2o_integration___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
    }
#endif
    __VstlExecute = Vtb_a2o_integration___024root___trigger_anySet__stl(vlSelfRef.__VstlTriggered);
    if (__VstlExecute) {
        {
            // Inlined CFunc: _eval_stl
            if ((1ULL & vlSelfRef.__VstlTriggered[0U])) {
                Vtb_a2o_integration___024root___stl_sequent__TOP__0(vlSelf);
            }
        }
    }
    return (__VstlExecute);
}

bool Vtb_a2o_integration___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 2> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_a2o_integration___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 2> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_integration___024root___dump_triggers__act\n"); );
    // Body
    if ((1U & (~ (IData)(Vtb_a2o_integration___024root___trigger_anySet__act(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: @(posedge tb_a2o_integration.clk_m)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 1U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 1 is active: @(posedge tb_a2o_integration.clk_74a)\n");
    }
    if ((1U & (IData)(triggers[1U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 64 is active: @( tb_a2o_integration.virtual_event)\n");
    }
    if ((1U & (IData)((triggers[1U] >> 1U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 65 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
    if ((1U & (IData)((triggers[1U] >> 2U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 66 is active: @(negedge tb_a2o_integration.clk_74a)\n");
    }
    if ((1U & (IData)((triggers[1U] >> 3U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 67 is active: @(negedge tb_a2o_integration.clk_m)\n");
    }
}
#endif  // VL_DEBUG

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_a2o_integration___024root___dump_triggers__act_ext(const VlUnpacked<QData/*63:0*/, 3> &ext, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_integration___024root___dump_triggers__act_ext\n"); );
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
    Vtb_a2o_integration___024root___dump_triggers__act(vec, tag);
    j = 0U;
    do {
        pre[j] = ext[j];
        j = ((IData)(1U) + j);
    } while ((1U > j));
    do {
        pre[j] = 0ULL;
        j = ((IData)(1U) + j);
    } while ((2U > j));
    Vtb_a2o_integration___024root___dump_triggers__act(pre, 
                                                       VL_CONCATN_NNN(tag, " pre"s));
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_a2o_integration___024root___ctor_var_reset(Vtb_a2o_integration___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_integration___024root___ctor_var_reset\n"); );
    Vtb_a2o_integration__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    const uint64_t __VscopeHash = VL_MURMUR64_HASH(vlSelf->vlNamep);
    vlSelf->tb_a2o_integration__DOT__pg_start = VL_SCOPED_RAND_RESET_I(10, __VscopeHash, 4709928192973460877ull);
    vlSelf->tb_a2o_integration__DOT__pub_toggle = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 10123626262994104434ull);
    vlSelf->tb_a2o_integration__DOT__byte_addr = VL_SCOPED_RAND_RESET_I(9, __VscopeHash, 2239925933679643268ull);
    vlSelf->tb_a2o_integration__DOT__cache_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5857864343880547500ull);
    vlSelf->tb_a2o_integration__DOT__cmd_count = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 15455881571202468279ull);
    vlSelf->tb_a2o_integration__DOT__page_idx = VL_SCOPED_RAND_RESET_I(3, __VscopeHash, 2282635484385704364ull);
    vlSelf->tb_a2o_integration__DOT__pg_idx_r = VL_SCOPED_RAND_RESET_I(3, __VscopeHash, 3821126335239657373ull);
    vlSelf->tb_a2o_integration__DOT__game_active = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 14308837200097020131ull);
    vlSelf->tb_a2o_integration__DOT__game_nav_left = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 8928169322848774529ull);
    vlSelf->tb_a2o_integration__DOT__game_nav_right = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9810447421064374601ull);
    vlSelf->tb_a2o_integration__DOT__game_nav_up = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5196289826973694140ull);
    vlSelf->tb_a2o_integration__DOT__game_confirm_pressed = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4281628902125825868ull);
    vlSelf->tb_a2o_integration__DOT__a2o_key = VL_SCOPED_RAND_RESET_I(7, __VscopeHash, 14329818445231444725ull);
    vlSelf->tb_a2o_integration__DOT__a2o_press = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9687233235904850449ull);
    vlSelf->tb_a2o_integration__DOT__a2o_release = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 18273575909607013649ull);
    vlSelf->tb_a2o_integration__DOT__gcell = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 4322810316008087986ull);
    vlSelf->tb_a2o_integration__DOT__on_cmd = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15592280566257990245ull);
    vlSelf->tb_a2o_integration__DOT__active = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9050227459704699959ull);
    vlSelf->tb_a2o_integration__DOT__commands_page = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 18384610497285756778ull);
    vlSelf->tb_a2o_integration__DOT__selected_row = VL_SCOPED_RAND_RESET_I(3, __VscopeHash, 3972129883927223672ull);
    vlSelf->tb_a2o_integration__DOT__selected_col = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 9828881139027301893ull);
    vlSelf->tb_a2o_integration__DOT__virtual_event = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16340495927557812161ull);
    vlSelf->tb_a2o_integration__DOT__virtual_pressed = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15846932870118118461ull);
    vlSelf->tb_a2o_integration__DOT__virtual_code = VL_SCOPED_RAND_RESET_I(7, __VscopeHash, 3429163987858159741ull);
    vlSelf->tb_a2o_integration__DOT__enabled_toggle = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16065948963158101383ull);
    for (int __Vi0 = 0; __Vi0 < 513; ++__Vi0) {
        vlSelf->tb_a2o_integration__DOT__img[__Vi0] = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 17423910644011056902ull);
    }
    vlSelf->tb_a2o_integration__DOT__loader__DOT__win_wr = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1658678010142239316ull);
    vlSelf->tb_a2o_integration__DOT__loader__DOT__wr_first = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 10288807269653950943ull);
    vlSelf->tb_a2o_integration__DOT__loader__DOT__size_clamped = VL_SCOPED_RAND_RESET_I(10, __VscopeHash, 12273096304022174775ull);
    vlSelf->tb_a2o_integration__DOT__loader__DOT__cap_done = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17421199190981315341ull);
    vlSelf->tb_a2o_integration__DOT__loader__DOT__cap_target = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 18434109613767794500ull);
    vlSelf->tb_a2o_integration__DOT__loader__DOT__rd_word = VL_SCOPED_RAND_RESET_I(7, __VscopeHash, 5419826357561123482ull);
    vlSelf->tb_a2o_integration__DOT__loader__DOT__b0_q = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 16325868512354703607ull);
    vlSelf->tb_a2o_integration__DOT__loader__DOT__b1_q = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 1718747061745131804ull);
    vlSelf->tb_a2o_integration__DOT__loader__DOT__pub_byte = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 14262503804950758324ull);
    vlSelf->tb_a2o_integration__DOT__loader__DOT__val_byte = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 10541470428142616411ull);
    for (int __Vi0 = 0; __Vi0 < 8; ++__Vi0) {
        vlSelf->tb_a2o_integration__DOT__loader__DOT__sh_start[__Vi0] = VL_SCOPED_RAND_RESET_I(10, __VscopeHash, 3807481932720348775ull);
    }
    for (int __Vi0 = 0; __Vi0 < 8; ++__Vi0) {
        vlSelf->tb_a2o_integration__DOT__loader__DOT__sh_len[__Vi0] = VL_SCOPED_RAND_RESET_I(10, __VscopeHash, 15251040812865348385ull);
    }
    for (int __Vi0 = 0; __Vi0 < 8; ++__Vi0) {
        vlSelf->tb_a2o_integration__DOT__loader__DOT__sh_count[__Vi0] = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 9158760641418240731ull);
    }
    for (int __Vi0 = 0; __Vi0 < 72; ++__Vi0) {
        vlSelf->tb_a2o_integration__DOT__loader__DOT__sh_key[__Vi0] = VL_SCOPED_RAND_RESET_I(7, __VscopeHash, 13827462311471360832ull);
    }
    for (int __Vi0 = 0; __Vi0 < 72; ++__Vi0) {
        vlSelf->tb_a2o_integration__DOT__loader__DOT__sh_key2[__Vi0] = VL_SCOPED_RAND_RESET_I(7, __VscopeHash, 10468029675540469055ull);
    }
    for (int __Vi0 = 0; __Vi0 < 72; ++__Vi0) {
        vlSelf->tb_a2o_integration__DOT__loader__DOT__sh_off[__Vi0] = VL_SCOPED_RAND_RESET_I(10, __VscopeHash, 3299103296592509611ull);
    }
    for (int __Vi0 = 0; __Vi0 < 72; ++__Vi0) {
        vlSelf->tb_a2o_integration__DOT__loader__DOT__sh_llen[__Vi0] = VL_SCOPED_RAND_RESET_I(5, __VscopeHash, 13482688941653737366ull);
    }
    for (int __Vi0 = 0; __Vi0 < 8; ++__Vi0) {
        vlSelf->tb_a2o_integration__DOT__loader__DOT__pt_start[__Vi0] = VL_SCOPED_RAND_RESET_I(10, __VscopeHash, 7168734980452645221ull);
    }
    vlSelf->tb_a2o_integration__DOT__loader__DOT__ci_i = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 9396068408545322856ull);
    vlSelf->tb_a2o_integration__DOT__loader__DOT__byte_ok = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12582764498174402564ull);
    vlSelf->tb_a2o_integration__DOT__loader__DOT__have_byte = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5849195117181470956ull);
    for (int __Vi0 = 0; __Vi0 < 128; ++__Vi0) {
        vlSelf->tb_a2o_integration__DOT__loader__DOT__u_bank1__DOT__mem[__Vi0] = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 17103742562997910094ull);
    }
    for (int __Vi0 = 0; __Vi0 < 128; ++__Vi0) {
        vlSelf->tb_a2o_integration__DOT__loader__DOT__u_bank0__DOT__mem[__Vi0] = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 6191703763125367535ull);
    }
    vlSelf->tb_a2o_integration__DOT__kb__DOT__shift_active = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4498951206236860703ull);
    vlSelf->tb_a2o_integration__DOT__kb__DOT__control_active = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17723913746635011275ull);
    vlSelf->tb_a2o_integration__DOT__kb__DOT__new_event = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 7709823756404675013ull);
    vlSelf->tb_a2o_integration__DOT__kb__DOT__joystick_fire_pressed = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15653319067410789165ull);
    vlSelf->tb_a2o_integration__DOT__kb__DOT__joystick_fire_released = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15758029716832501718ull);
    vlSelf->tb_a2o_integration__DOT__kb__DOT__directions = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 886552756554042788ull);
    vlSelf->tb_a2o_integration__DOT__kb__DOT__next_direction = VL_SCOPED_RAND_RESET_I(3, __VscopeHash, 16822540712572706160ull);
    vlSelf->tb_a2o_integration__DOT__kb__DOT__locked_direction_held = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5425074099671228519ull);
    vlSelf->tb_a2o_integration__DOT__kb__DOT__direction_press = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1008890958171290913ull);
    vlSelf->tb_a2o_integration__DOT__kb__DOT__next_hold_elapsed_ms = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 7535290369549323191ull);
    vlSelf->tb_a2o_integration__DOT__kb__DOT__next_step_elapsed_ms = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 16001827211578154652ull);
    vlSelf->tb_a2o_integration__DOT__kb__DOT__effective_repeat_stage = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 10941178958509486077ull);
    vlSelf->tb_a2o_integration__DOT__kb__DOT__navigation_snap_due = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 10098219872291607403ull);
    vlSelf->tb_a2o_integration__DOT__kb__DOT__navigation_first_repeat_due = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6059243207385639777ull);
    vlSelf->tb_a2o_integration__DOT__kb__DOT__navigation_repeat_due = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 13993945933407572332ull);
    vlSelf->tb_a2o_integration__DOT__kb__DOT__navigation_right = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12734771910366307972ull);
    vlSelf->tb_a2o_integration__DOT__kb__DOT__navigation_left = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 8562116243073220685ull);
    vlSelf->tb_a2o_integration__DOT__kb__DOT__navigation_down = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 311537778535014116ull);
    vlSelf->tb_a2o_integration__DOT__kb__DOT__navigation_up = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12405494514084447693ull);
    vlSelf->tb_a2o_integration__DOT__kb__DOT__next_back_hold_elapsed_ms = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 7241519439625213653ull);
    vlSelf->tb_a2o_integration__DOT__kb__DOT__next_back_step_elapsed_ms = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 5659202440542264519ull);
    vlSelf->tb_a2o_integration__DOT__kb__DOT__effective_back_repeat_stage = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 13963563755350208643ull);
    vlSelf->tb_a2o_integration__DOT__kb__DOT__back_pressed = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1624918807448842422ull);
    vlSelf->tb_a2o_integration__DOT__kb__DOT__back_first_repeat_due = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9860828729335990762ull);
    vlSelf->tb_a2o_integration__DOT__kb__DOT__back_repeat_due = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6961303993820711667ull);
    vlSelf->tb_a2o_integration__DOT__game__DOT__can_page_fwd = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 8921246816213013562ull);
    vlSelf->tb_a2o_integration__DOT__game__DOT__ncell = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 14390667158768950801ull);
    vlSelf->tb_a2o_integration__DOT__game__DOT__gcell_col = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 5193450790362689640ull);
    vlSelf->tb_a2o_integration__DOT__game__DOT__cmd_key2_sel = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 12157829017354687393ull);
    for (int __Vi0 = 0; __Vi0 < 9; ++__Vi0) {
        vlSelf->tb_a2o_integration__DOT__cache__DOT__key_mem[__Vi0] = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 7999301261747108089ull);
    }
    for (int __Vi0 = 0; __Vi0 < 9; ++__Vi0) {
        vlSelf->tb_a2o_integration__DOT__cache__DOT__key2_mem[__Vi0] = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 7768694977024491845ull);
    }
    vlSelf->__VdfgRegularize_h6e95ff9d_0_1 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_3 = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__en_r = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__loader__DOT__req_s1 = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__loader__DOT__req_s2 = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__loader__DOT__sz_s1 = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__loader__DOT__sz_s2 = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__loader__DOT__size_m = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__loader__DOT__sz_s3 = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__loader__DOT__byte_lane_q = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__pg_idx_r = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__pg_start = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__loader__DOT__vstate = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__loader__DOT__v_wait = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__loader__DOT__prot_bank_m = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__loader__DOT__ack_tgl = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__loader__DOT__v_reason = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__pub_toggle = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__loader__DOT__pub_bank = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__loader__DOT__pub_pages = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__loader__DOT__pub_valid = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__loader__DOT__v_ci = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__loader__DOT__v_pi = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__loader__DOT__val_lane = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__loader__DOT__v_rem = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__loader__DOT__cursor = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__loader__DOT__val_word = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__loader__DOT__v_cmd_total = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__loader__DOT__v_cmd_off = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__loader__DOT__v_key2 = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__loader__DOT__v_key = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__loader__DOT__v_ki = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__loader__DOT__v_klen = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__loader__DOT__v_rec_start = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__loader__DOT__v_pages = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__loader__DOT__v_len = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__loader__DOT__v_bank = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__loader__DOT__v_req = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__loader__DOT__b1_q = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__loader__DOT__b0_q = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__kb__DOT__raw_toggle = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__kb__DOT__enabled_d = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__enabled_toggle = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__kb__DOT__filtered_ps2_key = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__active = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__commands_page = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__kb__DOT__game_page = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__kb__DOT__saved_game = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__selected_row = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__selected_col = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__kb__DOT__saved_row = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__kb__DOT__saved_col = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__kb__DOT__shift_latched = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__kb__DOT__control_latched = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__kb__DOT__caps_latched = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__kb__DOT__open_apple = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__kb__DOT__closed_apple = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__kb__DOT__overlay_top = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__virtual_event = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__virtual_pressed = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__virtual_code = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__kb__DOT__virtual_key_down = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__kb__DOT__virtual_key_source = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__kb__DOT__reset_counter = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__kb__DOT__hold_counter = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__kb__DOT__command = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__kb__DOT__direction = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__kb__DOT__first_step_done = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__kb__DOT__repeat_active = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__kb__DOT__hold_elapsed_ms = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__kb__DOT__step_elapsed_ms = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__kb__DOT__repeat_stage = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__kb__DOT__snapped = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__kb__DOT__back_repeat_active = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__kb__DOT__back_hold_elapsed_ms = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__kb__DOT__back_step_elapsed_ms = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__kb__DOT__back_repeat_stage = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__kb__DOT__physical_left_shift = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__kb__DOT__physical_control = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__kb__DOT__joystick_buttons_d = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__kb__DOT__physical_right_shift = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__kb__DOT__ms_divider = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__a2o_press = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__a2o_release = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__gcell = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__page_idx = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__on_cmd = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__game__DOT__pending = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__game__DOT__seq = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__game__DOT__saved_page = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__game__DOT__have_profile = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__a2o_key = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__game__DOT__k2_q = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__game__DOT__gap_cnt = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__game__DOT__rel_cnt = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__game__DOT__np = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__game__DOT__multipage = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__cache__DOT__pt_sync = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__cache__DOT__state = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__cache_valid = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__cache__DOT__cached_page = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__cmd_count = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__byte_addr = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__cache__DOT__coff = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__cache__DOT__ci = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__cache__DOT__lj = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__cache__DOT__llen = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__cache__DOT__ki = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__cache__DOT__klen = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__cache__DOT__cc = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__cache__DOT__ni = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__cache__DOT__nlen = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__cache__DOT__base = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__loader__DOT__prot_s1 = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__loader__DOT__prot_s2 = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__loader__DOT__cap_bank = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__loader__DOT__wr_cnt = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__loader__DOT__cap_run = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__loader__DOT__req_len = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__loader__DOT__req_bank = 0;
    vlSelf->__Vdly__tb_a2o_integration__DOT__loader__DOT__req_tgl = 0;
    vlSelf->__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_start__v0 = 0;
    vlSelf->__VdlySet__tb_a2o_integration__DOT__loader__DOT__pt_start__v0 = 0;
    vlSelf->__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_len__v0 = 0;
    vlSelf->__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_count__v0 = 0;
    vlSelf->__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_start__v1 = 0;
    vlSelf->__VdlySet__tb_a2o_integration__DOT__loader__DOT__pt_start__v1 = 0;
    vlSelf->__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_len__v1 = 0;
    vlSelf->__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_count__v1 = 0;
    vlSelf->__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_start__v2 = 0;
    vlSelf->__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_len__v2 = 0;
    vlSelf->__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_count__v2 = 0;
    vlSelf->__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_start__v3 = 0;
    vlSelf->__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_len__v3 = 0;
    vlSelf->__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_count__v3 = 0;
    vlSelf->__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_start__v4 = 0;
    vlSelf->__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_len__v4 = 0;
    vlSelf->__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_count__v4 = 0;
    vlSelf->__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_start__v5 = 0;
    vlSelf->__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_len__v5 = 0;
    vlSelf->__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_count__v5 = 0;
    vlSelf->__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_start__v6 = 0;
    vlSelf->__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_len__v6 = 0;
    vlSelf->__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_count__v6 = 0;
    vlSelf->__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_start__v7 = 0;
    vlSelf->__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_len__v7 = 0;
    vlSelf->__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_count__v7 = 0;
    vlSelf->__VdlyVal__tb_a2o_integration__DOT__loader__DOT__sh_len__v0 = 0;
    vlSelf->__VdlyDim0__tb_a2o_integration__DOT__loader__DOT__sh_len__v0 = 0;
    vlSelf->__VdlySet__tb_a2o_integration__DOT__loader__DOT__sh_len__v0 = 0;
    vlSelf->__VdlyVal__tb_a2o_integration__DOT__loader__DOT__sh_off__v0 = 0;
    vlSelf->__VdlyDim0__tb_a2o_integration__DOT__loader__DOT__sh_off__v0 = 0;
    vlSelf->__VdlySet__tb_a2o_integration__DOT__loader__DOT__sh_off__v0 = 0;
    vlSelf->__VdlyVal__tb_a2o_integration__DOT__loader__DOT__sh_key__v0 = 0;
    vlSelf->__VdlyDim0__tb_a2o_integration__DOT__loader__DOT__sh_key__v0 = 0;
    vlSelf->__VdlySet__tb_a2o_integration__DOT__loader__DOT__sh_key__v0 = 0;
    vlSelf->__VdlyVal__tb_a2o_integration__DOT__loader__DOT__sh_key2__v0 = 0;
    vlSelf->__VdlyDim0__tb_a2o_integration__DOT__loader__DOT__sh_key2__v0 = 0;
    vlSelf->__VdlySet__tb_a2o_integration__DOT__loader__DOT__sh_key2__v0 = 0;
    vlSelf->__VdlyVal__tb_a2o_integration__DOT__loader__DOT__sh_llen__v0 = 0;
    vlSelf->__VdlyDim0__tb_a2o_integration__DOT__loader__DOT__sh_llen__v0 = 0;
    vlSelf->__VdlySet__tb_a2o_integration__DOT__loader__DOT__sh_llen__v0 = 0;
    vlSelf->__VdlyVal__tb_a2o_integration__DOT__loader__DOT__sh_start__v0 = 0;
    vlSelf->__VdlyDim0__tb_a2o_integration__DOT__loader__DOT__sh_start__v0 = 0;
    vlSelf->__VdlySet__tb_a2o_integration__DOT__loader__DOT__sh_start__v0 = 0;
    vlSelf->__VdlyVal__tb_a2o_integration__DOT__loader__DOT__sh_count__v0 = 0;
    vlSelf->__VdlyDim0__tb_a2o_integration__DOT__loader__DOT__sh_count__v0 = 0;
    vlSelf->__VdlySet__tb_a2o_integration__DOT__loader__DOT__sh_count__v0 = 0;
    vlSelf->__VdlyVal__tb_a2o_integration__DOT__cache__DOT__lbl_mem__v0 = 0;
    vlSelf->__VdlyDim0__tb_a2o_integration__DOT__cache__DOT__lbl_mem__v0 = 0;
    vlSelf->__VdlySet__tb_a2o_integration__DOT__cache__DOT__lbl_mem__v0 = 0;
    vlSelf->__VdlyVal__tb_a2o_integration__DOT__cache__DOT__len_mem__v0 = 0;
    vlSelf->__VdlyDim0__tb_a2o_integration__DOT__cache__DOT__len_mem__v0 = 0;
    vlSelf->__VdlySet__tb_a2o_integration__DOT__cache__DOT__len_mem__v0 = 0;
    vlSelf->__VdlyVal__tb_a2o_integration__DOT__cache__DOT__key_mem__v0 = 0;
    vlSelf->__VdlyDim0__tb_a2o_integration__DOT__cache__DOT__key_mem__v0 = 0;
    vlSelf->__VdlySet__tb_a2o_integration__DOT__cache__DOT__key_mem__v0 = 0;
    vlSelf->__VdlyVal__tb_a2o_integration__DOT__cache__DOT__key2_mem__v0 = 0;
    vlSelf->__VdlyDim0__tb_a2o_integration__DOT__cache__DOT__key2_mem__v0 = 0;
    vlSelf->__VdlySet__tb_a2o_integration__DOT__cache__DOT__key2_mem__v0 = 0;
    vlSelf->__VdlyDim0__tb_a2o_integration__DOT__cache__DOT__key2_mem__v1 = 0;
    vlSelf->__VdlySet__tb_a2o_integration__DOT__cache__DOT__key2_mem__v1 = 0;
    vlSelf->__VdlyVal__tb_a2o_integration__DOT__cache__DOT__name_mem__v0 = 0;
    vlSelf->__VdlyDim0__tb_a2o_integration__DOT__cache__DOT__name_mem__v0 = 0;
    vlSelf->__VdlySet__tb_a2o_integration__DOT__cache__DOT__name_mem__v0 = 0;
    vlSelf->__VdlyVal__tb_a2o_integration__DOT__loader__DOT__u_bank1__DOT__mem__v0 = 0;
    vlSelf->__VdlyDim0__tb_a2o_integration__DOT__loader__DOT__u_bank1__DOT__mem__v0 = 0;
    vlSelf->__VdlySet__tb_a2o_integration__DOT__loader__DOT__u_bank1__DOT__mem__v0 = 0;
    vlSelf->__VdlyVal__tb_a2o_integration__DOT__loader__DOT__u_bank0__DOT__mem__v0 = 0;
    vlSelf->__VdlyDim0__tb_a2o_integration__DOT__loader__DOT__u_bank0__DOT__mem__v0 = 0;
    vlSelf->__VdlySet__tb_a2o_integration__DOT__loader__DOT__u_bank0__DOT__mem__v0 = 0;
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VstlTriggered[__Vi0] = 0;
    }
    for (int __Vi0 = 0; __Vi0 < 3; ++__Vi0) {
        vlSelf->__VactTriggered[__Vi0] = 0;
    }
    for (int __Vi0 = 0; __Vi0 < 2; ++__Vi0) {
        vlSelf->__VactTriggeredAcc[__Vi0] = 0;
    }
    vlSelf->__Vtrigprevexpr___TOP__tb_a2o_integration__DOT__clk_m__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__tb_a2o_integration__DOT__clk_74a__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__tb_a2o_integration__DOT__virtual_event__0 = 0;
    for (int __Vi0 = 0; __Vi0 < 2; ++__Vi0) {
        vlSelf->__VnbaTriggered[__Vi0] = 0;
    }
    vlSelf->__Vi = 0;
}
