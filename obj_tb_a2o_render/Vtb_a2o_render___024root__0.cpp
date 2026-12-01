// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_a2o_render.h for the primary calling header

#include "Vtb_a2o_render__pch.h"

VlCoroutine Vtb_a2o_render___024root___eval_initial__TOP__Vtiming__0(Vtb_a2o_render___024root* vlSelf);
VlCoroutine Vtb_a2o_render___024root___eval_initial__TOP__Vtiming__1(Vtb_a2o_render___024root* vlSelf);
VlCoroutine Vtb_a2o_render___024root___eval_initial__TOP__Vtiming__2(Vtb_a2o_render___024root* vlSelf);

void Vtb_a2o_render___024root___eval_initial(Vtb_a2o_render___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_render___024root___eval_initial\n"); );
    Vtb_a2o_render__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_a2o_render___024root___eval_initial__TOP__Vtiming__0(vlSelf);
    Vtb_a2o_render___024root___eval_initial__TOP__Vtiming__1(vlSelf);
    Vtb_a2o_render___024root___eval_initial__TOP__Vtiming__2(vlSelf);
}

extern const VlWide<36>/*1151:0*/ Vtb_a2o_render__ConstPool__CONST_hb029ca01_0;
void Vtb_a2o_render___024root____VbeforeTrig_h2127ded5__0(Vtb_a2o_render___024root* vlSelf, const char* __VeventDescription);

VlCoroutine Vtb_a2o_render___024root___eval_initial__TOP__Vtiming__0(Vtb_a2o_render___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_render___024root___eval_initial__TOP__Vtiming__0\n"); );
    Vtb_a2o_render__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*23:0*/ tb_a2o_render__DOT__c;
    tb_a2o_render__DOT__c = 0;
    IData/*31:0*/ tb_a2o_render__DOT__unnamedblk1_1__DOT____Vrepeat0;
    tb_a2o_render__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*23:0*/ __Vtask_tb_a2o_render__DOT__sample__0__c;
    __Vtask_tb_a2o_render__DOT__sample__0__c = 0;
    CData/*0:0*/ __Vtask_tb_a2o_render__DOT__chk__1__cond;
    __Vtask_tb_a2o_render__DOT__chk__1__cond = 0;
    IData/*23:0*/ __Vtask_tb_a2o_render__DOT__sample__2__c;
    __Vtask_tb_a2o_render__DOT__sample__2__c = 0;
    CData/*0:0*/ __Vtask_tb_a2o_render__DOT__chk__3__cond;
    __Vtask_tb_a2o_render__DOT__chk__3__cond = 0;
    IData/*23:0*/ __Vtask_tb_a2o_render__DOT__sample__4__c;
    __Vtask_tb_a2o_render__DOT__sample__4__c = 0;
    CData/*0:0*/ __Vtask_tb_a2o_render__DOT__chk__5__cond;
    __Vtask_tb_a2o_render__DOT__chk__5__cond = 0;
    IData/*23:0*/ __Vtask_tb_a2o_render__DOT__sample__6__c;
    __Vtask_tb_a2o_render__DOT__sample__6__c = 0;
    CData/*0:0*/ __Vtask_tb_a2o_render__DOT__chk__7__cond;
    __Vtask_tb_a2o_render__DOT__chk__7__cond = 0;
    IData/*23:0*/ __Vtask_tb_a2o_render__DOT__sample__8__c;
    __Vtask_tb_a2o_render__DOT__sample__8__c = 0;
    CData/*0:0*/ __Vtask_tb_a2o_render__DOT__chk__9__cond;
    __Vtask_tb_a2o_render__DOT__chk__9__cond = 0;
    IData/*23:0*/ __Vtask_tb_a2o_render__DOT__sample__10__c;
    __Vtask_tb_a2o_render__DOT__sample__10__c = 0;
    CData/*0:0*/ __Vtask_tb_a2o_render__DOT__chk__11__cond;
    __Vtask_tb_a2o_render__DOT__chk__11__cond = 0;
    IData/*23:0*/ __Vtask_tb_a2o_render__DOT__sample__12__c;
    __Vtask_tb_a2o_render__DOT__sample__12__c = 0;
    CData/*0:0*/ __Vtask_tb_a2o_render__DOT__chk__13__cond;
    __Vtask_tb_a2o_render__DOT__chk__13__cond = 0;
    IData/*23:0*/ __Vtask_tb_a2o_render__DOT__sample__14__c;
    __Vtask_tb_a2o_render__DOT__sample__14__c = 0;
    CData/*0:0*/ __Vtask_tb_a2o_render__DOT__chk__15__cond;
    __Vtask_tb_a2o_render__DOT__chk__15__cond = 0;
    IData/*23:0*/ __Vtask_tb_a2o_render__DOT__sample__16__c;
    __Vtask_tb_a2o_render__DOT__sample__16__c = 0;
    CData/*0:0*/ __Vtask_tb_a2o_render__DOT__chk__17__cond;
    __Vtask_tb_a2o_render__DOT__chk__17__cond = 0;
    IData/*23:0*/ __Vtask_tb_a2o_render__DOT__sample__18__c;
    __Vtask_tb_a2o_render__DOT__sample__18__c = 0;
    CData/*0:0*/ __Vtask_tb_a2o_render__DOT__chk__19__cond;
    __Vtask_tb_a2o_render__DOT__chk__19__cond = 0;
    IData/*23:0*/ __Vtask_tb_a2o_render__DOT__sample__20__c;
    __Vtask_tb_a2o_render__DOT__sample__20__c = 0;
    CData/*0:0*/ __Vtask_tb_a2o_render__DOT__chk__21__cond;
    __Vtask_tb_a2o_render__DOT__chk__21__cond = 0;
    IData/*23:0*/ __Vtask_tb_a2o_render__DOT__sample__22__c;
    __Vtask_tb_a2o_render__DOT__sample__22__c = 0;
    CData/*0:0*/ __Vtask_tb_a2o_render__DOT__chk__23__cond;
    __Vtask_tb_a2o_render__DOT__chk__23__cond = 0;
    IData/*23:0*/ __Vtask_tb_a2o_render__DOT__sample__24__c;
    __Vtask_tb_a2o_render__DOT__sample__24__c = 0;
    CData/*0:0*/ __Vtask_tb_a2o_render__DOT__chk__25__cond;
    __Vtask_tb_a2o_render__DOT__chk__25__cond = 0;
    IData/*23:0*/ __Vtask_tb_a2o_render__DOT__sample__26__c;
    __Vtask_tb_a2o_render__DOT__sample__26__c = 0;
    CData/*0:0*/ __Vtask_tb_a2o_render__DOT__chk__27__cond;
    __Vtask_tb_a2o_render__DOT__chk__27__cond = 0;
    IData/*23:0*/ __Vtask_tb_a2o_render__DOT__sample__28__c;
    __Vtask_tb_a2o_render__DOT__sample__28__c = 0;
    CData/*0:0*/ __Vtask_tb_a2o_render__DOT__chk__29__cond;
    __Vtask_tb_a2o_render__DOT__chk__29__cond = 0;
    IData/*23:0*/ __Vtask_tb_a2o_render__DOT__sample__30__c;
    __Vtask_tb_a2o_render__DOT__sample__30__c = 0;
    CData/*0:0*/ __Vtask_tb_a2o_render__DOT__chk__31__cond;
    __Vtask_tb_a2o_render__DOT__chk__31__cond = 0;
    IData/*23:0*/ __Vtask_tb_a2o_render__DOT__sample__32__c;
    __Vtask_tb_a2o_render__DOT__sample__32__c = 0;
    CData/*0:0*/ __Vtask_tb_a2o_render__DOT__chk__33__cond;
    __Vtask_tb_a2o_render__DOT__chk__33__cond = 0;
    IData/*23:0*/ __Vtask_tb_a2o_render__DOT__sample__34__c;
    __Vtask_tb_a2o_render__DOT__sample__34__c = 0;
    CData/*0:0*/ __Vtask_tb_a2o_render__DOT__chk__35__cond;
    __Vtask_tb_a2o_render__DOT__chk__35__cond = 0;
    // Body
    vlSelfRef.tb_a2o_render__DOT__game_name_b[0U] = 0U;
    vlSelfRef.tb_a2o_render__DOT__game_name_b[1U] = 0U;
    vlSelfRef.tb_a2o_render__DOT__game_name_b[2U] = 0U;
    vlSelfRef.tb_a2o_render__DOT__game_name_b[3U] = 0U;
    vlSelfRef.tb_a2o_render__DOT__game_cmd_key_b[0U] = 0U;
    vlSelfRef.tb_a2o_render__DOT__game_cmd_key_b[1U] = 0U;
    vlSelfRef.tb_a2o_render__DOT__game_cmd_key_b[2U] = 0U;
    vlSelfRef.tb_a2o_render__DOT__game_cmd_key2_b[0U] = 0U;
    vlSelfRef.tb_a2o_render__DOT__game_cmd_key2_b[1U] = 0U;
    vlSelfRef.tb_a2o_render__DOT__game_cmd_key2_b[2U] = 0U;
    vlSelfRef.tb_a2o_render__DOT__game_cmd_len_b = 0ULL;
    VL_ASSIGN_W(1152, vlSelfRef.tb_a2o_render__DOT__game_cmd_lbl_b, Vtb_a2o_render__ConstPool__CONST_hb029ca01_0);
    vlSelfRef.tb_a2o_render__DOT__game_name_b[0U] = 0x676e7544U;
    vlSelfRef.tb_a2o_render__DOT__game_name_b[1U] = 
        (0x006e6f65U | (0xff000000U & vlSelfRef.tb_a2o_render__DOT__game_name_b[1U]));
    vlSelfRef.tb_a2o_render__DOT__game_cmd_key_b[0U] 
        = (0x4bU | (0xffffff00U & vlSelfRef.tb_a2o_render__DOT__game_cmd_key_b[0U]));
    vlSelfRef.tb_a2o_render__DOT__game_cmd_len_b = 
        (4ULL | (0x00001fffffffffe0ULL & vlSelfRef.tb_a2o_render__DOT__game_cmd_len_b));
    vlSelfRef.tb_a2o_render__DOT__game_cmd_lbl_b[0U] = 0x44434241U;
    vlSelfRef.tb_a2o_render__DOT__game_cmd_key_b[0U] 
        = (0x00004c00U | (0xffff00ffU & vlSelfRef.tb_a2o_render__DOT__game_cmd_key_b[0U]));
    vlSelfRef.tb_a2o_render__DOT__game_cmd_len_b = 
        (0x0000000000000080ULL | (0x00001ffffffffc1fULL 
                                  & vlSelfRef.tb_a2o_render__DOT__game_cmd_len_b));
    vlSelfRef.tb_a2o_render__DOT__game_cmd_lbl_b[4U] = 0x44434242U;
    vlSelfRef.tb_a2o_render__DOT__game_cmd_key_b[0U] 
        = (0x004d0000U | (0xff00ffffU & vlSelfRef.tb_a2o_render__DOT__game_cmd_key_b[0U]));
    vlSelfRef.tb_a2o_render__DOT__game_cmd_len_b = 
        (0x0000000000001000ULL | (0x00001fffffff83ffULL 
                                  & vlSelfRef.tb_a2o_render__DOT__game_cmd_len_b));
    vlSelfRef.tb_a2o_render__DOT__game_cmd_lbl_b[8U] = 0x44434243U;
    vlSelfRef.tb_a2o_render__DOT__game_cmd_key_b[0U] 
        = (0x4e000000U | (0x00ffffffU & vlSelfRef.tb_a2o_render__DOT__game_cmd_key_b[0U]));
    vlSelfRef.tb_a2o_render__DOT__game_cmd_len_b = 
        (0x0000000000020000ULL | (0x00001ffffff07fffULL 
                                  & vlSelfRef.tb_a2o_render__DOT__game_cmd_len_b));
    vlSelfRef.tb_a2o_render__DOT__game_cmd_lbl_b[12U] = 0x44434244U;
    vlSelfRef.tb_a2o_render__DOT__game_cmd_key_b[1U] 
        = (0x4fU | (0xffffff00U & vlSelfRef.tb_a2o_render__DOT__game_cmd_key_b[1U]));
    vlSelfRef.tb_a2o_render__DOT__game_cmd_len_b = 
        (0x0000000000400000ULL | (0x00001ffffe0fffffULL 
                                  & vlSelfRef.tb_a2o_render__DOT__game_cmd_len_b));
    vlSelfRef.tb_a2o_render__DOT__game_cmd_lbl_b[16U] = 0x44434245U;
    vlSelfRef.tb_a2o_render__DOT__game_cmd_key_b[1U] 
        = (0x00005000U | (0xffff00ffU & vlSelfRef.tb_a2o_render__DOT__game_cmd_key_b[1U]));
    vlSelfRef.tb_a2o_render__DOT__game_cmd_len_b = 
        (0x0000000008000000ULL | (0x00001fffc1ffffffULL 
                                  & vlSelfRef.tb_a2o_render__DOT__game_cmd_len_b));
    vlSelfRef.tb_a2o_render__DOT__game_cmd_lbl_b[20U] = 0x44434246U;
    vlSelfRef.tb_a2o_render__DOT__game_cmd_key_b[1U] 
        = (0x00510000U | (0xff00ffffU & vlSelfRef.tb_a2o_render__DOT__game_cmd_key_b[1U]));
    vlSelfRef.tb_a2o_render__DOT__game_cmd_len_b = 
        (0x0000000100000000ULL | (0x00001ff83fffffffULL 
                                  & vlSelfRef.tb_a2o_render__DOT__game_cmd_len_b));
    vlSelfRef.tb_a2o_render__DOT__game_cmd_lbl_b[24U] = 0x44434247U;
    vlSelfRef.tb_a2o_render__DOT__game_cmd_key_b[1U] 
        = (0x52000000U | (0x00ffffffU & vlSelfRef.tb_a2o_render__DOT__game_cmd_key_b[1U]));
    vlSelfRef.tb_a2o_render__DOT__game_cmd_len_b = 
        (0x0000002000000000ULL | (0x00001f07ffffffffULL 
                                  & vlSelfRef.tb_a2o_render__DOT__game_cmd_len_b));
    vlSelfRef.tb_a2o_render__DOT__game_cmd_lbl_b[28U] = 0x44434248U;
    vlSelfRef.tb_a2o_render__DOT__game_cmd_key_b[2U] = 0x00000053U;
    vlSelfRef.tb_a2o_render__DOT__game_cmd_len_b = 
        (0x0000040000000000ULL | (0x000000ffffffffffULL 
                                  & vlSelfRef.tb_a2o_render__DOT__game_cmd_len_b));
    vlSelfRef.tb_a2o_render__DOT__game_cmd_lbl_b[32U] = 0x44434249U;
    vlSelfRef.tb_a2o_render__DOT__hblank = 0U;
    vlSelfRef.tb_a2o_render__DOT__vblank = 0U;
    vlSelfRef.tb_a2o_render__DOT__reset = 0U;
    tb_a2o_render__DOT__unnamedblk1_1__DOT____Vrepeat0 = 4U;
    while (VL_LTS_III(32, 0U, tb_a2o_render__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_render___024root____VbeforeTrig_h2127ded5__0(vlSelf, 
                                                             "@(negedge tb_a2o_render.clk)");
        co_await vlSelfRef.__VtrigSched_h2127ded5__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_render.clk)", 
                                                             "verilog/tb\\tb_a2o_render.sv", 
                                                             63);
        tb_a2o_render__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (tb_a2o_render__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.tb_a2o_render__DOT__game_cell = 0U;
    vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__0__y = 0x0000007cU;
    vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__0__x = 0x00000068U;
    __Vtask_tb_a2o_render__DOT__sample__0__c = 0;
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS0 
        = (0x000003ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__0__x);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.addForce(0U, 9U, 
                                                                         &(vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS0), 0U);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS0 
        = (0x000001ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__0__y);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.addForce(0U, 8U, 
                                                                        &(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS0), 0U);
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_render.sv", 
                                         45);
    __Vtask_tb_a2o_render__DOT__sample__0__c = vlSelfRef.tb_a2o_render__DOT__rgb_out;
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x 
        = vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x));
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.release(0U, 9U);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y 
        = vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y));
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.release(0U, 8U);
    tb_a2o_render__DOT__c = __Vtask_tb_a2o_render__DOT__sample__0__c;
    vlSelfRef.__Vtask_tb_a2o_render__DOT__chk__1__what = "cell0 focused = SELECT"s;
    __Vtask_tb_a2o_render__DOT__chk__1__cond = (0x00506d61U 
                                                == tb_a2o_render__DOT__c);
    vlSelfRef.tb_a2o_render__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_render__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_render__DOT__chk__1__cond)))))) {
        vlSelfRef.tb_a2o_render__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_render__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_render__DOT__chk__1__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__2__y = 0x0000007cU;
    vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__2__x = 0x000000eaU;
    __Vtask_tb_a2o_render__DOT__sample__2__c = 0;
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS1 
        = (0x000003ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__2__x);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.addForce(0U, 9U, 
                                                                         &(vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS1), 0U);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS1 
        = (0x000001ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__2__y);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.addForce(0U, 8U, 
                                                                        &(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS1), 0U);
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_render.sv", 
                                         45);
    __Vtask_tb_a2o_render__DOT__sample__2__c = vlSelfRef.tb_a2o_render__DOT__rgb_out;
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x 
        = vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x));
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.release(0U, 9U);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y 
        = vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y));
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.release(0U, 8U);
    tb_a2o_render__DOT__c = __Vtask_tb_a2o_render__DOT__sample__2__c;
    vlSelfRef.__Vtask_tb_a2o_render__DOT__chk__3__what = "cell1 unfocused = KEY"s;
    __Vtask_tb_a2o_render__DOT__chk__3__cond = (0x00343633U 
                                                == tb_a2o_render__DOT__c);
    vlSelfRef.tb_a2o_render__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_render__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_render__DOT__chk__3__cond)))))) {
        vlSelfRef.tb_a2o_render__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_render__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_render__DOT__chk__3__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.tb_a2o_render__DOT__game_cell = 0U;
    vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__4__y = 0x0000008eU;
    vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__4__x = 0x00000176U;
    __Vtask_tb_a2o_render__DOT__sample__4__c = 0;
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS2 
        = (0x000003ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__4__x);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.addForce(0U, 9U, 
                                                                         &(vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS2), 0U);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS2 
        = (0x000001ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__4__y);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.addForce(0U, 8U, 
                                                                        &(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS2), 0U);
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_render.sv", 
                                         45);
    __Vtask_tb_a2o_render__DOT__sample__4__c = vlSelfRef.tb_a2o_render__DOT__rgb_out;
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x 
        = vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x));
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.release(0U, 9U);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y 
        = vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y));
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.release(0U, 8U);
    tb_a2o_render__DOT__c = __Vtask_tb_a2o_render__DOT__sample__4__c;
    vlSelfRef.__Vtask_tb_a2o_render__DOT__chk__5__what = "cell5 present = KEY"s;
    __Vtask_tb_a2o_render__DOT__chk__5__cond = (0x00343633U 
                                                == tb_a2o_render__DOT__c);
    vlSelfRef.tb_a2o_render__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_render__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_render__DOT__chk__5__cond)))))) {
        vlSelfRef.tb_a2o_render__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_render__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_render__DOT__chk__5__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.tb_a2o_render__DOT__game_cmd_count = 3U;
    vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__6__y = 0x0000008eU;
    vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__6__x = 0x00000068U;
    __Vtask_tb_a2o_render__DOT__sample__6__c = 0;
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS3 
        = (0x000003ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__6__x);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.addForce(0U, 9U, 
                                                                         &(vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS3), 0U);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS3 
        = (0x000001ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__6__y);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.addForce(0U, 8U, 
                                                                        &(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS3), 0U);
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_render.sv", 
                                         45);
    __Vtask_tb_a2o_render__DOT__sample__6__c = vlSelfRef.tb_a2o_render__DOT__rgb_out;
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x 
        = vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x));
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.release(0U, 9U);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y 
        = vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y));
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.release(0U, 8U);
    tb_a2o_render__DOT__c = __Vtask_tb_a2o_render__DOT__sample__6__c;
    vlSelfRef.__Vtask_tb_a2o_render__DOT__chk__7__what = "cell3 absent = WELL"s;
    __Vtask_tb_a2o_render__DOT__chk__7__cond = (0x00686a65U 
                                                == tb_a2o_render__DOT__c);
    vlSelfRef.tb_a2o_render__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_render__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_render__DOT__chk__7__cond)))))) {
        vlSelfRef.tb_a2o_render__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_render__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_render__DOT__chk__7__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.tb_a2o_render__DOT__game_cmd_count = 6U;
    vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__8__y = 0x00000069U;
    vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__8__x = 0x00000014U;
    __Vtask_tb_a2o_render__DOT__sample__8__c = 0;
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS4 
        = (0x000003ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__8__x);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.addForce(0U, 9U, 
                                                                         &(vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS4), 0U);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS4 
        = (0x000001ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__8__y);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.addForce(0U, 8U, 
                                                                        &(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS4), 0U);
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_render.sv", 
                                         45);
    __Vtask_tb_a2o_render__DOT__sample__8__c = vlSelfRef.tb_a2o_render__DOT__rgb_out;
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x 
        = vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x));
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.release(0U, 9U);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y 
        = vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y));
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.release(0U, 8U);
    tb_a2o_render__DOT__c = __Vtask_tb_a2o_render__DOT__sample__8__c;
    vlSelfRef.__Vtask_tb_a2o_render__DOT__chk__9__what = "header name glyph = TXT"s;
    __Vtask_tb_a2o_render__DOT__chk__9__cond = (0x00f2eee2U 
                                                == tb_a2o_render__DOT__c);
    vlSelfRef.tb_a2o_render__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_render__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_render__DOT__chk__9__cond)))))) {
        vlSelfRef.tb_a2o_render__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_render__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_render__DOT__chk__9__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__10__y = 0x0000007aU;
    vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__10__x = 0x0000002dU;
    __Vtask_tb_a2o_render__DOT__sample__10__c = 0;
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS5 
        = (0x000003ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__10__x);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.addForce(0U, 9U, 
                                                                         &(vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS5), 0U);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS5 
        = (0x000001ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__10__y);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.addForce(0U, 8U, 
                                                                        &(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS5), 0U);
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_render.sv", 
                                         45);
    __Vtask_tb_a2o_render__DOT__sample__10__c = vlSelfRef.tb_a2o_render__DOT__rgb_out;
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x 
        = vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x));
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.release(0U, 9U);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y 
        = vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y));
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.release(0U, 8U);
    tb_a2o_render__DOT__c = __Vtask_tb_a2o_render__DOT__sample__10__c;
    vlSelfRef.__Vtask_tb_a2o_render__DOT__chk__11__what = "cell0 label glyph = TXT"s;
    __Vtask_tb_a2o_render__DOT__chk__11__cond = (0x00f2eee2U 
                                                 == tb_a2o_render__DOT__c);
    vlSelfRef.tb_a2o_render__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_render__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_render__DOT__chk__11__cond)))))) {
        vlSelfRef.tb_a2o_render__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_render__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_render__DOT__chk__11__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__12__y = 0x0000007aU;
    vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__12__x = 0x000000a1U;
    __Vtask_tb_a2o_render__DOT__sample__12__c = 0;
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS6 
        = (0x000003ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__12__x);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.addForce(0U, 9U, 
                                                                         &(vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS6), 0U);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS6 
        = (0x000001ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__12__y);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.addForce(0U, 8U, 
                                                                        &(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS6), 0U);
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_render.sv", 
                                         45);
    __Vtask_tb_a2o_render__DOT__sample__12__c = vlSelfRef.tb_a2o_render__DOT__rgb_out;
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x 
        = vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x));
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.release(0U, 9U);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y 
        = vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y));
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.release(0U, 8U);
    tb_a2o_render__DOT__c = __Vtask_tb_a2o_render__DOT__sample__12__c;
    vlSelfRef.__Vtask_tb_a2o_render__DOT__chk__13__what = "cell0 key badge = TXT"s;
    __Vtask_tb_a2o_render__DOT__chk__13__cond = (0x00f2eee2U 
                                                 == tb_a2o_render__DOT__c);
    vlSelfRef.tb_a2o_render__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_render__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_render__DOT__chk__13__cond)))))) {
        vlSelfRef.tb_a2o_render__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_render__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_render__DOT__chk__13__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.tb_a2o_render__DOT__game_cell = 0x0bU;
    vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__14__y = 0x000000aeU;
    vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__14__x = 0x00000149U;
    __Vtask_tb_a2o_render__DOT__sample__14__c = 0;
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS7 
        = (0x000003ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__14__x);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.addForce(0U, 9U, 
                                                                         &(vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS7), 0U);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS7 
        = (0x000001ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__14__y);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.addForce(0U, 8U, 
                                                                        &(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS7), 0U);
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_render.sv", 
                                         45);
    __Vtask_tb_a2o_render__DOT__sample__14__c = vlSelfRef.tb_a2o_render__DOT__rgb_out;
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x 
        = vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x));
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.release(0U, 9U);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y 
        = vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y));
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.release(0U, 8U);
    tb_a2o_render__DOT__c = __Vtask_tb_a2o_render__DOT__sample__14__c;
    vlSelfRef.__Vtask_tb_a2o_render__DOT__chk__15__what = "NEXT footer focused = SELECT"s;
    __Vtask_tb_a2o_render__DOT__chk__15__cond = (0x00506d61U 
                                                 == tb_a2o_render__DOT__c);
    vlSelfRef.tb_a2o_render__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_render__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_render__DOT__chk__15__cond)))))) {
        vlSelfRef.tb_a2o_render__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_render__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_render__DOT__chk__15__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__16__y = 0x0000006cU;
    vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__16__x = 0x0000021aU;
    __Vtask_tb_a2o_render__DOT__sample__16__c = 0;
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS8 
        = (0x000003ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__16__x);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.addForce(0U, 9U, 
                                                                         &(vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS8), 0U);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS8 
        = (0x000001ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__16__y);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.addForce(0U, 8U, 
                                                                        &(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS8), 0U);
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_render.sv", 
                                         45);
    __Vtask_tb_a2o_render__DOT__sample__16__c = vlSelfRef.tb_a2o_render__DOT__rgb_out;
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x 
        = vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x));
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.release(0U, 9U);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y 
        = vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y));
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.release(0U, 8U);
    tb_a2o_render__DOT__c = __Vtask_tb_a2o_render__DOT__sample__16__c;
    vlSelfRef.__Vtask_tb_a2o_render__DOT__chk__17__what = "right-col CMD key unselected on game page"s;
    __Vtask_tb_a2o_render__DOT__chk__17__cond = (0x00343633U 
                                                 == tb_a2o_render__DOT__c);
    vlSelfRef.tb_a2o_render__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_render__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_render__DOT__chk__17__cond)))))) {
        vlSelfRef.tb_a2o_render__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_render__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_render__DOT__chk__17__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.tb_a2o_render__DOT__game_cell = 0U;
    vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__18__y = 0x000000aeU;
    vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__18__x = 0x000000aeU;
    __Vtask_tb_a2o_render__DOT__sample__18__c = 0;
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS9 
        = (0x000003ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__18__x);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.addForce(0U, 9U, 
                                                                         &(vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS9), 0U);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS9 
        = (0x000001ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__18__y);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.addForce(0U, 8U, 
                                                                        &(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS9), 0U);
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_render.sv", 
                                         45);
    __Vtask_tb_a2o_render__DOT__sample__18__c = vlSelfRef.tb_a2o_render__DOT__rgb_out;
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x 
        = vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x));
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.release(0U, 9U);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y 
        = vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y));
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.release(0U, 8U);
    tb_a2o_render__DOT__c = __Vtask_tb_a2o_render__DOT__sample__18__c;
    vlSelfRef.__Vtask_tb_a2o_render__DOT__chk__19__what = "PREV label = TXT"s;
    __Vtask_tb_a2o_render__DOT__chk__19__cond = (0x00f2eee2U 
                                                 == tb_a2o_render__DOT__c);
    vlSelfRef.tb_a2o_render__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_render__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_render__DOT__chk__19__cond)))))) {
        vlSelfRef.tb_a2o_render__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_render__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_render__DOT__chk__19__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__20__y = 0x000000aeU;
    vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__20__x = 0x000000e8U;
    __Vtask_tb_a2o_render__DOT__sample__20__c = 0;
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS10 
        = (0x000003ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__20__x);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.addForce(0U, 9U, 
                                                                         &(vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS10), 0U);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS10 
        = (0x000001ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__20__y);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.addForce(0U, 8U, 
                                                                        &(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS10), 0U);
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_render.sv", 
                                         45);
    __Vtask_tb_a2o_render__DOT__sample__20__c = vlSelfRef.tb_a2o_render__DOT__rgb_out;
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x 
        = vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x));
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.release(0U, 9U);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y 
        = vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y));
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.release(0U, 8U);
    tb_a2o_render__DOT__c = __Vtask_tb_a2o_render__DOT__sample__20__c;
    vlSelfRef.__Vtask_tb_a2o_render__DOT__chk__21__what = "BACK label = TXT"s;
    __Vtask_tb_a2o_render__DOT__chk__21__cond = (0x00f2eee2U 
                                                 == tb_a2o_render__DOT__c);
    vlSelfRef.tb_a2o_render__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_render__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_render__DOT__chk__21__cond)))))) {
        vlSelfRef.tb_a2o_render__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_render__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_render__DOT__chk__21__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__22__y = 0x000000aeU;
    vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__22__x = 0x00000124U;
    __Vtask_tb_a2o_render__DOT__sample__22__c = 0;
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS11 
        = (0x000003ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__22__x);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.addForce(0U, 9U, 
                                                                         &(vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS11), 0U);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS11 
        = (0x000001ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__22__y);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.addForce(0U, 8U, 
                                                                        &(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS11), 0U);
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_render.sv", 
                                         45);
    __Vtask_tb_a2o_render__DOT__sample__22__c = vlSelfRef.tb_a2o_render__DOT__rgb_out;
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x 
        = vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x));
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.release(0U, 9U);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y 
        = vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y));
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.release(0U, 8U);
    tb_a2o_render__DOT__c = __Vtask_tb_a2o_render__DOT__sample__22__c;
    vlSelfRef.__Vtask_tb_a2o_render__DOT__chk__23__what = "NEXT label = TXT"s;
    __Vtask_tb_a2o_render__DOT__chk__23__cond = (0x00f2eee2U 
                                                 == tb_a2o_render__DOT__c);
    vlSelfRef.tb_a2o_render__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_render__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_render__DOT__chk__23__cond)))))) {
        vlSelfRef.tb_a2o_render__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_render__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_render__DOT__chk__23__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.tb_a2o_render__DOT__game_cell = 5U;
    vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__24__y = 0x0000008eU;
    vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__24__x = 0x00000176U;
    __Vtask_tb_a2o_render__DOT__sample__24__c = 0;
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS12 
        = (0x000003ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__24__x);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.addForce(0U, 9U, 
                                                                         &(vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS12), 0U);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS12 
        = (0x000001ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__24__y);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.addForce(0U, 8U, 
                                                                        &(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS12), 0U);
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_render.sv", 
                                         45);
    __Vtask_tb_a2o_render__DOT__sample__24__c = vlSelfRef.tb_a2o_render__DOT__rgb_out;
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x 
        = vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x));
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.release(0U, 9U);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y 
        = vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y));
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.release(0U, 8U);
    tb_a2o_render__DOT__c = __Vtask_tb_a2o_render__DOT__sample__24__c;
    vlSelfRef.__Vtask_tb_a2o_render__DOT__chk__25__what = "cell5 focused = SELECT"s;
    __Vtask_tb_a2o_render__DOT__chk__25__cond = (0x00506d61U 
                                                 == tb_a2o_render__DOT__c);
    vlSelfRef.tb_a2o_render__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_render__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_render__DOT__chk__25__cond)))))) {
        vlSelfRef.tb_a2o_render__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_render__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_render__DOT__chk__25__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.tb_a2o_render__DOT__game_page = 0U;
    vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__26__y = 0x0000007cU;
    vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__26__x = 0x00000068U;
    __Vtask_tb_a2o_render__DOT__sample__26__c = 0;
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS13 
        = (0x000003ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__26__x);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.addForce(0U, 9U, 
                                                                         &(vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS13), 0U);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS13 
        = (0x000001ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__26__y);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.addForce(0U, 8U, 
                                                                        &(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS13), 0U);
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_render.sv", 
                                         45);
    __Vtask_tb_a2o_render__DOT__sample__26__c = vlSelfRef.tb_a2o_render__DOT__rgb_out;
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x 
        = vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x));
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.release(0U, 9U);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y 
        = vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y));
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.release(0U, 8U);
    tb_a2o_render__DOT__c = __Vtask_tb_a2o_render__DOT__sample__26__c;
    vlSelfRef.__Vtask_tb_a2o_render__DOT__chk__27__what = "game off: no game SELECT"s;
    __Vtask_tb_a2o_render__DOT__chk__27__cond = (0x00506d61U 
                                                 != tb_a2o_render__DOT__c);
    vlSelfRef.tb_a2o_render__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_render__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_render__DOT__chk__27__cond)))))) {
        vlSelfRef.tb_a2o_render__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_render__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_render__DOT__chk__27__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.tb_a2o_render__DOT__game_page = 1U;
    vlSelfRef.tb_a2o_render__DOT__game_cell = 0U;
    vlSelfRef.tb_a2o_render__DOT__game_cmd_key2_b[0U] = 0U;
    vlSelfRef.tb_a2o_render__DOT__game_cmd_key2_b[1U] = 0U;
    vlSelfRef.tb_a2o_render__DOT__game_cmd_key2_b[2U] = 0U;
    vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__28__y = 0x0000008dU;
    vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__28__x = 0x000001c2U;
    __Vtask_tb_a2o_render__DOT__sample__28__c = 0;
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS14 
        = (0x000003ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__28__x);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.addForce(0U, 9U, 
                                                                         &(vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS14), 0U);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS14 
        = (0x000001ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__28__y);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.addForce(0U, 8U, 
                                                                        &(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS14), 0U);
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_render.sv", 
                                         45);
    __Vtask_tb_a2o_render__DOT__sample__28__c = vlSelfRef.tb_a2o_render__DOT__rgb_out;
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x 
        = vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x));
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.release(0U, 9U);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y 
        = vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y));
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.release(0U, 8U);
    tb_a2o_render__DOT__c = __Vtask_tb_a2o_render__DOT__sample__28__c;
    vlSelfRef.__Vtask_tb_a2o_render__DOT__chk__29__what = "single-key cell5: badge glyph = TXT"s;
    __Vtask_tb_a2o_render__DOT__chk__29__cond = (0x00f2eee2U 
                                                 == tb_a2o_render__DOT__c);
    vlSelfRef.tb_a2o_render__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_render__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_render__DOT__chk__29__cond)))))) {
        vlSelfRef.tb_a2o_render__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_render__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_render__DOT__chk__29__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__30__y = 0x0000008dU;
    vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__30__x = 0x0000014fU;
    __Vtask_tb_a2o_render__DOT__sample__30__c = 0;
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS15 
        = (0x000003ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__30__x);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.addForce(0U, 9U, 
                                                                         &(vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS15), 0U);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS15 
        = (0x000001ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__30__y);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.addForce(0U, 8U, 
                                                                        &(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS15), 0U);
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_render.sv", 
                                         45);
    __Vtask_tb_a2o_render__DOT__sample__30__c = vlSelfRef.tb_a2o_render__DOT__rgb_out;
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x 
        = vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x));
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.release(0U, 9U);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y 
        = vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y));
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.release(0U, 8U);
    tb_a2o_render__DOT__c = __Vtask_tb_a2o_render__DOT__sample__30__c;
    vlSelfRef.__Vtask_tb_a2o_render__DOT__chk__31__what = "cell5 label = TXT"s;
    __Vtask_tb_a2o_render__DOT__chk__31__cond = (0x00f2eee2U 
                                                 == tb_a2o_render__DOT__c);
    vlSelfRef.tb_a2o_render__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_render__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_render__DOT__chk__31__cond)))))) {
        vlSelfRef.tb_a2o_render__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_render__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_render__DOT__chk__31__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.tb_a2o_render__DOT__game_cmd_key2_b[1U] 
        = (0x00004200U | (0xffff00ffU & vlSelfRef.tb_a2o_render__DOT__game_cmd_key2_b[1U]));
    vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__32__y = 0x0000008dU;
    vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__32__x = 0x000001c2U;
    __Vtask_tb_a2o_render__DOT__sample__32__c = 0;
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS16 
        = (0x000003ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__32__x);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.addForce(0U, 9U, 
                                                                         &(vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS16), 0U);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS16 
        = (0x000001ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__32__y);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.addForce(0U, 8U, 
                                                                        &(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS16), 0U);
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_render.sv", 
                                         45);
    __Vtask_tb_a2o_render__DOT__sample__32__c = vlSelfRef.tb_a2o_render__DOT__rgb_out;
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x 
        = vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x));
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.release(0U, 9U);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y 
        = vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y));
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.release(0U, 8U);
    tb_a2o_render__DOT__c = __Vtask_tb_a2o_render__DOT__sample__32__c;
    vlSelfRef.__Vtask_tb_a2o_render__DOT__chk__33__what = "two-key cell5: badge hidden (KEY body)"s;
    __Vtask_tb_a2o_render__DOT__chk__33__cond = (0x00343633U 
                                                 == tb_a2o_render__DOT__c);
    vlSelfRef.tb_a2o_render__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_render__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_render__DOT__chk__33__cond)))))) {
        vlSelfRef.tb_a2o_render__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_render__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_render__DOT__chk__33__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__34__y = 0x0000008dU;
    vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__34__x = 0x0000014fU;
    __Vtask_tb_a2o_render__DOT__sample__34__c = 0;
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS17 
        = (0x000003ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__34__x);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.addForce(0U, 9U, 
                                                                         &(vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS17), 0U);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS17 
        = (0x000001ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__34__y);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.addForce(0U, 8U, 
                                                                        &(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS17), 0U);
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_render.sv", 
                                         45);
    __Vtask_tb_a2o_render__DOT__sample__34__c = vlSelfRef.tb_a2o_render__DOT__rgb_out;
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x 
        = vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x));
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.release(0U, 9U);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y 
        = vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y));
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.release(0U, 8U);
    tb_a2o_render__DOT__c = __Vtask_tb_a2o_render__DOT__sample__34__c;
    vlSelfRef.__Vtask_tb_a2o_render__DOT__chk__35__what = "two-key cell5: label still TXT"s;
    __Vtask_tb_a2o_render__DOT__chk__35__cond = (0x00f2eee2U 
                                                 == tb_a2o_render__DOT__c);
    vlSelfRef.tb_a2o_render__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_render__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_render__DOT__chk__35__cond)))))) {
        vlSelfRef.tb_a2o_render__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_render__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_render__DOT__chk__35__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.tb_a2o_render__DOT__game_cmd_key2_b[0U] = 0U;
    vlSelfRef.tb_a2o_render__DOT__game_cmd_key2_b[1U] = 0U;
    vlSelfRef.tb_a2o_render__DOT__game_cmd_key2_b[2U] = 0U;
    if ((0U == vlSelfRef.tb_a2o_render__DOT__nfail)) {
        VL_WRITEF_NX("TB: A2O-RENDER PASS (nfail=%0d checks=%0d)\n",2
                     , '~',32,vlSelfRef.tb_a2o_render__DOT__nfail
                     , '~',32,vlSelfRef.tb_a2o_render__DOT__ncheck);
    } else {
        VL_WRITEF_NX("TB: A2O-RENDER FAIL (nfail=%0d checks=%0d)\n",2
                     , '~',32,vlSelfRef.tb_a2o_render__DOT__nfail
                     , '~',32,vlSelfRef.tb_a2o_render__DOT__ncheck);
    }
    VL_FINISH_MT("verilog/tb\\tb_a2o_render.sv", 115, "");
    co_return;
}

