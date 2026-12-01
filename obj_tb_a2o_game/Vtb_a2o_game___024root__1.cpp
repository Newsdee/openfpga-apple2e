// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_a2o_game.h for the primary calling header

#include "Vtb_a2o_game__pch.h"

VlCoroutine Vtb_a2o_game___024root___eval_initial__TOP__Vtiming__1(Vtb_a2o_game___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_game___024root___eval_initial__TOP__Vtiming__1\n"); );
    Vtb_a2o_game__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    co_await vlSelfRef.__VdlySched.delay(0x0000000df8475800ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         409);
    VL_WRITEF_NX("TB: A2O-GAME FAIL (watchdog)\n",0);
    VL_FINISH_MT("verilog/tb\\tb_a2o_game.sv", 411, "");
    co_return;
}

VlCoroutine Vtb_a2o_game___024root___eval_initial__TOP__Vtiming__2(Vtb_a2o_game___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_game___024root___eval_initial__TOP__Vtiming__2\n"); );
    Vtb_a2o_game__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    while (VL_LIKELY(!vlSymsp->_vm_contextp__->gotFinish())) {
        co_await vlSelfRef.__VdlySched.delay(0x000000000000886aULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_game.sv", 
                                             7);
        vlSelfRef.tb_a2o_game__DOT__clk = (1U & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__clk)));
    }
    co_return;
}

void Vtb_a2o_game___024root____VbeforeTrig_h2e770cad__0(Vtb_a2o_game___024root* vlSelf, const char* __VeventDescription);

VlCoroutine Vtb_a2o_game___024root___eval_initial__TOP__Vtiming__3(Vtb_a2o_game___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_game___024root___eval_initial__TOP__Vtiming__3\n"); );
    Vtb_a2o_game__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    while (VL_LIKELY(!vlSymsp->_vm_contextp__->gotFinish())) {
        Vtb_a2o_game___024root____VbeforeTrig_h2e770cad__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.virtual_event)");
        co_await vlSelfRef.__VtrigSched_h2e770cad__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.virtual_event)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             75);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_game.sv", 
                                             76);
        if (((IData)(vlSelfRef.tb_a2o_game__DOT__virtual_pressed) 
             & VL_GTS_III(32, 8U, vlSelfRef.tb_a2o_game__DOT__press_n))) {
            vlSelfRef.tb_a2o_game__DOT__press_code[(7U 
                                                    & vlSelfRef.tb_a2o_game__DOT__press_n)] 
                = vlSelfRef.tb_a2o_game__DOT__virtual_code;
            vlSelfRef.tb_a2o_game__DOT__press_time[(7U 
                                                    & vlSelfRef.tb_a2o_game__DOT__press_n)] 
                = (IData)(VL_TIME_UNITED_Q(1000));
            vlSelfRef.tb_a2o_game__DOT__press_n = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_game__DOT__press_n);
        }
    }
    co_return;
}

void Vtb_a2o_game___024root___eval_triggers_ext__act(Vtb_a2o_game___024root* vlSelf, const VlUnpacked<QData/*63:0*/, 2> &latched) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_game___024root___eval_triggers_ext__act\n"); );
    Vtb_a2o_game__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ __VactTrigPreLoopCounter;
    // Body
    __VactTrigPreLoopCounter = 0U;
    do {
        vlSelfRef.__VactTriggered[((IData)(2U) + __VactTrigPreLoopCounter)] 
            = (vlSelfRef.__VactTriggered[__VactTrigPreLoopCounter] 
               & (~ latched[__VactTrigPreLoopCounter]));
        __VactTrigPreLoopCounter = ((IData)(1U) + __VactTrigPreLoopCounter);
    } while ((1U > __VactTrigPreLoopCounter));
}

bool Vtb_a2o_game___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 2> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_game___024root___trigger_anySet__act\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        if (in[n]) {
            return (1U);
        }
        n = ((IData)(1U) + n);
    } while ((2U > n));
    return (0U);
}

extern const VlWide<10>/*319:0*/ Vtb_a2o_game__ConstPool__CONST_hb4617e49_0;
extern const VlUnpacked<CData/*3:0*/, 5> Vtb_a2o_game__ConstPool__TABLE_hc4d32ac8_0;
extern const VlWide<18>/*575:0*/ Vtb_a2o_game__ConstPool__CONST_h16553e74_0;
extern const VlUnpacked<CData/*3:0*/, 9> Vtb_a2o_game__ConstPool__TABLE_hc879ab93_0;
extern const VlWide<30>/*959:0*/ Vtb_a2o_game__ConstPool__CONST_h868761d5_0;
extern const VlUnpacked<CData/*7:0*/, 15> Vtb_a2o_game__ConstPool__TABLE_h2900d083_0;
extern const VlWide<26>/*831:0*/ Vtb_a2o_game__ConstPool__CONST_ha43f0273_0;
extern const VlUnpacked<CData/*7:0*/, 13> Vtb_a2o_game__ConstPool__TABLE_h94812359_0;
extern const VlWide<24>/*767:0*/ Vtb_a2o_game__ConstPool__CONST_h28073b5a_0;
extern const VlUnpacked<CData/*7:0*/, 12> Vtb_a2o_game__ConstPool__TABLE_hec430cdd_0;
extern const VlWide<12>/*383:0*/ Vtb_a2o_game__ConstPool__CONST_h937b6e48_0;
extern const VlUnpacked<CData/*7:0*/, 6> Vtb_a2o_game__ConstPool__TABLE_hc34f9b85_0;

void Vtb_a2o_game___024root___act_sequent__TOP__4(Vtb_a2o_game___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_game___024root___act_sequent__TOP__4\n"); );
    Vtb_a2o_game__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*6:0*/ __Vtask_tb_a2o_game__DOT__dut__DOT__press_virtual_key__490__code;
    __Vtask_tb_a2o_game__DOT__dut__DOT__press_virtual_key__490__code = 0;
    CData/*3:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__503__Vfuncout;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__503__Vfuncout = 0;
    CData/*2:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__503__row;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__503__row = 0;
    CData/*3:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_up_col__504__Vfuncout;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_up_col__504__Vfuncout = 0;
    CData/*2:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_up_col__504__row;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_up_col__504__row = 0;
    CData/*3:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_up_col__504__col;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_up_col__504__col = 0;
    CData/*3:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_down_col__505__Vfuncout;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_down_col__505__Vfuncout = 0;
    CData/*2:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_down_col__505__row;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_down_col__505__row = 0;
    CData/*3:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_down_col__505__col;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_down_col__505__col = 0;
    CData/*2:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__506__row;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__506__row = 0;
    CData/*2:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__507__row;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__507__row = 0;
    CData/*3:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__508__Vfuncout;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__508__Vfuncout = 0;
    CData/*2:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__508__row;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__508__row = 0;
    CData/*2:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__509__row;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__509__row = 0;
    CData/*3:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__510__Vfuncout;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__510__Vfuncout = 0;
    CData/*2:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__510__row;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__510__row = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__dut__DOT__activate_selected_key__512____VlefCall_0__is_letter;
    __Vtask_tb_a2o_game__DOT__dut__DOT__activate_selected_key__512____VlefCall_0__is_letter = 0;
    CData/*7:0*/ __Vtask_tb_a2o_game__DOT__dut__DOT__activate_selected_key__512__code;
    __Vtask_tb_a2o_game__DOT__dut__DOT__activate_selected_key__512__code = 0;
    CData/*7:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__Vfuncout;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__Vfuncout = 0;
    CData/*2:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__row;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__row = 0;
    CData/*3:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__col;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__col = 0;
    CData/*0:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__is_letter__514__Vfuncout;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__is_letter__514__Vfuncout = 0;
    CData/*7:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__is_letter__514__code;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__is_letter__514__code = 0;
    CData/*7:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__Vfuncout;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__Vfuncout = 0;
    CData/*2:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__row;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__row = 0;
    CData/*3:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__col;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__col = 0;
    CData/*7:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__Vfuncout;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__Vfuncout = 0;
    CData/*2:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__row;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__row = 0;
    CData/*3:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__col;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__col = 0;
    CData/*6:0*/ __Vtask_tb_a2o_game__DOT__dut__DOT__press_virtual_key__517__code;
    __Vtask_tb_a2o_game__DOT__dut__DOT__press_virtual_key__517__code = 0;
    IData/*31:0*/ __Vtemp_1;
    IData/*31:0*/ __Vtemp_2;
    IData/*31:0*/ __Vtemp_3;
    IData/*31:0*/ __Vtemp_4;
    IData/*31:0*/ __Vtemp_5;
    IData/*31:0*/ __Vtemp_6;
    IData/*31:0*/ __Vtemp_7;
    IData/*31:0*/ __Vtemp_8;
    IData/*31:0*/ __Vtemp_9;
    IData/*31:0*/ __Vtemp_10;
    IData/*31:0*/ __Vtemp_11;
    IData/*31:0*/ __Vtemp_12;
    IData/*31:0*/ __Vtemp_13;
    IData/*31:0*/ __Vtemp_14;
    IData/*31:0*/ __Vtemp_15;
    // Body
    vlSelfRef.__Vdly__tb_a2o_game__DOT__enabled_toggle = 0U;
    if (vlSelfRef.tb_a2o_game__DOT__reset) {
        vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__filtered_ps2_key = 0U;
        vlSelfRef.__Vdly__tb_a2o_game__DOT__active = 0U;
        vlSelfRef.__Vdly__tb_a2o_game__DOT__commands_page = 0U;
        vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__game_page = 0U;
        vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__saved_game = 0U;
        vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_row = 1U;
        vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_col = 1U;
        vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__saved_row = 1U;
        vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__saved_col = 1U;
        vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__shift_latched = 0U;
        vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__control_latched = 0U;
        vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__caps_latched = 1U;
        vlSelfRef.__Vdly__tb_a2o_game__DOT__enabled_toggle = 0U;
        vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__open_apple = 0U;
        vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__closed_apple = 0U;
        vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__overlay_top = 0U;
        vlSelfRef.__Vdly__tb_a2o_game__DOT__virtual_event = 0U;
        vlSelfRef.__Vdly__tb_a2o_game__DOT__virtual_pressed = 0U;
        vlSelfRef.__Vdly__tb_a2o_game__DOT__virtual_code = 0U;
        vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__virtual_key_down = 0U;
        vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__virtual_key_source = 0U;
        vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__reset_counter = 0U;
        vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__hold_counter = 0U;
        vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__command = 0U;
        vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__direction = 0U;
        vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__first_step_done = 0U;
        vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__repeat_active = 0U;
        vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__hold_elapsed_ms = 0U;
        vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__step_elapsed_ms = 0U;
        vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__repeat_stage = 0U;
        vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__snapped = 0U;
        vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__back_repeat_active = 0U;
        vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__back_hold_elapsed_ms = 0U;
        vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__back_step_elapsed_ms = 0U;
        vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__back_repeat_stage = 0U;
    } else {
        if ((((IData)(vlSelfRef.tb_a2o_game__DOT__game_active) 
              & (IData)(vlSelfRef.tb_a2o_game__DOT__a2o_press)) 
             & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__virtual_key_down)))) {
            __Vtask_tb_a2o_game__DOT__dut__DOT__press_virtual_key__490__code 
                = vlSelfRef.tb_a2o_game__DOT__a2o_key;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__virtual_event 
                = (1U & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__virtual_event)));
            vlSelfRef.__Vdly__tb_a2o_game__DOT__virtual_code 
                = __Vtask_tb_a2o_game__DOT__dut__DOT__press_virtual_key__490__code;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__virtual_pressed = 1U;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__virtual_key_down = 1U;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__virtual_key_source = 1U;
        } else if (((IData)(vlSelfRef.tb_a2o_game__DOT__game_active) 
                    & (IData)(vlSelfRef.tb_a2o_game__DOT__a2o_release))) {
            if (vlSelfRef.tb_a2o_game__DOT__dut__DOT__virtual_key_down) {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__virtual_event 
                    = (1U & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__virtual_event)));
                vlSelfRef.__Vdly__tb_a2o_game__DOT__virtual_pressed = 0U;
                vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__virtual_key_down = 0U;
                vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__virtual_key_source = 0U;
            }
        }
        if (vlSelfRef.tb_a2o_game__DOT__dut__DOT__direction_press) {
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__direction 
                = vlSelfRef.tb_a2o_game__DOT__dut__DOT__next_direction;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__first_step_done = 1U;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__repeat_active = 0U;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__hold_elapsed_ms = 0U;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__step_elapsed_ms = 0U;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__repeat_stage = 0U;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__snapped = 0U;
        } else if ((1U & ((~ (IData)(vlSelfRef.tb_a2o_game__DOT__active)) 
                          | (~ (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__locked_direction_held))))) {
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__direction = 0U;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__first_step_done = 0U;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__repeat_active = 0U;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__hold_elapsed_ms = 0U;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__step_elapsed_ms = 0U;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__repeat_stage = 0U;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__snapped = 0U;
        } else if ((0x37edU == (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__ms_divider))) {
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__hold_elapsed_ms 
                = vlSelfRef.tb_a2o_game__DOT__dut__DOT__next_hold_elapsed_ms;
            if ((0x00000640U <= vlSelfRef.tb_a2o_game__DOT__dut__DOT__next_hold_elapsed_ms)) {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__repeat_stage = 3U;
            } else if ((0x00000384U <= vlSelfRef.tb_a2o_game__DOT__dut__DOT__next_hold_elapsed_ms)) {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__repeat_stage = 2U;
            } else if (vlSelfRef.tb_a2o_game__DOT__dut__DOT__repeat_active) {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__repeat_stage = 1U;
            }
            if (vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_snap_due) {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__snapped = 1U;
            }
            if (vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_first_repeat_due) {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__repeat_active = 1U;
                vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__repeat_stage = 1U;
            }
            if ((((IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_snap_due) 
                  | (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_first_repeat_due)) 
                 | (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_repeat_due))) {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__step_elapsed_ms = 0U;
            } else if (vlSelfRef.tb_a2o_game__DOT__dut__DOT__repeat_active) {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__step_elapsed_ms 
                    = vlSelfRef.tb_a2o_game__DOT__dut__DOT__next_step_elapsed_ms;
            }
        }
        if ((1U & ((~ (IData)(vlSelfRef.tb_a2o_game__DOT__active)) 
                   | (~ ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                         >> 5U))))) {
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__back_repeat_active = 0U;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__back_hold_elapsed_ms = 0U;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__back_step_elapsed_ms = 0U;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__back_repeat_stage = 0U;
        } else if (vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_pressed) {
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__back_repeat_active = 0U;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__back_hold_elapsed_ms = 0U;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__back_step_elapsed_ms = 0U;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__back_repeat_stage = 0U;
        } else if ((0x37edU == (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__ms_divider))) {
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__back_hold_elapsed_ms 
                = vlSelfRef.tb_a2o_game__DOT__dut__DOT__next_back_hold_elapsed_ms;
            if ((0x00000640U <= vlSelfRef.tb_a2o_game__DOT__dut__DOT__next_back_hold_elapsed_ms)) {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__back_repeat_stage = 3U;
            } else if ((0x00000384U <= vlSelfRef.tb_a2o_game__DOT__dut__DOT__next_back_hold_elapsed_ms)) {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__back_repeat_stage = 2U;
            } else if (vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_repeat_active) {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__back_repeat_stage = 1U;
            }
            if (vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_first_repeat_due) {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__back_repeat_active = 1U;
                vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__back_repeat_stage = 1U;
            }
            if (((IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_first_repeat_due) 
                 | (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_repeat_due))) {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__back_step_elapsed_ms = 0U;
            } else if (vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_repeat_active) {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__back_step_elapsed_ms 
                    = vlSelfRef.tb_a2o_game__DOT__dut__DOT__next_back_step_elapsed_ms;
            }
        }
        if ((0U != (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__command))) {
            if ((0U != (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__reset_counter))) {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__reset_counter 
                    = (0x000007ffU & ((IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__reset_counter) 
                                      - (IData)(1U)));
            } else if ((0U != vlSelfRef.tb_a2o_game__DOT__dut__DOT__hold_counter)) {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__hold_counter 
                    = (0x0001ffffU & (vlSelfRef.tb_a2o_game__DOT__dut__DOT__hold_counter 
                                      - (IData)(1U)));
            } else {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__command = 0U;
                if (((1U == (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__virtual_key_source)) 
                     | (2U == (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__virtual_key_source)))) {
                    if (vlSelfRef.tb_a2o_game__DOT__dut__DOT__virtual_key_down) {
                        vlSelfRef.__Vdly__tb_a2o_game__DOT__virtual_event 
                            = (1U & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__virtual_event)));
                        vlSelfRef.__Vdly__tb_a2o_game__DOT__virtual_pressed = 0U;
                        vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__virtual_key_down = 0U;
                        vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__virtual_key_source = 0U;
                    }
                }
                if ((1U & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__commands_page)))) {
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__saved_row 
                        = vlSelfRef.tb_a2o_game__DOT__selected_row;
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__saved_col 
                        = vlSelfRef.tb_a2o_game__DOT__selected_col;
                }
                vlSelfRef.__Vdly__tb_a2o_game__DOT__active = 0U;
                vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__saved_game 
                    = vlSelfRef.tb_a2o_game__DOT__dut__DOT__game_page;
                vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__shift_latched = 0U;
                vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__control_latched = 0U;
                vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__open_apple = 0U;
                vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__closed_apple = 0U;
                if (vlSelfRef.tb_a2o_game__DOT__en_r) {
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__enabled_toggle = 1U;
                }
                vlSelfRef.__Vdly__tb_a2o_game__DOT__commands_page = 0U;
                vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__game_page = 0U;
            }
        } else if (((~ (IData)(vlSelfRef.tb_a2o_game__DOT__en_r)) 
                    & (IData)(vlSelfRef.tb_a2o_game__DOT__active))) {
            if (((1U == (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__virtual_key_source)) 
                 | (2U == (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__virtual_key_source)))) {
                if (vlSelfRef.tb_a2o_game__DOT__dut__DOT__virtual_key_down) {
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__virtual_event 
                        = (1U & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__virtual_event)));
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__virtual_pressed = 0U;
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__virtual_key_down = 0U;
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__virtual_key_source = 0U;
                }
            }
            if ((1U & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__commands_page)))) {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__saved_row 
                    = vlSelfRef.tb_a2o_game__DOT__selected_row;
                vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__saved_col 
                    = vlSelfRef.tb_a2o_game__DOT__selected_col;
            }
            vlSelfRef.__Vdly__tb_a2o_game__DOT__active = 0U;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__saved_game 
                = vlSelfRef.tb_a2o_game__DOT__dut__DOT__game_page;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__shift_latched = 0U;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__control_latched = 0U;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__open_apple = 0U;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__closed_apple = 0U;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__commands_page = 0U;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__game_page = 0U;
        } else if (((IData)(vlSelfRef.tb_a2o_game__DOT__en_r) 
                    & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__enabled_d)))) {
            vlSelfRef.__Vdly__tb_a2o_game__DOT__active = 1U;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__commands_page = 0U;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__game_page 
                = ((IData)(vlSelfRef.tb_a2o_game__DOT__profile_valid) 
                   & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__saved_game));
            vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_row 
                = vlSelfRef.tb_a2o_game__DOT__dut__DOT__saved_row;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_col 
                = vlSelfRef.tb_a2o_game__DOT__dut__DOT__saved_col;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__shift_latched = 0U;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__control_latched = 0U;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__open_apple = 0U;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__closed_apple = 0U;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__saved_game = 0U;
        } else if ((1U & ((~ ((IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__joystick_buttons_d) 
                              >> 2U)) & ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                                         >> 6U)))) {
            vlSelfRef.__Vdly__tb_a2o_game__DOT__enabled_toggle = 1U;
        } else if ((1U & (~ ((IData)(vlSelfRef.tb_a2o_game__DOT__active) 
                             & ((~ ((IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__joystick_buttons_d) 
                                    >> 3U)) & ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                                               >> 7U)))))) {
            if (((IData)(vlSelfRef.tb_a2o_game__DOT__active) 
                 & ((~ ((IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__joystick_buttons_d) 
                        >> 4U)) & ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                                   >> 8U)))) {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__overlay_top 
                    = (1U & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__overlay_top)));
            } else if ((1U & (((~ ((IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__joystick_buttons_d) 
                                   >> 5U)) & ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                                              >> 9U)) 
                              & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__virtual_key_down))))) {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__virtual_event 
                    = (1U & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__virtual_event)));
                vlSelfRef.__Vdly__tb_a2o_game__DOT__virtual_code = 0x0dU;
                vlSelfRef.__Vdly__tb_a2o_game__DOT__virtual_pressed = 1U;
                vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__virtual_key_down = 1U;
                vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__virtual_key_source = 3U;
            } else if ((((~ ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                             >> 9U)) & ((IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__joystick_buttons_d) 
                                        >> 5U)) & (3U 
                                                   == (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__virtual_key_source)))) {
                if (vlSelfRef.tb_a2o_game__DOT__dut__DOT__virtual_key_down) {
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__virtual_event 
                        = (1U & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__virtual_event)));
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__virtual_pressed = 0U;
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__virtual_key_down = 0U;
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__virtual_key_source = 0U;
                }
            } else if ((1U & (((~ ((IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__joystick_buttons_d) 
                                   >> 6U)) & ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                                              >> 0x0000000aU)) 
                              & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__virtual_key_down))))) {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__virtual_event 
                    = (1U & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__virtual_event)));
                vlSelfRef.__Vdly__tb_a2o_game__DOT__virtual_code = 0x20U;
                vlSelfRef.__Vdly__tb_a2o_game__DOT__virtual_pressed = 1U;
                vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__virtual_key_down = 1U;
                vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__virtual_key_source = 4U;
            } else if ((((~ ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                             >> 0x0000000aU)) & ((IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__joystick_buttons_d) 
                                                 >> 6U)) 
                        & (4U == (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__virtual_key_source)))) {
                if (vlSelfRef.tb_a2o_game__DOT__dut__DOT__virtual_key_down) {
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__virtual_event 
                        = (1U & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__virtual_event)));
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__virtual_pressed = 0U;
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__virtual_key_down = 0U;
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__virtual_key_source = 0U;
                }
            } else if ((((IData)(vlSelfRef.tb_a2o_game__DOT__active) 
                         & ((IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_pressed) 
                            | ((IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_repeat_due) 
                               | (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_first_repeat_due)))) 
                        & ((~ (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__virtual_key_down)) 
                           | (2U == (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__virtual_key_source))))) {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__virtual_event 
                    = (1U & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__virtual_event)));
                vlSelfRef.__Vdly__tb_a2o_game__DOT__virtual_code = 8U;
                vlSelfRef.__Vdly__tb_a2o_game__DOT__virtual_pressed = 1U;
                vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__virtual_key_down = 1U;
                vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__virtual_key_source = 2U;
            } else if ((((IData)(vlSelfRef.tb_a2o_game__DOT__active) 
                         & ((~ ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                                >> 5U)) & ((IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__joystick_buttons_d) 
                                           >> 1U))) 
                        & (2U == (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__virtual_key_source)))) {
                if (vlSelfRef.tb_a2o_game__DOT__dut__DOT__virtual_key_down) {
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__virtual_event 
                        = (1U & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__virtual_event)));
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__virtual_pressed = 0U;
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__virtual_key_down = 0U;
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__virtual_key_source = 0U;
                }
            } else if ((((IData)(vlSelfRef.tb_a2o_game__DOT__active) 
                         & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__profile_valid))) 
                        & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__game_page))) {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__game_page = 0U;
                vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_row = 0U;
                vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_col = 0x0eU;
            } else if (vlSelfRef.tb_a2o_game__DOT__game_active) {
                if ((((IData)(vlSelfRef.tb_a2o_game__DOT__game_confirm_pressed) 
                      & (IData)(vlSelfRef.tb_a2o_game__DOT__on_cmd)) 
                     & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__virtual_key_down)))) {
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__game_page = 0U;
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_row = 0U;
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_col = 0x0eU;
                }
            } else if ((((((IData)(vlSelfRef.tb_a2o_game__DOT__active) 
                           & (IData)(vlSelfRef.tb_a2o_game__DOT__commands_page)) 
                          & (0U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_row))) 
                         & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_snap_due)) 
                        & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_left))) {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_col = 0U;
            } else if ((((((IData)(vlSelfRef.tb_a2o_game__DOT__active) 
                           & (IData)(vlSelfRef.tb_a2o_game__DOT__commands_page)) 
                          & (0U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_row))) 
                         & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_snap_due)) 
                        & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_right))) {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_col = 3U;
            } else if (((((IData)(vlSelfRef.tb_a2o_game__DOT__active) 
                          & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__commands_page))) 
                         & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_snap_due)) 
                        & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_left))) {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_col = 0U;
            } else if (((((IData)(vlSelfRef.tb_a2o_game__DOT__active) 
                          & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__commands_page))) 
                         & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_snap_due)) 
                        & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_right))) {
                __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__503__row 
                    = vlSelfRef.tb_a2o_game__DOT__selected_row;
                __Vtemp_1 = VL_MATCHMASKED_I(32, (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__503__row), Vtb_a2o_game__ConstPool__CONST_hb4617e49_0);
                __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__503__Vfuncout 
                    = Vtb_a2o_game__ConstPool__TABLE_hc4d32ac8_0
                    [__Vtemp_1];
                vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_col 
                    = __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__503__Vfuncout;
            } else if (((((IData)(vlSelfRef.tb_a2o_game__DOT__active) 
                          & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__commands_page))) 
                         & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_snap_due)) 
                        & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_up))) {
                __Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_up_col__504__col 
                    = vlSelfRef.tb_a2o_game__DOT__selected_col;
                __Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_up_col__504__row 
                    = vlSelfRef.tb_a2o_game__DOT__selected_row;
                __Vtemp_2 = VL_MATCHMASKED_I(32, (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_up_col__504__col), Vtb_a2o_game__ConstPool__CONST_h16553e74_0);
                __Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_up_col__504__Vfuncout 
                    = (((2U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_up_col__504__row)) 
                        & (0x0dU == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_up_col__504__col)))
                        ? 0x0eU : ((4U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_up_col__504__row))
                                    ? Vtb_a2o_game__ConstPool__TABLE_hc879ab93_0
                                   [__Vtemp_2] : (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_up_col__504__col)));
                vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_col 
                    = __Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_up_col__504__Vfuncout;
                vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_row = 0U;
            } else if (((((IData)(vlSelfRef.tb_a2o_game__DOT__active) 
                          & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__commands_page))) 
                         & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_snap_due)) 
                        & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_down))) {
                __Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_down_col__505__col 
                    = vlSelfRef.tb_a2o_game__DOT__selected_col;
                __Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_down_col__505__row 
                    = vlSelfRef.tb_a2o_game__DOT__selected_row;
                __Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_down_col__505__Vfuncout 
                    = ((4U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_down_col__505__row))
                        ? (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_down_col__505__col)
                        : ((((0U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_down_col__505__row)) 
                             & (0x0eU == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_down_col__505__col))) 
                            | ((2U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_down_col__505__row)) 
                               & (0x0dU == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_down_col__505__col))))
                            ? 8U : ((2U >= (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_down_col__505__col))
                                     ? (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_down_col__505__col)
                                     : ((7U >= (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_down_col__505__col))
                                         ? 2U : ((0x0bU 
                                                  >= (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_down_col__505__col))
                                                  ? 8U
                                                  : 7U)))));
                vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_col 
                    = __Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_down_col__505__Vfuncout;
                vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_row = 4U;
            } else if ((((((IData)(vlSelfRef.tb_a2o_game__DOT__active) 
                           & (IData)(vlSelfRef.tb_a2o_game__DOT__commands_page)) 
                          & (0U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_row))) 
                         & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_left)) 
                        & (0U != (IData)(vlSelfRef.tb_a2o_game__DOT__selected_col)))) {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_col 
                    = (0x0000000fU & ((IData)(vlSelfRef.tb_a2o_game__DOT__selected_col) 
                                      - (IData)(1U)));
            } else if ((((((IData)(vlSelfRef.tb_a2o_game__DOT__active) 
                           & (IData)(vlSelfRef.tb_a2o_game__DOT__commands_page)) 
                          & (0U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_row))) 
                         & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_right)) 
                        & (3U != (IData)(vlSelfRef.tb_a2o_game__DOT__selected_col)))) {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_col 
                    = (0x0000000fU & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_game__DOT__selected_col)));
            } else if ((((((IData)(vlSelfRef.tb_a2o_game__DOT__active) 
                           & (IData)(vlSelfRef.tb_a2o_game__DOT__commands_page)) 
                          & (IData)(vlSelfRef.tb_a2o_game__DOT__profile_valid)) 
                         & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_down)) 
                        & (0U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_row)))) {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_row = 1U;
                vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_col = 0U;
            } else if ((((((IData)(vlSelfRef.tb_a2o_game__DOT__active) 
                           & (IData)(vlSelfRef.tb_a2o_game__DOT__commands_page)) 
                          & (IData)(vlSelfRef.tb_a2o_game__DOT__profile_valid)) 
                         & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_up)) 
                        & (1U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_row)))) {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_row = 0U;
                vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_col = 0U;
            } else if (((((IData)(vlSelfRef.tb_a2o_game__DOT__active) 
                          & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__commands_page))) 
                         & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_left)) 
                        & (0U != (IData)(vlSelfRef.tb_a2o_game__DOT__selected_col)))) {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_col 
                    = (0x0000000fU & ((IData)(vlSelfRef.tb_a2o_game__DOT__selected_col) 
                                      - (IData)(1U)));
            } else if ((((((IData)(vlSelfRef.tb_a2o_game__DOT__active) 
                           & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__commands_page))) 
                          & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_right)) 
                         & (1U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_row))) 
                        & (0x0dU == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_col)))) {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_row = 2U;
                vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_col = 0x0dU;
            } else if ((((((IData)(vlSelfRef.tb_a2o_game__DOT__active) 
                           & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__commands_page))) 
                          & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_right)) 
                         & (3U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_row))) 
                        & (0x0cU == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_col)))) {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_row = 4U;
                vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_col = 8U;
            } else if ((((((IData)(vlSelfRef.tb_a2o_game__DOT__active) 
                           & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__commands_page))) 
                          & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_right)) 
                         & (2U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_row))) 
                        & (0x0cU == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_col)))) {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_row = 1U;
                vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_col = 0x0dU;
            } else {
                __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__506__row 
                    = vlSelfRef.tb_a2o_game__DOT__selected_row;
                __Vtemp_3 = VL_MATCHMASKED_I(32, (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__506__row), Vtb_a2o_game__ConstPool__CONST_hb4617e49_0);
                vlSelfRef.tb_a2o_game__DOT__dut__DOT____VlemCall_0__row_last_col 
                    = Vtb_a2o_game__ConstPool__TABLE_hc4d32ac8_0
                    [__Vtemp_3];
                if (((((IData)(vlSelfRef.tb_a2o_game__DOT__active) 
                       & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__commands_page))) 
                      & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_right)) 
                     & ((IData)(vlSelfRef.tb_a2o_game__DOT__selected_col) 
                        < (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT____VlemCall_0__row_last_col)))) {
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_col 
                        = (0x0000000fU & ((IData)(1U) 
                                          + (IData)(vlSelfRef.tb_a2o_game__DOT__selected_col)));
                } else if ((((((IData)(vlSelfRef.tb_a2o_game__DOT__active) 
                               & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__commands_page))) 
                              & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_up)) 
                             & (2U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_row))) 
                            & (0x0dU == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_col)))) {
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_row = 0U;
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_col = 0x0eU;
                } else if ((((((IData)(vlSelfRef.tb_a2o_game__DOT__active) 
                               & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__commands_page))) 
                              & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_up)) 
                             & (4U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_row))) 
                            & (8U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_col)))) {
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_row = 2U;
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_col = 0x0dU;
                } else if ((((((IData)(vlSelfRef.tb_a2o_game__DOT__active) 
                               & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__commands_page))) 
                              & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_up)) 
                             & (4U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_row))) 
                            & (2U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_col)))) {
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_row = 3U;
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_col = 6U;
                } else if ((((((IData)(vlSelfRef.tb_a2o_game__DOT__active) 
                               & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__commands_page))) 
                              & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_up)) 
                             & (4U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_row))) 
                            & (1U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_col)))) {
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_row = 3U;
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_col = 2U;
                } else if ((((((IData)(vlSelfRef.tb_a2o_game__DOT__active) 
                               & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__commands_page))) 
                              & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_up)) 
                             & (4U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_row))) 
                            & (3U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_col)))) {
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_row = 3U;
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_col = 8U;
                } else if ((((((IData)(vlSelfRef.tb_a2o_game__DOT__active) 
                               & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__commands_page))) 
                              & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_up)) 
                             & (4U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_row))) 
                            & (4U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_col)))) {
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_row = 3U;
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_col = 9U;
                } else if ((((((IData)(vlSelfRef.tb_a2o_game__DOT__active) 
                               & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__commands_page))) 
                              & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_up)) 
                             & (4U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_row))) 
                            & (5U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_col)))) {
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_row = 3U;
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_col = 0x0aU;
                } else if ((((((IData)(vlSelfRef.tb_a2o_game__DOT__active) 
                               & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__commands_page))) 
                              & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_up)) 
                             & (4U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_row))) 
                            & (6U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_col)))) {
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_row = 3U;
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_col = 0x0bU;
                } else if ((((((IData)(vlSelfRef.tb_a2o_game__DOT__active) 
                               & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__commands_page))) 
                              & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_up)) 
                             & (4U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_row))) 
                            & (7U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_col)))) {
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_row = 3U;
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_col = 0x0cU;
                } else if (((((IData)(vlSelfRef.tb_a2o_game__DOT__active) 
                              & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__commands_page))) 
                             & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_up)) 
                            & (0U != (IData)(vlSelfRef.tb_a2o_game__DOT__selected_row)))) {
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_row 
                        = (7U & ((IData)(vlSelfRef.tb_a2o_game__DOT__selected_row) 
                                 - (IData)(1U)));
                    __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__507__row 
                        = (7U & ((IData)(vlSelfRef.tb_a2o_game__DOT__selected_row) 
                                 - (IData)(1U)));
                    __Vtemp_4 = VL_MATCHMASKED_I(32, (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__507__row), Vtb_a2o_game__ConstPool__CONST_hb4617e49_0);
                    vlSelfRef.tb_a2o_game__DOT__dut__DOT____VlemCall_1__row_last_col 
                        = Vtb_a2o_game__ConstPool__TABLE_hc4d32ac8_0
                        [__Vtemp_4];
                    if (((IData)(vlSelfRef.tb_a2o_game__DOT__selected_col) 
                         > (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT____VlemCall_1__row_last_col))) {
                        __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__508__row 
                            = (7U & ((IData)(vlSelfRef.tb_a2o_game__DOT__selected_row) 
                                     - (IData)(1U)));
                        __Vtemp_5 = VL_MATCHMASKED_I(32, (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__508__row), Vtb_a2o_game__ConstPool__CONST_hb4617e49_0);
                        __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__508__Vfuncout 
                            = Vtb_a2o_game__ConstPool__TABLE_hc4d32ac8_0
                            [__Vtemp_5];
                        vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_col 
                            = __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__508__Vfuncout;
                    }
                } else if ((((((IData)(vlSelfRef.tb_a2o_game__DOT__active) 
                               & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__commands_page))) 
                              & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_down)) 
                             & (1U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_row))) 
                            & (0x0dU == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_col)))) {
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_row = 3U;
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_col = 0x0cU;
                } else if ((((((IData)(vlSelfRef.tb_a2o_game__DOT__active) 
                               & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__commands_page))) 
                              & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_down)) 
                             & (3U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_row))) 
                            & (0x0cU == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_col)))) {
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_row = 4U;
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_col = 7U;
                } else if (((((((IData)(vlSelfRef.tb_a2o_game__DOT__active) 
                                & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__commands_page))) 
                               & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_down)) 
                              & (3U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_row))) 
                             & (3U <= (IData)(vlSelfRef.tb_a2o_game__DOT__selected_col))) 
                            & (7U >= (IData)(vlSelfRef.tb_a2o_game__DOT__selected_col)))) {
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_row = 4U;
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_col = 2U;
                } else if ((((((IData)(vlSelfRef.tb_a2o_game__DOT__active) 
                               & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__commands_page))) 
                              & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_down)) 
                             & (0U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_row))) 
                            & (0x0eU == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_col)))) {
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_row = 2U;
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_col = 0x0dU;
                } else if ((((((IData)(vlSelfRef.tb_a2o_game__DOT__active) 
                               & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__commands_page))) 
                              & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_down)) 
                             & (2U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_row))) 
                            & (0x0dU == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_col)))) {
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_row = 4U;
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_col = 8U;
                } else if (((((IData)(vlSelfRef.tb_a2o_game__DOT__active) 
                              & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__commands_page))) 
                             & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_down)) 
                            & (4U != (IData)(vlSelfRef.tb_a2o_game__DOT__selected_row)))) {
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_row 
                        = (7U & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_game__DOT__selected_row)));
                    __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__509__row 
                        = (7U & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_game__DOT__selected_row)));
                    __Vtemp_6 = VL_MATCHMASKED_I(32, (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__509__row), Vtb_a2o_game__ConstPool__CONST_hb4617e49_0);
                    vlSelfRef.tb_a2o_game__DOT__dut__DOT____VlemCall_2__row_last_col 
                        = Vtb_a2o_game__ConstPool__TABLE_hc4d32ac8_0
                        [__Vtemp_6];
                    if (((IData)(vlSelfRef.tb_a2o_game__DOT__selected_col) 
                         > (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT____VlemCall_2__row_last_col))) {
                        __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__510__row 
                            = (7U & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_game__DOT__selected_row)));
                        __Vtemp_7 = VL_MATCHMASKED_I(32, (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__510__row), Vtb_a2o_game__ConstPool__CONST_hb4617e49_0);
                        __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__510__Vfuncout 
                            = Vtb_a2o_game__ConstPool__TABLE_hc4d32ac8_0
                            [__Vtemp_7];
                        vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_col 
                            = __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__510__Vfuncout;
                    }
                } else if ((((IData)(vlSelfRef.tb_a2o_game__DOT__active) 
                             & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__joystick_fire_pressed)) 
                            & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__virtual_key_down)))) {
                    if (vlSelfRef.tb_a2o_game__DOT__commands_page) {
                        if (((1U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_row)) 
                             & (0U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_col)))) {
                            if (vlSelfRef.tb_a2o_game__DOT__profile_valid) {
                                vlSelfRef.__Vdly__tb_a2o_game__DOT__commands_page = 0U;
                                vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__game_page = 1U;
                            }
                        } else if ((0U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_col))) {
                            if (vlSelfRef.tb_a2o_game__DOT__profile_valid) {
                                vlSelfRef.__Vdly__tb_a2o_game__DOT__commands_page = 0U;
                                vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__game_page = 1U;
                            } else {
                                vlSelfRef.__Vdly__tb_a2o_game__DOT__commands_page = 0U;
                                vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_row = 0U;
                                vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_col = 0x0eU;
                            }
                        } else {
                            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__command 
                                = (7U & (IData)(vlSelfRef.tb_a2o_game__DOT__selected_col));
                            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__reset_counter = 0x0400U;
                            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__hold_counter = 0x00010000U;
                            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__control_latched 
                                = (1U != (IData)(vlSelfRef.tb_a2o_game__DOT__selected_col));
                            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__open_apple 
                                = (2U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_col));
                            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__closed_apple 
                                = (3U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_col));
                        }
                    } else {
                        __Vtask_tb_a2o_game__DOT__dut__DOT__activate_selected_key__512__code = 0U;
                        if (((0U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_row)) 
                             & (0x0eU == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_col)))) {
                            vlSelfRef.__Vdly__tb_a2o_game__DOT__commands_page = 1U;
                            vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_col = 0U;
                        } else if (((2U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_row)) 
                                    & (0x0dU == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_col)))) {
                            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__overlay_top 
                                = (1U & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__overlay_top)));
                        } else if (((2U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_row)) 
                                    & (0U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_col)))) {
                            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__control_latched 
                                = (1U & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__control_latched)));
                        } else if (((3U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_row)) 
                                    & ((0U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_col)) 
                                       | (0x0cU == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_col))))) {
                            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__shift_latched 
                                = (1U & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__shift_latched)));
                        } else if (((4U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_row)) 
                                    & (0U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_col)))) {
                            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__caps_latched 
                                = (1U & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__caps_latched)));
                        } else if (((4U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_row)) 
                                    & (1U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_col)))) {
                            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__open_apple 
                                = (1U & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__open_apple)));
                        } else if (((4U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_row)) 
                                    & (3U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_col)))) {
                            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__closed_apple 
                                = (1U & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__closed_apple)));
                        } else if ((1U & (~ ((4U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_row)) 
                                             & (8U 
                                                == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_col)))))) {
                            __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__col 
                                = vlSelfRef.tb_a2o_game__DOT__selected_col;
                            __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__row 
                                = vlSelfRef.tb_a2o_game__DOT__selected_row;
                            __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__Vfuncout = 0U;
                            if ((0U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__row))) {
                                __Vtemp_8 = VL_MATCHMASKED_I(32, (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__col), Vtb_a2o_game__ConstPool__CONST_h868761d5_0);
                                __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__Vfuncout 
                                    = Vtb_a2o_game__ConstPool__TABLE_h2900d083_0
                                    [__Vtemp_8];
                            } else if ((1U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__row))) {
                                if (((((((((0U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__col)) 
                                           | (1U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__col))) 
                                          | (2U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__col))) 
                                         | (3U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__col))) 
                                        | (4U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__col))) 
                                       | (5U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__col))) 
                                      | (6U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__col))) 
                                     | (7U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__col)))) {
                                    __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__Vfuncout 
                                        = ((0U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__col))
                                            ? 9U : 
                                           ((1U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__col))
                                             ? 0x51U
                                             : ((2U 
                                                 == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__col))
                                                 ? 0x57U
                                                 : 
                                                ((3U 
                                                  == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__col))
                                                  ? 0x45U
                                                  : 
                                                 ((4U 
                                                   == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__col))
                                                   ? 0x52U
                                                   : 
                                                  ((5U 
                                                    == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__col))
                                                    ? 0x54U
                                                    : 
                                                   ((6U 
                                                     == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__col))
                                                     ? 0x59U
                                                     : 0x55U)))))));
                                } else if ((8U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__col))) {
                                    __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__Vfuncout = 0x49U;
                                } else if ((9U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__col))) {
                                    __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__Vfuncout = 0x4fU;
                                } else if ((0x0aU == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__col))) {
                                    __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__Vfuncout = 0x50U;
                                } else if ((0x0bU == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__col))) {
                                    __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__Vfuncout = 0x5bU;
                                } else if ((0x0cU == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__col))) {
                                    __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__Vfuncout = 0x5dU;
                                } else if ((0x0dU == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__col))) {
                                    __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__Vfuncout = 0x0dU;
                                }
                            } else if ((2U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__row))) {
                                __Vtemp_9 = VL_MATCHMASKED_I(32, (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__col), Vtb_a2o_game__ConstPool__CONST_ha43f0273_0);
                                __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__Vfuncout 
                                    = Vtb_a2o_game__ConstPool__TABLE_h94812359_0
                                    [__Vtemp_9];
                            } else if ((3U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__row))) {
                                __Vtemp_10 = VL_MATCHMASKED_I(32, (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__col), Vtb_a2o_game__ConstPool__CONST_h28073b5a_0);
                                __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__Vfuncout 
                                    = Vtb_a2o_game__ConstPool__TABLE_hec430cdd_0
                                    [__Vtemp_10];
                            } else if ((4U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__row))) {
                                __Vtemp_11 = VL_MATCHMASKED_I(32, (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__col), Vtb_a2o_game__ConstPool__CONST_h937b6e48_0);
                                __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__Vfuncout 
                                    = Vtb_a2o_game__ConstPool__TABLE_hc34f9b85_0
                                    [__Vtemp_11];
                            }
                            __Vtask_tb_a2o_game__DOT__dut__DOT__activate_selected_key__512__code 
                                = __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__513__Vfuncout;
                            __Vfunc_tb_a2o_game__DOT__dut__DOT__is_letter__514__code 
                                = __Vtask_tb_a2o_game__DOT__dut__DOT__activate_selected_key__512__code;
                            __Vfunc_tb_a2o_game__DOT__dut__DOT__is_letter__514__Vfuncout 
                                = ((0x41U <= (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__is_letter__514__code)) 
                                   & (0x5aU >= (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__is_letter__514__code)));
                            __Vtask_tb_a2o_game__DOT__dut__DOT__activate_selected_key__512____VlefCall_0__is_letter 
                                = __Vfunc_tb_a2o_game__DOT__dut__DOT__is_letter__514__Vfuncout;
                            if (__Vtask_tb_a2o_game__DOT__dut__DOT__activate_selected_key__512____VlefCall_0__is_letter) {
                                if ((1U & (~ ((IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__shift_active) 
                                              ^ (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__caps_latched))))) {
                                    __Vtask_tb_a2o_game__DOT__dut__DOT__activate_selected_key__512__code 
                                        = (0x000000ffU 
                                           & ((IData)(0x20U) 
                                              + (IData)(__Vtask_tb_a2o_game__DOT__dut__DOT__activate_selected_key__512__code)));
                                }
                            } else if (vlSelfRef.tb_a2o_game__DOT__dut__DOT__shift_active) {
                                __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__col 
                                    = vlSelfRef.tb_a2o_game__DOT__selected_col;
                                __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__row 
                                    = vlSelfRef.tb_a2o_game__DOT__selected_row;
                                __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__col 
                                    = __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__col;
                                __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__row 
                                    = __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__row;
                                __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__Vfuncout = 0U;
                                if ((0U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__row))) {
                                    __Vtemp_12 = VL_MATCHMASKED_I(32, (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__col), Vtb_a2o_game__ConstPool__CONST_h868761d5_0);
                                    __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__Vfuncout 
                                        = Vtb_a2o_game__ConstPool__TABLE_h2900d083_0
                                        [__Vtemp_12];
                                } else if ((1U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__row))) {
                                    if (((((((((0U 
                                                == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__col)) 
                                               | (1U 
                                                  == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__col))) 
                                              | (2U 
                                                 == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__col))) 
                                             | (3U 
                                                == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__col))) 
                                            | (4U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__col))) 
                                           | (5U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__col))) 
                                          | (6U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__col))) 
                                         | (7U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__col)))) {
                                        __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__Vfuncout 
                                            = ((0U 
                                                == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__col))
                                                ? 9U
                                                : (
                                                   (1U 
                                                    == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__col))
                                                    ? 0x51U
                                                    : 
                                                   ((2U 
                                                     == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__col))
                                                     ? 0x57U
                                                     : 
                                                    ((3U 
                                                      == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__col))
                                                      ? 0x45U
                                                      : 
                                                     ((4U 
                                                       == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__col))
                                                       ? 0x52U
                                                       : 
                                                      ((5U 
                                                        == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__col))
                                                        ? 0x54U
                                                        : 
                                                       ((6U 
                                                         == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__col))
                                                         ? 0x59U
                                                         : 0x55U)))))));
                                    } else if ((8U 
                                                == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__col))) {
                                        __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__Vfuncout = 0x49U;
                                    } else if ((9U 
                                                == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__col))) {
                                        __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__Vfuncout = 0x4fU;
                                    } else if ((0x0aU 
                                                == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__col))) {
                                        __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__Vfuncout = 0x50U;
                                    } else if ((0x0bU 
                                                == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__col))) {
                                        __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__Vfuncout = 0x5bU;
                                    } else if ((0x0cU 
                                                == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__col))) {
                                        __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__Vfuncout = 0x5dU;
                                    } else if ((0x0dU 
                                                == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__col))) {
                                        __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__Vfuncout = 0x0dU;
                                    }
                                } else if ((2U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__row))) {
                                    __Vtemp_13 = VL_MATCHMASKED_I(32, (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__col), Vtb_a2o_game__ConstPool__CONST_ha43f0273_0);
                                    __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__Vfuncout 
                                        = Vtb_a2o_game__ConstPool__TABLE_h94812359_0
                                        [__Vtemp_13];
                                } else if ((3U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__row))) {
                                    __Vtemp_14 = VL_MATCHMASKED_I(32, (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__col), Vtb_a2o_game__ConstPool__CONST_h28073b5a_0);
                                    __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__Vfuncout 
                                        = Vtb_a2o_game__ConstPool__TABLE_hec430cdd_0
                                        [__Vtemp_14];
                                } else if ((4U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__row))) {
                                    __Vtemp_15 = VL_MATCHMASKED_I(32, (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__col), Vtb_a2o_game__ConstPool__CONST_h937b6e48_0);
                                    __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__Vfuncout 
                                        = Vtb_a2o_game__ConstPool__TABLE_hc34f9b85_0
                                        [__Vtemp_15];
                                }
                                __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__Vfuncout 
                                    = __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__516__Vfuncout;
                                if ((0U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__row))) {
                                    if (((((((((1U 
                                                == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__col)) 
                                               | (2U 
                                                  == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__col))) 
                                              | (3U 
                                                 == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__col))) 
                                             | (4U 
                                                == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__col))) 
                                            | (5U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__col))) 
                                           | (6U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__col))) 
                                          | (7U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__col))) 
                                         | (8U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__col)))) {
                                        __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__Vfuncout 
                                            = ((1U 
                                                == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__col))
                                                ? 0x21U
                                                : (
                                                   (2U 
                                                    == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__col))
                                                    ? 0x40U
                                                    : 
                                                   ((3U 
                                                     == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__col))
                                                     ? 0x23U
                                                     : 
                                                    ((4U 
                                                      == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__col))
                                                      ? 0x24U
                                                      : 
                                                     ((5U 
                                                       == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__col))
                                                       ? 0x25U
                                                       : 
                                                      ((6U 
                                                        == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__col))
                                                        ? 0x5eU
                                                        : 
                                                       ((7U 
                                                         == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__col))
                                                         ? 0x26U
                                                         : 0x2aU)))))));
                                    } else if ((9U 
                                                == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__col))) {
                                        __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__Vfuncout = 0x28U;
                                    } else if ((0x0aU 
                                                == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__col))) {
                                        __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__Vfuncout = 0x29U;
                                    } else if ((0x0bU 
                                                == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__col))) {
                                        __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__Vfuncout = 0x5fU;
                                    } else if ((0x0cU 
                                                == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__col))) {
                                        __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__Vfuncout = 0x2bU;
                                    }
                                } else if ((1U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__row))) {
                                    if ((0x0bU == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__col))) {
                                        __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__Vfuncout = 0x7bU;
                                    } else if ((0x0cU 
                                                == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__col))) {
                                        __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__Vfuncout = 0x7dU;
                                    }
                                } else if ((2U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__row))) {
                                    if ((0x0aU == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__col))) {
                                        __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__Vfuncout = 0x3aU;
                                    } else if ((0x0bU 
                                                == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__col))) {
                                        __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__Vfuncout = 0x22U;
                                    } else if ((0x0cU 
                                                == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__col))) {
                                        __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__Vfuncout = 0x7eU;
                                    }
                                } else if ((3U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__row))) {
                                    if ((1U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__col))) {
                                        __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__Vfuncout = 0x7cU;
                                    } else if ((9U 
                                                == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__col))) {
                                        __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__Vfuncout = 0x3cU;
                                    } else if ((0x0aU 
                                                == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__col))) {
                                        __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__Vfuncout = 0x3eU;
                                    } else if ((0x0bU 
                                                == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__col))) {
                                        __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__Vfuncout = 0x3fU;
                                    }
                                }
                                __Vtask_tb_a2o_game__DOT__dut__DOT__activate_selected_key__512__code 
                                    = __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__515__Vfuncout;
                            }
                            if (((IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__control_active) 
                                 & (0x40U <= (IData)(__Vtask_tb_a2o_game__DOT__dut__DOT__activate_selected_key__512__code)))) {
                                __Vtask_tb_a2o_game__DOT__dut__DOT__activate_selected_key__512__code 
                                    = (0x1fU & (IData)(__Vtask_tb_a2o_game__DOT__dut__DOT__activate_selected_key__512__code));
                            }
                            if ((0U != (IData)(__Vtask_tb_a2o_game__DOT__dut__DOT__activate_selected_key__512__code))) {
                                __Vtask_tb_a2o_game__DOT__dut__DOT__press_virtual_key__517__code 
                                    = (0x0000007fU 
                                       & (IData)(__Vtask_tb_a2o_game__DOT__dut__DOT__activate_selected_key__512__code));
                                vlSelfRef.__Vdly__tb_a2o_game__DOT__virtual_event 
                                    = (1U & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__virtual_event)));
                                vlSelfRef.__Vdly__tb_a2o_game__DOT__virtual_code 
                                    = __Vtask_tb_a2o_game__DOT__dut__DOT__press_virtual_key__517__code;
                                vlSelfRef.__Vdly__tb_a2o_game__DOT__virtual_pressed = 1U;
                                vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__virtual_key_down = 1U;
                                vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__virtual_key_source = 1U;
                            }
                        }
                    }
                } else if ((((IData)(vlSelfRef.tb_a2o_game__DOT__active) 
                             & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__joystick_fire_released)) 
                            & (1U == (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__virtual_key_source)))) {
                    if (vlSelfRef.tb_a2o_game__DOT__dut__DOT__virtual_key_down) {
                        vlSelfRef.__Vdly__tb_a2o_game__DOT__virtual_event 
                            = (1U & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__virtual_event)));
                        vlSelfRef.__Vdly__tb_a2o_game__DOT__virtual_pressed = 0U;
                        vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__virtual_key_down = 0U;
                        vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__virtual_key_source = 0U;
                    }
                } else if (vlSelfRef.tb_a2o_game__DOT__dut__DOT__raw_toggle) {
                    if ((! (IData)(vlSelfRef.tb_a2o_game__DOT__active))) {
                        vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__filtered_ps2_key 
                            = (0x00000400U & ((~ ((IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__filtered_ps2_key) 
                                                  >> 0x0aU)) 
                                              << 0x0000000aU));
                    }
                }
            }
        }
    }
}