VlCoroutine Vtb_a2o_render___024root___eval_initial__TOP__Vtiming__1(Vtb_a2o_render___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_render___024root___eval_initial__TOP__Vtiming__1\n"); );
    Vtb_a2o_render__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    co_await vlSelfRef.__VdlySched.delay(0x000000012a05f200ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_render.sv", 
                                         117);
    VL_WRITEF_NX("TB: A2O-RENDER FAIL (watchdog)\n",0);
    VL_FINISH_MT("verilog/tb\\tb_a2o_render.sv", 117, "");
    co_return;
}

VlCoroutine Vtb_a2o_render___024root___eval_initial__TOP__Vtiming__2(Vtb_a2o_render___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_render___024root___eval_initial__TOP__Vtiming__2\n"); );
    Vtb_a2o_render__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    while (VL_LIKELY(!vlSymsp->_vm_contextp__->gotFinish())) {
        co_await vlSelfRef.__VdlySched.delay(0x000000000000886aULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_render.sv", 
                                             8);
        vlSelfRef.tb_a2o_render__DOT__clk = (1U & (~ (IData)(vlSelfRef.tb_a2o_render__DOT__clk)));
    }
    co_return;
}

void Vtb_a2o_render___024root___eval_triggers_ext__act(Vtb_a2o_render___024root* vlSelf, const VlUnpacked<QData/*63:0*/, 2> &latched) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_render___024root___eval_triggers_ext__act\n"); );
    Vtb_a2o_render__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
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

bool Vtb_a2o_render___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 2> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_render___024root___trigger_anySet__act\n"); );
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

void Vtb_a2o_render___024root___act_comb__TOP__0(Vtb_a2o_render___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_render___024root___act_comb__TOP__0\n"); );
    Vtb_a2o_render__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS0 
        = (0x000001ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__0__y);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.touch();
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS1 
        = (0x000001ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__2__y);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.touch();
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS2 
        = (0x000001ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__4__y);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.touch();
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS3 
        = (0x000001ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__6__y);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.touch();
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS4 
        = (0x000001ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__8__y);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.touch();
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS5 
        = (0x000001ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__10__y);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.touch();
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS6 
        = (0x000001ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__12__y);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.touch();
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS7 
        = (0x000001ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__14__y);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.touch();
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS8 
        = (0x000001ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__16__y);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.touch();
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS9 
        = (0x000001ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__18__y);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.touch();
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS10 
        = (0x000001ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__20__y);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.touch();
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS11 
        = (0x000001ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__22__y);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.touch();
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS12 
        = (0x000001ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__24__y);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.touch();
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS13 
        = (0x000001ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__26__y);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.touch();
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS14 
        = (0x000001ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__28__y);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.touch();
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS15 
        = (0x000001ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__30__y);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.touch();
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS16 
        = (0x000001ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__32__y);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.touch();
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS17 
        = (0x000001ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__34__y);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.touch();
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS0 
        = (0x000003ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__0__x);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.touch();
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS1 
        = (0x000003ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__2__x);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.touch();
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS2 
        = (0x000003ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__4__x);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.touch();
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS3 
        = (0x000003ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__6__x);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.touch();
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS4 
        = (0x000003ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__8__x);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.touch();
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS5 
        = (0x000003ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__10__x);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.touch();
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS6 
        = (0x000003ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__12__x);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.touch();
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS7 
        = (0x000003ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__14__x);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.touch();
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS8 
        = (0x000003ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__16__x);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.touch();
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS9 
        = (0x000003ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__18__x);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.touch();
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS10 
        = (0x000003ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__20__x);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.touch();
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS11 
        = (0x000003ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__22__x);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.touch();
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS12 
        = (0x000003ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__24__x);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.touch();
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS13 
        = (0x000003ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__26__x);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.touch();
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS14 
        = (0x000003ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__28__x);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.touch();
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS15 
        = (0x000003ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__30__x);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.touch();
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS16 
        = (0x000003ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__32__x);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.touch();
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS17 
        = (0x000003ffU & vlSelfRef.__Vtask_tb_a2o_render__DOT__sample__34__x);
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.touch();
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x 
        = vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x));
}

extern const VlWide<20>/*639:0*/ Vtb_a2o_render__ConstPool__CONST_h0c7e2d64_0;
extern const VlUnpacked<SData/*9:0*/, 10> Vtb_a2o_render__ConstPool__TABLE_h5a464ada_0;
extern const VlWide<16>/*511:0*/ Vtb_a2o_render__ConstPool__CONST_h56f7134d_0;
extern const VlUnpacked<IData/*23:0*/, 8> Vtb_a2o_render__ConstPool__TABLE_hcae29695_0;
extern const VlWide<26>/*831:0*/ Vtb_a2o_render__ConstPool__CONST_ha43f0273_0;
extern const VlWide<24>/*767:0*/ Vtb_a2o_render__ConstPool__CONST_h28073b5a_0;
extern const VlUnpacked<CData/*7:0*/, 13> Vtb_a2o_render__ConstPool__TABLE_hd9278b68_0;
extern const VlUnpacked<CData/*7:0*/, 13> Vtb_a2o_render__ConstPool__TABLE_h56d09cf6_0;
extern const VlUnpacked<CData/*7:0*/, 13> Vtb_a2o_render__ConstPool__TABLE_h94812359_0;
extern const VlUnpacked<CData/*7:0*/, 12> Vtb_a2o_render__ConstPool__TABLE_hec430cdd_0;
extern const VlWide<8>/*255:0*/ Vtb_a2o_render__ConstPool__CONST_hcad9ca82_0;
extern const VlUnpacked<CData/*7:0*/, 4> Vtb_a2o_render__ConstPool__TABLE_h377dfdb7_0;
extern const VlUnpacked<CData/*7:0*/, 4> Vtb_a2o_render__ConstPool__TABLE_h3c2d2cfc_0;
extern const VlUnpacked<CData/*7:0*/, 4> Vtb_a2o_render__ConstPool__TABLE_h4ab47f75_0;
extern const VlUnpacked<CData/*7:0*/, 4> Vtb_a2o_render__ConstPool__TABLE_he7a41c67_0;
extern const VlUnpacked<CData/*7:0*/, 4> Vtb_a2o_render__ConstPool__TABLE_h017e8601_0;
extern const VlWide<10>/*319:0*/ Vtb_a2o_render__ConstPool__CONST_hb4617e49_0;
extern const VlUnpacked<CData/*7:0*/, 5> Vtb_a2o_render__ConstPool__TABLE_h65facfda_0;
extern const VlUnpacked<CData/*7:0*/, 4> Vtb_a2o_render__ConstPool__TABLE_hd44c1dd2_0;
extern const VlWide<10>/*319:0*/ Vtb_a2o_render__ConstPool__CONST_h4e0cf568_0;
extern const VlUnpacked<CData/*7:0*/, 5> Vtb_a2o_render__ConstPool__TABLE_h0f510cdb_0;