void Vtb_a2o_game___024root___act_comb__TOP__1(Vtb_a2o_game___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_game___024root___act_comb__TOP__1\n"); );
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
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_pressed 
        = ((IData)(vlSelfRef.tb_a2o_game__DOT__active) 
           & ((~ ((IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__joystick_buttons_d) 
                  >> 1U)) & ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                             >> 5U)));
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
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__joystick_fire_pressed 
        = (1U & ((~ (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__joystick_buttons_d)) 
                 & ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                    >> 4U)));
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
    vlSelfRef.tb_a2o_game__DOT__game_nav_up = ((IData)(vlSelfRef.tb_a2o_game__DOT__game_active) 
                                               & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_up));
}

void Vtb_a2o_game___024root___act_sequent__TOP__6(Vtb_a2o_game___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_game___024root___act_sequent__TOP__6\n"); );
    Vtb_a2o_game__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__enabled_d 
        = ((1U & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__reset))) 
           && (IData)(vlSelfRef.tb_a2o_game__DOT__en_r));
    vlSelfRef.__Vdly__tb_a2o_game__DOT__a2o_press = 0U;
    vlSelfRef.__Vdly__tb_a2o_game__DOT__a2o_release = 0U;
    if (vlSelfRef.tb_a2o_game__DOT__reset) {
        vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__joystick_buttons_d 
            = (0x0000007fU & ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                              >> 4U));
        vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__raw_toggle = 0U;
        vlSelfRef.__Vdly__tb_a2o_game__DOT__gcell = 0U;
        vlSelfRef.__Vdly__tb_a2o_game__DOT__page_idx = 0U;
        vlSelfRef.__Vdly__tb_a2o_game__DOT__on_cmd = 0U;
        vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__pending = 0U;
        vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__seq = 0U;
        vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__saved_page = 0U;
        vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__have_profile = 0U;
        vlSelfRef.__Vdly__tb_a2o_game__DOT__a2o_key = 0U;
    } else {
        vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__joystick_buttons_d 
            = (0x0000007fU & ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                              >> 4U));
        if (vlSelfRef.tb_a2o_game__DOT__dut__DOT__new_event) {
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__raw_toggle = 0U;
        }
        if (vlSelfRef.tb_a2o_game__DOT__profile_valid) {
            if ((1U & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__have_profile)))) {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__have_profile = 1U;
                vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__saved_page = 0U;
            }
        } else {
            vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__have_profile = 0U;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__saved_page = 0U;
            if ((((IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__pending) 
                  | (1U == (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__seq))) 
                 | (3U == (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__seq)))) {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__a2o_release = 1U;
            }
            vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__pending = 0U;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__seq = 0U;
        }
        if ((((IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__saved_page) 
              >= (IData)(vlSelfRef.tb_a2o_game__DOT__page_count)) 
             & (0U != (IData)(vlSelfRef.tb_a2o_game__DOT__page_count)))) {
            vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__saved_page = 0U;
        }
        if (((~ (IData)(vlSelfRef.tb_a2o_game__DOT__cache_valid)) 
             & ((IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__pending) 
                | (0U != (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__seq))))) {
            if ((((IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__pending) 
                  | (1U == (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__seq))) 
                 | (3U == (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__seq)))) {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__a2o_release = 1U;
            }
            vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__pending = 0U;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__seq = 0U;
        }
        vlSelfRef.__Vdly__tb_a2o_game__DOT__page_idx 
            = vlSelfRef.tb_a2o_game__DOT__game__DOT__saved_page;
        vlSelfRef.__Vdly__tb_a2o_game__DOT__on_cmd 
            = (0x0aU == (IData)(vlSelfRef.tb_a2o_game__DOT__gcell));
        if (vlSelfRef.tb_a2o_game__DOT__game_active) {
            vlSelfRef.__Vdly__tb_a2o_game__DOT__gcell 
                = (0x0000000fU & ((((IData)(vlSelfRef.tb_a2o_game__DOT__cache_valid) 
                                    & (9U > (IData)(vlSelfRef.tb_a2o_game__DOT__gcell))) 
                                   & ((IData)(vlSelfRef.tb_a2o_game__DOT__gcell) 
                                      >= (IData)(vlSelfRef.tb_a2o_game__DOT__cmd_count_r)))
                                   ? ((IData)(vlSelfRef.tb_a2o_game__DOT__cmd_count_r) 
                                      - (IData)(1U))
                                   : (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__ncell)));
            if ((((((((IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__multipage) 
                      & (IData)(vlSelfRef.tb_a2o_game__DOT__cache_valid)) 
                     & (9U > (IData)(vlSelfRef.tb_a2o_game__DOT__gcell))) 
                    & ((IData)(vlSelfRef.tb_a2o_game__DOT__gcell) 
                       < (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__np))) 
                   & (IData)(vlSelfRef.tb_a2o_game__DOT__game_nav_left)) 
                  & (0U == (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__gcell_col))) 
                 & (0U != (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__saved_page)))) {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__saved_page 
                    = (7U & ((IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__saved_page) 
                             - (IData)(1U)));
            }
            if (((((((IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__can_page_fwd) 
                     & (IData)(vlSelfRef.tb_a2o_game__DOT__cache_valid)) 
                    & (9U > (IData)(vlSelfRef.tb_a2o_game__DOT__gcell))) 
                   & ((IData)(vlSelfRef.tb_a2o_game__DOT__gcell) 
                      < (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__np))) 
                  & (IData)(vlSelfRef.tb_a2o_game__DOT__game_nav_right)) 
                 & (2U == (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__gcell_col)))) {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__saved_page 
                    = (7U & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__saved_page)));
            }
            if ((((((IData)(vlSelfRef.tb_a2o_game__DOT__game_confirm_pressed) 
                    & (0U == (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__seq))) 
                   & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__pending))) 
                  & (IData)(vlSelfRef.tb_a2o_game__DOT__profile_valid)) 
                 & (IData)(vlSelfRef.tb_a2o_game__DOT__cache_valid))) {
                if ((0x0aU == (IData)(vlSelfRef.tb_a2o_game__DOT__gcell))) {
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__on_cmd = 1U;
                } else if ((((9U == (IData)(vlSelfRef.tb_a2o_game__DOT__gcell)) 
                             & (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__multipage)) 
                            & (0U != (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__saved_page)))) {
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__saved_page 
                        = (7U & ((IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__saved_page) 
                                 - (IData)(1U)));
                } else if (((0x0bU == (IData)(vlSelfRef.tb_a2o_game__DOT__gcell)) 
                            & (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__can_page_fwd))) {
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__saved_page 
                        = (7U & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__saved_page)));
                } else if (((9U > (IData)(vlSelfRef.tb_a2o_game__DOT__gcell)) 
                            & ((IData)(vlSelfRef.tb_a2o_game__DOT__gcell) 
                               < (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__np)))) {
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__a2o_key 
                        = (0x0000007fU & ((((0U == 
                                             (0x0000001fU 
                                              & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_1)))
                                             ? 0U : 
                                            (vlSelfRef.tb_a2o_game__DOT__cmd_key_b
                                             [(((IData)(6U) 
                                                + (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_1)) 
                                               >> 5U)] 
                                             << ((IData)(0x00000020U) 
                                                 - 
                                                 (0x0000001fU 
                                                  & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_1))))) 
                                           | (vlSelfRef.tb_a2o_game__DOT__cmd_key_b
                                              [((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_1) 
                                                >> 5U)] 
                                              >> (0x0000001fU 
                                                  & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_1)))) 
                                          & (- (IData)(
                                                       (0x47U 
                                                        >= (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_1))))));
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__a2o_press = 1U;
                    if ((0U != (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__cmd_key2_sel))) {
                        vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__k2_q 
                            = (0x0000007fU & (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__cmd_key2_sel));
                        vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__seq = 1U;
                    } else {
                        vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__pending = 1U;
                    }
                }
            }
            if (((IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__joystick_fire_released) 
                 & (IData)(vlSelfRef.tb_a2o_game__DOT__game_active))) {
                if (vlSelfRef.tb_a2o_game__DOT__game__DOT__pending) {
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__a2o_release = 1U;
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__pending = 0U;
                } else if ((1U == (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__seq))) {
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__a2o_release = 1U;
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__seq = 2U;
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__gap_cnt = 0x00045e98U;
                }
            }
            if ((2U == (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__seq))) {
                if ((0U == vlSelfRef.tb_a2o_game__DOT__game__DOT__gap_cnt)) {
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__a2o_key 
                        = vlSelfRef.tb_a2o_game__DOT__game__DOT__k2_q;
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__a2o_press = 1U;
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__rel_cnt = 0x00022f4cU;
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__seq = 3U;
                } else {
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__gap_cnt 
                        = (0x000fffffU & (vlSelfRef.tb_a2o_game__DOT__game__DOT__gap_cnt 
                                          - (IData)(1U)));
                }
            } else if ((3U == (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__seq))) {
                if ((0U == vlSelfRef.tb_a2o_game__DOT__game__DOT__rel_cnt)) {
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__a2o_release = 1U;
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__seq = 0U;
                } else {
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__rel_cnt 
                        = (0x000fffffU & (vlSelfRef.tb_a2o_game__DOT__game__DOT__rel_cnt 
                                          - (IData)(1U)));
                }
            }
        } else {
            if ((((IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__pending) 
                  | (1U == (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__seq))) 
                 | (3U == (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__seq)))) {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__a2o_release = 1U;
            }
            vlSelfRef.__Vdly__tb_a2o_game__DOT__gcell = 0x0aU;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__on_cmd = 1U;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__pending = 0U;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__seq = 0U;
        }
    }
}