void Vtb_a2o_render___024root___act_comb__TOP__1(Vtb_a2o_render___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_render___024root___act_comb__TOP__1\n"); );
    Vtb_a2o_render__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ tb_a2o_render__DOT__font_alternate;
    tb_a2o_render__DOT__font_alternate = 0;
    SData/*9:0*/ tb_a2o_render__DOT__dut__DOT__key_left;
    tb_a2o_render__DOT__dut__DOT__key_left = 0;
    SData/*8:0*/ tb_a2o_render__DOT__dut__DOT__key_top;
    tb_a2o_render__DOT__dut__DOT__key_top = 0;
    CData/*7:0*/ tb_a2o_render__DOT__dut__DOT__key_width;
    tb_a2o_render__DOT__dut__DOT__key_width = 0;
    CData/*5:0*/ tb_a2o_render__DOT__dut__DOT__key_height;
    tb_a2o_render__DOT__dut__DOT__key_height = 0;
    CData/*2:0*/ tb_a2o_render__DOT__dut__DOT__text_length;
    tb_a2o_render__DOT__dut__DOT__text_length = 0;
    SData/*9:0*/ tb_a2o_render__DOT__dut__DOT__text_left;
    tb_a2o_render__DOT__dut__DOT__text_left = 0;
    CData/*3:0*/ tb_a2o_render__DOT__dut__DOT__text_slot;
    tb_a2o_render__DOT__dut__DOT__text_slot = 0;
    CData/*2:0*/ tb_a2o_render__DOT__dut__DOT__glyph_column;
    tb_a2o_render__DOT__dut__DOT__glyph_column = 0;
    CData/*3:0*/ tb_a2o_render__DOT__dut__DOT__glyph_y;
    tb_a2o_render__DOT__dut__DOT__glyph_y = 0;
    SData/*8:0*/ tb_a2o_render__DOT__dut__DOT__panel_y;
    tb_a2o_render__DOT__dut__DOT__panel_y = 0;
    CData/*4:0*/ tb_a2o_render__DOT__dut__DOT__badge_x;
    tb_a2o_render__DOT__dut__DOT__badge_x = 0;
    CData/*4:0*/ tb_a2o_render__DOT__dut__DOT__badge_y;
    tb_a2o_render__DOT__dut__DOT__badge_y = 0;
    CData/*2:0*/ tb_a2o_render__DOT__dut__DOT__pixel_row;
    tb_a2o_render__DOT__dut__DOT__pixel_row = 0;
    CData/*3:0*/ tb_a2o_render__DOT__dut__DOT__pixel_col;
    tb_a2o_render__DOT__dut__DOT__pixel_col = 0;
    CData/*0:0*/ tb_a2o_render__DOT__dut__DOT__key_pixel;
    tb_a2o_render__DOT__dut__DOT__key_pixel = 0;
    CData/*0:0*/ tb_a2o_render__DOT__dut__DOT__key_shadow_pixel;
    tb_a2o_render__DOT__dut__DOT__key_shadow_pixel = 0;
    CData/*0:0*/ tb_a2o_render__DOT__dut__DOT__badge_pixel;
    tb_a2o_render__DOT__dut__DOT__badge_pixel = 0;
    IData/*23:0*/ tb_a2o_render__DOT__dut__DOT__badge_color;
    tb_a2o_render__DOT__dut__DOT__badge_color = 0;
    IData/*23:0*/ tb_a2o_render__DOT__dut__DOT__overlay_color;
    tb_a2o_render__DOT__dut__DOT__overlay_color = 0;
    CData/*0:0*/ tb_a2o_render__DOT__dut__DOT__panel_pixel;
    tb_a2o_render__DOT__dut__DOT__panel_pixel = 0;
    CData/*0:0*/ tb_a2o_render__DOT__dut__DOT__border_pixel;
    tb_a2o_render__DOT__dut__DOT__border_pixel = 0;
    CData/*0:0*/ tb_a2o_render__DOT__dut__DOT__well_pixel;
    tb_a2o_render__DOT__dut__DOT__well_pixel = 0;
    CData/*0:0*/ tb_a2o_render__DOT__dut__DOT__separator_pixel;
    tb_a2o_render__DOT__dut__DOT__separator_pixel = 0;
    CData/*0:0*/ tb_a2o_render__DOT__dut__DOT__selected_pixel;
    tb_a2o_render__DOT__dut__DOT__selected_pixel = 0;
    CData/*0:0*/ tb_a2o_render__DOT__dut__DOT__latched_pixel;
    tb_a2o_render__DOT__dut__DOT__latched_pixel = 0;
    CData/*0:0*/ tb_a2o_render__DOT__dut__DOT__glyph_pixel;
    tb_a2o_render__DOT__dut__DOT__glyph_pixel = 0;
    CData/*0:0*/ tb_a2o_render__DOT__dut__DOT__glyph_inactive;
    tb_a2o_render__DOT__dut__DOT__glyph_inactive = 0;
    CData/*0:0*/ tb_a2o_render__DOT__dut__DOT__label_pixel;
    tb_a2o_render__DOT__dut__DOT__label_pixel = 0;
    CData/*0:0*/ tb_a2o_render__DOT__dut__DOT__on_light_pixel;
    tb_a2o_render__DOT__dut__DOT__on_light_pixel = 0;
    CData/*0:0*/ tb_a2o_render__DOT__dut__DOT__on_light_border_pixel;
    tb_a2o_render__DOT__dut__DOT__on_light_border_pixel = 0;
    CData/*0:0*/ tb_a2o_render__DOT__dut__DOT__on_light_lit_pixel;
    tb_a2o_render__DOT__dut__DOT__on_light_lit_pixel = 0;
    CData/*7:0*/ tb_a2o_render__DOT__dut__DOT__requested_character;
    tb_a2o_render__DOT__dut__DOT__requested_character = 0;
    CData/*7:0*/ tb_a2o_render__DOT__dut__DOT__game_key_sel;
    tb_a2o_render__DOT__dut__DOT__game_key_sel = 0;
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
    IData/*31:0*/ __Vtemp_16;
    IData/*31:0*/ __Vtemp_17;
    IData/*31:0*/ __Vtemp_18;
    IData/*31:0*/ __Vtemp_19;
    IData/*31:0*/ __Vtemp_20;
    IData/*31:0*/ __Vtemp_21;
    IData/*31:0*/ __Vtemp_22;
    IData/*31:0*/ __Vtemp_23;
    IData/*31:0*/ __Vtemp_24;
    IData/*31:0*/ __Vtemp_25;
    IData/*31:0*/ __Vtemp_26;
    IData/*31:0*/ __Vtemp_27;
    // Body
    tb_a2o_render__DOT__dut__DOT__key_pixel = 0U;
    tb_a2o_render__DOT__dut__DOT__key_shadow_pixel = 0U;
    tb_a2o_render__DOT__dut__DOT__badge_pixel = 0U;
    tb_a2o_render__DOT__dut__DOT__badge_color = 0x00343633U;
    tb_a2o_render__DOT__dut__DOT__overlay_color = 0x00d0c4b1U;
    tb_a2o_render__DOT__dut__DOT__panel_pixel = 0U;
    tb_a2o_render__DOT__dut__DOT__border_pixel = 0U;
    tb_a2o_render__DOT__dut__DOT__well_pixel = 0U;
    tb_a2o_render__DOT__dut__DOT__separator_pixel = 0U;
    tb_a2o_render__DOT__dut__DOT__selected_pixel = 0U;
    tb_a2o_render__DOT__dut__DOT__latched_pixel = 0U;
    tb_a2o_render__DOT__dut__DOT__glyph_pixel = 0U;
    tb_a2o_render__DOT__dut__DOT__glyph_inactive = 0U;
    tb_a2o_render__DOT__dut__DOT__label_pixel = 0U;
    tb_a2o_render__DOT__dut__DOT__on_light_pixel = 0U;
    tb_a2o_render__DOT__dut__DOT__on_light_border_pixel = 0U;
    tb_a2o_render__DOT__dut__DOT__on_light_lit_pixel = 0U;
    tb_a2o_render__DOT__font_alternate = 0U;
    tb_a2o_render__DOT__dut__DOT__requested_character = 0U;
    tb_a2o_render__DOT__dut__DOT__game_key_sel = 0U;
    tb_a2o_render__DOT__dut__DOT__pixel_row = 0U;
    tb_a2o_render__DOT__dut__DOT__pixel_col = 0U;
    tb_a2o_render__DOT__dut__DOT__key_left = 0U;
    tb_a2o_render__DOT__dut__DOT__key_top = 0U;
    tb_a2o_render__DOT__dut__DOT__key_width = 0U;
    tb_a2o_render__DOT__dut__DOT__key_height = 0U;
    tb_a2o_render__DOT__dut__DOT__text_length = 0U;
    tb_a2o_render__DOT__dut__DOT__text_left = 0U;
    tb_a2o_render__DOT__dut__DOT__text_slot = 0U;
    tb_a2o_render__DOT__dut__DOT__glyph_column = 0U;
    tb_a2o_render__DOT__dut__DOT__glyph_y = 0U;
    tb_a2o_render__DOT__dut__DOT__badge_x = 0U;
    tb_a2o_render__DOT__dut__DOT__badge_y = 0U;
    tb_a2o_render__DOT__dut__DOT__panel_y = 0x005eU;
    if (((((((~ (IData)(vlSelfRef.tb_a2o_render__DOT__hblank)) 
             & (~ (IData)(vlSelfRef.tb_a2o_render__DOT__vblank))) 
            & (4U <= (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x))) 
           & (0x022cU > (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x))) 
          & (0x005eU <= vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)))) 
         & (0x00c0U > vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y))))) {
        tb_a2o_render__DOT__dut__DOT__panel_pixel = 
            (((((5U <= (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)) 
                & (0x022bU > (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x))) 
               & (vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                  >= ((IData)(1U) + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y)))) 
              & (vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                 < ((IData)(0x00000061U) + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y)))) 
             & (~ ((((vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                      == ((IData)(1U) + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y))) 
                     | (vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                        == ((IData)(0x00000060U) + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y)))) 
                    & ((0x000aU > (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)) 
                       | (0x0227U <= (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)))) 
                   | (((vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                        == ((IData)(2U) + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y))) 
                       | (vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                          == ((IData)(0x0000005fU) 
                              + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y)))) 
                      & ((5U == (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)) 
                         | (0x022aU == (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)))))));
        vlSelfRef.tb_a2o_render__DOT__dut__DOT____VlemCall_0__horizontal_edge 
            = (5U == (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x));
        vlSelfRef.tb_a2o_render__DOT__dut__DOT____VlemCall_1__horizontal_edge 
            = (0x022aU == (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x));
        tb_a2o_render__DOT__dut__DOT__border_pixel 
            = ((IData)(tb_a2o_render__DOT__dut__DOT__panel_pixel) 
               & ((((vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                     == ((IData)(1U) + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y))) 
                    | (vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                       == ((IData)(0x00000060U) + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y)))) 
                   | (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT____VlemCall_0__horizontal_edge)) 
                  | (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT____VlemCall_1__horizontal_edge)));
        tb_a2o_render__DOT__dut__DOT__well_pixel = 
            (((((IData)(tb_a2o_render__DOT__dut__DOT__panel_pixel) 
                & (0x000fU <= (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x))) 
               & (0x01ebU > (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x))) 
              & (vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                 >= ((IData)(6U) + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y)))) 
             & (vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                < ((IData)(0x0000005aU) + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y))));
        tb_a2o_render__DOT__dut__DOT__separator_pixel 
            = ((IData)(tb_a2o_render__DOT__dut__DOT__well_pixel) 
               & ((((vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                     == ((IData)(0x00000016U) + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y))) 
                    | (vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                       == ((IData)(0x00000027U) + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y)))) 
                   | (vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                      == ((IData)(0x00000038U) + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y)))) 
                  | (vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                     == ((IData)(0x00000049U) + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y)))));
        if (((((0x01f7U <= (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)) 
               & (0x021fU > (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x))) 
              & (vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                 >= ((IData)(0x00000047U) + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y)))) 
             & (vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                < ((IData)(0x0000005bU) + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y))))) {
            tb_a2o_render__DOT__dut__DOT__badge_x = 
                (0x0000001fU & ((((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
                                  - (IData)(4U)) - (IData)(0x000001f3U)) 
                                >> 1U));
            tb_a2o_render__DOT__dut__DOT__badge_y = 
                (0x0000001fU & ((vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                                 - (IData)(tb_a2o_render__DOT__dut__DOT__panel_y)) 
                                - (IData)(7U)));
            tb_a2o_render__DOT__dut__DOT__badge_pixel 
                = (1U & (~ (((0U == (IData)(tb_a2o_render__DOT__dut__DOT__badge_x)) 
                             | (0x13U == (IData)(tb_a2o_render__DOT__dut__DOT__badge_x))) 
                            & ((0U == (IData)(tb_a2o_render__DOT__dut__DOT__badge_y)) 
                               | (0x13U == (IData)(tb_a2o_render__DOT__dut__DOT__badge_y))))));
            tb_a2o_render__DOT__dut__DOT__badge_color 
                = (((0U == (IData)(tb_a2o_render__DOT__dut__DOT__badge_y)) 
                    | (0U == (IData)(tb_a2o_render__DOT__dut__DOT__badge_x)))
                    ? 0x0020211fU : (((0x13U == (IData)(tb_a2o_render__DOT__dut__DOT__badge_y)) 
                                      | (0x13U == (IData)(tb_a2o_render__DOT__dut__DOT__badge_x)))
                                      ? 0x005b5d57U
                                      : 0x00343633U));
            vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_pixel__38__y 
                = (0x0000003fU & ((IData)(tb_a2o_render__DOT__dut__DOT__badge_y) 
                                  - (IData)(7U)));
            vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_pixel__38__x 
                = (0x0000003fU & ((IData)(tb_a2o_render__DOT__dut__DOT__badge_x) 
                                  - (IData)(6U)));
            vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_row__39__row 
                = (0x0000000fU & (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_pixel__38__y));
            __Vtemp_1 = VL_MATCHMASKED_I(32, (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_row__39__row), Vtb_a2o_render__ConstPool__CONST_h0c7e2d64_0);
            vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_row__39__Vfuncout 
                = Vtb_a2o_render__ConstPool__TABLE_h5a464ada_0
                [__Vtemp_1];
            vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_pixel__38__row_bits 
                = vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_row__39__Vfuncout;
            vlSelfRef.tb_a2o_render__DOT__dut__DOT____VlemCall_2__badge_logo_pixel 
                = ((((VL_LTES_III(32, 0U, VL_EXTENDS_II(32,6, (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_pixel__38__x))) 
                      & VL_GTS_III(32, 0x0000000aU, 
                                   VL_EXTENDS_II(32,6, (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_pixel__38__x)))) 
                     & VL_LTES_III(32, 0U, VL_EXTENDS_II(32,6, (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_pixel__38__y)))) 
                    & VL_GTS_III(32, 9U, VL_EXTENDS_II(32,6, (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_pixel__38__y)))) 
                   & ((9U >= (0x0000000fU & ((IData)(9U) 
                                             - VL_EXTENDS_II(4,6, (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_pixel__38__x))))) 
                      && (1U & ((IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_pixel__38__row_bits) 
                                >> (0x0000000fU & ((IData)(9U) 
                                                   - 
                                                   VL_EXTENDS_II(4,6, (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_pixel__38__x))))))));
            if (vlSelfRef.tb_a2o_render__DOT__dut__DOT____VlemCall_2__badge_logo_pixel) {
                tb_a2o_render__DOT__dut__DOT__badge_color = 0x00161715U;
            }
            vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_pixel__40__y 
                = (0x0000003fU & ((IData)(tb_a2o_render__DOT__dut__DOT__badge_y) 
                                  - (IData)(6U)));
            vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_pixel__40__x 
                = (0x0000003fU & ((IData)(tb_a2o_render__DOT__dut__DOT__badge_x) 
                                  - (IData)(5U)));
            vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_row__41__row 
                = (0x0000000fU & (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_pixel__40__y));
            __Vtemp_2 = VL_MATCHMASKED_I(32, (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_row__41__row), Vtb_a2o_render__ConstPool__CONST_h0c7e2d64_0);
            vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_row__41__Vfuncout 
                = Vtb_a2o_render__ConstPool__TABLE_h5a464ada_0
                [__Vtemp_2];
            vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_pixel__40__row_bits 
                = vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_row__41__Vfuncout;
            vlSelfRef.tb_a2o_render__DOT__dut__DOT____VlemCall_3__badge_logo_pixel 
                = ((((VL_LTES_III(32, 0U, VL_EXTENDS_II(32,6, (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_pixel__40__x))) 
                      & VL_GTS_III(32, 0x0000000aU, 
                                   VL_EXTENDS_II(32,6, (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_pixel__40__x)))) 
                     & VL_LTES_III(32, 0U, VL_EXTENDS_II(32,6, (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_pixel__40__y)))) 
                    & VL_GTS_III(32, 9U, VL_EXTENDS_II(32,6, (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_pixel__40__y)))) 
                   & ((9U >= (0x0000000fU & ((IData)(9U) 
                                             - VL_EXTENDS_II(4,6, (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_pixel__40__x))))) 
                      && (1U & ((IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_pixel__40__row_bits) 
                                >> (0x0000000fU & ((IData)(9U) 
                                                   - 
                                                   VL_EXTENDS_II(4,6, (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_pixel__40__x))))))));
            if (vlSelfRef.tb_a2o_render__DOT__dut__DOT____VlemCall_3__badge_logo_pixel) {
                __Vtemp_3 = VL_MATCHMASKED_I(32, (IData)(tb_a2o_render__DOT__dut__DOT__badge_y), Vtb_a2o_render__ConstPool__CONST_h56f7134d_0);
                tb_a2o_render__DOT__dut__DOT__badge_color 
                    = Vtb_a2o_render__ConstPool__TABLE_hcae29695_0
                    [__Vtemp_3];
            }
            if ((((4U == (IData)(tb_a2o_render__DOT__dut__DOT__badge_y)) 
                  & ((0x0bU == (IData)(tb_a2o_render__DOT__dut__DOT__badge_x)) 
                     | (0x0cU == (IData)(tb_a2o_render__DOT__dut__DOT__badge_x)))) 
                 | ((5U == (IData)(tb_a2o_render__DOT__dut__DOT__badge_y)) 
                    & (0x0bU == (IData)(tb_a2o_render__DOT__dut__DOT__badge_x))))) {
                tb_a2o_render__DOT__dut__DOT__badge_color = 0x0063c65aU;
            }
        }
        if (vlSelfRef.tb_a2o_render__DOT__game_page) {
            tb_a2o_render__DOT__dut__DOT__key_height = 0x10U;
            if (((vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                  >= (0x000001ffU & ((IData)(7U) + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y)))) 
                 & (vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                    < (0x000001ffU & ((IData)(0x0013U) 
                                      + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y)))))) {
                tb_a2o_render__DOT__dut__DOT__pixel_row = 3U;
                tb_a2o_render__DOT__dut__DOT__pixel_col = 3U;
                tb_a2o_render__DOT__dut__DOT__key_top 
                    = (0x000001ffU & ((IData)(7U) + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y)));
            } else if (((vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                         >= (0x000001ffU & ((IData)(0x004cU) 
                                            + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y)))) 
                        & (vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                           < (0x000001ffU & ((IData)(0x0058U) 
                                             + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y)))))) {
                tb_a2o_render__DOT__dut__DOT__pixel_row = 3U;
                tb_a2o_render__DOT__dut__DOT__key_top 
                    = (0x000001ffU & ((IData)(0x004cU) 
                                      + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y)));
                tb_a2o_render__DOT__dut__DOT__key_height = 0x0cU;
                if (((0x00a8U <= (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)) 
                     & (0x00deU > (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)))) {
                    tb_a2o_render__DOT__dut__DOT__pixel_col = 0U;
                    tb_a2o_render__DOT__dut__DOT__key_left = 0x00a8U;
                    tb_a2o_render__DOT__dut__DOT__key_width = 0x36U;
                    tb_a2o_render__DOT__dut__DOT__key_pixel = 1U;
                } else if (((0x00e2U <= (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)) 
                            & (0x011aU > (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)))) {
                    tb_a2o_render__DOT__dut__DOT__pixel_col = 1U;
                    tb_a2o_render__DOT__dut__DOT__key_left = 0x00e2U;
                    tb_a2o_render__DOT__dut__DOT__key_width = 0x38U;
                    tb_a2o_render__DOT__dut__DOT__key_pixel = 1U;
                } else if (((0x011eU <= (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)) 
                            & (0x0154U > (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)))) {
                    tb_a2o_render__DOT__dut__DOT__pixel_col = 2U;
                    tb_a2o_render__DOT__dut__DOT__key_left = 0x011eU;
                    tb_a2o_render__DOT__dut__DOT__key_width = 0x36U;
                    tb_a2o_render__DOT__dut__DOT__key_pixel = 1U;
                }
                tb_a2o_render__DOT__dut__DOT__selected_pixel 
                    = ((IData)(tb_a2o_render__DOT__dut__DOT__key_pixel) 
                       & ((((9U == (IData)(vlSelfRef.tb_a2o_render__DOT__game_cell)) 
                            & (0U == (IData)(tb_a2o_render__DOT__dut__DOT__pixel_col))) 
                           | ((0x0aU == (IData)(vlSelfRef.tb_a2o_render__DOT__game_cell)) 
                              & (1U == (IData)(tb_a2o_render__DOT__dut__DOT__pixel_col)))) 
                          | ((0x0bU == (IData)(vlSelfRef.tb_a2o_render__DOT__game_cell)) 
                             & (2U == (IData)(tb_a2o_render__DOT__dut__DOT__pixel_col)))));
            }
            if (((vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                  >= (0x000001ffU & ((IData)(0x0016U) 
                                     + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y)))) 
                 & (vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                    < (0x000001ffU & ((IData)(0x004cU) 
                                      + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y)))))) {
                if ((vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                     < (0x000001ffU & ((IData)(0x0028U) 
                                       + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y))))) {
                    tb_a2o_render__DOT__dut__DOT__pixel_row = 0U;
                    tb_a2o_render__DOT__dut__DOT__key_top 
                        = (0x000001ffU & ((IData)(0x0017U) 
                                          + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y)));
                } else if ((vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                            < (0x000001ffU & ((IData)(0x003aU) 
                                              + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y))))) {
                    tb_a2o_render__DOT__dut__DOT__pixel_row = 1U;
                    tb_a2o_render__DOT__dut__DOT__key_top 
                        = (0x000001ffU & ((IData)(0x0029U) 
                                          + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y)));
                } else {
                    tb_a2o_render__DOT__dut__DOT__pixel_row = 2U;
                    tb_a2o_render__DOT__dut__DOT__key_top 
                        = (0x000001ffU & ((IData)(0x003bU) 
                                          + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y)));
                }
                tb_a2o_render__DOT__dut__DOT__key_height = 0x0fU;
                if (((0x0027U <= (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)) 
                     & (0x00b1U > (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)))) {
                    tb_a2o_render__DOT__dut__DOT__pixel_col = 0U;
                    tb_a2o_render__DOT__dut__DOT__key_left = 0x0027U;
                    tb_a2o_render__DOT__dut__DOT__key_width = 0x8aU;
                } else if (((0x00b8U <= (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)) 
                            & (0x0142U > (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)))) {
                    tb_a2o_render__DOT__dut__DOT__pixel_col = 1U;
                    tb_a2o_render__DOT__dut__DOT__key_left = 0x00b8U;
                    tb_a2o_render__DOT__dut__DOT__key_width = 0x8aU;
                } else if (((0x0149U <= (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)) 
                            & (0x01d3U > (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)))) {
                    tb_a2o_render__DOT__dut__DOT__pixel_col = 2U;
                    tb_a2o_render__DOT__dut__DOT__key_left = 0x0149U;
                    tb_a2o_render__DOT__dut__DOT__key_width = 0x8aU;
                }
                tb_a2o_render__DOT__dut__DOT__key_pixel 
                    = ((((((3U > (IData)(tb_a2o_render__DOT__dut__DOT__pixel_col)) 
                           & ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
                              >= (IData)(tb_a2o_render__DOT__dut__DOT__key_left))) 
                          & ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
                             < (0x000003ffU & ((IData)(tb_a2o_render__DOT__dut__DOT__key_left) 
                                               + (IData)(tb_a2o_render__DOT__dut__DOT__key_width))))) 
                         & (vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                            >= (IData)(tb_a2o_render__DOT__dut__DOT__key_top))) 
                        & (vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                           < (0x000001ffU & ((IData)(0x000fU) 
                                             + (IData)(tb_a2o_render__DOT__dut__DOT__key_top))))) 
                       & ((((IData)(3U) * (3U & (IData)(tb_a2o_render__DOT__dut__DOT__pixel_row))) 
                           + (3U & (IData)(tb_a2o_render__DOT__dut__DOT__pixel_col))) 
                          < (IData)(vlSelfRef.tb_a2o_render__DOT__game_cmd_count)));
                tb_a2o_render__DOT__dut__DOT__selected_pixel 
                    = (((IData)(tb_a2o_render__DOT__dut__DOT__key_pixel) 
                        & (9U > (IData)(vlSelfRef.tb_a2o_render__DOT__game_cell))) 
                       & ((((IData)(3U) * (3U & (IData)(tb_a2o_render__DOT__dut__DOT__pixel_row))) 
                           + (3U & (IData)(tb_a2o_render__DOT__dut__DOT__pixel_col))) 
                          == (IData)(vlSelfRef.tb_a2o_render__DOT__game_cell)));
            }
            if (((((vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                    >= (0x000001ffU & ((IData)(7U) 
                                       + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y)))) 
                   & (vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                      < (0x000001ffU & ((IData)(0x0015U) 
                                        + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y))))) 
                  & (0x01f7U <= (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x))) 
                 & (0x021fU > (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)))) {
                tb_a2o_render__DOT__dut__DOT__pixel_row = 0U;
                tb_a2o_render__DOT__dut__DOT__pixel_col = 0x0eU;
                tb_a2o_render__DOT__dut__DOT__key_left = 0x01f7U;
                tb_a2o_render__DOT__dut__DOT__key_top 
                    = (0x000001ffU & ((IData)(7U) + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y)));
                tb_a2o_render__DOT__dut__DOT__key_width = 0x28U;
                tb_a2o_render__DOT__dut__DOT__key_height = 0x0eU;
                tb_a2o_render__DOT__dut__DOT__key_pixel = 1U;
                tb_a2o_render__DOT__dut__DOT__selected_pixel = 0U;
            } else if (((((vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                           >= (0x000001ffU & ((IData)(0x0018U) 
                                              + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y)))) 
                          & (vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                             < (0x000001ffU & ((IData)(0x0026U) 
                                               + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y))))) 
                         & (0x01f7U <= (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x))) 
                        & (0x021fU > (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)))) {
                tb_a2o_render__DOT__dut__DOT__pixel_row = 2U;
                tb_a2o_render__DOT__dut__DOT__pixel_col = 0x0dU;
                tb_a2o_render__DOT__dut__DOT__key_left = 0x01f7U;
                tb_a2o_render__DOT__dut__DOT__key_top 
                    = (0x000001ffU & ((IData)(0x0018U) 
                                      + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y)));
                tb_a2o_render__DOT__dut__DOT__key_width = 0x28U;
                tb_a2o_render__DOT__dut__DOT__key_height = 0x0eU;
                tb_a2o_render__DOT__dut__DOT__key_pixel = 1U;
            } else if (((((vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                           >= (0x000001ffU & ((IData)(0x0029U) 
                                              + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y)))) 
                          & (vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                             < (0x000001ffU & ((IData)(0x0037U) 
                                               + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y))))) 
                         & (0x01f7U <= (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x))) 
                        & (0x021fU > (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)))) {
                tb_a2o_render__DOT__dut__DOT__pixel_row = 4U;
                tb_a2o_render__DOT__dut__DOT__pixel_col = 8U;
                tb_a2o_render__DOT__dut__DOT__key_left = 0x01f7U;
                tb_a2o_render__DOT__dut__DOT__key_top 
                    = (0x000001ffU & ((IData)(0x0029U) 
                                      + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y)));
                tb_a2o_render__DOT__dut__DOT__key_width = 0x28U;
                tb_a2o_render__DOT__dut__DOT__key_height = 0x0eU;
                tb_a2o_render__DOT__dut__DOT__key_pixel = 1U;
                tb_a2o_render__DOT__dut__DOT__latched_pixel = 0U;
            }
        } else if (((vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                     >= ((IData)(7U) + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y))) 
                    & (vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                       < ((IData)(0x00000059U) + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y))))) {
            tb_a2o_render__DOT__dut__DOT__key_height = 0x0eU;
            tb_a2o_render__DOT__dut__DOT__latched_pixel = 0U;
            if ((((vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                   >= ((IData)(0x00000018U) + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y))) 
                  & (vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                     < ((IData)(0x00000037U) + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y)))) 
                 & ((((vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                       < ((IData)(0x00000026U) + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y))) 
                      & (0x01c2U <= (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x))) 
                     & (0x01e8U > (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x))) 
                    | (((vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                         >= ((IData)(0x00000026U) + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y))) 
                        & (0x01d0U <= (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x))) 
                       & (0x01e8U > (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)))))) {
                tb_a2o_render__DOT__dut__DOT__pixel_row = 1U;
                tb_a2o_render__DOT__dut__DOT__pixel_col = 0x0dU;
                tb_a2o_render__DOT__dut__DOT__key_left = 0x01c2U;
                tb_a2o_render__DOT__dut__DOT__key_top 
                    = (0x000001ffU & ((IData)(0x0018U) 
                                      + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y)));
                tb_a2o_render__DOT__dut__DOT__key_width = 0x26U;
                tb_a2o_render__DOT__dut__DOT__key_height = 0x1fU;
                tb_a2o_render__DOT__dut__DOT__key_pixel = 1U;
            } else if ((vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                        < ((IData)(0x00000015U) + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y)))) {
                tb_a2o_render__DOT__dut__DOT__pixel_row = 0U;
                tb_a2o_render__DOT__dut__DOT__key_top 
                    = (0x000001ffU & ((IData)(7U) + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y)));
                if (((0x0012U <= (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)) 
                     & (0x0038U > (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)))) {
                    tb_a2o_render__DOT__dut__DOT__pixel_col = 0U;
                    tb_a2o_render__DOT__dut__DOT__key_left = 0x0012U;
                    tb_a2o_render__DOT__dut__DOT__key_width = 0x26U;
                    tb_a2o_render__DOT__dut__DOT__key_pixel = 1U;
                } else if (((0x003aU <= (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)) 
                            & (0x01b8U > (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)))) {
                    tb_a2o_render__DOT__dut__DOT__pixel_col 
                        = (0x0000000fU & ((IData)(1U) 
                                          + ((((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
                                               - (IData)(4U)) 
                                              - (IData)(0x00000036U)) 
                                             >> 5U)));
                    tb_a2o_render__DOT__dut__DOT__key_left 
                        = (0x000003ffU & ((IData)(0x003aU) 
                                          + (((IData)(tb_a2o_render__DOT__dut__DOT__pixel_col) 
                                              - (IData)(1U)) 
                                             << 5U)));
                    tb_a2o_render__DOT__dut__DOT__key_width = 0x1eU;
                    tb_a2o_render__DOT__dut__DOT__key_pixel 
                        = ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
                           < (0x000003ffU & ((IData)(0x001eU) 
                                             + (IData)(tb_a2o_render__DOT__dut__DOT__key_left))));
                } else if (((0x01baU <= (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)) 
                            & (0x01e8U > (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)))) {
                    tb_a2o_render__DOT__dut__DOT__pixel_col = 0x0dU;
                    tb_a2o_render__DOT__dut__DOT__key_left = 0x01baU;
                    tb_a2o_render__DOT__dut__DOT__key_width = 0x2eU;
                    tb_a2o_render__DOT__dut__DOT__key_pixel = 1U;
                } else if (((0x01f7U <= (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)) 
                            & (0x021fU > (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)))) {
                    tb_a2o_render__DOT__dut__DOT__pixel_col = 0x0eU;
                    tb_a2o_render__DOT__dut__DOT__key_left = 0x01f7U;
                    tb_a2o_render__DOT__dut__DOT__key_width = 0x28U;
                    tb_a2o_render__DOT__dut__DOT__key_pixel = 1U;
                }
            } else if (((vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                         >= ((IData)(0x00000018U) + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y))) 
                        & (vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                           < ((IData)(0x00000026U) 
                              + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y))))) {
                tb_a2o_render__DOT__dut__DOT__pixel_row = 1U;
                tb_a2o_render__DOT__dut__DOT__key_top 
                    = (0x000001ffU & ((IData)(0x0018U) 
                                      + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y)));
                if (((0x0012U <= (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)) 
                     & (0x0040U > (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)))) {
                    tb_a2o_render__DOT__dut__DOT__pixel_col = 0U;
                    tb_a2o_render__DOT__dut__DOT__key_left = 0x0012U;
                    tb_a2o_render__DOT__dut__DOT__key_width = 0x2eU;
                    tb_a2o_render__DOT__dut__DOT__key_pixel = 1U;
                } else if (((0x0042U <= (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)) 
                            & (0x01c0U > (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)))) {
                    tb_a2o_render__DOT__dut__DOT__pixel_col 
                        = (0x0000000fU & ((IData)(1U) 
                                          + ((((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
                                               - (IData)(4U)) 
                                              - (IData)(0x0000003eU)) 
                                             >> 5U)));
                    tb_a2o_render__DOT__dut__DOT__key_left 
                        = (0x000003ffU & ((IData)(0x0042U) 
                                          + (((IData)(tb_a2o_render__DOT__dut__DOT__pixel_col) 
                                              - (IData)(1U)) 
                                             << 5U)));
                    tb_a2o_render__DOT__dut__DOT__key_width = 0x1eU;
                    tb_a2o_render__DOT__dut__DOT__key_pixel 
                        = ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
                           < ((IData)(0x0000001eU) 
                              + (IData)(tb_a2o_render__DOT__dut__DOT__key_left)));
                } else if (((0x01f7U <= (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)) 
                            & (0x021fU > (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)))) {
                    tb_a2o_render__DOT__dut__DOT__pixel_row = 2U;
                    tb_a2o_render__DOT__dut__DOT__pixel_col = 0x0dU;
                    tb_a2o_render__DOT__dut__DOT__key_left = 0x01f7U;
                    tb_a2o_render__DOT__dut__DOT__key_width = 0x28U;
                    tb_a2o_render__DOT__dut__DOT__key_pixel = 1U;
                }
            } else if (((vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                         >= ((IData)(0x00000029U) + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y))) 
                        & (vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                           < ((IData)(0x00000037U) 
                              + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y))))) {
                tb_a2o_render__DOT__dut__DOT__pixel_row = 2U;
                tb_a2o_render__DOT__dut__DOT__key_top 
                    = (0x000001ffU & ((IData)(0x0029U) 
                                      + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y)));
                if (((0x0012U <= (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)) 
                     & (0x004eU > (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)))) {
                    tb_a2o_render__DOT__dut__DOT__pixel_col = 0U;
                    tb_a2o_render__DOT__dut__DOT__key_left = 0x0012U;
                    tb_a2o_render__DOT__dut__DOT__key_width = 0x3cU;
                    tb_a2o_render__DOT__dut__DOT__key_pixel = 1U;
                } else if (((0x0050U <= (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)) 
                            & (0x01ceU > (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)))) {
                    tb_a2o_render__DOT__dut__DOT__pixel_col 
                        = (0x0000000fU & ((IData)(1U) 
                                          + ((((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
                                               - (IData)(4U)) 
                                              - (IData)(0x0000004cU)) 
                                             >> 5U)));
                    tb_a2o_render__DOT__dut__DOT__key_left 
                        = (0x000003ffU & ((IData)(0x0050U) 
                                          + (((IData)(tb_a2o_render__DOT__dut__DOT__pixel_col) 
                                              - (IData)(1U)) 
                                             << 5U)));
                    tb_a2o_render__DOT__dut__DOT__key_width = 0x1eU;
                    tb_a2o_render__DOT__dut__DOT__key_pixel 
                        = ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
                           < ((IData)(0x0000001eU) 
                              + (IData)(tb_a2o_render__DOT__dut__DOT__key_left)));
                } else if (((0x01f7U <= (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)) 
                            & (0x021fU > (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)))) {
                    tb_a2o_render__DOT__dut__DOT__pixel_row = 4U;
                    tb_a2o_render__DOT__dut__DOT__pixel_col = 8U;
                    tb_a2o_render__DOT__dut__DOT__key_left = 0x01f7U;
                    tb_a2o_render__DOT__dut__DOT__key_width = 0x28U;
                    tb_a2o_render__DOT__dut__DOT__key_pixel = 1U;
                }
            } else if (((vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                         >= ((IData)(0x0000003aU) + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y))) 
                        & (vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                           < ((IData)(0x00000048U) 
                              + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y))))) {
                tb_a2o_render__DOT__dut__DOT__pixel_row = 3U;
                tb_a2o_render__DOT__dut__DOT__key_top 
                    = (0x000001ffU & ((IData)(0x003aU) 
                                      + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y)));
                if (((0x0012U <= (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)) 
                     & (0x003dU > (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)))) {
                    tb_a2o_render__DOT__dut__DOT__pixel_col = 0U;
                    tb_a2o_render__DOT__dut__DOT__key_left = 0x0012U;
                    tb_a2o_render__DOT__dut__DOT__key_width = 0x2bU;
                    tb_a2o_render__DOT__dut__DOT__key_pixel = 1U;
                } else if (((0x003fU <= (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)) 
                            & (0x019dU > (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)))) {
                    tb_a2o_render__DOT__dut__DOT__pixel_col 
                        = (0x0000000fU & ((IData)(1U) 
                                          + ((((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
                                               - (IData)(4U)) 
                                              - (IData)(0x0000003bU)) 
                                             >> 5U)));
                    tb_a2o_render__DOT__dut__DOT__key_left 
                        = (0x000003ffU & ((IData)(0x003fU) 
                                          + (((IData)(tb_a2o_render__DOT__dut__DOT__pixel_col) 
                                              - (IData)(1U)) 
                                             << 5U)));
                    tb_a2o_render__DOT__dut__DOT__key_width = 0x1eU;
                    tb_a2o_render__DOT__dut__DOT__key_pixel 
                        = ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
                           < ((IData)(0x0000001eU) 
                              + (IData)(tb_a2o_render__DOT__dut__DOT__key_left)));
                } else if (((0x019fU <= (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)) 
                            & (0x01e8U > (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)))) {
                    tb_a2o_render__DOT__dut__DOT__pixel_col = 0x0cU;
                    tb_a2o_render__DOT__dut__DOT__key_left = 0x019fU;
                    tb_a2o_render__DOT__dut__DOT__key_width = 0x49U;
                    tb_a2o_render__DOT__dut__DOT__key_pixel = 1U;
                }
            } else if (((vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                         >= ((IData)(0x0000004bU) + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y))) 
                        & (vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                           < ((IData)(0x00000059U) 
                              + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y))))) {
                tb_a2o_render__DOT__dut__DOT__key_top 
                    = (0x000001ffU & ((IData)(0x004bU) 
                                      + (IData)(tb_a2o_render__DOT__dut__DOT__panel_y)));
                tb_a2o_render__DOT__dut__DOT__pixel_row = 4U;
                vlSelfRef.tb_a2o_render__DOT__dut__DOT____VlemCall_4__horizontal_edge 
                    = (0x0044U == (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x));
                if (((0x0012U <= (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)) 
                     & (0x0042U > (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)))) {
                    tb_a2o_render__DOT__dut__DOT__pixel_col = 0U;
                    tb_a2o_render__DOT__dut__DOT__key_left = 0x0012U;
                    tb_a2o_render__DOT__dut__DOT__key_width = 0x30U;
                    tb_a2o_render__DOT__dut__DOT__key_pixel = 1U;
                } else if (((0x0064U <= (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)) 
                            & (0x0082U > (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)))) {
                    tb_a2o_render__DOT__dut__DOT__pixel_col = 1U;
                    tb_a2o_render__DOT__dut__DOT__key_left = 0x0064U;
                    tb_a2o_render__DOT__dut__DOT__key_width = 0x1eU;
                    tb_a2o_render__DOT__dut__DOT__key_pixel = 1U;
                } else if (((0x0084U <= (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)) 
                            & (0x0142U > (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)))) {
                    tb_a2o_render__DOT__dut__DOT__pixel_col = 2U;
                    tb_a2o_render__DOT__dut__DOT__key_left = 0x0084U;
                    tb_a2o_render__DOT__dut__DOT__key_width = 0xbeU;
                    tb_a2o_render__DOT__dut__DOT__key_pixel = 1U;
                } else if (((0x0144U <= (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)) 
                            & (0x0162U > (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)))) {
                    tb_a2o_render__DOT__dut__DOT__pixel_col = 3U;
                    tb_a2o_render__DOT__dut__DOT__key_left = 0x0144U;
                    tb_a2o_render__DOT__dut__DOT__key_width = 0x1eU;
                    tb_a2o_render__DOT__dut__DOT__key_pixel = 1U;
                } else if (((0x0164U <= (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)) 
                            & (0x0183U > (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)))) {
                    tb_a2o_render__DOT__dut__DOT__pixel_col = 4U;
                    tb_a2o_render__DOT__dut__DOT__key_left = 0x0164U;
                    tb_a2o_render__DOT__dut__DOT__key_width = 0x1fU;
                    tb_a2o_render__DOT__dut__DOT__key_pixel = 1U;
                } else if (((0x0185U <= (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)) 
                            & (0x01a4U > (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)))) {
                    tb_a2o_render__DOT__dut__DOT__pixel_col = 5U;
                    tb_a2o_render__DOT__dut__DOT__key_left = 0x0185U;
                    tb_a2o_render__DOT__dut__DOT__key_width = 0x1fU;
                    tb_a2o_render__DOT__dut__DOT__key_pixel = 1U;
                } else if (((0x01a6U <= (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)) 
                            & (0x01c5U > (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)))) {
                    tb_a2o_render__DOT__dut__DOT__pixel_col = 6U;
                    tb_a2o_render__DOT__dut__DOT__key_left = 0x01a6U;
                    tb_a2o_render__DOT__dut__DOT__key_width = 0x1fU;
                    tb_a2o_render__DOT__dut__DOT__key_pixel = 1U;
                } else if (((0x01c7U <= (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)) 
                            & (0x01e8U > (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)))) {
                    tb_a2o_render__DOT__dut__DOT__pixel_col = 7U;
                    tb_a2o_render__DOT__dut__DOT__key_left = 0x01c7U;
                    tb_a2o_render__DOT__dut__DOT__key_width = 0x21U;
                    tb_a2o_render__DOT__dut__DOT__key_pixel = 1U;
                }
                vlSelfRef.tb_a2o_render__DOT__dut__DOT____VlemCall_5__horizontal_edge 
                    = (0x0061U == (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x));
                tb_a2o_render__DOT__dut__DOT__on_light_pixel 
                    = (((((0x0044U <= (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)) 
                          & (0x0062U > (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x))) 
                         & (vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                            >= (IData)(tb_a2o_render__DOT__dut__DOT__key_top))) 
                        & (vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                           < ((IData)(0x0000000eU) 
                              + (IData)(tb_a2o_render__DOT__dut__DOT__key_top)))) 
                       & (~ (((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT____VlemCall_4__horizontal_edge) 
                              | (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT____VlemCall_5__horizontal_edge)) 
                             & ((vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                                 == (IData)(tb_a2o_render__DOT__dut__DOT__key_top)) 
                                | (vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                                   == ((IData)(0x0000000dU) 
                                       + (IData)(tb_a2o_render__DOT__dut__DOT__key_top)))))));
                vlSelfRef.tb_a2o_render__DOT__dut__DOT____VlemCall_6__horizontal_edge 
                    = (0x0044U == (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x));
                vlSelfRef.tb_a2o_render__DOT__dut__DOT____VlemCall_7__horizontal_edge 
                    = (0x0061U == (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x));
                tb_a2o_render__DOT__dut__DOT__on_light_border_pixel 
                    = ((IData)(tb_a2o_render__DOT__dut__DOT__on_light_pixel) 
                       & ((((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT____VlemCall_6__horizontal_edge) 
                            | (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT____VlemCall_7__horizontal_edge)) 
                           | (vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                              == (IData)(tb_a2o_render__DOT__dut__DOT__key_top))) 
                          | (vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                             == ((IData)(0x0000000dU) 
                                 + (IData)(tb_a2o_render__DOT__dut__DOT__key_top)))));
                tb_a2o_render__DOT__dut__DOT__on_light_lit_pixel 
                    = ((((0x004eU <= (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)) 
                         & (0x0058U > (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x))) 
                        & (vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                           >= ((IData)(4U) + (IData)(tb_a2o_render__DOT__dut__DOT__key_top)))) 
                       & (vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                          < ((IData)(0x0000000aU) + (IData)(tb_a2o_render__DOT__dut__DOT__key_top))));
            }
            tb_a2o_render__DOT__dut__DOT__selected_pixel 
                = ((0U == (IData)(tb_a2o_render__DOT__dut__DOT__pixel_row)) 
                   & (0U == (IData)(tb_a2o_render__DOT__dut__DOT__pixel_col)));
        }
        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__horizontal_edge__46__target 
            = tb_a2o_render__DOT__dut__DOT__key_left;
        vlSelfRef.tb_a2o_render__DOT__dut__DOT____VlemCall_8__horizontal_edge 
            = ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
               == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__horizontal_edge__46__target));
        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__horizontal_edge__47__target 
            = (0x000003ffU & (((IData)(tb_a2o_render__DOT__dut__DOT__key_left) 
                               + (IData)(tb_a2o_render__DOT__dut__DOT__key_width)) 
                              - (IData)(1U)));
        vlSelfRef.tb_a2o_render__DOT__dut__DOT____VlemCall_9__horizontal_edge 
            = ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
               == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__horizontal_edge__47__target));
        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__horizontal_edge__48__target 
            = tb_a2o_render__DOT__dut__DOT__key_left;
        vlSelfRef.tb_a2o_render__DOT__dut__DOT____VlemCall_10__horizontal_edge 
            = ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
               == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__horizontal_edge__48__target));
        if ((((IData)(tb_a2o_render__DOT__dut__DOT__key_pixel) 
              & (((IData)(vlSelfRef.tb_a2o_render__DOT__game_page) 
                  | (1U != (IData)(tb_a2o_render__DOT__dut__DOT__pixel_row))) 
                 | (0x0dU != (IData)(tb_a2o_render__DOT__dut__DOT__pixel_col)))) 
             & (((vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                  == (IData)(tb_a2o_render__DOT__dut__DOT__key_top)) 
                 & ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT____VlemCall_8__horizontal_edge) 
                    | (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT____VlemCall_9__horizontal_edge))) 
                | ((vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                    == (((IData)(tb_a2o_render__DOT__dut__DOT__key_top) 
                         + (IData)(tb_a2o_render__DOT__dut__DOT__key_height)) 
                        - (IData)(1U))) & (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT____VlemCall_10__horizontal_edge))))) {
            tb_a2o_render__DOT__dut__DOT__key_pixel = 0U;
        }
        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__horizontal_edge__49__target 
            = tb_a2o_render__DOT__dut__DOT__key_left;
        vlSelfRef.tb_a2o_render__DOT__dut__DOT____VlemCall_11__horizontal_edge 
            = ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
               == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__horizontal_edge__49__target));
        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__horizontal_edge__50__target 
            = (0x000003ffU & (((IData)(tb_a2o_render__DOT__dut__DOT__key_left) 
                               + (IData)(tb_a2o_render__DOT__dut__DOT__key_width)) 
                              - (IData)(1U)));
        vlSelfRef.tb_a2o_render__DOT__dut__DOT____VlemCall_12__horizontal_edge 
            = ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
               == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__horizontal_edge__50__target));
        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__horizontal_edge__51__target 
            = tb_a2o_render__DOT__dut__DOT__key_left;
        vlSelfRef.tb_a2o_render__DOT__dut__DOT____VlemCall_13__horizontal_edge 
            = ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
               == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__horizontal_edge__51__target));
        if (((((IData)(tb_a2o_render__DOT__dut__DOT__key_pixel) 
               & (1U == (IData)(tb_a2o_render__DOT__dut__DOT__pixel_row))) 
              & (0x0dU == (IData)(tb_a2o_render__DOT__dut__DOT__pixel_col))) 
             & (((vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                  == (IData)(tb_a2o_render__DOT__dut__DOT__key_top)) 
                 & ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT____VlemCall_11__horizontal_edge) 
                    | (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT____VlemCall_12__horizontal_edge))) 
                | ((vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                    == ((IData)(0x0000000dU) + (IData)(tb_a2o_render__DOT__dut__DOT__key_top))) 
                   & (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT____VlemCall_13__horizontal_edge))))) {
            tb_a2o_render__DOT__dut__DOT__key_pixel = 0U;
        }
        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__horizontal_edge__52__target 
            = (0x000003ffU & (((IData)(tb_a2o_render__DOT__dut__DOT__key_left) 
                               + (IData)(tb_a2o_render__DOT__dut__DOT__key_width)) 
                              - (IData)(1U)));
        vlSelfRef.tb_a2o_render__DOT__dut__DOT____VlemCall_14__horizontal_edge 
            = ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
               == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__horizontal_edge__52__target));
        tb_a2o_render__DOT__dut__DOT__key_shadow_pixel 
            = (((IData)(tb_a2o_render__DOT__dut__DOT__key_pixel) 
                & (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT____VlemCall_14__horizontal_edge)) 
               & (vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                  == (((IData)(tb_a2o_render__DOT__dut__DOT__key_top) 
                       + (IData)(tb_a2o_render__DOT__dut__DOT__key_height)) 
                      - (IData)(1U))));
        if ((((IData)(vlSelfRef.tb_a2o_render__DOT__game_page) 
              & (3U == (IData)(tb_a2o_render__DOT__dut__DOT__pixel_row))) 
             & (3U == (IData)(tb_a2o_render__DOT__dut__DOT__pixel_col)))) {
            if (((0x0012U <= (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)) 
                 & (0x0092U > (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)))) {
                tb_a2o_render__DOT__dut__DOT__text_slot 
                    = (0x0000000fU & ((((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
                                        - (IData)(4U)) 
                                       - (IData)(0x0000000eU)) 
                                      >> 3U));
                if ((7U > (IData)(tb_a2o_render__DOT__dut__DOT__text_slot))) {
                    tb_a2o_render__DOT__dut__DOT__glyph_y 
                        = (0x0000000fU & ((vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                                           - (IData)(tb_a2o_render__DOT__dut__DOT__panel_y)) 
                                          - (IData)(9U)));
                    tb_a2o_render__DOT__dut__DOT__requested_character 
                        = (0x000000ffU & (((0U == (0x0000001fU 
                                                   & ((IData)(tb_a2o_render__DOT__dut__DOT__text_slot) 
                                                      << 3U)))
                                            ? 0U : 
                                           (vlSelfRef.tb_a2o_render__DOT__game_name_b
                                            [(((IData)(7U) 
                                               + (0x0000007fU 
                                                  & ((IData)(tb_a2o_render__DOT__dut__DOT__text_slot) 
                                                     << 3U))) 
                                              >> 5U)] 
                                            << ((IData)(0x00000020U) 
                                                - (0x0000001fU 
                                                   & ((IData)(tb_a2o_render__DOT__dut__DOT__text_slot) 
                                                      << 3U))))) 
                                          | (vlSelfRef.tb_a2o_render__DOT__game_name_b
                                             [(3U & 
                                               ((IData)(tb_a2o_render__DOT__dut__DOT__text_slot) 
                                                >> 2U))] 
                                             >> (0x0000001fU 
                                                 & ((IData)(tb_a2o_render__DOT__dut__DOT__text_slot) 
                                                    << 3U)))));
                    tb_a2o_render__DOT__dut__DOT__glyph_column 
                        = (7U & (((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
                                  - (IData)(4U)) - (IData)(6U)));
                    tb_a2o_render__DOT__dut__DOT__label_pixel 
                        = (8U > (IData)(tb_a2o_render__DOT__dut__DOT__glyph_y));
                }
            } else if (((0x01bcU <= (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)) 
                        & (0x01d4U > (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x)))) {
                tb_a2o_render__DOT__dut__DOT__text_slot 
                    = (0x0000000fU & ((((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
                                        - (IData)(4U)) 
                                       - (IData)(0x000001b8U)) 
                                      >> 3U));
                tb_a2o_render__DOT__dut__DOT__glyph_y 
                    = (0x0000000fU & ((vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                                       - (IData)(tb_a2o_render__DOT__dut__DOT__panel_y)) 
                                      - (IData)(9U)));
                tb_a2o_render__DOT__dut__DOT__requested_character 
                    = ((0U == (IData)(tb_a2o_render__DOT__dut__DOT__text_slot))
                        ? 0x00000031U : ((1U == (IData)(tb_a2o_render__DOT__dut__DOT__text_slot))
                                          ? 0x0000002fU
                                          : 0x00000034U));
                tb_a2o_render__DOT__dut__DOT__glyph_column 
                    = (7U & ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
                             - (IData)(4U)));
                tb_a2o_render__DOT__dut__DOT__label_pixel 
                    = (8U > (IData)(tb_a2o_render__DOT__dut__DOT__glyph_y));
            }
            tb_a2o_render__DOT__font_alternate = 0U;
            if (((IData)(tb_a2o_render__DOT__dut__DOT__label_pixel) 
                 & (0U != (IData)(tb_a2o_render__DOT__dut__DOT__requested_character)))) {
                vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_font_pixel__53__column 
                    = tb_a2o_render__DOT__dut__DOT__glyph_column;
                vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_font_pixel__53__Vfuncout 
                    = (1U & (0xffU >> (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_font_pixel__53__column)));
                tb_a2o_render__DOT__dut__DOT__glyph_pixel 
                    = vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_font_pixel__53__Vfuncout;
            }
        } else if (tb_a2o_render__DOT__dut__DOT__key_pixel) {
            if (((IData)(vlSelfRef.tb_a2o_render__DOT__game_page) 
                 & (~ (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__rcol_chrome)))) {
                tb_a2o_render__DOT__font_alternate = 0U;
                if ((3U > (IData)(tb_a2o_render__DOT__dut__DOT__pixel_row))) {
                    vlSelfRef.tb_a2o_render__DOT__dut__DOT__gcell 
                        = (0x0000000fU & (((IData)(3U) 
                                           * (3U & (IData)(tb_a2o_render__DOT__dut__DOT__pixel_row))) 
                                          + (3U & (IData)(tb_a2o_render__DOT__dut__DOT__pixel_col))));
                    vlSelfRef.tb_a2o_render__DOT__dut__DOT__label_right 
                        = (0x000007ffU & ((IData)(0x0074U) 
                                          + (IData)(tb_a2o_render__DOT__dut__DOT__key_left)));
                    vlSelfRef.tb_a2o_render__DOT__dut__DOT__badge_left 
                        = (0x000007ffU & ((IData)(0x0078U) 
                                          + (IData)(tb_a2o_render__DOT__dut__DOT__key_left)));
                    if ((((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
                          >= (0x000003ffU & ((IData)(4U) 
                                             + (IData)(tb_a2o_render__DOT__dut__DOT__key_left)))) 
                         & ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
                            < (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__label_right)))) {
                        tb_a2o_render__DOT__dut__DOT__text_slot 
                            = (0x0000000fU & ((((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
                                                - (IData)(tb_a2o_render__DOT__dut__DOT__key_left)) 
                                               - (IData)(4U)) 
                                              >> 3U));
                        if (((IData)(tb_a2o_render__DOT__dut__DOT__text_slot) 
                             < ((0x2cU >= (0x0000003fU 
                                           & ((IData)(5U) 
                                              * (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__gcell))))
                                 ? (0x0000001fU & (IData)(
                                                          (vlSelfRef.tb_a2o_render__DOT__game_cmd_len_b 
                                                           >> 
                                                           (0x0000003fU 
                                                            & ((IData)(5U) 
                                                               * (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__gcell))))))
                                 : 0U))) {
                            tb_a2o_render__DOT__dut__DOT__glyph_y 
                                = (0x0000000fU & ((vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                                                   - (IData)(tb_a2o_render__DOT__dut__DOT__key_top)) 
                                                  - (IData)(4U)));
                            tb_a2o_render__DOT__dut__DOT__requested_character 
                                = ((0x047fU >= (0x000007ffU 
                                                & (((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__gcell) 
                                                    << 7U) 
                                                   + 
                                                   ((IData)(tb_a2o_render__DOT__dut__DOT__text_slot) 
                                                    << 3U))))
                                    ? (0x000000ffU 
                                       & (((0U == (0x0000001fU 
                                                   & (((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__gcell) 
                                                       << 7U) 
                                                      + 
                                                      ((IData)(tb_a2o_render__DOT__dut__DOT__text_slot) 
                                                       << 3U))))
                                            ? 0U : 
                                           (vlSelfRef.tb_a2o_render__DOT__game_cmd_lbl_b
                                            [(((IData)(7U) 
                                               + (0x000007ffU 
                                                  & (((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__gcell) 
                                                      << 7U) 
                                                     + 
                                                     ((IData)(tb_a2o_render__DOT__dut__DOT__text_slot) 
                                                      << 3U)))) 
                                              >> 5U)] 
                                            << ((IData)(0x00000020U) 
                                                - (0x0000001fU 
                                                   & (((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__gcell) 
                                                       << 7U) 
                                                      + 
                                                      ((IData)(tb_a2o_render__DOT__dut__DOT__text_slot) 
                                                       << 3U)))))) 
                                          | (vlSelfRef.tb_a2o_render__DOT__game_cmd_lbl_b
                                             [(0x0000003fU 
                                               & ((((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__gcell) 
                                                    << 7U) 
                                                   + 
                                                   ((IData)(tb_a2o_render__DOT__dut__DOT__text_slot) 
                                                    << 3U)) 
                                                  >> 5U))] 
                                             >> (0x0000001fU 
                                                 & (((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__gcell) 
                                                     << 7U) 
                                                    + 
                                                    ((IData)(tb_a2o_render__DOT__dut__DOT__text_slot) 
                                                     << 3U))))))
                                    : 0U);
                            tb_a2o_render__DOT__dut__DOT__glyph_column 
                                = (7U & (((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
                                          - (IData)(tb_a2o_render__DOT__dut__DOT__key_left)) 
                                         - (IData)(4U)));
                            tb_a2o_render__DOT__dut__DOT__label_pixel 
                                = (8U > (IData)(tb_a2o_render__DOT__dut__DOT__glyph_y));
                        }
                    } else if ((((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
                                 >= (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__badge_left)) 
                                & ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
                                   < (0x000007ffU & 
                                      ((IData)(8U) 
                                       + (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__badge_left)))))) {
                        vlSelfRef.tb_a2o_render__DOT__dut__DOT__game_key2_sel 
                            = ((0x47U >= (0x0000007fU 
                                          & ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__gcell) 
                                             << 3U)))
                                ? (0x000000ffU & ((
                                                   (0U 
                                                    == 
                                                    (0x0000001fU 
                                                     & ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__gcell) 
                                                        << 3U)))
                                                    ? 0U
                                                    : 
                                                   (vlSelfRef.tb_a2o_render__DOT__game_cmd_key2_b
                                                    [
                                                    (((IData)(7U) 
                                                      + 
                                                      (0x0000007fU 
                                                       & ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__gcell) 
                                                          << 3U))) 
                                                     >> 5U)] 
                                                    << 
                                                    ((IData)(0x00000020U) 
                                                     - 
                                                     (0x0000001fU 
                                                      & ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__gcell) 
                                                         << 3U))))) 
                                                  | (vlSelfRef.tb_a2o_render__DOT__game_cmd_key2_b
                                                     [
                                                     (3U 
                                                      & ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__gcell) 
                                                         >> 2U))] 
                                                     >> 
                                                     (0x0000001fU 
                                                      & ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__gcell) 
                                                         << 3U)))))
                                : 0U);
                        if ((0U == (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__game_key2_sel))) {
                            tb_a2o_render__DOT__dut__DOT__game_key_sel 
                                = ((0x47U >= (0x0000007fU 
                                              & ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__gcell) 
                                                 << 3U)))
                                    ? (0x000000ffU 
                                       & (((0U == (0x0000001fU 
                                                   & ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__gcell) 
                                                      << 3U)))
                                            ? 0U : 
                                           (vlSelfRef.tb_a2o_render__DOT__game_cmd_key_b
                                            [(((IData)(7U) 
                                               + (0x0000007fU 
                                                  & ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__gcell) 
                                                     << 3U))) 
                                              >> 5U)] 
                                            << ((IData)(0x00000020U) 
                                                - (0x0000001fU 
                                                   & ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__gcell) 
                                                      << 3U))))) 
                                          | (vlSelfRef.tb_a2o_render__DOT__game_cmd_key_b
                                             [(3U & 
                                               ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__gcell) 
                                                >> 2U))] 
                                             >> (0x0000001fU 
                                                 & ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__gcell) 
                                                    << 3U)))))
                                    : 0U);
                            tb_a2o_render__DOT__dut__DOT__glyph_y 
                                = (0x0000000fU & ((vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                                                   - (IData)(tb_a2o_render__DOT__dut__DOT__key_top)) 
                                                  - (IData)(4U)));
                            tb_a2o_render__DOT__dut__DOT__requested_character 
                                = (0x0000007fU & (IData)(tb_a2o_render__DOT__dut__DOT__game_key_sel));
                            tb_a2o_render__DOT__dut__DOT__glyph_column 
                                = (7U & ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
                                         - (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__badge_left)));
                            tb_a2o_render__DOT__dut__DOT__label_pixel 
                                = (8U > (IData)(tb_a2o_render__DOT__dut__DOT__glyph_y));
                        }
                    }
                } else {
                    tb_a2o_render__DOT__dut__DOT__text_length = 4U;
                    tb_a2o_render__DOT__dut__DOT__text_left 
                        = (0x000003ffU & ((IData)(4U) 
                                          + (IData)(tb_a2o_render__DOT__dut__DOT__key_left)));
                    if ((((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
                          >= (IData)(tb_a2o_render__DOT__dut__DOT__text_left)) 
                         & ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
                            < (0x000003ffU & ((IData)(0x0020U) 
                                              + (IData)(tb_a2o_render__DOT__dut__DOT__text_left)))))) {
                        tb_a2o_render__DOT__dut__DOT__text_slot 
                            = (0x0000000fU & (((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
                                               - (IData)(tb_a2o_render__DOT__dut__DOT__text_left)) 
                                              >> 3U));
                        if (((IData)(tb_a2o_render__DOT__dut__DOT__text_slot) 
                             < (IData)(tb_a2o_render__DOT__dut__DOT__text_length))) {
                            tb_a2o_render__DOT__dut__DOT__glyph_y 
                                = (0x0000000fU & ((vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                                                   - (IData)(tb_a2o_render__DOT__dut__DOT__key_top)) 
                                                  - (IData)(2U)));
                            tb_a2o_render__DOT__dut__DOT__requested_character 
                                = ((0U == (IData)(tb_a2o_render__DOT__dut__DOT__pixel_col))
                                    ? ((0U == (IData)(tb_a2o_render__DOT__dut__DOT__text_slot))
                                        ? 0x50U : (
                                                   (1U 
                                                    == (IData)(tb_a2o_render__DOT__dut__DOT__text_slot))
                                                    ? 0x52U
                                                    : 
                                                   ((2U 
                                                     == (IData)(tb_a2o_render__DOT__dut__DOT__text_slot))
                                                     ? 0x45U
                                                     : 0x56U)))
                                    : ((1U == (IData)(tb_a2o_render__DOT__dut__DOT__pixel_col))
                                        ? ((0U == (IData)(tb_a2o_render__DOT__dut__DOT__text_slot))
                                            ? 0x42U
                                            : ((1U 
                                                == (IData)(tb_a2o_render__DOT__dut__DOT__text_slot))
                                                ? 0x41U
                                                : (
                                                   (2U 
                                                    == (IData)(tb_a2o_render__DOT__dut__DOT__text_slot))
                                                    ? 0x43U
                                                    : 0x4bU)))
                                        : ((0U == (IData)(tb_a2o_render__DOT__dut__DOT__text_slot))
                                            ? 0x4eU
                                            : ((1U 
                                                == (IData)(tb_a2o_render__DOT__dut__DOT__text_slot))
                                                ? 0x45U
                                                : (
                                                   (2U 
                                                    == (IData)(tb_a2o_render__DOT__dut__DOT__text_slot))
                                                    ? 0x58U
                                                    : 0x54U)))));
                            tb_a2o_render__DOT__dut__DOT__glyph_column 
                                = (7U & ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
                                         - (IData)(tb_a2o_render__DOT__dut__DOT__text_left)));
                            tb_a2o_render__DOT__dut__DOT__label_pixel 
                                = (8U > (IData)(tb_a2o_render__DOT__dut__DOT__glyph_y));
                        }
                    }
                }
                if (((IData)(tb_a2o_render__DOT__dut__DOT__label_pixel) 
                     & (0U != (IData)(tb_a2o_render__DOT__dut__DOT__requested_character)))) {
                    vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_font_pixel__54__alternate 
                        = tb_a2o_render__DOT__font_alternate;
                    vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_font_pixel__54__column 
                        = tb_a2o_render__DOT__dut__DOT__glyph_column;
                    vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_font_pixel__54__Vfuncout 
                        = (1U & ((IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_font_pixel__54__alternate)
                                  ? (~ (0xffU >> (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_font_pixel__54__column)))
                                  : (0xffU >> (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_font_pixel__54__column))));
                    tb_a2o_render__DOT__dut__DOT__glyph_pixel 
                        = vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_font_pixel__54__Vfuncout;
                }
            } else {
                vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__has_symbol_pair__55__col 
                    = tb_a2o_render__DOT__dut__DOT__pixel_col;
                vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__has_symbol_pair__55__row 
                    = tb_a2o_render__DOT__dut__DOT__pixel_row;
                vlSelfRef.tb_a2o_render__DOT__dut__DOT____VlemCall_15__has_symbol_pair 
                    = ((((((0U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__has_symbol_pair__55__row)) 
                           & (1U <= (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__has_symbol_pair__55__col))) 
                          & (0x0cU >= (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__has_symbol_pair__55__col))) 
                         | ((1U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__has_symbol_pair__55__row)) 
                            & ((0x0bU == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__has_symbol_pair__55__col)) 
                               | (0x0cU == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__has_symbol_pair__55__col))))) 
                        | ((2U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__has_symbol_pair__55__row)) 
                           & ((0x0aU <= (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__has_symbol_pair__55__col)) 
                              & (0x0cU >= (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__has_symbol_pair__55__col))))) 
                       | ((3U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__has_symbol_pair__55__row)) 
                          & ((1U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__has_symbol_pair__55__col)) 
                             | ((9U <= (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__has_symbol_pair__55__col)) 
                                & (0x0bU >= (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__has_symbol_pair__55__col))))));
                if (vlSelfRef.tb_a2o_render__DOT__dut__DOT____VlemCall_15__has_symbol_pair) {
                    if (((vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                          < ((IData)(6U) + (IData)(tb_a2o_render__DOT__dut__DOT__key_top))) 
                         | (((vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                              == ((IData)(6U) + (IData)(tb_a2o_render__DOT__dut__DOT__key_top))) 
                             | (vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                                == ((IData)(7U) + (IData)(tb_a2o_render__DOT__dut__DOT__key_top)))) 
                            & ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
                               < ((IData)(0x00000010U) 
                                  + (IData)(tb_a2o_render__DOT__dut__DOT__key_left)))))) {
                        tb_a2o_render__DOT__dut__DOT__glyph_y 
                            = (0x0000000fU & (vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                                              - (IData)(tb_a2o_render__DOT__dut__DOT__key_top)));
                        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__caps = 0U;
                        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__shifted = 1U;
                        tb_a2o_render__DOT__dut__DOT__glyph_inactive = 1U;
                        if (((((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
                               >= ((IData)(4U) + (IData)(tb_a2o_render__DOT__dut__DOT__key_left))) 
                              & ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
                                 < ((IData)(0x0000000cU) 
                                    + (IData)(tb_a2o_render__DOT__dut__DOT__key_left)))) 
                             & (8U > (IData)(tb_a2o_render__DOT__dut__DOT__glyph_y)))) {
                            tb_a2o_render__DOT__dut__DOT__glyph_column 
                                = (7U & (((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
                                          - (IData)(tb_a2o_render__DOT__dut__DOT__key_left)) 
                                         - (IData)(4U)));
                            tb_a2o_render__DOT__dut__DOT__label_pixel = 1U;
                        }
                        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__col 
                            = tb_a2o_render__DOT__dut__DOT__pixel_col;
                        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__row 
                            = tb_a2o_render__DOT__dut__DOT__pixel_row;
                        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__57__col 
                            = vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__col;
                        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__57__row 
                            = vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__row;
                        __Vtemp_4 = VL_MATCHMASKED_I(32, (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__57__col), Vtb_a2o_render__ConstPool__CONST_ha43f0273_0);
                        __Vtemp_5 = VL_MATCHMASKED_I(32, (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__57__col), Vtb_a2o_render__ConstPool__CONST_ha43f0273_0);
                        __Vtemp_6 = VL_MATCHMASKED_I(32, (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__57__col), Vtb_a2o_render__ConstPool__CONST_ha43f0273_0);
                        __Vtemp_7 = VL_MATCHMASKED_I(32, (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__57__col), Vtb_a2o_render__ConstPool__CONST_h28073b5a_0);
                        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__57__Vfuncout 
                            = ((0U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__57__row))
                                ? Vtb_a2o_render__ConstPool__TABLE_hd9278b68_0
                               [__Vtemp_4] : ((1U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__57__row))
                                               ? Vtb_a2o_render__ConstPool__TABLE_h56d09cf6_0
                                              [__Vtemp_5]
                                               : ((2U 
                                                   == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__57__row))
                                                   ? Vtb_a2o_render__ConstPool__TABLE_h94812359_0
                                                  [__Vtemp_6]
                                                   : 
                                                  ((3U 
                                                    == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__57__row))
                                                    ? Vtb_a2o_render__ConstPool__TABLE_hec430cdd_0
                                                   [__Vtemp_7]
                                                    : 0U))));
                        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__code 
                            = vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__57__Vfuncout;
                        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__Vfuncout 
                            = vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__code;
                        if (((0x41U <= (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__code)) 
                             & (0x5aU >= (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__code)))) {
                            if ((1U & (~ ((IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__shifted) 
                                          ^ (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__caps))))) {
                                vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__Vfuncout 
                                    = (0x000000ffU 
                                       & ((IData)(0x20U) 
                                          + (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__code)));
                            }
                        } else if (((0U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__row)) 
                                    & (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__shifted))) {
                            vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__Vfuncout 
                                = (((((((((1U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__col)) 
                                          | (2U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__col))) 
                                         | (3U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__col))) 
                                        | (4U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__col))) 
                                       | (5U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__col))) 
                                      | (6U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__col))) 
                                     | (7U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__col))) 
                                    | (8U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__col)))
                                    ? ((1U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__col))
                                        ? 0x21U : (
                                                   (2U 
                                                    == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__col))
                                                    ? 0x40U
                                                    : 
                                                   ((3U 
                                                     == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__col))
                                                     ? 0x23U
                                                     : 
                                                    ((4U 
                                                      == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__col))
                                                      ? 0x24U
                                                      : 
                                                     ((5U 
                                                       == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__col))
                                                       ? 0x25U
                                                       : 
                                                      ((6U 
                                                        == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__col))
                                                        ? 0x5eU
                                                        : 
                                                       ((7U 
                                                         == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__col))
                                                         ? 0x26U
                                                         : 0x2aU)))))))
                                    : ((9U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__col))
                                        ? 0x28U : (
                                                   (0x0aU 
                                                    == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__col))
                                                    ? 0x29U
                                                    : 
                                                   ((0x0bU 
                                                     == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__col))
                                                     ? 0x5fU
                                                     : 
                                                    ((0x0cU 
                                                      == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__col))
                                                      ? 0x2bU
                                                      : (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__code))))));
                        } else if (((1U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__row)) 
                                    & (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__shifted))) {
                            if ((0x0bU == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__col))) {
                                vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__Vfuncout = 0x7bU;
                            } else if ((0x0cU == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__col))) {
                                vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__Vfuncout = 0x7dU;
                            }
                        } else if (((2U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__row)) 
                                    & (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__shifted))) {
                            if ((0x0aU == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__col))) {
                                vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__Vfuncout = 0x3aU;
                            } else if ((0x0bU == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__col))) {
                                vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__Vfuncout = 0x22U;
                            } else if ((0x0cU == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__col))) {
                                vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__Vfuncout = 0x7eU;
                            }
                        } else if (((3U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__row)) 
                                    & (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__shifted))) {
                            if ((1U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__col))) {
                                vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__Vfuncout = 0x7cU;
                            } else if ((9U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__col))) {
                                vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__Vfuncout = 0x3cU;
                            } else if ((0x0aU == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__col))) {
                                vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__Vfuncout = 0x3eU;
                            } else if ((0x0bU == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__col))) {
                                vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__Vfuncout = 0x3fU;
                            }
                        }
                        tb_a2o_render__DOT__dut__DOT__requested_character 
                            = vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__Vfuncout;
                    } else {
                        tb_a2o_render__DOT__dut__DOT__glyph_y 
                            = (0x0000000fU & ((vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                                               - (IData)(tb_a2o_render__DOT__dut__DOT__key_top)) 
                                              - (IData)(6U)));
                        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__caps = 0U;
                        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__shifted = 0U;
                        tb_a2o_render__DOT__dut__DOT__glyph_inactive = 0U;
                        if (((((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
                               >= ((IData)(0x00000012U) 
                                   + (IData)(tb_a2o_render__DOT__dut__DOT__key_left))) 
                              & ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
                                 < ((IData)(0x0000001aU) 
                                    + (IData)(tb_a2o_render__DOT__dut__DOT__key_left)))) 
                             & (8U > (IData)(tb_a2o_render__DOT__dut__DOT__glyph_y)))) {
                            tb_a2o_render__DOT__dut__DOT__glyph_column 
                                = (7U & (((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
                                          - (IData)(tb_a2o_render__DOT__dut__DOT__key_left)) 
                                         - (IData)(2U)));
                            tb_a2o_render__DOT__dut__DOT__label_pixel = 1U;
                        }
                        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__col 
                            = tb_a2o_render__DOT__dut__DOT__pixel_col;
                        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__row 
                            = tb_a2o_render__DOT__dut__DOT__pixel_row;
                        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__59__col 
                            = vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__col;
                        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__59__row 
                            = vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__row;
                        __Vtemp_8 = VL_MATCHMASKED_I(32, (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__59__col), Vtb_a2o_render__ConstPool__CONST_ha43f0273_0);
                        __Vtemp_9 = VL_MATCHMASKED_I(32, (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__59__col), Vtb_a2o_render__ConstPool__CONST_ha43f0273_0);
                        __Vtemp_10 = VL_MATCHMASKED_I(32, (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__59__col), Vtb_a2o_render__ConstPool__CONST_ha43f0273_0);
                        __Vtemp_11 = VL_MATCHMASKED_I(32, (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__59__col), Vtb_a2o_render__ConstPool__CONST_h28073b5a_0);
                        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__59__Vfuncout 
                            = ((0U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__59__row))
                                ? Vtb_a2o_render__ConstPool__TABLE_hd9278b68_0
                               [__Vtemp_8] : ((1U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__59__row))
                                               ? Vtb_a2o_render__ConstPool__TABLE_h56d09cf6_0
                                              [__Vtemp_9]
                                               : ((2U 
                                                   == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__59__row))
                                                   ? Vtb_a2o_render__ConstPool__TABLE_h94812359_0
                                                  [__Vtemp_10]
                                                   : 
                                                  ((3U 
                                                    == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__59__row))
                                                    ? Vtb_a2o_render__ConstPool__TABLE_hec430cdd_0
                                                   [__Vtemp_11]
                                                    : 0U))));
                        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__code 
                            = vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__59__Vfuncout;
                        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__Vfuncout 
                            = vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__code;
                        if (((0x41U <= (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__code)) 
                             & (0x5aU >= (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__code)))) {
                            if ((1U & (~ ((IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__shifted) 
                                          ^ (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__caps))))) {
                                vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__Vfuncout 
                                    = (0x000000ffU 
                                       & ((IData)(0x20U) 
                                          + (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__code)));
                            }
                        } else if (((0U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__row)) 
                                    & (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__shifted))) {
                            vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__Vfuncout 
                                = (((((((((1U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__col)) 
                                          | (2U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__col))) 
                                         | (3U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__col))) 
                                        | (4U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__col))) 
                                       | (5U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__col))) 
                                      | (6U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__col))) 
                                     | (7U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__col))) 
                                    | (8U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__col)))
                                    ? ((1U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__col))
                                        ? 0x21U : (
                                                   (2U 
                                                    == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__col))
                                                    ? 0x40U
                                                    : 
                                                   ((3U 
                                                     == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__col))
                                                     ? 0x23U
                                                     : 
                                                    ((4U 
                                                      == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__col))
                                                      ? 0x24U
                                                      : 
                                                     ((5U 
                                                       == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__col))
                                                       ? 0x25U
                                                       : 
                                                      ((6U 
                                                        == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__col))
                                                        ? 0x5eU
                                                        : 
                                                       ((7U 
                                                         == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__col))
                                                         ? 0x26U
                                                         : 0x2aU)))))))
                                    : ((9U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__col))
                                        ? 0x28U : (
                                                   (0x0aU 
                                                    == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__col))
                                                    ? 0x29U
                                                    : 
                                                   ((0x0bU 
                                                     == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__col))
                                                     ? 0x5fU
                                                     : 
                                                    ((0x0cU 
                                                      == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__col))
                                                      ? 0x2bU
                                                      : (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__code))))));
                        } else if (((1U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__row)) 
                                    & (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__shifted))) {
                            if ((0x0bU == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__col))) {
                                vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__Vfuncout = 0x7bU;
                            } else if ((0x0cU == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__col))) {
                                vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__Vfuncout = 0x7dU;
                            }
                        } else if (((2U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__row)) 
                                    & (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__shifted))) {
                            if ((0x0aU == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__col))) {
                                vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__Vfuncout = 0x3aU;
                            } else if ((0x0bU == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__col))) {
                                vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__Vfuncout = 0x22U;
                            } else if ((0x0cU == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__col))) {
                                vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__Vfuncout = 0x7eU;
                            }
                        } else if (((3U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__row)) 
                                    & (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__shifted))) {
                            if ((1U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__col))) {
                                vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__Vfuncout = 0x7cU;
                            } else if ((9U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__col))) {
                                vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__Vfuncout = 0x3cU;
                            } else if ((0x0aU == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__col))) {
                                vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__Vfuncout = 0x3eU;
                            } else if ((0x0bU == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__col))) {
                                vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__Vfuncout = 0x3fU;
                            }
                        }
                        tb_a2o_render__DOT__dut__DOT__requested_character 
                            = vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__Vfuncout;
                    }
                    if ((0U != (IData)(tb_a2o_render__DOT__dut__DOT__requested_character))) {
                        if (tb_a2o_render__DOT__dut__DOT__label_pixel) {
                            vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_font_pixel__60__column 
                                = tb_a2o_render__DOT__dut__DOT__glyph_column;
                            vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_font_pixel__60__Vfuncout 
                                = (1U & (0xffU >> (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_font_pixel__60__column)));
                            tb_a2o_render__DOT__dut__DOT__glyph_pixel 
                                = vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_font_pixel__60__Vfuncout;
                        }
                    }
                } else {
                    vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61__commands = 0U;
                    tb_a2o_render__DOT__dut__DOT__glyph_inactive = 0U;
                    vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61__col 
                        = tb_a2o_render__DOT__dut__DOT__pixel_col;
                    vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61__row 
                        = tb_a2o_render__DOT__dut__DOT__pixel_row;
                    if ((((IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61__commands) 
                          & (0U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61__row))) 
                         & (3U >= (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61__col)))) {
                        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61____VlefCond_1 = 4U;
                    } else if (((0U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61__row)) 
                                & (((0U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61__col)) 
                                    | (0x0dU == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61__col))) 
                                   | (0x0eU == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61__col))))) {
                        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61____VlefCond_1 = 3U;
                    } else if (((1U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61__row)) 
                                & (0U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61__col)))) {
                        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61____VlefCond_1 = 2U;
                    } else if (((1U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61__row)) 
                                & (0x0dU == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61__col)))) {
                        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61____VlefCond_1 = 1U;
                    } else if (((2U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61__row)) 
                                & (0U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61__col)))) {
                        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61____VlefCond_1 = 4U;
                    } else if (((2U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61__row)) 
                                & (0x0dU == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61__col)))) {
                        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61____VlefCond_1 = 2U;
                    } else if (((3U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61__row)) 
                                & (0U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61__col)))) {
                        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61____VlefCond_1 = 1U;
                    } else if (((3U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61__row)) 
                                & (0x0cU == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61__col)))) {
                        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61____VlefCond_1 = 5U;
                    } else if (((4U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61__row)) 
                                & (0U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61__col)))) {
                        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61____VlefCond_1 = 4U;
                    } else if (((4U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61__row)) 
                                & (((1U <= (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61__col)) 
                                    & (7U >= (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61__col))) 
                                   & (2U != (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61__col))))) {
                        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61____VlefCond_1 = 1U;
                    } else if (((4U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61__row)) 
                                & (8U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61__col)))) {
                        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61____VlefCond_1 = 1U;
                    } else {
                        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__62__col 
                            = vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61__col;
                        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__62__row 
                            = vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61__row;
                        __Vtemp_12 = VL_MATCHMASKED_I(32, (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__62__col), Vtb_a2o_render__ConstPool__CONST_ha43f0273_0);
                        __Vtemp_13 = VL_MATCHMASKED_I(32, (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__62__col), Vtb_a2o_render__ConstPool__CONST_ha43f0273_0);
                        __Vtemp_14 = VL_MATCHMASKED_I(32, (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__62__col), Vtb_a2o_render__ConstPool__CONST_ha43f0273_0);
                        __Vtemp_15 = VL_MATCHMASKED_I(32, (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__62__col), Vtb_a2o_render__ConstPool__CONST_h28073b5a_0);
                        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__62__Vfuncout 
                            = ((0U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__62__row))
                                ? Vtb_a2o_render__ConstPool__TABLE_hd9278b68_0
                               [__Vtemp_12] : ((1U 
                                                == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__62__row))
                                                ? Vtb_a2o_render__ConstPool__TABLE_h56d09cf6_0
                                               [__Vtemp_13]
                                                : (
                                                   (2U 
                                                    == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__62__row))
                                                    ? Vtb_a2o_render__ConstPool__TABLE_h94812359_0
                                                   [__Vtemp_14]
                                                    : 
                                                   ((3U 
                                                     == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__62__row))
                                                     ? Vtb_a2o_render__ConstPool__TABLE_hec430cdd_0
                                                    [__Vtemp_15]
                                                     : 0U))));
                        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61____VlefCall_0__key_character 
                            = vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__62__Vfuncout;
                        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61____VlefCond_1 
                            = ((0U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61____VlefCall_0__key_character))
                                ? 0U : 1U);
                    }
                    vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61__Vfuncout 
                        = vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61____VlefCond_1;
                    tb_a2o_render__DOT__dut__DOT__text_length 
                        = vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61__Vfuncout;
                    if (((1U == (IData)(tb_a2o_render__DOT__dut__DOT__pixel_row)) 
                         & (0x0dU == (IData)(tb_a2o_render__DOT__dut__DOT__pixel_col)))) {
                        tb_a2o_render__DOT__dut__DOT__text_left 
                            = (0x000003ffU & ((IData)(tb_a2o_render__DOT__dut__DOT__key_left) 
                                              + (0x000001ffU 
                                                 & (((IData)(tb_a2o_render__DOT__dut__DOT__key_width) 
                                                     - 
                                                     ((IData)(tb_a2o_render__DOT__dut__DOT__text_length) 
                                                      << 3U)) 
                                                    >> 1U))));
                        if (((vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                              >= ((IData)(3U) + (IData)(tb_a2o_render__DOT__dut__DOT__key_top))) 
                             & (vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                                < ((IData)(0x0000000bU) 
                                   + (IData)(tb_a2o_render__DOT__dut__DOT__key_top))))) {
                            tb_a2o_render__DOT__dut__DOT__glyph_y 
                                = (0x0000000fU & ((vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                                                   - (IData)(tb_a2o_render__DOT__dut__DOT__key_top)) 
                                                  - (IData)(3U)));
                            if ((((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
                                  >= (IData)(tb_a2o_render__DOT__dut__DOT__text_left)) 
                                 & ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
                                    < ((IData)(8U) 
                                       + (IData)(tb_a2o_render__DOT__dut__DOT__text_left))))) {
                                tb_a2o_render__DOT__dut__DOT__glyph_column 
                                    = (7U & ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
                                             - (IData)(tb_a2o_render__DOT__dut__DOT__text_left)));
                                tb_a2o_render__DOT__dut__DOT__label_pixel = 1U;
                            }
                        }
                    } else {
                        tb_a2o_render__DOT__dut__DOT__text_left 
                            = (0x000003ffU & ((IData)(tb_a2o_render__DOT__dut__DOT__key_left) 
                                              + (0x000001ffU 
                                                 & (((IData)(tb_a2o_render__DOT__dut__DOT__key_width) 
                                                     - 
                                                     ((IData)(tb_a2o_render__DOT__dut__DOT__text_length) 
                                                      << 3U)) 
                                                    >> 1U))));
                        if (((vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                              >= ((IData)(tb_a2o_render__DOT__dut__DOT__key_top) 
                                  + (((IData)(tb_a2o_render__DOT__dut__DOT__key_height) 
                                      - (IData)(8U)) 
                                     >> 1U))) & (vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                                                 < 
                                                 ((IData)(8U) 
                                                  + 
                                                  ((IData)(tb_a2o_render__DOT__dut__DOT__key_top) 
                                                   + 
                                                   (((IData)(tb_a2o_render__DOT__dut__DOT__key_height) 
                                                     - (IData)(8U)) 
                                                    >> 1U)))))) {
                            tb_a2o_render__DOT__dut__DOT__glyph_y 
                                = (0x0000000fU & ((vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y)) 
                                                   - (IData)(tb_a2o_render__DOT__dut__DOT__key_top)) 
                                                  - 
                                                  (((IData)(tb_a2o_render__DOT__dut__DOT__key_height) 
                                                    - (IData)(8U)) 
                                                   >> 1U)));
                            if (((((2U == (IData)(tb_a2o_render__DOT__dut__DOT__pixel_row)) 
                                   & (0x0dU == (IData)(tb_a2o_render__DOT__dut__DOT__pixel_col))) 
                                  & ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
                                     >= ((IData)(2U) 
                                         + (IData)(tb_a2o_render__DOT__dut__DOT__text_left)))) 
                                 & ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
                                    < ((IData)(0x0000000aU) 
                                       + (IData)(tb_a2o_render__DOT__dut__DOT__text_left))))) {
                                tb_a2o_render__DOT__dut__DOT__text_slot = 0U;
                                tb_a2o_render__DOT__dut__DOT__glyph_column 
                                    = (7U & (((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
                                              - (IData)(tb_a2o_render__DOT__dut__DOT__text_left)) 
                                             - (IData)(2U)));
                                tb_a2o_render__DOT__dut__DOT__label_pixel = 1U;
                            } else if (((((2U == (IData)(tb_a2o_render__DOT__dut__DOT__pixel_row)) 
                                          & (0x0dU 
                                             == (IData)(tb_a2o_render__DOT__dut__DOT__pixel_col))) 
                                         & ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
                                            >= ((IData)(8U) 
                                                + (IData)(tb_a2o_render__DOT__dut__DOT__text_left)))) 
                                        & ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
                                           < ((IData)(0x00000010U) 
                                              + (IData)(tb_a2o_render__DOT__dut__DOT__text_left))))) {
                                tb_a2o_render__DOT__dut__DOT__text_slot = 1U;
                                tb_a2o_render__DOT__dut__DOT__glyph_column 
                                    = (7U & ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
                                             - (IData)(tb_a2o_render__DOT__dut__DOT__text_left)));
                                tb_a2o_render__DOT__dut__DOT__label_pixel = 1U;
                            } else if (((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
                                        < (IData)(tb_a2o_render__DOT__dut__DOT__text_left))) {
                                tb_a2o_render__DOT__dut__DOT__text_slot = 0U;
                            } else {
                                tb_a2o_render__DOT__dut__DOT__text_slot 
                                    = (0x0000000fU 
                                       & (((IData)(1U) 
                                           + ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
                                              - (IData)(tb_a2o_render__DOT__dut__DOT__text_left))) 
                                          >> 3U));
                                if (((IData)(tb_a2o_render__DOT__dut__DOT__text_slot) 
                                     >= (IData)(tb_a2o_render__DOT__dut__DOT__text_length))) {
                                    tb_a2o_render__DOT__dut__DOT__text_slot 
                                        = (0x0000000fU 
                                           & ((IData)(tb_a2o_render__DOT__dut__DOT__text_length) 
                                              - (IData)(1U)));
                                }
                            }
                            if ((((~ ((2U == (IData)(tb_a2o_render__DOT__dut__DOT__pixel_row)) 
                                      & (0x0dU == (IData)(tb_a2o_render__DOT__dut__DOT__pixel_col)))) 
                                  & ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
                                     >= (IData)(tb_a2o_render__DOT__dut__DOT__text_left))) 
                                 & ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
                                    < (0x000003ffU 
                                       & ((IData)(tb_a2o_render__DOT__dut__DOT__text_left) 
                                          + ((IData)(tb_a2o_render__DOT__dut__DOT__text_length) 
                                             << 3U)))))) {
                                tb_a2o_render__DOT__dut__DOT__glyph_column 
                                    = (7U & ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x) 
                                             - (IData)(tb_a2o_render__DOT__dut__DOT__text_left)));
                                tb_a2o_render__DOT__dut__DOT__label_pixel = 1U;
                            }
                        }
                    }
                    if (((0U != (IData)(tb_a2o_render__DOT__dut__DOT__text_length)) 
                         & (8U > (IData)(tb_a2o_render__DOT__dut__DOT__glyph_y)))) {
                        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__commands = 0U;
                        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__slot 
                            = tb_a2o_render__DOT__dut__DOT__text_slot;
                        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__col 
                            = tb_a2o_render__DOT__dut__DOT__pixel_col;
                        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__row 
                            = tb_a2o_render__DOT__dut__DOT__pixel_row;
                        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__caps = 0U;
                        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__shifted = 0U;
                        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__col 
                            = vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__col;
                        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__row 
                            = vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__row;
                        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__65__col 
                            = vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__col;
                        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__65__row 
                            = vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__row;
                        __Vtemp_16 = VL_MATCHMASKED_I(32, (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__65__col), Vtb_a2o_render__ConstPool__CONST_ha43f0273_0);
                        __Vtemp_17 = VL_MATCHMASKED_I(32, (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__65__col), Vtb_a2o_render__ConstPool__CONST_ha43f0273_0);
                        __Vtemp_18 = VL_MATCHMASKED_I(32, (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__65__col), Vtb_a2o_render__ConstPool__CONST_ha43f0273_0);
                        __Vtemp_19 = VL_MATCHMASKED_I(32, (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__65__col), Vtb_a2o_render__ConstPool__CONST_h28073b5a_0);
                        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__65__Vfuncout 
                            = ((0U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__65__row))
                                ? Vtb_a2o_render__ConstPool__TABLE_hd9278b68_0
                               [__Vtemp_16] : ((1U 
                                                == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__65__row))
                                                ? Vtb_a2o_render__ConstPool__TABLE_h56d09cf6_0
                                               [__Vtemp_17]
                                                : (
                                                   (2U 
                                                    == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__65__row))
                                                    ? Vtb_a2o_render__ConstPool__TABLE_h94812359_0
                                                   [__Vtemp_18]
                                                    : 
                                                   ((3U 
                                                     == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__65__row))
                                                     ? Vtb_a2o_render__ConstPool__TABLE_hec430cdd_0
                                                    [__Vtemp_19]
                                                     : 0U))));
                        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__code 
                            = vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__65__Vfuncout;
                        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__Vfuncout 
                            = vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__code;
                        if (((0x41U <= (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__code)) 
                             & (0x5aU >= (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__code)))) {
                            if ((1U & (~ ((IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__shifted) 
                                          ^ (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__caps))))) {
                                vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__Vfuncout 
                                    = (0x000000ffU 
                                       & ((IData)(0x20U) 
                                          + (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__code)));
                            }
                        } else if (((0U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__row)) 
                                    & (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__shifted))) {
                            vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__Vfuncout 
                                = (((((((((1U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__col)) 
                                          | (2U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__col))) 
                                         | (3U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__col))) 
                                        | (4U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__col))) 
                                       | (5U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__col))) 
                                      | (6U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__col))) 
                                     | (7U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__col))) 
                                    | (8U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__col)))
                                    ? ((1U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__col))
                                        ? 0x21U : (
                                                   (2U 
                                                    == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__col))
                                                    ? 0x40U
                                                    : 
                                                   ((3U 
                                                     == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__col))
                                                     ? 0x23U
                                                     : 
                                                    ((4U 
                                                      == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__col))
                                                      ? 0x24U
                                                      : 
                                                     ((5U 
                                                       == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__col))
                                                       ? 0x25U
                                                       : 
                                                      ((6U 
                                                        == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__col))
                                                        ? 0x5eU
                                                        : 
                                                       ((7U 
                                                         == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__col))
                                                         ? 0x26U
                                                         : 0x2aU)))))))
                                    : ((9U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__col))
                                        ? 0x28U : (
                                                   (0x0aU 
                                                    == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__col))
                                                    ? 0x29U
                                                    : 
                                                   ((0x0bU 
                                                     == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__col))
                                                     ? 0x5fU
                                                     : 
                                                    ((0x0cU 
                                                      == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__col))
                                                      ? 0x2bU
                                                      : (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__code))))));
                        } else if (((1U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__row)) 
                                    & (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__shifted))) {
                            if ((0x0bU == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__col))) {
                                vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__Vfuncout = 0x7bU;
                            } else if ((0x0cU == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__col))) {
                                vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__Vfuncout = 0x7dU;
                            }
                        } else if (((2U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__row)) 
                                    & (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__shifted))) {
                            if ((0x0aU == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__col))) {
                                vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__Vfuncout = 0x3aU;
                            } else if ((0x0bU == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__col))) {
                                vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__Vfuncout = 0x22U;
                            } else if ((0x0cU == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__col))) {
                                vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__Vfuncout = 0x7eU;
                            }
                        } else if (((3U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__row)) 
                                    & (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__shifted))) {
                            if ((1U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__col))) {
                                vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__Vfuncout = 0x7cU;
                            } else if ((9U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__col))) {
                                vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__Vfuncout = 0x3cU;
                            } else if ((0x0aU == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__col))) {
                                vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__Vfuncout = 0x3eU;
                            } else if ((0x0bU == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__col))) {
                                vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__Vfuncout = 0x3fU;
                            }
                        }
                        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__Vfuncout 
                            = vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__Vfuncout;
                        if ((((IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__commands) 
                              & (0U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__row))) 
                             & (3U >= (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__col)))) {
                            __Vtemp_20 = VL_MATCHMASKED_I(32, (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__slot), Vtb_a2o_render__ConstPool__CONST_hcad9ca82_0);
                            __Vtemp_21 = VL_MATCHMASKED_I(32, (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__slot), Vtb_a2o_render__ConstPool__CONST_hcad9ca82_0);
                            __Vtemp_22 = VL_MATCHMASKED_I(32, (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__slot), Vtb_a2o_render__ConstPool__CONST_hcad9ca82_0);
                            __Vtemp_23 = VL_MATCHMASKED_I(32, (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__slot), Vtb_a2o_render__ConstPool__CONST_hcad9ca82_0);
                            vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__Vfuncout 
                                = ((0U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__col))
                                    ? Vtb_a2o_render__ConstPool__TABLE_h377dfdb7_0
                                   [__Vtemp_20] : (
                                                   (1U 
                                                    == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__col))
                                                    ? Vtb_a2o_render__ConstPool__TABLE_h3c2d2cfc_0
                                                   [__Vtemp_21]
                                                    : 
                                                   ((2U 
                                                     == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__col))
                                                     ? Vtb_a2o_render__ConstPool__TABLE_h4ab47f75_0
                                                    [__Vtemp_22]
                                                     : Vtb_a2o_render__ConstPool__TABLE_he7a41c67_0
                                                    [__Vtemp_23])));
                        } else if (((0U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__row)) 
                                    & (0U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__col)))) {
                            vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__Vfuncout 
                                = ((0U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__slot))
                                    ? 0x45U : ((1U 
                                                == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__slot))
                                                ? 0x73U
                                                : 0x63U));
                        } else if (((0U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__row)) 
                                    & (0x0dU == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__col)))) {
                            vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__Vfuncout 
                                = ((0U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__slot))
                                    ? 0x44U : ((1U 
                                                == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__slot))
                                                ? 0x65U
                                                : 0x6cU));
                        } else if (((0U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__row)) 
                                    & (0x0eU == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__col)))) {
                            vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__Vfuncout 
                                = ((0U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__slot))
                                    ? 0x43U : ((1U 
                                                == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__slot))
                                                ? 0x4dU
                                                : 0x44U));
                        } else if (((1U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__row)) 
                                    & (0U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__col)))) {
                            vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__Vfuncout 
                                = ((0U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__slot))
                                    ? 0x55U : 0x5fU);
                        } else if (((1U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__row)) 
                                    & (0x0dU == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__col)))) {
                            vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__Vfuncout = 0x4dU;
                        } else if (((2U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__row)) 
                                    & (0U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__col)))) {
                            __Vtemp_24 = VL_MATCHMASKED_I(32, (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__slot), Vtb_a2o_render__ConstPool__CONST_hcad9ca82_0);
                            vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__Vfuncout 
                                = Vtb_a2o_render__ConstPool__TABLE_h017e8601_0
                                [__Vtemp_24];
                        } else if (((2U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__row)) 
                                    & (0x0dU == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__col)))) {
                            vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__Vfuncout 
                                = ((0U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__slot))
                                    ? 0x46U : 0x47U);
                        } else if (((3U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__row)) 
                                    & (0U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__col)))) {
                            vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__Vfuncout = 0x52U;
                        } else if (((3U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__row)) 
                                    & (0x0cU == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__col)))) {
                            __Vtemp_25 = VL_MATCHMASKED_I(32, (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__slot), Vtb_a2o_render__ConstPool__CONST_hb4617e49_0);
                            vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__Vfuncout 
                                = Vtb_a2o_render__ConstPool__TABLE_h65facfda_0
                                [__Vtemp_25];
                        } else if (((4U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__row)) 
                                    & (0U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__col)))) {
                            __Vtemp_26 = VL_MATCHMASKED_I(32, (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__slot), Vtb_a2o_render__ConstPool__CONST_hcad9ca82_0);
                            vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__Vfuncout 
                                = Vtb_a2o_render__ConstPool__TABLE_hd44c1dd2_0
                                [__Vtemp_26];
                        } else if (((4U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__row)) 
                                    & (1U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__col)))) {
                            vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__Vfuncout = 0x41U;
                        } else if (((4U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__row)) 
                                    & (3U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__col)))) {
                            vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__Vfuncout = 0x40U;
                        } else if ((4U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__row))) {
                            __Vtemp_27 = VL_MATCHMASKED_I(32, (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__col), Vtb_a2o_render__ConstPool__CONST_h4e0cf568_0);
                            vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__Vfuncout 
                                = Vtb_a2o_render__ConstPool__TABLE_h0f510cdb_0
                                [__Vtemp_27];
                        }
                        tb_a2o_render__DOT__dut__DOT__requested_character 
                            = vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__Vfuncout;
                        tb_a2o_render__DOT__font_alternate 
                            = (((((1U == (IData)(tb_a2o_render__DOT__dut__DOT__pixel_row)) 
                                  & ((0U == (IData)(tb_a2o_render__DOT__dut__DOT__pixel_col)) 
                                     | (0x0dU == (IData)(tb_a2o_render__DOT__dut__DOT__pixel_col)))) 
                                 | ((2U == (IData)(tb_a2o_render__DOT__dut__DOT__pixel_row)) 
                                    & (0x0dU == (IData)(tb_a2o_render__DOT__dut__DOT__pixel_col)))) 
                                | ((3U == (IData)(tb_a2o_render__DOT__dut__DOT__pixel_row)) 
                                   & (0U == (IData)(tb_a2o_render__DOT__dut__DOT__pixel_col)))) 
                               | ((4U == (IData)(tb_a2o_render__DOT__dut__DOT__pixel_row)) 
                                  & (((1U <= (IData)(tb_a2o_render__DOT__dut__DOT__pixel_col)) 
                                      & (7U >= (IData)(tb_a2o_render__DOT__dut__DOT__pixel_col))) 
                                     & (2U != (IData)(tb_a2o_render__DOT__dut__DOT__pixel_col)))));
                        if ((((4U == (IData)(tb_a2o_render__DOT__dut__DOT__pixel_row)) 
                              & (8U == (IData)(tb_a2o_render__DOT__dut__DOT__pixel_col))) 
                             & (IData)(tb_a2o_render__DOT__dut__DOT__label_pixel))) {
                            vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_diamond_pixel__66__y 
                                = (7U & (IData)(tb_a2o_render__DOT__dut__DOT__glyph_y));
                            vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_diamond_pixel__66__x 
                                = tb_a2o_render__DOT__dut__DOT__glyph_column;
                            vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__diamond_pixel__67__y 
                                = vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_diamond_pixel__66__y;
                            vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__diamond_pixel__67__x 
                                = vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_diamond_pixel__66__x;
                            vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__diamond_pixel__67__Vfuncout 
                                = ((((((1U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__diamond_pixel__67__y)) 
                                       & (3U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__diamond_pixel__67__x))) 
                                      | ((2U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__diamond_pixel__67__y)) 
                                         & ((2U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__diamond_pixel__67__x)) 
                                            | (4U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__diamond_pixel__67__x))))) 
                                     | ((3U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__diamond_pixel__67__y)) 
                                        & ((1U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__diamond_pixel__67__x)) 
                                           | (5U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__diamond_pixel__67__x))))) 
                                    | ((4U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__diamond_pixel__67__y)) 
                                       & ((2U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__diamond_pixel__67__x)) 
                                          | (4U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__diamond_pixel__67__x))))) 
                                   | ((5U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__diamond_pixel__67__y)) 
                                      & (3U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__diamond_pixel__67__x))));
                            vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_diamond_pixel__66____VlefCall_0__diamond_pixel 
                                = vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__diamond_pixel__67__Vfuncout;
                            vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_diamond_pixel__66__Vfuncout 
                                = vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_diamond_pixel__66____VlefCall_0__diamond_pixel;
                            tb_a2o_render__DOT__dut__DOT__glyph_pixel 
                                = vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_diamond_pixel__66__Vfuncout;
                        } else if (tb_a2o_render__DOT__dut__DOT__label_pixel) {
                            vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_font_pixel__70__alternate 
                                = tb_a2o_render__DOT__font_alternate;
                            vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_font_pixel__70__column 
                                = tb_a2o_render__DOT__dut__DOT__glyph_column;
                            vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_font_pixel__70__Vfuncout 
                                = (1U & ((IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_font_pixel__70__alternate)
                                          ? (~ (0xffU 
                                                >> (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_font_pixel__70__column)))
                                          : (0xffU 
                                             >> (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_font_pixel__70__column))));
                            tb_a2o_render__DOT__dut__DOT__glyph_pixel 
                                = vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_font_pixel__70__Vfuncout;
                        }
                    }
                }
            }
        }
    }
    if (tb_a2o_render__DOT__dut__DOT__panel_pixel) {
        tb_a2o_render__DOT__dut__DOT__overlay_color 
            = ((IData)(tb_a2o_render__DOT__dut__DOT__border_pixel)
                ? 0x00b8b8b0U : 0x00d0c4b1U);
        if (tb_a2o_render__DOT__dut__DOT__well_pixel) {
            tb_a2o_render__DOT__dut__DOT__overlay_color 
                = ((IData)(tb_a2o_render__DOT__dut__DOT__separator_pixel)
                    ? 0x004f504cU : 0x00686a65U);
        }
        if (tb_a2o_render__DOT__dut__DOT__badge_pixel) {
            tb_a2o_render__DOT__dut__DOT__overlay_color 
                = tb_a2o_render__DOT__dut__DOT__badge_color;
        }
        if (tb_a2o_render__DOT__dut__DOT__on_light_pixel) {
            tb_a2o_render__DOT__dut__DOT__overlay_color = 0x00656864U;
        }
        if (tb_a2o_render__DOT__dut__DOT__on_light_border_pixel) {
            tb_a2o_render__DOT__dut__DOT__overlay_color = 0x0020211fU;
        }
        if (tb_a2o_render__DOT__dut__DOT__on_light_lit_pixel) {
            tb_a2o_render__DOT__dut__DOT__overlay_color = 0x00a8d89aU;
        }
        if (tb_a2o_render__DOT__dut__DOT__key_pixel) {
            tb_a2o_render__DOT__dut__DOT__overlay_color 
                = ((IData)(tb_a2o_render__DOT__dut__DOT__selected_pixel)
                    ? 0x00506d61U : ((IData)(tb_a2o_render__DOT__dut__DOT__latched_pixel)
                                      ? 0x008a7040U
                                      : 0x00343633U));
        }
        if (tb_a2o_render__DOT__dut__DOT__key_shadow_pixel) {
            tb_a2o_render__DOT__dut__DOT__overlay_color 
                = ((IData)(tb_a2o_render__DOT__dut__DOT__selected_pixel)
                    ? 0x003b5148U : ((IData)(tb_a2o_render__DOT__dut__DOT__latched_pixel)
                                      ? 0x0066522fU
                                      : 0x004f504cU));
        }
        if (tb_a2o_render__DOT__dut__DOT__glyph_pixel) {
            tb_a2o_render__DOT__dut__DOT__overlay_color 
                = ((IData)(tb_a2o_render__DOT__dut__DOT__glyph_inactive)
                    ? 0x008f8c84U : 0x00f2eee2U);
        }
        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__blend_color__71__mode = 0U;
        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__blend_color__71__foreground 
            = tb_a2o_render__DOT__dut__DOT__overlay_color;
        vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__blend_color__71__background = 0U;
        vlSelfRef.tb_a2o_render__DOT__dut__DOT____VlemCall_16__blend_color = 0;
        if ((2U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__blend_color__71__mode))) {
            vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__blend50__73__foreground 
                = vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__blend_color__71__foreground;
            vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__blend50__73__background 
                = vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__blend_color__71__background;
            vlSelfRef.tb_a2o_render__DOT__dut__DOT____VlemCall_16__blend_color = 0;
            vlSelfRef.tb_a2o_render__DOT__dut__DOT____VlemCall_16__blend_color 
                = ((0x0000ffffU & vlSelfRef.tb_a2o_render__DOT__dut__DOT____VlemCall_16__blend_color) 
                   | (0x00ff0000U & (((0x0000007fU 
                                       & (vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__blend50__73__background 
                                          >> 0x11U)) 
                                      + (0x0000007fU 
                                         & (vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__blend50__73__foreground 
                                            >> 0x11U))) 
                                     << 0x00000010U)));
            vlSelfRef.tb_a2o_render__DOT__dut__DOT____VlemCall_16__blend_color 
                = ((0x00ff00ffU & vlSelfRef.tb_a2o_render__DOT__dut__DOT____VlemCall_16__blend_color) 
                   | (0x0000ff00U & (((0x0000007fU 
                                       & (vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__blend50__73__background 
                                          >> 9U)) + 
                                      (0x0000007fU 
                                       & (vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__blend50__73__foreground 
                                          >> 9U))) 
                                     << 8U)));
            vlSelfRef.tb_a2o_render__DOT__dut__DOT____VlemCall_16__blend_color 
                = ((0x00ffff00U & vlSelfRef.tb_a2o_render__DOT__dut__DOT____VlemCall_16__blend_color) 
                   | (0x000000ffU & ((0x0000007fU & 
                                      (vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__blend50__73__background 
                                       >> 1U)) + (0x0000007fU 
                                                  & (vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__blend50__73__foreground 
                                                     >> 1U)))));
        } else if ((3U == (IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__blend_color__71__mode))) {
            vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__blend75__74__foreground 
                = vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__blend_color__71__foreground;
            vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__blend75__74__background 
                = vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__blend_color__71__background;
            vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__blend75__74__red_sum 
                = (0x000003ffU & (((0x000000ffU & (vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__blend75__74__background 
                                                   >> 0x10U)) 
                                   + (0x000001feU & 
                                      (vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__blend75__74__background 
                                       >> 0x0000000fU))) 
                                  + (0x000000ffU & 
                                     (vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__blend75__74__foreground 
                                      >> 0x10U))));
            vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__blend75__74__green_sum 
                = (0x000003ffU & (((0x000000ffU & (vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__blend75__74__background 
                                                   >> 8U)) 
                                   + (0x000001feU & 
                                      (vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__blend75__74__background 
                                       >> 7U))) + (0x000000ffU 
                                                   & (vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__blend75__74__foreground 
                                                      >> 8U))));
            vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__blend75__74__blue_sum 
                = (0x000003ffU & (((0x000000ffU & vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__blend75__74__background) 
                                   + (0x000001feU & 
                                      (vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__blend75__74__background 
                                       << 1U))) + (0x000000ffU 
                                                   & vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__blend75__74__foreground)));
            vlSelfRef.tb_a2o_render__DOT__dut__DOT____VlemCall_16__blend_color 
                = ((0x00ff0000U & ((IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__blend75__74__red_sum) 
                                   << 0x0000000eU)) 
                   | ((0x0000ff00U & ((IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__blend75__74__green_sum) 
                                      << 6U)) | (0x000000ffU 
                                                 & ((IData)(vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__blend75__74__blue_sum) 
                                                    >> 2U))));
        } else {
            vlSelfRef.tb_a2o_render__DOT__dut__DOT____VlemCall_16__blend_color 
                = vlSelfRef.__Vfunc_tb_a2o_render__DOT__dut__DOT__blend_color__71__foreground;
        }
    } else {
        vlSelfRef.tb_a2o_render__DOT__dut__DOT____VlemCall_16__blend_color = 0U;
    }
    vlSelfRef.tb_a2o_render__DOT__rgb_out = vlSelfRef.tb_a2o_render__DOT__dut__DOT____VlemCall_16__blend_color;
    vlSelfRef.tb_a2o_render__DOT__dut__DOT__rcol_chrome 
        = (((0U == (IData)(tb_a2o_render__DOT__dut__DOT__pixel_row)) 
            & (0x0eU == (IData)(tb_a2o_render__DOT__dut__DOT__pixel_col))) 
           | (((2U == (IData)(tb_a2o_render__DOT__dut__DOT__pixel_row)) 
               & (0x0dU == (IData)(tb_a2o_render__DOT__dut__DOT__pixel_col))) 
              | ((4U == (IData)(tb_a2o_render__DOT__dut__DOT__pixel_row)) 
                 & (8U == (IData)(tb_a2o_render__DOT__dut__DOT__pixel_col)))));
}

void Vtb_a2o_render___024root___timing_ready(Vtb_a2o_render___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_render___024root___timing_ready\n"); );
    Vtb_a2o_render__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((2ULL & vlSelfRef.__VactTriggered[1U])) {
        vlSelfRef.__VtrigSched_h2127ded5__0.ready("@(negedge tb_a2o_render.clk)");
    }
}

void Vtb_a2o_render___024root___timing_resume(Vtb_a2o_render___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_render___024root___timing_resume\n"); );
    Vtb_a2o_render__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VtrigSched_h2127ded5__0.moveToResumeQueue(
                                                          "@(negedge tb_a2o_render.clk)");
    vlSelfRef.__VtrigSched_h2127ded5__0.resume("@(negedge tb_a2o_render.clk)");
    if ((4ULL & vlSelfRef.__VactTriggered[1U])) {
        vlSelfRef.__VdlySched.resume();
    }
}

void Vtb_a2o_render___024root___trigger_orInto__act_vec_ext(VlUnpacked<QData/*63:0*/, 3> &out, const VlUnpacked<QData/*63:0*/, 2> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_render___024root___trigger_orInto__act_vec_ext\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = (out[n] | in[n]);
        n = ((IData)(1U) + n);
    } while ((1U >= n));
}

void Vtb_a2o_render___024root___trigger_orInto__act_ext_vec(VlUnpacked<QData/*63:0*/, 2> &out, const VlUnpacked<QData/*63:0*/, 3> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_render___024root___trigger_orInto__act_ext_vec\n"); );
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
VL_ATTR_COLD void Vtb_a2o_render___024root___dump_triggers__act_ext(const VlUnpacked<QData/*63:0*/, 3> &ext, const std::string &tag);
#endif  // VL_DEBUG
bool Vtb_a2o_render___024root___trigger_anySet__act_ext(const VlUnpacked<QData/*63:0*/, 3> &in);

bool Vtb_a2o_render___024root___eval_phase__act(Vtb_a2o_render___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_render___024root___eval_phase__act\n"); );
    Vtb_a2o_render__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VactExecute;
    // Body
    {
        // Inlined CFunc: _eval_triggers_vec__act
        vlSelfRef.__VactTriggered[0U] = (QData)((IData)(
                                                        ((IData)(vlSelfRef.tb_a2o_render__DOT__clk) 
                                                         & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_render__DOT__clk__0)))));
        vlSelfRef.__VactTriggered[1U] = (QData)((IData)(
                                                        ((vlSelfRef.__VdlySched.awaitingCurrentTime() 
                                                          << 2U) 
                                                         | ((((~ (IData)(vlSelfRef.tb_a2o_render__DOT__clk)) 
                                                              & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_render__DOT__clk__0)) 
                                                             << 1U) 
                                                            | ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__rcol_chrome) 
                                                               != (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_render__DOT__dut__DOT__rcol_chrome__0))))));
        vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_render__DOT__clk__0 
            = vlSelfRef.tb_a2o_render__DOT__clk;
        vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_render__DOT__dut__DOT__rcol_chrome__0 
            = vlSelfRef.tb_a2o_render__DOT__dut__DOT__rcol_chrome;
    }
    Vtb_a2o_render___024root___timing_ready(vlSelf);
    Vtb_a2o_render___024root___trigger_orInto__act_vec_ext(vlSelfRef.__VactTriggered, vlSelfRef.__VactTriggeredAcc);
    Vtb_a2o_render___024root___eval_triggers_ext__act(vlSelf, vlSelfRef.__VnbaTriggered);
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_a2o_render___024root___dump_triggers__act_ext(vlSelfRef.__VactTriggered, "act"s);
    }