void Vtb_a2o_game___024root___act_comb__TOP__2(Vtb_a2o_game___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_game___024root___act_comb__TOP__2\n"); );
    Vtb_a2o_game__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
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
    vlSelfRef.tb_a2o_game__DOT__game_confirm_pressed 
        = ((IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__joystick_fire_pressed) 
           & (IData)(vlSelfRef.tb_a2o_game__DOT__game_active));
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__joystick_fire_released 
        = (1U & ((~ ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                     >> 4U)) & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__joystick_buttons_d)));
    vlSelfRef.tb_a2o_game__DOT__game_nav_left = ((IData)(vlSelfRef.tb_a2o_game__DOT__game_active) 
                                                 & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_left));
    vlSelfRef.tb_a2o_game__DOT__game__DOT__can_page_fwd 
        = ((1U < (IData)(vlSelfRef.tb_a2o_game__DOT__page_count)) 
           & ((0x0000000fU & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__saved_page))) 
              < (IData)(vlSelfRef.tb_a2o_game__DOT__page_count)));
    vlSelfRef.tb_a2o_game__DOT__game_nav_right = ((IData)(vlSelfRef.tb_a2o_game__DOT__game_active) 
                                                  & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_right));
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

void Vtb_a2o_game___024root___eval_act(Vtb_a2o_game___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_game___024root___eval_act\n"); );
    Vtb_a2o_game__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1ULL & vlSelfRef.__VactTriggered[2U])) {
        {
            // Inlined CFunc: _act_sequent__TOP__0
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__ms_divider 
                = vlSelfRef.tb_a2o_game__DOT__dut__DOT__ms_divider;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__gcell 
                = vlSelfRef.tb_a2o_game__DOT__gcell;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__pending 
                = vlSelfRef.tb_a2o_game__DOT__game__DOT__pending;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__seq 
                = vlSelfRef.tb_a2o_game__DOT__game__DOT__seq;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__saved_page 
                = vlSelfRef.tb_a2o_game__DOT__game__DOT__saved_page;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__have_profile 
                = vlSelfRef.tb_a2o_game__DOT__game__DOT__have_profile;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__k2_q 
                = vlSelfRef.tb_a2o_game__DOT__game__DOT__k2_q;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__gap_cnt 
                = vlSelfRef.tb_a2o_game__DOT__game__DOT__gap_cnt;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__rel_cnt 
                = vlSelfRef.tb_a2o_game__DOT__game__DOT__rel_cnt;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__filtered_ps2_key 
                = vlSelfRef.tb_a2o_game__DOT__dut__DOT__filtered_ps2_key;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__active 
                = vlSelfRef.tb_a2o_game__DOT__active;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__commands_page 
                = vlSelfRef.tb_a2o_game__DOT__commands_page;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__game_page 
                = vlSelfRef.tb_a2o_game__DOT__dut__DOT__game_page;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__saved_game 
                = vlSelfRef.tb_a2o_game__DOT__dut__DOT__saved_game;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_row 
                = vlSelfRef.tb_a2o_game__DOT__selected_row;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_col 
                = vlSelfRef.tb_a2o_game__DOT__selected_col;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__saved_row 
                = vlSelfRef.tb_a2o_game__DOT__dut__DOT__saved_row;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__saved_col 
                = vlSelfRef.tb_a2o_game__DOT__dut__DOT__saved_col;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__shift_latched 
                = vlSelfRef.tb_a2o_game__DOT__dut__DOT__shift_latched;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__control_latched 
                = vlSelfRef.tb_a2o_game__DOT__dut__DOT__control_latched;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__caps_latched 
                = vlSelfRef.tb_a2o_game__DOT__dut__DOT__caps_latched;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__open_apple 
                = vlSelfRef.tb_a2o_game__DOT__dut__DOT__open_apple;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__closed_apple 
                = vlSelfRef.tb_a2o_game__DOT__dut__DOT__closed_apple;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__overlay_top 
                = vlSelfRef.tb_a2o_game__DOT__dut__DOT__overlay_top;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__virtual_event 
                = vlSelfRef.tb_a2o_game__DOT__virtual_event;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__virtual_key_down 
                = vlSelfRef.tb_a2o_game__DOT__dut__DOT__virtual_key_down;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__virtual_key_source 
                = vlSelfRef.tb_a2o_game__DOT__dut__DOT__virtual_key_source;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__reset_counter 
                = vlSelfRef.tb_a2o_game__DOT__dut__DOT__reset_counter;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__hold_counter 
                = vlSelfRef.tb_a2o_game__DOT__dut__DOT__hold_counter;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__command 
                = vlSelfRef.tb_a2o_game__DOT__dut__DOT__command;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__repeat_active 
                = vlSelfRef.tb_a2o_game__DOT__dut__DOT__repeat_active;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__back_repeat_active 
                = vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_repeat_active;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__en_r 
                = vlSelfRef.tb_a2o_game__DOT__en_r;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__physical_left_shift 
                = vlSelfRef.tb_a2o_game__DOT__dut__DOT__physical_left_shift;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__physical_control 
                = vlSelfRef.tb_a2o_game__DOT__dut__DOT__physical_control;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__physical_right_shift 
                = vlSelfRef.tb_a2o_game__DOT__dut__DOT__physical_right_shift;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__page_idx 
                = vlSelfRef.tb_a2o_game__DOT__page_idx;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__virtual_pressed 
                = vlSelfRef.tb_a2o_game__DOT__virtual_pressed;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__virtual_code 
                = vlSelfRef.tb_a2o_game__DOT__virtual_code;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__direction 
                = vlSelfRef.tb_a2o_game__DOT__dut__DOT__direction;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__first_step_done 
                = vlSelfRef.tb_a2o_game__DOT__dut__DOT__first_step_done;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__hold_elapsed_ms 
                = vlSelfRef.tb_a2o_game__DOT__dut__DOT__hold_elapsed_ms;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__step_elapsed_ms 
                = vlSelfRef.tb_a2o_game__DOT__dut__DOT__step_elapsed_ms;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__repeat_stage 
                = vlSelfRef.tb_a2o_game__DOT__dut__DOT__repeat_stage;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__snapped 
                = vlSelfRef.tb_a2o_game__DOT__dut__DOT__snapped;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__back_hold_elapsed_ms 
                = vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_hold_elapsed_ms;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__back_step_elapsed_ms 
                = vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_step_elapsed_ms;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__back_repeat_stage 
                = vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_repeat_stage;
        }
    }
    if ((1ULL & vlSelfRef.__VactTriggered[1U])) {
        {
            // Inlined CFunc: _act_sequent__TOP__1
            vlSelfRef.tb_a2o_game__DOT__ev_count = 
                ((IData)(1U) + vlSelfRef.tb_a2o_game__DOT__ev_count);
        }
    }
    if (((6ULL & vlSelfRef.__VactTriggered[1U]) | (1ULL 
                                                   & vlSelfRef.__VactTriggered[0U]))) {
        {
            // Inlined CFunc: _act_comb__TOP__0
            vlSelfRef.__VdfgRegularize_h6e95ff9d_0_3 
                = ((0x37edU == (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__ms_divider)) 
                   & ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                      >> 5U));
            vlSelfRef.tb_a2o_game__DOT__dut__DOT__directions 
                = ((0U != (0x0000000fU & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick)))
                    ? (0x0000000fU & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick))
                    : 0U);
        }
    }
    if ((1ULL & vlSelfRef.__VactTriggered[0U])) {
        {
            // Inlined CFunc: _act_sequent__TOP__2
            if (vlSelfRef.tb_a2o_game__DOT__reset) {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__ms_divider = 0U;
                vlSelfRef.__Vdly__tb_a2o_game__DOT__en_r = 0U;
                vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__physical_left_shift = 0U;
                vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__physical_control = 0U;
                vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__physical_right_shift = 0U;
            } else {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__ms_divider 
                    = ((0x37edU == (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__ms_divider))
                        ? 0U : (0x00003fffU & ((IData)(1U) 
                                               + (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__ms_divider))));
                if (vlSelfRef.tb_a2o_game__DOT__en_set) {
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__en_r = 1U;
                } else if (vlSelfRef.tb_a2o_game__DOT__enabled_toggle) {
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__en_r 
                        = (1U & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__en_r)));
                }
            }
        }
    }
    if ((1ULL & vlSelfRef.__VactTriggered[2U])) {
        {
            // Inlined CFunc: _act_sequent__TOP__3
            vlSelfRef.__Vdly__tb_a2o_game__DOT__enabled_toggle 
                = vlSelfRef.tb_a2o_game__DOT__enabled_toggle;
        }
    }
    if ((1ULL & vlSelfRef.__VactTriggered[0U])) {
        Vtb_a2o_game___024root___act_sequent__TOP__4(vlSelf);
    }
    if (((6ULL & vlSelfRef.__VactTriggered[1U]) | (1ULL 
                                                   & vlSelfRef.__VactTriggered[0U]))) {
        Vtb_a2o_game___024root___act_comb__TOP__1(vlSelf);
    }
    if ((1ULL & vlSelfRef.__VactTriggered[2U])) {
        {
            // Inlined CFunc: _act_sequent__TOP__5
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__joystick_buttons_d 
                = vlSelfRef.tb_a2o_game__DOT__dut__DOT__joystick_buttons_d;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__raw_toggle 
                = vlSelfRef.tb_a2o_game__DOT__dut__DOT__raw_toggle;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__enabled_d 
                = vlSelfRef.tb_a2o_game__DOT__dut__DOT__enabled_d;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__a2o_press 
                = vlSelfRef.tb_a2o_game__DOT__a2o_press;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__a2o_key 
                = vlSelfRef.tb_a2o_game__DOT__a2o_key;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__a2o_release 
                = vlSelfRef.tb_a2o_game__DOT__a2o_release;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__on_cmd 
                = vlSelfRef.tb_a2o_game__DOT__on_cmd;
        }
    }
    if ((1ULL & vlSelfRef.__VactTriggered[0U])) {
        Vtb_a2o_game___024root___act_sequent__TOP__6(vlSelf);
    }
    if (((6ULL & vlSelfRef.__VactTriggered[1U]) | (1ULL 
                                                   & vlSelfRef.__VactTriggered[0U]))) {
        Vtb_a2o_game___024root___act_comb__TOP__2(vlSelf);
    }
    if ((1ULL & vlSelfRef.__VactTriggered[2U])) {
        {
            // Inlined CFunc: _act_sequent__TOP__7
            vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__multipage 
                = vlSelfRef.tb_a2o_game__DOT__game__DOT__multipage;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__np 
                = vlSelfRef.tb_a2o_game__DOT__game__DOT__np;
        }
    }
    if ((1ULL & vlSelfRef.__VactTriggered[0U])) {
        {
            // Inlined CFunc: _act_sequent__TOP__8
            vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__multipage 
                = ((1U & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__reset))) 
                   && (1U < (IData)(vlSelfRef.tb_a2o_game__DOT__page_count)));
            if (vlSelfRef.tb_a2o_game__DOT__reset) {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__np = 0U;
            } else if (vlSelfRef.tb_a2o_game__DOT__cache_valid) {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__np 
                    = vlSelfRef.tb_a2o_game__DOT__cmd_count_r;
            }
        }
    }
}