#endif
    Vtb_a2o_render___024root___trigger_orInto__act_ext_vec(vlSelfRef.__VnbaTriggered, vlSelfRef.__VactTriggered);
    __VactExecute = Vtb_a2o_render___024root___trigger_anySet__act_ext(vlSelfRef.__VactTriggered);
    if (__VactExecute) {
        vlSelfRef.__VactTriggeredAcc.fill(0ULL);
        Vtb_a2o_render___024root___timing_resume(vlSelf);
        {
            // Inlined CFunc: _eval_act
            if ((1ULL & vlSelfRef.__VactTriggered[0U])) {
                {
                    // Inlined CFunc: _act_sequent__TOP__0
                    if (((IData)(vlSelfRef.tb_a2o_render__DOT__reset) 
                         | (IData)(vlSelfRef.tb_a2o_render__DOT__vblank))) {
                        vlSelfRef.__Vdly__tb_a2o_render__DOT__dut__DOT__video_y = 0U;
                        vlSelfRef.__VdlyMask__tb_a2o_render__DOT__dut__DOT__video_y = 0x01ffU;
                        vlSelfRef.__Vdly__tb_a2o_render__DOT__dut__DOT__source_x = 0U;
                    } else {
                        if (((~ (IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__hblank_d)) 
                             & (IData)(vlSelfRef.tb_a2o_render__DOT__hblank))) {
                            vlSelfRef.__Vdly__tb_a2o_render__DOT__dut__DOT__video_y 
                                = (0x000001ffU & ((IData)(1U) 
                                                  + vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y))));
                            vlSelfRef.__VdlyMask__tb_a2o_render__DOT__dut__DOT__video_y = 0x01ffU;
                        }
                        vlSelfRef.__Vdly__tb_a2o_render__DOT__dut__DOT__source_x 
                            = ((IData)(vlSelfRef.tb_a2o_render__DOT__hblank)
                                ? 0U : (0x000003ffU 
                                        & ((IData)(1U) 
                                           + vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x)))));
                    }
                    vlSelfRef.__VdlyMask__tb_a2o_render__DOT__dut__DOT__source_x = 0x03ffU;
                }
            }
            if ((1ULL & vlSelfRef.__VactTriggered[2U])) {
                {
                    // Inlined CFunc: _act_sequent__TOP__1
                    vlSelfRef.__Vdly__tb_a2o_render__DOT__dut__DOT__hblank_d 
                        = vlSelfRef.tb_a2o_render__DOT__dut__DOT__hblank_d;
                }
            }
            if ((6ULL & vlSelfRef.__VactTriggered[1U])) {
                Vtb_a2o_render___024root___act_comb__TOP__0(vlSelf);
            }
            if ((1ULL & vlSelfRef.__VactTriggered[0U])) {
                {
                    // Inlined CFunc: _act_sequent__TOP__2
                    vlSelfRef.__Vdly__tb_a2o_render__DOT__dut__DOT__hblank_d 
                        = vlSelfRef.tb_a2o_render__DOT__hblank;
                }
            }
            if ((7ULL & vlSelfRef.__VactTriggered[1U])) {
                Vtb_a2o_render___024root___act_comb__TOP__1(vlSelf);
            }
        }
    }
    return (__VactExecute);
}

bool Vtb_a2o_render___024root___trigger_anySet__act_ext(const VlUnpacked<QData/*63:0*/, 3> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_render___024root___trigger_anySet__act_ext\n"); );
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

bool Vtb_a2o_render___024root___eval_phase__inact(Vtb_a2o_render___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_render___024root___eval_phase__inact\n"); );
    Vtb_a2o_render__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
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

void Vtb_a2o_render___024root___trigger_clear__act(VlUnpacked<QData/*63:0*/, 2> &out) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_render___024root___trigger_clear__act\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = 0ULL;
        n = ((IData)(1U) + n);
    } while ((2U > n));
}

bool Vtb_a2o_render___024root___eval_phase__nba(Vtb_a2o_render___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_render___024root___eval_phase__nba\n"); );
    Vtb_a2o_render__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = Vtb_a2o_render___024root___trigger_anySet__act(vlSelfRef.__VnbaTriggered);
    if (__VnbaExecute) {
        {
            // Inlined CFunc: _eval_nba
            if ((1ULL & vlSelfRef.__VnbaTriggered[0U])) {
                {
                    // Inlined CFunc: _nba_sequent__TOP__0
                    vlSelfRef.tb_a2o_render__DOT__dut__DOT__hblank_d 
                        = vlSelfRef.__Vdly__tb_a2o_render__DOT__dut__DOT__hblank_d;
                    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y 
                        = (((IData)(vlSelfRef.__Vdly__tb_a2o_render__DOT__dut__DOT__video_y) 
                            & (IData)(vlSelfRef.__VdlyMask__tb_a2o_render__DOT__dut__DOT__video_y)) 
                           | ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y) 
                              & (~ (IData)(vlSelfRef.__VdlyMask__tb_a2o_render__DOT__dut__DOT__video_y))));
                    vlSelfRef.__VdlyMask__tb_a2o_render__DOT__dut__DOT__video_y = 0U;
                    vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x 
                        = (((IData)(vlSelfRef.__Vdly__tb_a2o_render__DOT__dut__DOT__source_x) 
                            & (IData)(vlSelfRef.__VdlyMask__tb_a2o_render__DOT__dut__DOT__source_x)) 
                           | ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x) 
                              & (~ (IData)(vlSelfRef.__VdlyMask__tb_a2o_render__DOT__dut__DOT__source_x))));
                    vlSelfRef.__VdlyMask__tb_a2o_render__DOT__dut__DOT__source_x = 0U;
                }
            }
            if (((6ULL & vlSelfRef.__VnbaTriggered[1U]) 
                 | (1ULL & vlSelfRef.__VnbaTriggered[0U]))) {
                {
                    // Inlined CFunc: _nba_comb__TOP__0
                    vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_x 
                        = vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x__VforceVec.read((SData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x));
                }
            }
            if (((7ULL & vlSelfRef.__VnbaTriggered[1U]) 
                 | (1ULL & vlSelfRef.__VnbaTriggered[0U]))) {
                Vtb_a2o_render___024root___act_comb__TOP__1(vlSelf);
            }
        }
        Vtb_a2o_render___024root___trigger_clear__act(vlSelfRef.__VnbaTriggered);
    }
    return (__VnbaExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_a2o_render___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 2> &triggers, const std::string &tag);