void Vtb_a2o_game___024root___nba_sequent__TOP__0(Vtb_a2o_game___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_game___024root___nba_sequent__TOP__0\n"); );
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
    vlSelfRef.tb_a2o_game__DOT__en_r = vlSelfRef.__Vdly__tb_a2o_game__DOT__en_r;
    vlSelfRef.tb_a2o_game__DOT__a2o_press = vlSelfRef.__Vdly__tb_a2o_game__DOT__a2o_press;
    vlSelfRef.tb_a2o_game__DOT__a2o_release = vlSelfRef.__Vdly__tb_a2o_game__DOT__a2o_release;
    vlSelfRef.tb_a2o_game__DOT__page_idx = vlSelfRef.__Vdly__tb_a2o_game__DOT__page_idx;
    vlSelfRef.tb_a2o_game__DOT__on_cmd = vlSelfRef.__Vdly__tb_a2o_game__DOT__on_cmd;
    vlSelfRef.tb_a2o_game__DOT__game__DOT__pending 
        = vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__pending;
    vlSelfRef.tb_a2o_game__DOT__game__DOT__seq = vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__seq;
    vlSelfRef.tb_a2o_game__DOT__game__DOT__have_profile 
        = vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__have_profile;
    vlSelfRef.tb_a2o_game__DOT__a2o_key = vlSelfRef.__Vdly__tb_a2o_game__DOT__a2o_key;
    vlSelfRef.tb_a2o_game__DOT__game__DOT__k2_q = vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__k2_q;
    vlSelfRef.tb_a2o_game__DOT__game__DOT__gap_cnt 
        = vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__gap_cnt;
    vlSelfRef.tb_a2o_game__DOT__game__DOT__rel_cnt 
        = vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__rel_cnt;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__enabled_d 
        = vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__enabled_d;
    vlSelfRef.tb_a2o_game__DOT__enabled_toggle = vlSelfRef.__Vdly__tb_a2o_game__DOT__enabled_toggle;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__filtered_ps2_key 
        = vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__filtered_ps2_key;
    vlSelfRef.tb_a2o_game__DOT__commands_page = vlSelfRef.__Vdly__tb_a2o_game__DOT__commands_page;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__saved_game 
        = vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__saved_game;
    vlSelfRef.tb_a2o_game__DOT__selected_row = vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_row;
    vlSelfRef.tb_a2o_game__DOT__selected_col = vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_col;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__saved_row 
        = vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__saved_row;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__saved_col 
        = vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__saved_col;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__caps_latched 
        = vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__caps_latched;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__open_apple 
        = vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__open_apple;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__closed_apple 
        = vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__closed_apple;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__overlay_top 
        = vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__overlay_top;
    vlSelfRef.tb_a2o_game__DOT__virtual_event = vlSelfRef.__Vdly__tb_a2o_game__DOT__virtual_event;
    vlSelfRef.tb_a2o_game__DOT__virtual_pressed = vlSelfRef.__Vdly__tb_a2o_game__DOT__virtual_pressed;
    vlSelfRef.tb_a2o_game__DOT__virtual_code = vlSelfRef.__Vdly__tb_a2o_game__DOT__virtual_code;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__virtual_key_down 
        = vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__virtual_key_down;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__virtual_key_source 
        = vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__virtual_key_source;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__reset_counter 
        = vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__reset_counter;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__hold_counter 
        = vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__hold_counter;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__command = vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__command;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__raw_toggle 
        = vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__raw_toggle;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__control_latched 
        = vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__control_latched;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__physical_control 
        = vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__physical_control;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__shift_latched 
        = vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__shift_latched;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__physical_left_shift 
        = vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__physical_left_shift;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__physical_right_shift 
        = vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__physical_right_shift;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_step_elapsed_ms 
        = vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__back_step_elapsed_ms;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_repeat_stage 
        = vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__back_repeat_stage;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_repeat_active 
        = vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__back_repeat_active;
    vlSelfRef.tb_a2o_game__DOT__game__DOT__np = vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__np;
    vlSelfRef.tb_a2o_game__DOT__game__DOT__multipage 
        = vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__multipage;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__joystick_buttons_d 
        = vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__joystick_buttons_d;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_hold_elapsed_ms 
        = vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__back_hold_elapsed_ms;
    vlSelfRef.tb_a2o_game__DOT__gcell = vlSelfRef.__Vdly__tb_a2o_game__DOT__gcell;
    vlSelfRef.tb_a2o_game__DOT__game__DOT__saved_page 
        = vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__saved_page;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__game_page 
        = vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__game_page;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__step_elapsed_ms 
        = vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__step_elapsed_ms;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__repeat_stage 
        = vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__repeat_stage;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__snapped = vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__snapped;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__first_step_done 
        = vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__first_step_done;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__repeat_active 
        = vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__repeat_active;
    vlSelfRef.tb_a2o_game__DOT__active = vlSelfRef.__Vdly__tb_a2o_game__DOT__active;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__hold_elapsed_ms 
        = vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__hold_elapsed_ms;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__ms_divider 
        = vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__ms_divider;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__direction 
        = vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__direction;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__new_event 
        = vlSelfRef.tb_a2o_game__DOT__dut__DOT__raw_toggle;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__control_active 
        = ((IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__control_latched) 
           | (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__physical_control));
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__shift_active 
        = ((IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__shift_latched) 
           | ((IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__physical_left_shift) 
              | (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__physical_right_shift)));
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__next_back_step_elapsed_ms 
        = ((IData)(1U) + vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_step_elapsed_ms);
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__next_back_hold_elapsed_ms 
        = ((IData)(1U) + vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_hold_elapsed_ms);
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__effective_back_repeat_stage 
        = (3U & (((0x00000384U <= ((IData)(1U) + vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_hold_elapsed_ms))
                   ? 2U : (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_repeat_stage)) 
                 | (- (IData)((0x00000640U <= ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_hold_elapsed_ms))))));
    vlSelfRef.tb_a2o_game__DOT__game__DOT__gcell_col 
        = (0x0000000fU & VL_MODDIV_III(4, (IData)(vlSelfRef.tb_a2o_game__DOT__gcell), (IData)(3U)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_1 = (((IData)(vlSelfRef.tb_a2o_game__DOT__gcell) 
                                                 & (- (IData)(
                                                              (9U 
                                                               > (IData)(vlSelfRef.tb_a2o_game__DOT__gcell))))) 
                                                << 3U);
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__next_step_elapsed_ms 
        = ((IData)(1U) + vlSelfRef.tb_a2o_game__DOT__dut__DOT__step_elapsed_ms);
    vlSelfRef.tb_a2o_game__DOT__game_active = ((IData)(vlSelfRef.tb_a2o_game__DOT__active) 
                                               & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__game_page));
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__next_hold_elapsed_ms 
        = ((IData)(1U) + vlSelfRef.tb_a2o_game__DOT__dut__DOT__hold_elapsed_ms);
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__effective_repeat_stage 
        = (3U & (((0x00000384U <= ((IData)(1U) + vlSelfRef.tb_a2o_game__DOT__dut__DOT__hold_elapsed_ms))
                   ? 2U : (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__repeat_stage)) 
                 | (- (IData)((0x00000640U <= ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_game__DOT__dut__DOT__hold_elapsed_ms))))));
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
}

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
    vlSelfRef.tb_a2o_game__DOT__game__DOT__can_page_fwd 
        = ((1U < (IData)(vlSelfRef.tb_a2o_game__DOT__page_count)) 
           & ((0x0000000fU & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__saved_page))) 
              < (IData)(vlSelfRef.tb_a2o_game__DOT__page_count)));
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_pressed 
        = ((IData)(vlSelfRef.tb_a2o_game__DOT__active) 
           & ((~ ((IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__joystick_buttons_d) 
                  >> 1U)) & ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                             >> 5U)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_3 = ((0x37edU 
                                                 == (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__ms_divider)) 
                                                & ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                                                   >> 5U));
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
    vlSelfRef.tb_a2o_game__DOT__game_confirm_pressed 
        = ((IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__joystick_fire_pressed) 
           & (IData)(vlSelfRef.tb_a2o_game__DOT__game_active));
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
    if ((8ULL & vlSelfRef.__VactTriggered[1U])) {
        vlSelfRef.__VtrigSched_h2e770cad__0.ready("@(posedge tb_a2o_game.virtual_event)");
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
    vlSelfRef.__VtrigSched_h2e770cad__0.moveToResumeQueue(
                                                          "@(posedge tb_a2o_game.virtual_event)");
    vlSelfRef.__VtrigSched_h4359e607__0.resume("@(posedge tb_a2o_game.clk)");
    vlSelfRef.__VtrigSched_h4359e6c6__0.resume("@(negedge tb_a2o_game.clk)");
    vlSelfRef.__VtrigSched_h2e770cad__0.resume("@(posedge tb_a2o_game.virtual_event)");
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

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_a2o_game___024root___dump_triggers__act_ext(const VlUnpacked<QData/*63:0*/, 3> &ext, const std::string &tag);
#endif  // VL_DEBUG
bool Vtb_a2o_game___024root___trigger_anySet__act_ext(const VlUnpacked<QData/*63:0*/, 3> &in);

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
                                                        (((((IData)(vlSelfRef.tb_a2o_game__DOT__virtual_event) 
                                                            & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_game__DOT__virtual_event__0))) 
                                                           << 3U) 
                                                          | (((~ (IData)(vlSelfRef.tb_a2o_game__DOT__clk)) 
                                                              & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_game__DOT__clk__0)) 
                                                             << 2U)) 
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
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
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
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h4359e607__0.ready(__VeventDescription);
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

void Vtb_a2o_game___024root____VbeforeTrig_h2e770cad__0(Vtb_a2o_game___024root* vlSelf, const char* __VeventDescription) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_game___024root____VbeforeTrig_h2e770cad__0\n"); );
    Vtb_a2o_game__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    VlUnpacked<QData/*63:0*/, 2> __VTmp;
    // Body
    __VTmp[0U] = 0ULL;
    __VTmp[1U] = (QData)((IData)((((IData)(vlSelfRef.tb_a2o_game__DOT__virtual_event) 
                                   & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_game__DOT__virtual_event__0))) 
                                  << 3U)));
    vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_game__DOT__virtual_event__0 
        = vlSelfRef.tb_a2o_game__DOT__virtual_event;
    if ((8ULL & __VTmp[1U])) {
        vlSelfRef.__VtrigSched_h2e770cad__0.ready(__VeventDescription);
    }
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