#endif  // VL_DEBUG

void Vtb_a2o_render___024root___eval(Vtb_a2o_render___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_render___024root___eval\n"); );
    Vtb_a2o_render__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ __VnbaIterCount;
    // Body
    __VnbaIterCount = 0U;
    do {
        if (VL_UNLIKELY(((0x00002710U < __VnbaIterCount)))) {
#ifdef VL_DEBUG
            Vtb_a2o_render___024root___dump_triggers__act(vlSelfRef.__VnbaTriggered, "nba"s);
#endif
            VL_FATAL_MT("verilog/tb\\tb_a2o_render.sv", 7, "", "DIDNOTCONVERGE: NBA region did not converge after '--converge-limit' of 10000 tries");
        }
        __VnbaIterCount = ((IData)(1U) + __VnbaIterCount);
        vlSelfRef.__VinactIterCount = 0U;
        do {
            if (VL_UNLIKELY(((0x00002710U < vlSelfRef.__VinactIterCount)))) {
                VL_FATAL_MT("verilog/tb\\tb_a2o_render.sv", 7, "", "DIDNOTCONVERGE: Inactive region did not converge after '--converge-limit' of 10000 tries");
            }
            vlSelfRef.__VinactIterCount = ((IData)(1U) 
                                           + vlSelfRef.__VinactIterCount);
            vlSelfRef.__VactIterCount = 0U;
            do {
                if (VL_UNLIKELY(((0x00002710U < vlSelfRef.__VactIterCount)))) {
#ifdef VL_DEBUG
                    Vtb_a2o_render___024root___dump_triggers__act_ext(vlSelfRef.__VactTriggered, "act"s);
#endif
                    VL_FATAL_MT("verilog/tb\\tb_a2o_render.sv", 7, "", "DIDNOTCONVERGE: Active region did not converge after '--converge-limit' of 10000 tries");
                }
                vlSelfRef.__VactIterCount = ((IData)(1U) 
                                             + vlSelfRef.__VactIterCount);
                vlSelfRef.__VactPhaseResult = Vtb_a2o_render___024root___eval_phase__act(vlSelf);
            } while (vlSelfRef.__VactPhaseResult);
            vlSelfRef.__VinactPhaseResult = Vtb_a2o_render___024root___eval_phase__inact(vlSelf);
        } while (vlSelfRef.__VinactPhaseResult);
        vlSelfRef.__VnbaPhaseResult = Vtb_a2o_render___024root___eval_phase__nba(vlSelf);
    } while (vlSelfRef.__VnbaPhaseResult);
}

void Vtb_a2o_render___024root____VbeforeTrig_h2127ded5__0(Vtb_a2o_render___024root* vlSelf, const char* __VeventDescription) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_render___024root____VbeforeTrig_h2127ded5__0\n"); );
    Vtb_a2o_render__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    VlUnpacked<QData/*63:0*/, 2> __VTmp;
    // Body
    __VTmp[0U] = 0ULL;
    __VTmp[1U] = (QData)((IData)((((~ (IData)(vlSelfRef.tb_a2o_render__DOT__clk)) 
                                   & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_render__DOT__clk__0)) 
                                  << 1U)));
    vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_render__DOT__clk__0 
        = vlSelfRef.tb_a2o_render__DOT__clk;
    if ((2ULL & __VTmp[1U])) {
        vlSelfRef.__VtrigSched_h2127ded5__0.ready(__VeventDescription);
    }
    vlSelfRef.__VactTriggeredAcc[1U] = (vlSelfRef.__VactTriggeredAcc[1U] 
                                        | __VTmp[1U]);
}

#ifdef VL_DEBUG
void Vtb_a2o_render___024root___eval_debug_assertions(Vtb_a2o_render___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_render___024root___eval_debug_assertions\n"); );
    Vtb_a2o_render__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}
#endif  // VL_DEBUG
