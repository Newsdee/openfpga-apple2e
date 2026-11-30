// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_a2o_loader.h for the primary calling header

#include "Vtb_a2o_loader__pch.h"

VlCoroutine Vtb_a2o_loader___024root___eval_initial__TOP__Vtiming__0(Vtb_a2o_loader___024root* vlSelf);
VlCoroutine Vtb_a2o_loader___024root___eval_initial__TOP__Vtiming__1(Vtb_a2o_loader___024root* vlSelf);
VlCoroutine Vtb_a2o_loader___024root___eval_initial__TOP__Vtiming__2(Vtb_a2o_loader___024root* vlSelf);
VlCoroutine Vtb_a2o_loader___024root___eval_initial__TOP__Vtiming__3(Vtb_a2o_loader___024root* vlSelf);

void Vtb_a2o_loader___024root___eval_initial(Vtb_a2o_loader___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_loader___024root___eval_initial\n"); );
    Vtb_a2o_loader__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_a2o_loader___024root___eval_initial__TOP__Vtiming__0(vlSelf);
    Vtb_a2o_loader___024root___eval_initial__TOP__Vtiming__1(vlSelf);
    Vtb_a2o_loader___024root___eval_initial__TOP__Vtiming__2(vlSelf);
    Vtb_a2o_loader___024root___eval_initial__TOP__Vtiming__3(vlSelf);
}

VlCoroutine Vtb_a2o_loader___024root___eval_initial__TOP__Vtiming__0(Vtb_a2o_loader___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_loader___024root___eval_initial__TOP__Vtiming__0\n"); );
    Vtb_a2o_loader__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    while (true) {
        co_await vlSelfRef.__VdlySched.delay(0x0000000000001a4eULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             23);
        vlSelfRef.tb_a2o_loader__DOT__clk_74a = (1U 
                                                 & (~ (IData)(vlSelfRef.tb_a2o_loader__DOT__clk_74a)));
    }
    co_return;
}

VlCoroutine Vtb_a2o_loader___024root___eval_initial__TOP__Vtiming__1(Vtb_a2o_loader___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_loader___024root___eval_initial__TOP__Vtiming__1\n"); );
    Vtb_a2o_loader__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    while (true) {
        co_await vlSelfRef.__VdlySched.delay(0x000000000000886aULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             24);
        vlSelfRef.tb_a2o_loader__DOT__clk_m = (1U & 
                                               (~ (IData)(vlSelfRef.tb_a2o_loader__DOT__clk_m)));
    }
    co_return;
}

void Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(Vtb_a2o_loader___024root* vlSelf, const char* __VeventDescription);
void Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(Vtb_a2o_loader___024root* vlSelf, const char* __VeventDescription);
void Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(Vtb_a2o_loader___024root* vlSelf, const char* __VeventDescription);

VlCoroutine Vtb_a2o_loader___024root___eval_initial__TOP__Vtiming__2(Vtb_a2o_loader___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_loader___024root___eval_initial__TOP__Vtiming__2\n"); );
    Vtb_a2o_loader__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ tb_a2o_loader__DOT__unnamedblk1_2__DOT____Vrepeat1;
    tb_a2o_loader__DOT__unnamedblk1_2__DOT____Vrepeat1 = 0;
    IData/*31:0*/ tb_a2o_loader__DOT__unnamedblk1_3__DOT____Vrepeat2;
    tb_a2o_loader__DOT__unnamedblk1_3__DOT____Vrepeat2 = 0;
    IData/*31:0*/ tb_a2o_loader__DOT__unnamedblk1_4__DOT____Vrepeat3;
    tb_a2o_loader__DOT__unnamedblk1_4__DOT____Vrepeat3 = 0;
    IData/*31:0*/ tb_a2o_loader__DOT__unnamedblk1_5__DOT____Vrepeat4;
    tb_a2o_loader__DOT__unnamedblk1_5__DOT____Vrepeat4 = 0;
    IData/*31:0*/ tb_a2o_loader__DOT__unnamedblk1_6__DOT____Vrepeat5;
    tb_a2o_loader__DOT__unnamedblk1_6__DOT____Vrepeat5 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__0__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__0__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__1__n;
    __Vtask_tb_a2o_loader__DOT__set_size__1__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__2__n;
    __Vtask_tb_a2o_loader__DOT__dma__2__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__2__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__2__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__2__nw;
    __Vtask_tb_a2o_loader__DOT__dma__2__nw = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__3__expect_v;
    __Vtask_tb_a2o_loader__DOT__wait_valid__3__expect_v = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__3__timeout_us;
    __Vtask_tb_a2o_loader__DOT__wait_valid__3__timeout_us = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__3__t;
    __Vtask_tb_a2o_loader__DOT__wait_valid__3__t = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__4__cond;
    __Vtask_tb_a2o_loader__DOT__chk__4__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__5__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__5__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__6__cond;
    __Vtask_tb_a2o_loader__DOT__chk__6__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__7__cond;
    __Vtask_tb_a2o_loader__DOT__chk__7__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__8__cond;
    __Vtask_tb_a2o_loader__DOT__chk__8__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__9__n;
    __Vtask_tb_a2o_loader__DOT__readback__9__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__9__unnamedblk3__DOT__i;
    __Vtask_tb_a2o_loader__DOT__readback__9__unnamedblk3__DOT__i = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__10__cond;
    __Vtask_tb_a2o_loader__DOT__chk__10__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_ok__11__n;
    __Vtask_tb_a2o_loader__DOT__load_ok__11__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__12__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__12__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__13__n;
    __Vtask_tb_a2o_loader__DOT__set_size__13__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__14__n;
    __Vtask_tb_a2o_loader__DOT__dma__14__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__14__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__14__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__14__nw;
    __Vtask_tb_a2o_loader__DOT__dma__14__nw = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__15__expect_v;
    __Vtask_tb_a2o_loader__DOT__wait_valid__15__expect_v = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__15__timeout_us;
    __Vtask_tb_a2o_loader__DOT__wait_valid__15__timeout_us = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__15__t;
    __Vtask_tb_a2o_loader__DOT__wait_valid__15__t = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__16__cond;
    __Vtask_tb_a2o_loader__DOT__chk__16__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__17__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__17__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__18__np;
    __Vtask_tb_a2o_loader__DOT__check_desc__18__np = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__18__nc;
    __Vtask_tb_a2o_loader__DOT__check_desc__18__nc = 0;
    VlQueue<SData/*9:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__18__egs;
    __Vtask_tb_a2o_loader__DOT__check_desc__18__egs.atDefault() = 0;
    VlQueue<SData/*9:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__18__egl;
    __Vtask_tb_a2o_loader__DOT__check_desc__18__egl.atDefault() = 0;
    VlQueue<CData/*3:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__18__egc;
    __Vtask_tb_a2o_loader__DOT__check_desc__18__egc.atDefault() = 0;
    VlQueue<CData/*6:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__18__ek;
    __Vtask_tb_a2o_loader__DOT__check_desc__18__ek.atDefault() = 0;
    VlQueue<SData/*9:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__18__eo;
    __Vtask_tb_a2o_loader__DOT__check_desc__18__eo.atDefault() = 0;
    VlQueue<CData/*4:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__18__el;
    __Vtask_tb_a2o_loader__DOT__check_desc__18__el.atDefault() = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__18__unnamedblk4__DOT__p;
    __Vtask_tb_a2o_loader__DOT__check_desc__18__unnamedblk4__DOT__p = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__18__unnamedblk5__DOT__c;
    __Vtask_tb_a2o_loader__DOT__check_desc__18__unnamedblk5__DOT__c = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__19__cond;
    __Vtask_tb_a2o_loader__DOT__chk__19__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__20__cond;
    __Vtask_tb_a2o_loader__DOT__chk__20__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__21__cond;
    __Vtask_tb_a2o_loader__DOT__chk__21__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__22__cond;
    __Vtask_tb_a2o_loader__DOT__chk__22__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__23__cond;
    __Vtask_tb_a2o_loader__DOT__chk__23__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__24__cond;
    __Vtask_tb_a2o_loader__DOT__chk__24__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__25__cond;
    __Vtask_tb_a2o_loader__DOT__chk__25__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__26__n;
    __Vtask_tb_a2o_loader__DOT__readback__26__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__26__unnamedblk3__DOT__i;
    __Vtask_tb_a2o_loader__DOT__readback__26__unnamedblk3__DOT__i = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__27__cond;
    __Vtask_tb_a2o_loader__DOT__chk__27__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_ok__28__n;
    __Vtask_tb_a2o_loader__DOT__load_ok__28__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__29__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__29__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__30__n;
    __Vtask_tb_a2o_loader__DOT__set_size__30__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__31__n;
    __Vtask_tb_a2o_loader__DOT__dma__31__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__31__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__31__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__31__nw;
    __Vtask_tb_a2o_loader__DOT__dma__31__nw = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__32__expect_v;
    __Vtask_tb_a2o_loader__DOT__wait_valid__32__expect_v = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__32__timeout_us;
    __Vtask_tb_a2o_loader__DOT__wait_valid__32__timeout_us = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__32__t;
    __Vtask_tb_a2o_loader__DOT__wait_valid__32__t = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__33__cond;
    __Vtask_tb_a2o_loader__DOT__chk__33__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__34__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__34__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__35__np;
    __Vtask_tb_a2o_loader__DOT__check_desc__35__np = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__35__nc;
    __Vtask_tb_a2o_loader__DOT__check_desc__35__nc = 0;
    VlQueue<SData/*9:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__35__egs;
    __Vtask_tb_a2o_loader__DOT__check_desc__35__egs.atDefault() = 0;
    VlQueue<SData/*9:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__35__egl;
    __Vtask_tb_a2o_loader__DOT__check_desc__35__egl.atDefault() = 0;
    VlQueue<CData/*3:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__35__egc;
    __Vtask_tb_a2o_loader__DOT__check_desc__35__egc.atDefault() = 0;
    VlQueue<CData/*6:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__35__ek;
    __Vtask_tb_a2o_loader__DOT__check_desc__35__ek.atDefault() = 0;
    VlQueue<SData/*9:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__35__eo;
    __Vtask_tb_a2o_loader__DOT__check_desc__35__eo.atDefault() = 0;
    VlQueue<CData/*4:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__35__el;
    __Vtask_tb_a2o_loader__DOT__check_desc__35__el.atDefault() = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__35__unnamedblk4__DOT__p;
    __Vtask_tb_a2o_loader__DOT__check_desc__35__unnamedblk4__DOT__p = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__35__unnamedblk5__DOT__c;
    __Vtask_tb_a2o_loader__DOT__check_desc__35__unnamedblk5__DOT__c = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__36__cond;
    __Vtask_tb_a2o_loader__DOT__chk__36__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__37__cond;
    __Vtask_tb_a2o_loader__DOT__chk__37__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__38__cond;
    __Vtask_tb_a2o_loader__DOT__chk__38__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__39__cond;
    __Vtask_tb_a2o_loader__DOT__chk__39__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__40__cond;
    __Vtask_tb_a2o_loader__DOT__chk__40__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__41__cond;
    __Vtask_tb_a2o_loader__DOT__chk__41__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__42__cond;
    __Vtask_tb_a2o_loader__DOT__chk__42__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__43__n;
    __Vtask_tb_a2o_loader__DOT__readback__43__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__43__unnamedblk3__DOT__i;
    __Vtask_tb_a2o_loader__DOT__readback__43__unnamedblk3__DOT__i = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__44__cond;
    __Vtask_tb_a2o_loader__DOT__chk__44__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_ok__45__n;
    __Vtask_tb_a2o_loader__DOT__load_ok__45__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__46__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__46__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__47__n;
    __Vtask_tb_a2o_loader__DOT__set_size__47__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__48__n;
    __Vtask_tb_a2o_loader__DOT__dma__48__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__48__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__48__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__48__nw;
    __Vtask_tb_a2o_loader__DOT__dma__48__nw = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__49__expect_v;
    __Vtask_tb_a2o_loader__DOT__wait_valid__49__expect_v = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__49__timeout_us;
    __Vtask_tb_a2o_loader__DOT__wait_valid__49__timeout_us = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__49__t;
    __Vtask_tb_a2o_loader__DOT__wait_valid__49__t = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__50__cond;
    __Vtask_tb_a2o_loader__DOT__chk__50__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__51__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__51__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__52__np;
    __Vtask_tb_a2o_loader__DOT__check_desc__52__np = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__52__nc;
    __Vtask_tb_a2o_loader__DOT__check_desc__52__nc = 0;
    VlQueue<SData/*9:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__52__egs;
    __Vtask_tb_a2o_loader__DOT__check_desc__52__egs.atDefault() = 0;
    VlQueue<SData/*9:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__52__egl;
    __Vtask_tb_a2o_loader__DOT__check_desc__52__egl.atDefault() = 0;
    VlQueue<CData/*3:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__52__egc;
    __Vtask_tb_a2o_loader__DOT__check_desc__52__egc.atDefault() = 0;
    VlQueue<CData/*6:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__52__ek;
    __Vtask_tb_a2o_loader__DOT__check_desc__52__ek.atDefault() = 0;
    VlQueue<SData/*9:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__52__eo;
    __Vtask_tb_a2o_loader__DOT__check_desc__52__eo.atDefault() = 0;
    VlQueue<CData/*4:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__52__el;
    __Vtask_tb_a2o_loader__DOT__check_desc__52__el.atDefault() = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__52__unnamedblk4__DOT__p;
    __Vtask_tb_a2o_loader__DOT__check_desc__52__unnamedblk4__DOT__p = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__52__unnamedblk5__DOT__c;
    __Vtask_tb_a2o_loader__DOT__check_desc__52__unnamedblk5__DOT__c = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__53__cond;
    __Vtask_tb_a2o_loader__DOT__chk__53__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__54__cond;
    __Vtask_tb_a2o_loader__DOT__chk__54__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__55__cond;
    __Vtask_tb_a2o_loader__DOT__chk__55__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__56__cond;
    __Vtask_tb_a2o_loader__DOT__chk__56__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__57__cond;
    __Vtask_tb_a2o_loader__DOT__chk__57__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__58__cond;
    __Vtask_tb_a2o_loader__DOT__chk__58__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__59__cond;
    __Vtask_tb_a2o_loader__DOT__chk__59__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__60__n;
    __Vtask_tb_a2o_loader__DOT__readback__60__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__60__unnamedblk3__DOT__i;
    __Vtask_tb_a2o_loader__DOT__readback__60__unnamedblk3__DOT__i = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__61__cond;
    __Vtask_tb_a2o_loader__DOT__chk__61__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_ok__62__n;
    __Vtask_tb_a2o_loader__DOT__load_ok__62__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__63__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__63__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__64__n;
    __Vtask_tb_a2o_loader__DOT__set_size__64__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__65__n;
    __Vtask_tb_a2o_loader__DOT__dma__65__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__65__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__65__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__65__nw;
    __Vtask_tb_a2o_loader__DOT__dma__65__nw = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__66__expect_v;
    __Vtask_tb_a2o_loader__DOT__wait_valid__66__expect_v = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__66__timeout_us;
    __Vtask_tb_a2o_loader__DOT__wait_valid__66__timeout_us = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__66__t;
    __Vtask_tb_a2o_loader__DOT__wait_valid__66__t = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__67__cond;
    __Vtask_tb_a2o_loader__DOT__chk__67__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__68__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__68__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__69__np;
    __Vtask_tb_a2o_loader__DOT__check_desc__69__np = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__69__nc;
    __Vtask_tb_a2o_loader__DOT__check_desc__69__nc = 0;
    VlQueue<SData/*9:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__69__egs;
    __Vtask_tb_a2o_loader__DOT__check_desc__69__egs.atDefault() = 0;
    VlQueue<SData/*9:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__69__egl;
    __Vtask_tb_a2o_loader__DOT__check_desc__69__egl.atDefault() = 0;
    VlQueue<CData/*3:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__69__egc;
    __Vtask_tb_a2o_loader__DOT__check_desc__69__egc.atDefault() = 0;
    VlQueue<CData/*6:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__69__ek;
    __Vtask_tb_a2o_loader__DOT__check_desc__69__ek.atDefault() = 0;
    VlQueue<SData/*9:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__69__eo;
    __Vtask_tb_a2o_loader__DOT__check_desc__69__eo.atDefault() = 0;
    VlQueue<CData/*4:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__69__el;
    __Vtask_tb_a2o_loader__DOT__check_desc__69__el.atDefault() = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__69__unnamedblk4__DOT__p;
    __Vtask_tb_a2o_loader__DOT__check_desc__69__unnamedblk4__DOT__p = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__69__unnamedblk5__DOT__c;
    __Vtask_tb_a2o_loader__DOT__check_desc__69__unnamedblk5__DOT__c = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__70__cond;
    __Vtask_tb_a2o_loader__DOT__chk__70__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__71__cond;
    __Vtask_tb_a2o_loader__DOT__chk__71__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__72__cond;
    __Vtask_tb_a2o_loader__DOT__chk__72__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__73__cond;
    __Vtask_tb_a2o_loader__DOT__chk__73__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__74__cond;
    __Vtask_tb_a2o_loader__DOT__chk__74__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__75__cond;
    __Vtask_tb_a2o_loader__DOT__chk__75__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__76__cond;
    __Vtask_tb_a2o_loader__DOT__chk__76__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__77__n;
    __Vtask_tb_a2o_loader__DOT__readback__77__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__77__unnamedblk3__DOT__i;
    __Vtask_tb_a2o_loader__DOT__readback__77__unnamedblk3__DOT__i = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__78__cond;
    __Vtask_tb_a2o_loader__DOT__chk__78__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_ok__79__n;
    __Vtask_tb_a2o_loader__DOT__load_ok__79__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__80__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__80__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__81__n;
    __Vtask_tb_a2o_loader__DOT__set_size__81__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__82__n;
    __Vtask_tb_a2o_loader__DOT__dma__82__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__82__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__82__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__82__nw;
    __Vtask_tb_a2o_loader__DOT__dma__82__nw = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__83__expect_v;
    __Vtask_tb_a2o_loader__DOT__wait_valid__83__expect_v = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__83__timeout_us;
    __Vtask_tb_a2o_loader__DOT__wait_valid__83__timeout_us = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__83__t;
    __Vtask_tb_a2o_loader__DOT__wait_valid__83__t = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__84__cond;
    __Vtask_tb_a2o_loader__DOT__chk__84__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__85__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__85__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__86__np;
    __Vtask_tb_a2o_loader__DOT__check_desc__86__np = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__86__nc;
    __Vtask_tb_a2o_loader__DOT__check_desc__86__nc = 0;
    VlQueue<SData/*9:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__86__egs;
    __Vtask_tb_a2o_loader__DOT__check_desc__86__egs.atDefault() = 0;
    VlQueue<SData/*9:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__86__egl;
    __Vtask_tb_a2o_loader__DOT__check_desc__86__egl.atDefault() = 0;
    VlQueue<CData/*3:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__86__egc;
    __Vtask_tb_a2o_loader__DOT__check_desc__86__egc.atDefault() = 0;
    VlQueue<CData/*6:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__86__ek;
    __Vtask_tb_a2o_loader__DOT__check_desc__86__ek.atDefault() = 0;
    VlQueue<SData/*9:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__86__eo;
    __Vtask_tb_a2o_loader__DOT__check_desc__86__eo.atDefault() = 0;
    VlQueue<CData/*4:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__86__el;
    __Vtask_tb_a2o_loader__DOT__check_desc__86__el.atDefault() = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__86__unnamedblk4__DOT__p;
    __Vtask_tb_a2o_loader__DOT__check_desc__86__unnamedblk4__DOT__p = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__86__unnamedblk5__DOT__c;
    __Vtask_tb_a2o_loader__DOT__check_desc__86__unnamedblk5__DOT__c = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__87__cond;
    __Vtask_tb_a2o_loader__DOT__chk__87__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__88__cond;
    __Vtask_tb_a2o_loader__DOT__chk__88__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__89__cond;
    __Vtask_tb_a2o_loader__DOT__chk__89__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__90__cond;
    __Vtask_tb_a2o_loader__DOT__chk__90__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__91__cond;
    __Vtask_tb_a2o_loader__DOT__chk__91__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__92__cond;
    __Vtask_tb_a2o_loader__DOT__chk__92__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__93__cond;
    __Vtask_tb_a2o_loader__DOT__chk__93__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__94__n;
    __Vtask_tb_a2o_loader__DOT__readback__94__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__94__unnamedblk3__DOT__i;
    __Vtask_tb_a2o_loader__DOT__readback__94__unnamedblk3__DOT__i = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__95__cond;
    __Vtask_tb_a2o_loader__DOT__chk__95__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_ok__96__n;
    __Vtask_tb_a2o_loader__DOT__load_ok__96__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__97__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__97__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__98__n;
    __Vtask_tb_a2o_loader__DOT__set_size__98__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__99__n;
    __Vtask_tb_a2o_loader__DOT__dma__99__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__99__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__99__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__99__nw;
    __Vtask_tb_a2o_loader__DOT__dma__99__nw = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__100__expect_v;
    __Vtask_tb_a2o_loader__DOT__wait_valid__100__expect_v = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__100__timeout_us;
    __Vtask_tb_a2o_loader__DOT__wait_valid__100__timeout_us = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__100__t;
    __Vtask_tb_a2o_loader__DOT__wait_valid__100__t = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__101__cond;
    __Vtask_tb_a2o_loader__DOT__chk__101__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__102__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__102__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__103__np;
    __Vtask_tb_a2o_loader__DOT__check_desc__103__np = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__103__nc;
    __Vtask_tb_a2o_loader__DOT__check_desc__103__nc = 0;
    VlQueue<SData/*9:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__103__egs;
    __Vtask_tb_a2o_loader__DOT__check_desc__103__egs.atDefault() = 0;
    VlQueue<SData/*9:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__103__egl;
    __Vtask_tb_a2o_loader__DOT__check_desc__103__egl.atDefault() = 0;
    VlQueue<CData/*3:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__103__egc;
    __Vtask_tb_a2o_loader__DOT__check_desc__103__egc.atDefault() = 0;
    VlQueue<CData/*6:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__103__ek;
    __Vtask_tb_a2o_loader__DOT__check_desc__103__ek.atDefault() = 0;
    VlQueue<SData/*9:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__103__eo;
    __Vtask_tb_a2o_loader__DOT__check_desc__103__eo.atDefault() = 0;
    VlQueue<CData/*4:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__103__el;
    __Vtask_tb_a2o_loader__DOT__check_desc__103__el.atDefault() = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__103__unnamedblk4__DOT__p;
    __Vtask_tb_a2o_loader__DOT__check_desc__103__unnamedblk4__DOT__p = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__103__unnamedblk5__DOT__c;
    __Vtask_tb_a2o_loader__DOT__check_desc__103__unnamedblk5__DOT__c = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__104__cond;
    __Vtask_tb_a2o_loader__DOT__chk__104__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__105__cond;
    __Vtask_tb_a2o_loader__DOT__chk__105__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__106__cond;
    __Vtask_tb_a2o_loader__DOT__chk__106__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__107__cond;
    __Vtask_tb_a2o_loader__DOT__chk__107__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__108__cond;
    __Vtask_tb_a2o_loader__DOT__chk__108__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__109__cond;
    __Vtask_tb_a2o_loader__DOT__chk__109__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__110__cond;
    __Vtask_tb_a2o_loader__DOT__chk__110__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__111__n;
    __Vtask_tb_a2o_loader__DOT__readback__111__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__111__unnamedblk3__DOT__i;
    __Vtask_tb_a2o_loader__DOT__readback__111__unnamedblk3__DOT__i = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__112__cond;
    __Vtask_tb_a2o_loader__DOT__chk__112__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__113__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__113__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__114__n;
    __Vtask_tb_a2o_loader__DOT__set_size__114__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__115__n;
    __Vtask_tb_a2o_loader__DOT__dma__115__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__115__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__115__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__115__nw;
    __Vtask_tb_a2o_loader__DOT__dma__115__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__116__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__116__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__117__cond;
    __Vtask_tb_a2o_loader__DOT__chk__117__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__118__cond;
    __Vtask_tb_a2o_loader__DOT__chk__118__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__119__n;
    __Vtask_tb_a2o_loader__DOT__set_size__119__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__120__n;
    __Vtask_tb_a2o_loader__DOT__dma__120__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__120__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__120__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__120__nw;
    __Vtask_tb_a2o_loader__DOT__dma__120__nw = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__121__expect_v;
    __Vtask_tb_a2o_loader__DOT__wait_valid__121__expect_v = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__121__timeout_us;
    __Vtask_tb_a2o_loader__DOT__wait_valid__121__timeout_us = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__121__t;
    __Vtask_tb_a2o_loader__DOT__wait_valid__121__t = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__122__cond;
    __Vtask_tb_a2o_loader__DOT__chk__122__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__123__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__123__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__124__n;
    __Vtask_tb_a2o_loader__DOT__load_reject__124__n = 0;
    CData/*2:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__124__reason;
    __Vtask_tb_a2o_loader__DOT__load_reject__124__reason = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__125__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__125__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__126__n;
    __Vtask_tb_a2o_loader__DOT__set_size__126__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__127__n;
    __Vtask_tb_a2o_loader__DOT__dma__127__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__127__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__127__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__127__nw;
    __Vtask_tb_a2o_loader__DOT__dma__127__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__128__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__128__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__129__cond;
    __Vtask_tb_a2o_loader__DOT__chk__129__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__130__cond;
    __Vtask_tb_a2o_loader__DOT__chk__130__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__131__n;
    __Vtask_tb_a2o_loader__DOT__load_reject__131__n = 0;
    CData/*2:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__131__reason;
    __Vtask_tb_a2o_loader__DOT__load_reject__131__reason = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__132__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__132__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__133__n;
    __Vtask_tb_a2o_loader__DOT__set_size__133__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__134__n;
    __Vtask_tb_a2o_loader__DOT__dma__134__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__134__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__134__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__134__nw;
    __Vtask_tb_a2o_loader__DOT__dma__134__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__135__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__135__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__136__cond;
    __Vtask_tb_a2o_loader__DOT__chk__136__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__137__cond;
    __Vtask_tb_a2o_loader__DOT__chk__137__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__138__n;
    __Vtask_tb_a2o_loader__DOT__load_reject__138__n = 0;
    CData/*2:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__138__reason;
    __Vtask_tb_a2o_loader__DOT__load_reject__138__reason = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__139__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__139__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__140__n;
    __Vtask_tb_a2o_loader__DOT__set_size__140__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__141__n;
    __Vtask_tb_a2o_loader__DOT__dma__141__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__141__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__141__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__141__nw;
    __Vtask_tb_a2o_loader__DOT__dma__141__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__142__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__142__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__143__cond;
    __Vtask_tb_a2o_loader__DOT__chk__143__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__144__cond;
    __Vtask_tb_a2o_loader__DOT__chk__144__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__145__n;
    __Vtask_tb_a2o_loader__DOT__load_reject__145__n = 0;
    CData/*2:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__145__reason;
    __Vtask_tb_a2o_loader__DOT__load_reject__145__reason = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__146__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__146__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__147__n;
    __Vtask_tb_a2o_loader__DOT__set_size__147__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__148__n;
    __Vtask_tb_a2o_loader__DOT__dma__148__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__148__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__148__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__148__nw;
    __Vtask_tb_a2o_loader__DOT__dma__148__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__149__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__149__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__150__cond;
    __Vtask_tb_a2o_loader__DOT__chk__150__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__151__cond;
    __Vtask_tb_a2o_loader__DOT__chk__151__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__152__n;
    __Vtask_tb_a2o_loader__DOT__load_reject__152__n = 0;
    CData/*2:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__152__reason;
    __Vtask_tb_a2o_loader__DOT__load_reject__152__reason = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__153__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__153__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__154__n;
    __Vtask_tb_a2o_loader__DOT__set_size__154__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__155__n;
    __Vtask_tb_a2o_loader__DOT__dma__155__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__155__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__155__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__155__nw;
    __Vtask_tb_a2o_loader__DOT__dma__155__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__156__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__156__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__157__cond;
    __Vtask_tb_a2o_loader__DOT__chk__157__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__158__cond;
    __Vtask_tb_a2o_loader__DOT__chk__158__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__159__n;
    __Vtask_tb_a2o_loader__DOT__load_reject__159__n = 0;
    CData/*2:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__159__reason;
    __Vtask_tb_a2o_loader__DOT__load_reject__159__reason = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__160__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__160__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__161__n;
    __Vtask_tb_a2o_loader__DOT__set_size__161__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__162__n;
    __Vtask_tb_a2o_loader__DOT__dma__162__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__162__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__162__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__162__nw;
    __Vtask_tb_a2o_loader__DOT__dma__162__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__163__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__163__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__164__cond;
    __Vtask_tb_a2o_loader__DOT__chk__164__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__165__cond;
    __Vtask_tb_a2o_loader__DOT__chk__165__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__166__n;
    __Vtask_tb_a2o_loader__DOT__load_reject__166__n = 0;
    CData/*2:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__166__reason;
    __Vtask_tb_a2o_loader__DOT__load_reject__166__reason = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__167__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__167__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__168__n;
    __Vtask_tb_a2o_loader__DOT__set_size__168__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__169__n;
    __Vtask_tb_a2o_loader__DOT__dma__169__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__169__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__169__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__169__nw;
    __Vtask_tb_a2o_loader__DOT__dma__169__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__170__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__170__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__171__cond;
    __Vtask_tb_a2o_loader__DOT__chk__171__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__172__cond;
    __Vtask_tb_a2o_loader__DOT__chk__172__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__173__n;
    __Vtask_tb_a2o_loader__DOT__load_reject__173__n = 0;
    CData/*2:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__173__reason;
    __Vtask_tb_a2o_loader__DOT__load_reject__173__reason = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__174__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__174__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__175__n;
    __Vtask_tb_a2o_loader__DOT__set_size__175__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__176__n;
    __Vtask_tb_a2o_loader__DOT__dma__176__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__176__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__176__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__176__nw;
    __Vtask_tb_a2o_loader__DOT__dma__176__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__177__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__177__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__178__cond;
    __Vtask_tb_a2o_loader__DOT__chk__178__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__179__cond;
    __Vtask_tb_a2o_loader__DOT__chk__179__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__180__n;
    __Vtask_tb_a2o_loader__DOT__load_reject__180__n = 0;
    CData/*2:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__180__reason;
    __Vtask_tb_a2o_loader__DOT__load_reject__180__reason = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__181__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__181__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__182__n;
    __Vtask_tb_a2o_loader__DOT__set_size__182__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__183__n;
    __Vtask_tb_a2o_loader__DOT__dma__183__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__183__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__183__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__183__nw;
    __Vtask_tb_a2o_loader__DOT__dma__183__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__184__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__184__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__185__cond;
    __Vtask_tb_a2o_loader__DOT__chk__185__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__186__cond;
    __Vtask_tb_a2o_loader__DOT__chk__186__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__187__n;
    __Vtask_tb_a2o_loader__DOT__load_reject__187__n = 0;
    CData/*2:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__187__reason;
    __Vtask_tb_a2o_loader__DOT__load_reject__187__reason = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__188__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__188__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__189__n;
    __Vtask_tb_a2o_loader__DOT__set_size__189__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__190__n;
    __Vtask_tb_a2o_loader__DOT__dma__190__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__190__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__190__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__190__nw;
    __Vtask_tb_a2o_loader__DOT__dma__190__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__191__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__191__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__192__cond;
    __Vtask_tb_a2o_loader__DOT__chk__192__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__193__cond;
    __Vtask_tb_a2o_loader__DOT__chk__193__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__194__n;
    __Vtask_tb_a2o_loader__DOT__load_reject__194__n = 0;
    CData/*2:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__194__reason;
    __Vtask_tb_a2o_loader__DOT__load_reject__194__reason = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__195__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__195__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__196__n;
    __Vtask_tb_a2o_loader__DOT__set_size__196__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__197__n;
    __Vtask_tb_a2o_loader__DOT__dma__197__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__197__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__197__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__197__nw;
    __Vtask_tb_a2o_loader__DOT__dma__197__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__198__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__198__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__199__cond;
    __Vtask_tb_a2o_loader__DOT__chk__199__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__200__cond;
    __Vtask_tb_a2o_loader__DOT__chk__200__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__201__n;
    __Vtask_tb_a2o_loader__DOT__load_reject__201__n = 0;
    CData/*2:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__201__reason;
    __Vtask_tb_a2o_loader__DOT__load_reject__201__reason = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__202__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__202__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__203__n;
    __Vtask_tb_a2o_loader__DOT__set_size__203__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__204__n;
    __Vtask_tb_a2o_loader__DOT__dma__204__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__204__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__204__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__204__nw;
    __Vtask_tb_a2o_loader__DOT__dma__204__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__205__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__205__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__206__cond;
    __Vtask_tb_a2o_loader__DOT__chk__206__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__207__cond;
    __Vtask_tb_a2o_loader__DOT__chk__207__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__208__n;
    __Vtask_tb_a2o_loader__DOT__load_reject__208__n = 0;
    CData/*2:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__208__reason;
    __Vtask_tb_a2o_loader__DOT__load_reject__208__reason = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__209__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__209__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__210__n;
    __Vtask_tb_a2o_loader__DOT__set_size__210__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__211__n;
    __Vtask_tb_a2o_loader__DOT__dma__211__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__211__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__211__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__211__nw;
    __Vtask_tb_a2o_loader__DOT__dma__211__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__212__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__212__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__213__cond;
    __Vtask_tb_a2o_loader__DOT__chk__213__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__214__cond;
    __Vtask_tb_a2o_loader__DOT__chk__214__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__215__n;
    __Vtask_tb_a2o_loader__DOT__load_reject__215__n = 0;
    CData/*2:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__215__reason;
    __Vtask_tb_a2o_loader__DOT__load_reject__215__reason = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__216__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__216__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__217__n;
    __Vtask_tb_a2o_loader__DOT__set_size__217__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__218__n;
    __Vtask_tb_a2o_loader__DOT__dma__218__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__218__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__218__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__218__nw;
    __Vtask_tb_a2o_loader__DOT__dma__218__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__219__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__219__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__220__cond;
    __Vtask_tb_a2o_loader__DOT__chk__220__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__221__cond;
    __Vtask_tb_a2o_loader__DOT__chk__221__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__222__n;
    __Vtask_tb_a2o_loader__DOT__load_reject__222__n = 0;
    CData/*2:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__222__reason;
    __Vtask_tb_a2o_loader__DOT__load_reject__222__reason = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__223__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__223__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__224__n;
    __Vtask_tb_a2o_loader__DOT__set_size__224__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__225__n;
    __Vtask_tb_a2o_loader__DOT__dma__225__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__225__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__225__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__225__nw;
    __Vtask_tb_a2o_loader__DOT__dma__225__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__226__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__226__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__227__cond;
    __Vtask_tb_a2o_loader__DOT__chk__227__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__228__cond;
    __Vtask_tb_a2o_loader__DOT__chk__228__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__229__n;
    __Vtask_tb_a2o_loader__DOT__load_reject__229__n = 0;
    CData/*2:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__229__reason;
    __Vtask_tb_a2o_loader__DOT__load_reject__229__reason = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__230__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__230__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__231__n;
    __Vtask_tb_a2o_loader__DOT__set_size__231__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__232__n;
    __Vtask_tb_a2o_loader__DOT__dma__232__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__232__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__232__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__232__nw;
    __Vtask_tb_a2o_loader__DOT__dma__232__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__233__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__233__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__234__cond;
    __Vtask_tb_a2o_loader__DOT__chk__234__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__235__cond;
    __Vtask_tb_a2o_loader__DOT__chk__235__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__236__n;
    __Vtask_tb_a2o_loader__DOT__load_reject__236__n = 0;
    CData/*2:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__236__reason;
    __Vtask_tb_a2o_loader__DOT__load_reject__236__reason = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__237__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__237__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__238__n;
    __Vtask_tb_a2o_loader__DOT__set_size__238__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__239__n;
    __Vtask_tb_a2o_loader__DOT__dma__239__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__239__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__239__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__239__nw;
    __Vtask_tb_a2o_loader__DOT__dma__239__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__240__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__240__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__241__cond;
    __Vtask_tb_a2o_loader__DOT__chk__241__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__242__cond;
    __Vtask_tb_a2o_loader__DOT__chk__242__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__243__n;
    __Vtask_tb_a2o_loader__DOT__load_reject__243__n = 0;
    CData/*2:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__243__reason;
    __Vtask_tb_a2o_loader__DOT__load_reject__243__reason = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__244__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__244__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__245__n;
    __Vtask_tb_a2o_loader__DOT__set_size__245__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__246__n;
    __Vtask_tb_a2o_loader__DOT__dma__246__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__246__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__246__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__246__nw;
    __Vtask_tb_a2o_loader__DOT__dma__246__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__247__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__247__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__248__cond;
    __Vtask_tb_a2o_loader__DOT__chk__248__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__249__cond;
    __Vtask_tb_a2o_loader__DOT__chk__249__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__250__n;
    __Vtask_tb_a2o_loader__DOT__load_reject__250__n = 0;
    CData/*2:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__250__reason;
    __Vtask_tb_a2o_loader__DOT__load_reject__250__reason = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__251__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__251__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__252__n;
    __Vtask_tb_a2o_loader__DOT__set_size__252__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__253__n;
    __Vtask_tb_a2o_loader__DOT__dma__253__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__253__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__253__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__253__nw;
    __Vtask_tb_a2o_loader__DOT__dma__253__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__254__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__254__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__255__cond;
    __Vtask_tb_a2o_loader__DOT__chk__255__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__256__cond;
    __Vtask_tb_a2o_loader__DOT__chk__256__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__257__n;
    __Vtask_tb_a2o_loader__DOT__load_reject__257__n = 0;
    CData/*2:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__257__reason;
    __Vtask_tb_a2o_loader__DOT__load_reject__257__reason = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__258__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__258__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__259__n;
    __Vtask_tb_a2o_loader__DOT__set_size__259__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__260__n;
    __Vtask_tb_a2o_loader__DOT__dma__260__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__260__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__260__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__260__nw;
    __Vtask_tb_a2o_loader__DOT__dma__260__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__261__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__261__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__262__cond;
    __Vtask_tb_a2o_loader__DOT__chk__262__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__263__cond;
    __Vtask_tb_a2o_loader__DOT__chk__263__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__264__n;
    __Vtask_tb_a2o_loader__DOT__load_reject__264__n = 0;
    CData/*2:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__264__reason;
    __Vtask_tb_a2o_loader__DOT__load_reject__264__reason = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__265__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__265__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__266__n;
    __Vtask_tb_a2o_loader__DOT__set_size__266__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__267__n;
    __Vtask_tb_a2o_loader__DOT__dma__267__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__267__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__267__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__267__nw;
    __Vtask_tb_a2o_loader__DOT__dma__267__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__268__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__268__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__269__cond;
    __Vtask_tb_a2o_loader__DOT__chk__269__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__270__cond;
    __Vtask_tb_a2o_loader__DOT__chk__270__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__271__n;
    __Vtask_tb_a2o_loader__DOT__load_reject__271__n = 0;
    CData/*2:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__271__reason;
    __Vtask_tb_a2o_loader__DOT__load_reject__271__reason = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__272__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__272__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__273__n;
    __Vtask_tb_a2o_loader__DOT__set_size__273__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__274__n;
    __Vtask_tb_a2o_loader__DOT__dma__274__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__274__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__274__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__274__nw;
    __Vtask_tb_a2o_loader__DOT__dma__274__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__275__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__275__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__276__cond;
    __Vtask_tb_a2o_loader__DOT__chk__276__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__277__cond;
    __Vtask_tb_a2o_loader__DOT__chk__277__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__278__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__278__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__279__n;
    __Vtask_tb_a2o_loader__DOT__readback__279__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__279__unnamedblk3__DOT__i;
    __Vtask_tb_a2o_loader__DOT__readback__279__unnamedblk3__DOT__i = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__280__cond;
    __Vtask_tb_a2o_loader__DOT__chk__280__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_ok__281__n;
    __Vtask_tb_a2o_loader__DOT__load_ok__281__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__282__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__282__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__283__n;
    __Vtask_tb_a2o_loader__DOT__set_size__283__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__284__n;
    __Vtask_tb_a2o_loader__DOT__dma__284__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__284__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__284__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__284__nw;
    __Vtask_tb_a2o_loader__DOT__dma__284__nw = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__285__expect_v;
    __Vtask_tb_a2o_loader__DOT__wait_valid__285__expect_v = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__285__timeout_us;
    __Vtask_tb_a2o_loader__DOT__wait_valid__285__timeout_us = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__285__t;
    __Vtask_tb_a2o_loader__DOT__wait_valid__285__t = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__286__cond;
    __Vtask_tb_a2o_loader__DOT__chk__286__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__287__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__287__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__288__n;
    __Vtask_tb_a2o_loader__DOT__readback__288__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__288__unnamedblk3__DOT__i;
    __Vtask_tb_a2o_loader__DOT__readback__288__unnamedblk3__DOT__i = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__289__cond;
    __Vtask_tb_a2o_loader__DOT__chk__289__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__290__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__290__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__291__n;
    __Vtask_tb_a2o_loader__DOT__set_size__291__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__292__n;
    __Vtask_tb_a2o_loader__DOT__dma__292__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__292__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__292__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__292__nw;
    __Vtask_tb_a2o_loader__DOT__dma__292__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__293__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__293__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__294__cond;
    __Vtask_tb_a2o_loader__DOT__chk__294__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__295__n;
    __Vtask_tb_a2o_loader__DOT__readback__295__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__295__unnamedblk3__DOT__i;
    __Vtask_tb_a2o_loader__DOT__readback__295__unnamedblk3__DOT__i = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__296__cond;
    __Vtask_tb_a2o_loader__DOT__chk__296__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__297__n;
    __Vtask_tb_a2o_loader__DOT__set_size__297__n = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__298__expect_v;
    __Vtask_tb_a2o_loader__DOT__wait_valid__298__expect_v = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__298__timeout_us;
    __Vtask_tb_a2o_loader__DOT__wait_valid__298__timeout_us = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__298__t;
    __Vtask_tb_a2o_loader__DOT__wait_valid__298__t = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__299__cond;
    __Vtask_tb_a2o_loader__DOT__chk__299__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__300__n;
    __Vtask_tb_a2o_loader__DOT__set_size__300__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__301__n;
    __Vtask_tb_a2o_loader__DOT__dma__301__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__301__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__301__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__301__nw;
    __Vtask_tb_a2o_loader__DOT__dma__301__nw = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__302__expect_v;
    __Vtask_tb_a2o_loader__DOT__wait_valid__302__expect_v = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__302__timeout_us;
    __Vtask_tb_a2o_loader__DOT__wait_valid__302__timeout_us = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__302__t;
    __Vtask_tb_a2o_loader__DOT__wait_valid__302__t = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__303__cond;
    __Vtask_tb_a2o_loader__DOT__chk__303__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__304__n;
    __Vtask_tb_a2o_loader__DOT__readback__304__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__304__unnamedblk3__DOT__i;
    __Vtask_tb_a2o_loader__DOT__readback__304__unnamedblk3__DOT__i = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__305__cond;
    __Vtask_tb_a2o_loader__DOT__chk__305__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__306__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__306__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__307__n;
    __Vtask_tb_a2o_loader__DOT__set_size__307__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__308__n;
    __Vtask_tb_a2o_loader__DOT__dma__308__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__308__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__308__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__308__nw;
    __Vtask_tb_a2o_loader__DOT__dma__308__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__309__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__309__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__310__n;
    __Vtask_tb_a2o_loader__DOT__set_size__310__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__311__n;
    __Vtask_tb_a2o_loader__DOT__dma__311__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__311__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__311__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__311__nw;
    __Vtask_tb_a2o_loader__DOT__dma__311__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__312__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__312__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__313__cond;
    __Vtask_tb_a2o_loader__DOT__chk__313__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__314__n;
    __Vtask_tb_a2o_loader__DOT__readback__314__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__314__unnamedblk3__DOT__i;
    __Vtask_tb_a2o_loader__DOT__readback__314__unnamedblk3__DOT__i = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__315__cond;
    __Vtask_tb_a2o_loader__DOT__chk__315__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__316__np;
    __Vtask_tb_a2o_loader__DOT__check_desc__316__np = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__316__nc;
    __Vtask_tb_a2o_loader__DOT__check_desc__316__nc = 0;
    VlQueue<SData/*9:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__316__egs;
    __Vtask_tb_a2o_loader__DOT__check_desc__316__egs.atDefault() = 0;
    VlQueue<SData/*9:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__316__egl;
    __Vtask_tb_a2o_loader__DOT__check_desc__316__egl.atDefault() = 0;
    VlQueue<CData/*3:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__316__egc;
    __Vtask_tb_a2o_loader__DOT__check_desc__316__egc.atDefault() = 0;
    VlQueue<CData/*6:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__316__ek;
    __Vtask_tb_a2o_loader__DOT__check_desc__316__ek.atDefault() = 0;
    VlQueue<SData/*9:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__316__eo;
    __Vtask_tb_a2o_loader__DOT__check_desc__316__eo.atDefault() = 0;
    VlQueue<CData/*4:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__316__el;
    __Vtask_tb_a2o_loader__DOT__check_desc__316__el.atDefault() = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__316__unnamedblk4__DOT__p;
    __Vtask_tb_a2o_loader__DOT__check_desc__316__unnamedblk4__DOT__p = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__316__unnamedblk5__DOT__c;
    __Vtask_tb_a2o_loader__DOT__check_desc__316__unnamedblk5__DOT__c = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__317__cond;
    __Vtask_tb_a2o_loader__DOT__chk__317__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__318__cond;
    __Vtask_tb_a2o_loader__DOT__chk__318__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__319__cond;
    __Vtask_tb_a2o_loader__DOT__chk__319__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__320__cond;
    __Vtask_tb_a2o_loader__DOT__chk__320__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__321__cond;
    __Vtask_tb_a2o_loader__DOT__chk__321__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__322__cond;
    __Vtask_tb_a2o_loader__DOT__chk__322__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__323__cond;
    __Vtask_tb_a2o_loader__DOT__chk__323__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__324__cond;
    __Vtask_tb_a2o_loader__DOT__chk__324__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__325__n;
    __Vtask_tb_a2o_loader__DOT__readback__325__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__325__unnamedblk3__DOT__i;
    __Vtask_tb_a2o_loader__DOT__readback__325__unnamedblk3__DOT__i = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__326__cond;
    __Vtask_tb_a2o_loader__DOT__chk__326__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__327__n;
    __Vtask_tb_a2o_loader__DOT__set_size__327__n = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__328__expect_v;
    __Vtask_tb_a2o_loader__DOT__wait_valid__328__expect_v = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__328__timeout_us;
    __Vtask_tb_a2o_loader__DOT__wait_valid__328__timeout_us = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__328__t;
    __Vtask_tb_a2o_loader__DOT__wait_valid__328__t = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__329__cond;
    __Vtask_tb_a2o_loader__DOT__chk__329__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__330__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__330__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__331__n;
    __Vtask_tb_a2o_loader__DOT__set_size__331__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__332__n;
    __Vtask_tb_a2o_loader__DOT__dma__332__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__332__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__332__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__332__nw;
    __Vtask_tb_a2o_loader__DOT__dma__332__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__333__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__333__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__334__expect_v;
    __Vtask_tb_a2o_loader__DOT__wait_valid__334__expect_v = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__334__timeout_us;
    __Vtask_tb_a2o_loader__DOT__wait_valid__334__timeout_us = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__334__t;
    __Vtask_tb_a2o_loader__DOT__wait_valid__334__t = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__335__cond;
    __Vtask_tb_a2o_loader__DOT__chk__335__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__336__n;
    __Vtask_tb_a2o_loader__DOT__readback__336__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__336__unnamedblk3__DOT__i;
    __Vtask_tb_a2o_loader__DOT__readback__336__unnamedblk3__DOT__i = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__337__cond;
    __Vtask_tb_a2o_loader__DOT__chk__337__cond = 0;
    // Body
    tb_a2o_loader__DOT__unnamedblk1_2__DOT____Vrepeat1 = 0x0000000aU;
    while (VL_LTS_III(32, 0U, tb_a2o_loader__DOT__unnamedblk1_2__DOT____Vrepeat1)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             162);
        tb_a2o_loader__DOT__unnamedblk1_2__DOT____Vrepeat1 
            = (tb_a2o_loader__DOT__unnamedblk1_2__DOT____Vrepeat1 
               - (IData)(1U));
    }
    vlSelfRef.tb_a2o_loader__DOT__reset_m = 0U;
    tb_a2o_loader__DOT__unnamedblk1_3__DOT____Vrepeat2 = 5U;
    while (VL_LTS_III(32, 0U, tb_a2o_loader__DOT__unnamedblk1_3__DOT____Vrepeat2)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             164);
        tb_a2o_loader__DOT__unnamedblk1_3__DOT____Vrepeat2 
            = (tb_a2o_loader__DOT__unnamedblk1_3__DOT____Vrepeat2 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__0__path = "verilog/tb/a2o_vec/golden.hex"s;
    __Vtask_tb_a2o_loader__DOT__load_hex__0__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__0__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__0__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__0__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__0__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__0__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__0__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__0__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__1__n = 0x0000000cU;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         86);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__1__n;
    __Vtask_tb_a2o_loader__DOT__dma__2__n = 0x0000000cU;
    __Vtask_tb_a2o_loader__DOT__dma__2__nw = VL_DIVS_III(32, 
                                                         ((IData)(3U) 
                                                          + __Vtask_tb_a2o_loader__DOT__dma__2__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__2__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__2__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__2__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__2__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             76);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__2__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__2__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__2__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__2__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__2__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__2__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__2__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__2__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__2__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             80);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__2__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__2__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__wait_valid__3__timeout_us = 0x000001f4U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__3__expect_v = 1U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__3__t = 0U;
    while ((((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
             != (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__3__expect_v)) 
            & VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__wait_valid__3__t, 
                         VL_MULS_III(32, (IData)(0x000003e8U), __Vtask_tb_a2o_loader__DOT__wait_valid__3__timeout_us)))) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             93);
        __Vtask_tb_a2o_loader__DOT__wait_valid__3__t 
            = ((IData)(0x00000046U) + __Vtask_tb_a2o_loader__DOT__wait_valid__3__t);
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__4__what
                  ,"profile_valid=%0b expected %0b",2
                  , '#',1,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid
                  , '#',1,(IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__3__expect_v));
    __Vtask_tb_a2o_loader__DOT__chk__4__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
                                                == (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__3__expect_v));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__4__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__4__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__settle__5__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__5__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__5__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             102);
        __Vtask_tb_a2o_loader__DOT__settle__5__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__5__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__6__what = "golden page_count"s;
    __Vtask_tb_a2o_loader__DOT__chk__6__cond = (1U 
                                                == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_pages));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__6__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__6__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_m)");
    co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_m)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         173);
    vlSelfRef.tb_a2o_loader__DOT__pg_idx = 0U;
    Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                         "@(posedge tb_a2o_loader.clk_m)");
    co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_a2o_loader.clk_m)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         174);
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_loader.sv", 
                                         174);
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__7__what = "golden page descriptor"s;
    __Vtask_tb_a2o_loader__DOT__chk__7__cond = (((4U 
                                                  == (IData)(vlSelfRef.tb_a2o_loader__DOT__pg_start)) 
                                                 & (8U 
                                                    == (IData)(vlSelfRef.tb_a2o_loader__DOT__pg_len))) 
                                                & (1U 
                                                   == (IData)(vlSelfRef.tb_a2o_loader__DOT__pg_count)));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__7__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__7__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_m)");
    co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_m)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         177);
    vlSelfRef.tb_a2o_loader__DOT__cmd_idx = 0U;
    Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                         "@(posedge tb_a2o_loader.clk_m)");
    co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_a2o_loader.clk_m)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         178);
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_loader.sv", 
                                         178);
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__8__what = "golden command descriptor"s;
    __Vtask_tb_a2o_loader__DOT__chk__8__cond = (((0x4bU 
                                                  == (IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_key)) 
                                                 & (0x000aU 
                                                    == (IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_off))) 
                                                & (2U 
                                                   == (IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_len)));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__8__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__8__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__readback__9__n = 0x0000000cU;
    __Vtask_tb_a2o_loader__DOT__readback__9__unnamedblk3__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__readback__9__unnamedblk3__DOT__i = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__readback__9__unnamedblk3__DOT__i, __Vtask_tb_a2o_loader__DOT__readback__9__n)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             107);
        vlSelfRef.tb_a2o_loader__DOT__byte_addr = (0x000001ffU 
                                                   & __Vtask_tb_a2o_loader__DOT__readback__9__unnamedblk3__DOT__i);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             109);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             110);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__10__what
                      ,"byte[%0d]=%02x expected %02x",3
                      , '~',32,__Vtask_tb_a2o_loader__DOT__readback__9__unnamedblk3__DOT__i
                      , '#',8,(0x000000ffU & ((0U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                               ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                                  >> 0x00000018U)
                                               : ((1U 
                                                   == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                                   ? 
                                                  (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                                   >> 0x00000010U)
                                                   : 
                                                  ((2U 
                                                    == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                                    ? 
                                                   (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                                    >> 8U)
                                                    : vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q))))
                      , '#',8,((0x0200U >= (0x000003ffU 
                                            & __Vtask_tb_a2o_loader__DOT__readback__9__unnamedblk3__DOT__i))
                                ? vlSelfRef.tb_a2o_loader__DOT__img
                               [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__9__unnamedblk3__DOT__i)]
                                : 0U));
        __Vtask_tb_a2o_loader__DOT__chk__10__cond = 
            ((0x000000ffU & ((0U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                              ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                 >> 0x00000018U) : 
                             ((1U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                               ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                  >> 0x00000010U) : 
                              ((2U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                   >> 8U) : vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q)))) 
             == ((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__9__unnamedblk3__DOT__i))
                  ? vlSelfRef.tb_a2o_loader__DOT__img
                 [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__9__unnamedblk3__DOT__i)]
                  : 0U));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__10__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__10__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__readback__9__unnamedblk3__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__readback__9__unnamedblk3__DOT__i);
    }
    VL_WRITEF_NX("TB: T1 golden done\n",0);
    __Vtask_tb_a2o_loader__DOT__load_ok__11__n = 0x00000058U;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_ok__11__path = "verilog/tb/a2o_vec/dungeon.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__12__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_ok__11__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__12__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__12__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__12__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__12__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__12__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__12__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__12__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__12__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__13__n = __Vtask_tb_a2o_loader__DOT__load_ok__11__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         86);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__13__n;
    __Vtask_tb_a2o_loader__DOT__dma__14__n = __Vtask_tb_a2o_loader__DOT__load_ok__11__n;
    __Vtask_tb_a2o_loader__DOT__dma__14__nw = VL_DIVS_III(32, 
                                                          ((IData)(3U) 
                                                           + __Vtask_tb_a2o_loader__DOT__dma__14__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__14__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__14__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__14__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__14__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             76);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__14__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__14__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__14__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__14__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__14__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__14__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__14__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__14__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__14__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             80);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__14__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__14__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__wait_valid__15__timeout_us = 0x000001f4U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__15__expect_v = 1U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__15__t = 0U;
    while ((((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
             != (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__15__expect_v)) 
            & VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__wait_valid__15__t, 
                         VL_MULS_III(32, (IData)(0x000003e8U), __Vtask_tb_a2o_loader__DOT__wait_valid__15__timeout_us)))) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             93);
        __Vtask_tb_a2o_loader__DOT__wait_valid__15__t 
            = ((IData)(0x00000046U) + __Vtask_tb_a2o_loader__DOT__wait_valid__15__t);
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__16__what
                  ,"profile_valid=%0b expected %0b",2
                  , '#',1,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid
                  , '#',1,(IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__15__expect_v));
    __Vtask_tb_a2o_loader__DOT__chk__16__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
                                                 == (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__15__expect_v));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__16__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__16__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__settle__17__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__17__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__17__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             102);
        __Vtask_tb_a2o_loader__DOT__settle__17__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__17__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    __Vtask_tb_a2o_loader__DOT__check_desc__18__el 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__DUNGEON_LEN);
    __Vtask_tb_a2o_loader__DOT__check_desc__18__eo 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__DUNGEON_OFF);
    __Vtask_tb_a2o_loader__DOT__check_desc__18__ek 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__DUNGEON_KEY);
    __Vtask_tb_a2o_loader__DOT__check_desc__18__egc 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__DUNGEON_PGC);
    __Vtask_tb_a2o_loader__DOT__check_desc__18__egl 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__DUNGEON_PGL);
    __Vtask_tb_a2o_loader__DOT__check_desc__18__egs 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__DUNGEON_PGS);
    __Vtask_tb_a2o_loader__DOT__check_desc__18__nc = 6U;
    __Vtask_tb_a2o_loader__DOT__check_desc__18__np = 1U;
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__19__what
                  ,"page_count=%0d exp %0d",2, '#',4,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_pages
                  , '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__18__np);
    __Vtask_tb_a2o_loader__DOT__chk__19__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_pages) 
                                                 == 
                                                 (0x0000000fU 
                                                  & __Vtask_tb_a2o_loader__DOT__check_desc__18__np));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__19__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__19__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__check_desc__18__unnamedblk4__DOT__p = 0U;
    __Vtask_tb_a2o_loader__DOT__check_desc__18__unnamedblk4__DOT__p = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__check_desc__18__unnamedblk4__DOT__p, __Vtask_tb_a2o_loader__DOT__check_desc__18__np)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             126);
        vlSelfRef.tb_a2o_loader__DOT__pg_idx = (7U 
                                                & __Vtask_tb_a2o_loader__DOT__check_desc__18__unnamedblk4__DOT__p);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             127);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             127);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__20__what
                      ,"pg%0d start=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__18__unnamedblk4__DOT__p
                      , '#',10,(IData)(vlSelfRef.tb_a2o_loader__DOT__pg_start)
                      , '#',10,__Vtask_tb_a2o_loader__DOT__check_desc__18__egs.at(__Vtask_tb_a2o_loader__DOT__check_desc__18__unnamedblk4__DOT__p));
        __Vtask_tb_a2o_loader__DOT__chk__20__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__pg_start) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__18__egs.at(__Vtask_tb_a2o_loader__DOT__check_desc__18__unnamedblk4__DOT__p));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__20__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__20__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__21__what
                      ,"pg%0d len=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__18__unnamedblk4__DOT__p
                      , '#',10,(IData)(vlSelfRef.tb_a2o_loader__DOT__pg_len)
                      , '#',10,__Vtask_tb_a2o_loader__DOT__check_desc__18__egl.at(__Vtask_tb_a2o_loader__DOT__check_desc__18__unnamedblk4__DOT__p));
        __Vtask_tb_a2o_loader__DOT__chk__21__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__pg_len) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__18__egl.at(__Vtask_tb_a2o_loader__DOT__check_desc__18__unnamedblk4__DOT__p));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__21__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__21__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__22__what
                      ,"pg%0d count=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__18__unnamedblk4__DOT__p
                      , '#',4,(IData)(vlSelfRef.tb_a2o_loader__DOT__pg_count)
                      , '#',4,__Vtask_tb_a2o_loader__DOT__check_desc__18__egc.at(__Vtask_tb_a2o_loader__DOT__check_desc__18__unnamedblk4__DOT__p));
        __Vtask_tb_a2o_loader__DOT__chk__22__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__pg_count) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__18__egc.at(__Vtask_tb_a2o_loader__DOT__check_desc__18__unnamedblk4__DOT__p));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__22__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__22__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__check_desc__18__unnamedblk4__DOT__p 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__check_desc__18__unnamedblk4__DOT__p);
    }
    __Vtask_tb_a2o_loader__DOT__check_desc__18__unnamedblk5__DOT__c = 0U;
    __Vtask_tb_a2o_loader__DOT__check_desc__18__unnamedblk5__DOT__c = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__check_desc__18__unnamedblk5__DOT__c, __Vtask_tb_a2o_loader__DOT__check_desc__18__nc)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             133);
        vlSelfRef.tb_a2o_loader__DOT__cmd_idx = (0x0000007fU 
                                                 & __Vtask_tb_a2o_loader__DOT__check_desc__18__unnamedblk5__DOT__c);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             134);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             134);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__23__what
                      ,"cmd%0d key=%02x exp %02x",3
                      , '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__18__unnamedblk5__DOT__c
                      , '#',7,(IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_key)
                      , '#',7,__Vtask_tb_a2o_loader__DOT__check_desc__18__ek.at(__Vtask_tb_a2o_loader__DOT__check_desc__18__unnamedblk5__DOT__c));
        __Vtask_tb_a2o_loader__DOT__chk__23__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_key) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__18__ek.at(__Vtask_tb_a2o_loader__DOT__check_desc__18__unnamedblk5__DOT__c));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__23__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__23__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__24__what
                      ,"cmd%0d off=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__18__unnamedblk5__DOT__c
                      , '#',10,(IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_off)
                      , '#',10,__Vtask_tb_a2o_loader__DOT__check_desc__18__eo.at(__Vtask_tb_a2o_loader__DOT__check_desc__18__unnamedblk5__DOT__c));
        __Vtask_tb_a2o_loader__DOT__chk__24__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_off) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__18__eo.at(__Vtask_tb_a2o_loader__DOT__check_desc__18__unnamedblk5__DOT__c));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__24__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__24__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__25__what
                      ,"cmd%0d len=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__18__unnamedblk5__DOT__c
                      , '#',5,(IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_len)
                      , '#',5,__Vtask_tb_a2o_loader__DOT__check_desc__18__el.at(__Vtask_tb_a2o_loader__DOT__check_desc__18__unnamedblk5__DOT__c));
        __Vtask_tb_a2o_loader__DOT__chk__25__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_len) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__18__el.at(__Vtask_tb_a2o_loader__DOT__check_desc__18__unnamedblk5__DOT__c));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__25__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__25__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__check_desc__18__unnamedblk5__DOT__c 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__check_desc__18__unnamedblk5__DOT__c);
    }
    __Vtask_tb_a2o_loader__DOT__readback__26__n = 0x00000058U;
    __Vtask_tb_a2o_loader__DOT__readback__26__unnamedblk3__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__readback__26__unnamedblk3__DOT__i = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__readback__26__unnamedblk3__DOT__i, __Vtask_tb_a2o_loader__DOT__readback__26__n)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             107);
        vlSelfRef.tb_a2o_loader__DOT__byte_addr = (0x000001ffU 
                                                   & __Vtask_tb_a2o_loader__DOT__readback__26__unnamedblk3__DOT__i);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             109);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             110);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__27__what
                      ,"byte[%0d]=%02x expected %02x",3
                      , '~',32,__Vtask_tb_a2o_loader__DOT__readback__26__unnamedblk3__DOT__i
                      , '#',8,(0x000000ffU & ((0U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                               ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                                  >> 0x00000018U)
                                               : ((1U 
                                                   == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                                   ? 
                                                  (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                                   >> 0x00000010U)
                                                   : 
                                                  ((2U 
                                                    == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                                    ? 
                                                   (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                                    >> 8U)
                                                    : vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q))))
                      , '#',8,((0x0200U >= (0x000003ffU 
                                            & __Vtask_tb_a2o_loader__DOT__readback__26__unnamedblk3__DOT__i))
                                ? vlSelfRef.tb_a2o_loader__DOT__img
                               [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__26__unnamedblk3__DOT__i)]
                                : 0U));
        __Vtask_tb_a2o_loader__DOT__chk__27__cond = 
            ((0x000000ffU & ((0U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                              ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                 >> 0x00000018U) : 
                             ((1U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                               ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                  >> 0x00000010U) : 
                              ((2U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                   >> 8U) : vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q)))) 
             == ((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__26__unnamedblk3__DOT__i))
                  ? vlSelfRef.tb_a2o_loader__DOT__img
                 [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__26__unnamedblk3__DOT__i)]
                  : 0U));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__27__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__27__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__readback__26__unnamedblk3__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__readback__26__unnamedblk3__DOT__i);
    }
    VL_WRITEF_NX("TB: T2 dungeon done\n",0);
    __Vtask_tb_a2o_loader__DOT__load_ok__28__n = 0x000000efU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_ok__28__path = "verilog/tb/a2o_vec/ultima1.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__29__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_ok__28__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__29__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__29__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__29__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__29__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__29__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__29__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__29__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__29__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__30__n = __Vtask_tb_a2o_loader__DOT__load_ok__28__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         86);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__30__n;
    __Vtask_tb_a2o_loader__DOT__dma__31__n = __Vtask_tb_a2o_loader__DOT__load_ok__28__n;
    __Vtask_tb_a2o_loader__DOT__dma__31__nw = VL_DIVS_III(32, 
                                                          ((IData)(3U) 
                                                           + __Vtask_tb_a2o_loader__DOT__dma__31__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__31__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__31__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__31__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__31__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             76);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__31__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__31__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__31__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__31__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__31__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__31__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__31__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__31__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__31__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             80);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__31__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__31__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__wait_valid__32__timeout_us = 0x000001f4U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__32__expect_v = 1U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__32__t = 0U;
    while ((((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
             != (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__32__expect_v)) 
            & VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__wait_valid__32__t, 
                         VL_MULS_III(32, (IData)(0x000003e8U), __Vtask_tb_a2o_loader__DOT__wait_valid__32__timeout_us)))) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             93);
        __Vtask_tb_a2o_loader__DOT__wait_valid__32__t 
            = ((IData)(0x00000046U) + __Vtask_tb_a2o_loader__DOT__wait_valid__32__t);
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__33__what
                  ,"profile_valid=%0b expected %0b",2
                  , '#',1,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid
                  , '#',1,(IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__32__expect_v));
    __Vtask_tb_a2o_loader__DOT__chk__33__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
                                                 == (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__32__expect_v));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__33__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__33__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__settle__34__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__34__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__34__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             102);
        __Vtask_tb_a2o_loader__DOT__settle__34__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__34__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    __Vtask_tb_a2o_loader__DOT__check_desc__35__el 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__ULTIMA1_LEN);
    __Vtask_tb_a2o_loader__DOT__check_desc__35__eo 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__ULTIMA1_OFF);
    __Vtask_tb_a2o_loader__DOT__check_desc__35__ek 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__ULTIMA1_KEY);
    __Vtask_tb_a2o_loader__DOT__check_desc__35__egc 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__ULTIMA1_PGC);
    __Vtask_tb_a2o_loader__DOT__check_desc__35__egl 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__ULTIMA1_PGL);
    __Vtask_tb_a2o_loader__DOT__check_desc__35__egs 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__ULTIMA1_PGS);
    __Vtask_tb_a2o_loader__DOT__check_desc__35__nc = 0x00000015U;
    __Vtask_tb_a2o_loader__DOT__check_desc__35__np = 4U;
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__36__what
                  ,"page_count=%0d exp %0d",2, '#',4,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_pages
                  , '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__35__np);
    __Vtask_tb_a2o_loader__DOT__chk__36__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_pages) 
                                                 == 
                                                 (0x0000000fU 
                                                  & __Vtask_tb_a2o_loader__DOT__check_desc__35__np));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__36__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__36__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__check_desc__35__unnamedblk4__DOT__p = 0U;
    __Vtask_tb_a2o_loader__DOT__check_desc__35__unnamedblk4__DOT__p = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__check_desc__35__unnamedblk4__DOT__p, __Vtask_tb_a2o_loader__DOT__check_desc__35__np)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             126);
        vlSelfRef.tb_a2o_loader__DOT__pg_idx = (7U 
                                                & __Vtask_tb_a2o_loader__DOT__check_desc__35__unnamedblk4__DOT__p);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             127);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             127);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__37__what
                      ,"pg%0d start=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__35__unnamedblk4__DOT__p
                      , '#',10,(IData)(vlSelfRef.tb_a2o_loader__DOT__pg_start)
                      , '#',10,__Vtask_tb_a2o_loader__DOT__check_desc__35__egs.at(__Vtask_tb_a2o_loader__DOT__check_desc__35__unnamedblk4__DOT__p));
        __Vtask_tb_a2o_loader__DOT__chk__37__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__pg_start) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__35__egs.at(__Vtask_tb_a2o_loader__DOT__check_desc__35__unnamedblk4__DOT__p));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__37__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__37__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__38__what
                      ,"pg%0d len=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__35__unnamedblk4__DOT__p
                      , '#',10,(IData)(vlSelfRef.tb_a2o_loader__DOT__pg_len)
                      , '#',10,__Vtask_tb_a2o_loader__DOT__check_desc__35__egl.at(__Vtask_tb_a2o_loader__DOT__check_desc__35__unnamedblk4__DOT__p));
        __Vtask_tb_a2o_loader__DOT__chk__38__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__pg_len) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__35__egl.at(__Vtask_tb_a2o_loader__DOT__check_desc__35__unnamedblk4__DOT__p));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__38__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__38__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__39__what
                      ,"pg%0d count=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__35__unnamedblk4__DOT__p
                      , '#',4,(IData)(vlSelfRef.tb_a2o_loader__DOT__pg_count)
                      , '#',4,__Vtask_tb_a2o_loader__DOT__check_desc__35__egc.at(__Vtask_tb_a2o_loader__DOT__check_desc__35__unnamedblk4__DOT__p));
        __Vtask_tb_a2o_loader__DOT__chk__39__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__pg_count) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__35__egc.at(__Vtask_tb_a2o_loader__DOT__check_desc__35__unnamedblk4__DOT__p));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__39__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__39__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__check_desc__35__unnamedblk4__DOT__p 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__check_desc__35__unnamedblk4__DOT__p);
    }
    __Vtask_tb_a2o_loader__DOT__check_desc__35__unnamedblk5__DOT__c = 0U;
    __Vtask_tb_a2o_loader__DOT__check_desc__35__unnamedblk5__DOT__c = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__check_desc__35__unnamedblk5__DOT__c, __Vtask_tb_a2o_loader__DOT__check_desc__35__nc)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             133);
        vlSelfRef.tb_a2o_loader__DOT__cmd_idx = (0x0000007fU 
                                                 & __Vtask_tb_a2o_loader__DOT__check_desc__35__unnamedblk5__DOT__c);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             134);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             134);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__40__what
                      ,"cmd%0d key=%02x exp %02x",3
                      , '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__35__unnamedblk5__DOT__c
                      , '#',7,(IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_key)
                      , '#',7,__Vtask_tb_a2o_loader__DOT__check_desc__35__ek.at(__Vtask_tb_a2o_loader__DOT__check_desc__35__unnamedblk5__DOT__c));
        __Vtask_tb_a2o_loader__DOT__chk__40__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_key) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__35__ek.at(__Vtask_tb_a2o_loader__DOT__check_desc__35__unnamedblk5__DOT__c));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__40__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__40__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__41__what
                      ,"cmd%0d off=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__35__unnamedblk5__DOT__c
                      , '#',10,(IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_off)
                      , '#',10,__Vtask_tb_a2o_loader__DOT__check_desc__35__eo.at(__Vtask_tb_a2o_loader__DOT__check_desc__35__unnamedblk5__DOT__c));
        __Vtask_tb_a2o_loader__DOT__chk__41__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_off) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__35__eo.at(__Vtask_tb_a2o_loader__DOT__check_desc__35__unnamedblk5__DOT__c));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__41__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__41__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__42__what
                      ,"cmd%0d len=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__35__unnamedblk5__DOT__c
                      , '#',5,(IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_len)
                      , '#',5,__Vtask_tb_a2o_loader__DOT__check_desc__35__el.at(__Vtask_tb_a2o_loader__DOT__check_desc__35__unnamedblk5__DOT__c));
        __Vtask_tb_a2o_loader__DOT__chk__42__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_len) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__35__el.at(__Vtask_tb_a2o_loader__DOT__check_desc__35__unnamedblk5__DOT__c));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__42__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__42__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__check_desc__35__unnamedblk5__DOT__c 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__check_desc__35__unnamedblk5__DOT__c);
    }
    __Vtask_tb_a2o_loader__DOT__readback__43__n = 0x000000efU;
    __Vtask_tb_a2o_loader__DOT__readback__43__unnamedblk3__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__readback__43__unnamedblk3__DOT__i = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__readback__43__unnamedblk3__DOT__i, __Vtask_tb_a2o_loader__DOT__readback__43__n)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             107);
        vlSelfRef.tb_a2o_loader__DOT__byte_addr = (0x000001ffU 
                                                   & __Vtask_tb_a2o_loader__DOT__readback__43__unnamedblk3__DOT__i);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             109);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             110);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__44__what
                      ,"byte[%0d]=%02x expected %02x",3
                      , '~',32,__Vtask_tb_a2o_loader__DOT__readback__43__unnamedblk3__DOT__i
                      , '#',8,(0x000000ffU & ((0U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                               ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                                  >> 0x00000018U)
                                               : ((1U 
                                                   == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                                   ? 
                                                  (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                                   >> 0x00000010U)
                                                   : 
                                                  ((2U 
                                                    == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                                    ? 
                                                   (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                                    >> 8U)
                                                    : vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q))))
                      , '#',8,((0x0200U >= (0x000003ffU 
                                            & __Vtask_tb_a2o_loader__DOT__readback__43__unnamedblk3__DOT__i))
                                ? vlSelfRef.tb_a2o_loader__DOT__img
                               [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__43__unnamedblk3__DOT__i)]
                                : 0U));
        __Vtask_tb_a2o_loader__DOT__chk__44__cond = 
            ((0x000000ffU & ((0U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                              ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                 >> 0x00000018U) : 
                             ((1U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                               ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                  >> 0x00000010U) : 
                              ((2U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                   >> 8U) : vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q)))) 
             == ((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__43__unnamedblk3__DOT__i))
                  ? vlSelfRef.tb_a2o_loader__DOT__img
                 [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__43__unnamedblk3__DOT__i)]
                  : 0U));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__44__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__44__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__readback__43__unnamedblk3__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__readback__43__unnamedblk3__DOT__i);
    }
    VL_WRITEF_NX("TB: T3 ultima1 done\n",0);
    __Vtask_tb_a2o_loader__DOT__load_ok__45__n = 0x0000006dU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_ok__45__path = "verilog/tb/a2o_vec/regr.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__46__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_ok__45__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__46__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__46__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__46__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__46__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__46__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__46__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__46__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__46__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__47__n = __Vtask_tb_a2o_loader__DOT__load_ok__45__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         86);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__47__n;
    __Vtask_tb_a2o_loader__DOT__dma__48__n = __Vtask_tb_a2o_loader__DOT__load_ok__45__n;
    __Vtask_tb_a2o_loader__DOT__dma__48__nw = VL_DIVS_III(32, 
                                                          ((IData)(3U) 
                                                           + __Vtask_tb_a2o_loader__DOT__dma__48__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__48__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__48__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__48__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__48__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             76);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__48__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__48__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__48__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__48__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__48__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__48__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__48__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__48__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__48__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             80);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__48__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__48__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__wait_valid__49__timeout_us = 0x000001f4U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__49__expect_v = 1U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__49__t = 0U;
    while ((((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
             != (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__49__expect_v)) 
            & VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__wait_valid__49__t, 
                         VL_MULS_III(32, (IData)(0x000003e8U), __Vtask_tb_a2o_loader__DOT__wait_valid__49__timeout_us)))) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             93);
        __Vtask_tb_a2o_loader__DOT__wait_valid__49__t 
            = ((IData)(0x00000046U) + __Vtask_tb_a2o_loader__DOT__wait_valid__49__t);
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__50__what
                  ,"profile_valid=%0b expected %0b",2
                  , '#',1,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid
                  , '#',1,(IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__49__expect_v));
    __Vtask_tb_a2o_loader__DOT__chk__50__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
                                                 == (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__49__expect_v));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__50__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__50__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__settle__51__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__51__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__51__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             102);
        __Vtask_tb_a2o_loader__DOT__settle__51__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__51__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    __Vtask_tb_a2o_loader__DOT__check_desc__52__el 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__REGR_LEN);
    __Vtask_tb_a2o_loader__DOT__check_desc__52__eo 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__REGR_OFF);
    __Vtask_tb_a2o_loader__DOT__check_desc__52__ek 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__REGR_KEY);
    __Vtask_tb_a2o_loader__DOT__check_desc__52__egc 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__REGR_PGC);
    __Vtask_tb_a2o_loader__DOT__check_desc__52__egl 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__REGR_PGL);
    __Vtask_tb_a2o_loader__DOT__check_desc__52__egs 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__REGR_PGS);
    __Vtask_tb_a2o_loader__DOT__check_desc__52__nc = 0x0000000bU;
    __Vtask_tb_a2o_loader__DOT__check_desc__52__np = 2U;
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__53__what
                  ,"page_count=%0d exp %0d",2, '#',4,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_pages
                  , '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__52__np);
    __Vtask_tb_a2o_loader__DOT__chk__53__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_pages) 
                                                 == 
                                                 (0x0000000fU 
                                                  & __Vtask_tb_a2o_loader__DOT__check_desc__52__np));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__53__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__53__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__check_desc__52__unnamedblk4__DOT__p = 0U;
    __Vtask_tb_a2o_loader__DOT__check_desc__52__unnamedblk4__DOT__p = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__check_desc__52__unnamedblk4__DOT__p, __Vtask_tb_a2o_loader__DOT__check_desc__52__np)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             126);
        vlSelfRef.tb_a2o_loader__DOT__pg_idx = (7U 
                                                & __Vtask_tb_a2o_loader__DOT__check_desc__52__unnamedblk4__DOT__p);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             127);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             127);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__54__what
                      ,"pg%0d start=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__52__unnamedblk4__DOT__p
                      , '#',10,(IData)(vlSelfRef.tb_a2o_loader__DOT__pg_start)
                      , '#',10,__Vtask_tb_a2o_loader__DOT__check_desc__52__egs.at(__Vtask_tb_a2o_loader__DOT__check_desc__52__unnamedblk4__DOT__p));
        __Vtask_tb_a2o_loader__DOT__chk__54__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__pg_start) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__52__egs.at(__Vtask_tb_a2o_loader__DOT__check_desc__52__unnamedblk4__DOT__p));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__54__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__54__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__55__what
                      ,"pg%0d len=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__52__unnamedblk4__DOT__p
                      , '#',10,(IData)(vlSelfRef.tb_a2o_loader__DOT__pg_len)
                      , '#',10,__Vtask_tb_a2o_loader__DOT__check_desc__52__egl.at(__Vtask_tb_a2o_loader__DOT__check_desc__52__unnamedblk4__DOT__p));
        __Vtask_tb_a2o_loader__DOT__chk__55__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__pg_len) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__52__egl.at(__Vtask_tb_a2o_loader__DOT__check_desc__52__unnamedblk4__DOT__p));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__55__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__55__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__56__what
                      ,"pg%0d count=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__52__unnamedblk4__DOT__p
                      , '#',4,(IData)(vlSelfRef.tb_a2o_loader__DOT__pg_count)
                      , '#',4,__Vtask_tb_a2o_loader__DOT__check_desc__52__egc.at(__Vtask_tb_a2o_loader__DOT__check_desc__52__unnamedblk4__DOT__p));
        __Vtask_tb_a2o_loader__DOT__chk__56__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__pg_count) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__52__egc.at(__Vtask_tb_a2o_loader__DOT__check_desc__52__unnamedblk4__DOT__p));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__56__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__56__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__check_desc__52__unnamedblk4__DOT__p 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__check_desc__52__unnamedblk4__DOT__p);
    }
    __Vtask_tb_a2o_loader__DOT__check_desc__52__unnamedblk5__DOT__c = 0U;
    __Vtask_tb_a2o_loader__DOT__check_desc__52__unnamedblk5__DOT__c = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__check_desc__52__unnamedblk5__DOT__c, __Vtask_tb_a2o_loader__DOT__check_desc__52__nc)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             133);
        vlSelfRef.tb_a2o_loader__DOT__cmd_idx = (0x0000007fU 
                                                 & __Vtask_tb_a2o_loader__DOT__check_desc__52__unnamedblk5__DOT__c);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             134);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             134);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__57__what
                      ,"cmd%0d key=%02x exp %02x",3
                      , '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__52__unnamedblk5__DOT__c
                      , '#',7,(IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_key)
                      , '#',7,__Vtask_tb_a2o_loader__DOT__check_desc__52__ek.at(__Vtask_tb_a2o_loader__DOT__check_desc__52__unnamedblk5__DOT__c));
        __Vtask_tb_a2o_loader__DOT__chk__57__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_key) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__52__ek.at(__Vtask_tb_a2o_loader__DOT__check_desc__52__unnamedblk5__DOT__c));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__57__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__57__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__58__what
                      ,"cmd%0d off=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__52__unnamedblk5__DOT__c
                      , '#',10,(IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_off)
                      , '#',10,__Vtask_tb_a2o_loader__DOT__check_desc__52__eo.at(__Vtask_tb_a2o_loader__DOT__check_desc__52__unnamedblk5__DOT__c));
        __Vtask_tb_a2o_loader__DOT__chk__58__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_off) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__52__eo.at(__Vtask_tb_a2o_loader__DOT__check_desc__52__unnamedblk5__DOT__c));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__58__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__58__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__59__what
                      ,"cmd%0d len=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__52__unnamedblk5__DOT__c
                      , '#',5,(IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_len)
                      , '#',5,__Vtask_tb_a2o_loader__DOT__check_desc__52__el.at(__Vtask_tb_a2o_loader__DOT__check_desc__52__unnamedblk5__DOT__c));
        __Vtask_tb_a2o_loader__DOT__chk__59__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_len) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__52__el.at(__Vtask_tb_a2o_loader__DOT__check_desc__52__unnamedblk5__DOT__c));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__59__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__59__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__check_desc__52__unnamedblk5__DOT__c 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__check_desc__52__unnamedblk5__DOT__c);
    }
    __Vtask_tb_a2o_loader__DOT__readback__60__n = 0x0000006dU;
    __Vtask_tb_a2o_loader__DOT__readback__60__unnamedblk3__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__readback__60__unnamedblk3__DOT__i = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__readback__60__unnamedblk3__DOT__i, __Vtask_tb_a2o_loader__DOT__readback__60__n)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             107);
        vlSelfRef.tb_a2o_loader__DOT__byte_addr = (0x000001ffU 
                                                   & __Vtask_tb_a2o_loader__DOT__readback__60__unnamedblk3__DOT__i);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             109);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             110);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__61__what
                      ,"byte[%0d]=%02x expected %02x",3
                      , '~',32,__Vtask_tb_a2o_loader__DOT__readback__60__unnamedblk3__DOT__i
                      , '#',8,(0x000000ffU & ((0U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                               ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                                  >> 0x00000018U)
                                               : ((1U 
                                                   == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                                   ? 
                                                  (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                                   >> 0x00000010U)
                                                   : 
                                                  ((2U 
                                                    == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                                    ? 
                                                   (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                                    >> 8U)
                                                    : vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q))))
                      , '#',8,((0x0200U >= (0x000003ffU 
                                            & __Vtask_tb_a2o_loader__DOT__readback__60__unnamedblk3__DOT__i))
                                ? vlSelfRef.tb_a2o_loader__DOT__img
                               [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__60__unnamedblk3__DOT__i)]
                                : 0U));
        __Vtask_tb_a2o_loader__DOT__chk__61__cond = 
            ((0x000000ffU & ((0U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                              ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                 >> 0x00000018U) : 
                             ((1U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                               ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                  >> 0x00000010U) : 
                              ((2U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                   >> 8U) : vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q)))) 
             == ((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__60__unnamedblk3__DOT__i))
                  ? vlSelfRef.tb_a2o_loader__DOT__img
                 [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__60__unnamedblk3__DOT__i)]
                  : 0U));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__61__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__61__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__readback__60__unnamedblk3__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__readback__60__unnamedblk3__DOT__i);
    }
    VL_WRITEF_NX("TB: T3b regr (2+9 cmds) done\n",0);
    __Vtask_tb_a2o_loader__DOT__load_ok__62__n = 0x0000013cU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_ok__62__path = "verilog/tb/a2o_vec/maxcnt.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__63__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_ok__62__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__63__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__63__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__63__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__63__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__63__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__63__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__63__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__63__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__64__n = __Vtask_tb_a2o_loader__DOT__load_ok__62__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         86);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__64__n;
    __Vtask_tb_a2o_loader__DOT__dma__65__n = __Vtask_tb_a2o_loader__DOT__load_ok__62__n;
    __Vtask_tb_a2o_loader__DOT__dma__65__nw = VL_DIVS_III(32, 
                                                          ((IData)(3U) 
                                                           + __Vtask_tb_a2o_loader__DOT__dma__65__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__65__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__65__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__65__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__65__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             76);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__65__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__65__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__65__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__65__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__65__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__65__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__65__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__65__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__65__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             80);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__65__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__65__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__wait_valid__66__timeout_us = 0x000001f4U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__66__expect_v = 1U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__66__t = 0U;
    while ((((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
             != (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__66__expect_v)) 
            & VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__wait_valid__66__t, 
                         VL_MULS_III(32, (IData)(0x000003e8U), __Vtask_tb_a2o_loader__DOT__wait_valid__66__timeout_us)))) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             93);
        __Vtask_tb_a2o_loader__DOT__wait_valid__66__t 
            = ((IData)(0x00000046U) + __Vtask_tb_a2o_loader__DOT__wait_valid__66__t);
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__67__what
                  ,"profile_valid=%0b expected %0b",2
                  , '#',1,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid
                  , '#',1,(IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__66__expect_v));
    __Vtask_tb_a2o_loader__DOT__chk__67__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
                                                 == (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__66__expect_v));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__67__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__67__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__settle__68__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__68__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__68__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             102);
        __Vtask_tb_a2o_loader__DOT__settle__68__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__68__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    __Vtask_tb_a2o_loader__DOT__check_desc__69__el 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__MAXCNT_LEN);
    __Vtask_tb_a2o_loader__DOT__check_desc__69__eo 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__MAXCNT_OFF);
    __Vtask_tb_a2o_loader__DOT__check_desc__69__ek 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__MAXCNT_KEY);
    __Vtask_tb_a2o_loader__DOT__check_desc__69__egc 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__MAXCNT_PGC);
    __Vtask_tb_a2o_loader__DOT__check_desc__69__egl 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__MAXCNT_PGL);
    __Vtask_tb_a2o_loader__DOT__check_desc__69__egs 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__MAXCNT_PGS);
    __Vtask_tb_a2o_loader__DOT__check_desc__69__nc = 0x00000048U;
    __Vtask_tb_a2o_loader__DOT__check_desc__69__np = 8U;
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__70__what
                  ,"page_count=%0d exp %0d",2, '#',4,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_pages
                  , '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__69__np);
    __Vtask_tb_a2o_loader__DOT__chk__70__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_pages) 
                                                 == 
                                                 (0x0000000fU 
                                                  & __Vtask_tb_a2o_loader__DOT__check_desc__69__np));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__70__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__70__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__check_desc__69__unnamedblk4__DOT__p = 0U;
    __Vtask_tb_a2o_loader__DOT__check_desc__69__unnamedblk4__DOT__p = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__check_desc__69__unnamedblk4__DOT__p, __Vtask_tb_a2o_loader__DOT__check_desc__69__np)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             126);
        vlSelfRef.tb_a2o_loader__DOT__pg_idx = (7U 
                                                & __Vtask_tb_a2o_loader__DOT__check_desc__69__unnamedblk4__DOT__p);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             127);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             127);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__71__what
                      ,"pg%0d start=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__69__unnamedblk4__DOT__p
                      , '#',10,(IData)(vlSelfRef.tb_a2o_loader__DOT__pg_start)
                      , '#',10,__Vtask_tb_a2o_loader__DOT__check_desc__69__egs.at(__Vtask_tb_a2o_loader__DOT__check_desc__69__unnamedblk4__DOT__p));
        __Vtask_tb_a2o_loader__DOT__chk__71__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__pg_start) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__69__egs.at(__Vtask_tb_a2o_loader__DOT__check_desc__69__unnamedblk4__DOT__p));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__71__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__71__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__72__what
                      ,"pg%0d len=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__69__unnamedblk4__DOT__p
                      , '#',10,(IData)(vlSelfRef.tb_a2o_loader__DOT__pg_len)
                      , '#',10,__Vtask_tb_a2o_loader__DOT__check_desc__69__egl.at(__Vtask_tb_a2o_loader__DOT__check_desc__69__unnamedblk4__DOT__p));
        __Vtask_tb_a2o_loader__DOT__chk__72__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__pg_len) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__69__egl.at(__Vtask_tb_a2o_loader__DOT__check_desc__69__unnamedblk4__DOT__p));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__72__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__72__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__73__what
                      ,"pg%0d count=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__69__unnamedblk4__DOT__p
                      , '#',4,(IData)(vlSelfRef.tb_a2o_loader__DOT__pg_count)
                      , '#',4,__Vtask_tb_a2o_loader__DOT__check_desc__69__egc.at(__Vtask_tb_a2o_loader__DOT__check_desc__69__unnamedblk4__DOT__p));
        __Vtask_tb_a2o_loader__DOT__chk__73__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__pg_count) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__69__egc.at(__Vtask_tb_a2o_loader__DOT__check_desc__69__unnamedblk4__DOT__p));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__73__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__73__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__check_desc__69__unnamedblk4__DOT__p 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__check_desc__69__unnamedblk4__DOT__p);
    }
    __Vtask_tb_a2o_loader__DOT__check_desc__69__unnamedblk5__DOT__c = 0U;
    __Vtask_tb_a2o_loader__DOT__check_desc__69__unnamedblk5__DOT__c = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__check_desc__69__unnamedblk5__DOT__c, __Vtask_tb_a2o_loader__DOT__check_desc__69__nc)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             133);
        vlSelfRef.tb_a2o_loader__DOT__cmd_idx = (0x0000007fU 
                                                 & __Vtask_tb_a2o_loader__DOT__check_desc__69__unnamedblk5__DOT__c);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             134);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             134);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__74__what
                      ,"cmd%0d key=%02x exp %02x",3
                      , '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__69__unnamedblk5__DOT__c
                      , '#',7,(IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_key)
                      , '#',7,__Vtask_tb_a2o_loader__DOT__check_desc__69__ek.at(__Vtask_tb_a2o_loader__DOT__check_desc__69__unnamedblk5__DOT__c));
        __Vtask_tb_a2o_loader__DOT__chk__74__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_key) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__69__ek.at(__Vtask_tb_a2o_loader__DOT__check_desc__69__unnamedblk5__DOT__c));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__74__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__74__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__75__what
                      ,"cmd%0d off=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__69__unnamedblk5__DOT__c
                      , '#',10,(IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_off)
                      , '#',10,__Vtask_tb_a2o_loader__DOT__check_desc__69__eo.at(__Vtask_tb_a2o_loader__DOT__check_desc__69__unnamedblk5__DOT__c));
        __Vtask_tb_a2o_loader__DOT__chk__75__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_off) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__69__eo.at(__Vtask_tb_a2o_loader__DOT__check_desc__69__unnamedblk5__DOT__c));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__75__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__75__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__76__what
                      ,"cmd%0d len=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__69__unnamedblk5__DOT__c
                      , '#',5,(IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_len)
                      , '#',5,__Vtask_tb_a2o_loader__DOT__check_desc__69__el.at(__Vtask_tb_a2o_loader__DOT__check_desc__69__unnamedblk5__DOT__c));
        __Vtask_tb_a2o_loader__DOT__chk__76__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_len) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__69__el.at(__Vtask_tb_a2o_loader__DOT__check_desc__69__unnamedblk5__DOT__c));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__76__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__76__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__check_desc__69__unnamedblk5__DOT__c 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__check_desc__69__unnamedblk5__DOT__c);
    }
    __Vtask_tb_a2o_loader__DOT__readback__77__n = 0x0000013cU;
    __Vtask_tb_a2o_loader__DOT__readback__77__unnamedblk3__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__readback__77__unnamedblk3__DOT__i = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__readback__77__unnamedblk3__DOT__i, __Vtask_tb_a2o_loader__DOT__readback__77__n)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             107);
        vlSelfRef.tb_a2o_loader__DOT__byte_addr = (0x000001ffU 
                                                   & __Vtask_tb_a2o_loader__DOT__readback__77__unnamedblk3__DOT__i);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             109);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             110);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__78__what
                      ,"byte[%0d]=%02x expected %02x",3
                      , '~',32,__Vtask_tb_a2o_loader__DOT__readback__77__unnamedblk3__DOT__i
                      , '#',8,(0x000000ffU & ((0U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                               ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                                  >> 0x00000018U)
                                               : ((1U 
                                                   == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                                   ? 
                                                  (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                                   >> 0x00000010U)
                                                   : 
                                                  ((2U 
                                                    == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                                    ? 
                                                   (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                                    >> 8U)
                                                    : vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q))))
                      , '#',8,((0x0200U >= (0x000003ffU 
                                            & __Vtask_tb_a2o_loader__DOT__readback__77__unnamedblk3__DOT__i))
                                ? vlSelfRef.tb_a2o_loader__DOT__img
                               [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__77__unnamedblk3__DOT__i)]
                                : 0U));
        __Vtask_tb_a2o_loader__DOT__chk__78__cond = 
            ((0x000000ffU & ((0U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                              ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                 >> 0x00000018U) : 
                             ((1U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                               ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                  >> 0x00000010U) : 
                              ((2U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                   >> 8U) : vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q)))) 
             == ((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__77__unnamedblk3__DOT__i))
                  ? vlSelfRef.tb_a2o_loader__DOT__img
                 [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__77__unnamedblk3__DOT__i)]
                  : 0U));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__78__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__78__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__readback__77__unnamedblk3__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__readback__77__unnamedblk3__DOT__i);
    }
    VL_WRITEF_NX("TB: T4 maxcnt done\n",0);
    __Vtask_tb_a2o_loader__DOT__load_ok__79__n = 0x000001c8U;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_ok__79__path = "verilog/tb/a2o_vec/maxstr.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__80__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_ok__79__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__80__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__80__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__80__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__80__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__80__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__80__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__80__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__80__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__81__n = __Vtask_tb_a2o_loader__DOT__load_ok__79__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         86);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__81__n;
    __Vtask_tb_a2o_loader__DOT__dma__82__n = __Vtask_tb_a2o_loader__DOT__load_ok__79__n;
    __Vtask_tb_a2o_loader__DOT__dma__82__nw = VL_DIVS_III(32, 
                                                          ((IData)(3U) 
                                                           + __Vtask_tb_a2o_loader__DOT__dma__82__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__82__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__82__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__82__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__82__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             76);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__82__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__82__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__82__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__82__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__82__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__82__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__82__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__82__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__82__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             80);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__82__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__82__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__wait_valid__83__timeout_us = 0x000001f4U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__83__expect_v = 1U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__83__t = 0U;
    while ((((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
             != (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__83__expect_v)) 
            & VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__wait_valid__83__t, 
                         VL_MULS_III(32, (IData)(0x000003e8U), __Vtask_tb_a2o_loader__DOT__wait_valid__83__timeout_us)))) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             93);
        __Vtask_tb_a2o_loader__DOT__wait_valid__83__t 
            = ((IData)(0x00000046U) + __Vtask_tb_a2o_loader__DOT__wait_valid__83__t);
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__84__what
                  ,"profile_valid=%0b expected %0b",2
                  , '#',1,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid
                  , '#',1,(IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__83__expect_v));
    __Vtask_tb_a2o_loader__DOT__chk__84__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
                                                 == (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__83__expect_v));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__84__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__84__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__settle__85__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__85__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__85__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             102);
        __Vtask_tb_a2o_loader__DOT__settle__85__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__85__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    __Vtask_tb_a2o_loader__DOT__check_desc__86__el 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__MAXSTR_LEN);
    __Vtask_tb_a2o_loader__DOT__check_desc__86__eo 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__MAXSTR_OFF);
    __Vtask_tb_a2o_loader__DOT__check_desc__86__ek 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__MAXSTR_KEY);
    __Vtask_tb_a2o_loader__DOT__check_desc__86__egc 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__MAXSTR_PGC);
    __Vtask_tb_a2o_loader__DOT__check_desc__86__egl 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__MAXSTR_PGL);
    __Vtask_tb_a2o_loader__DOT__check_desc__86__egs 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__MAXSTR_PGS);
    __Vtask_tb_a2o_loader__DOT__check_desc__86__nc = 0x00000014U;
    __Vtask_tb_a2o_loader__DOT__check_desc__86__np = 4U;
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__87__what
                  ,"page_count=%0d exp %0d",2, '#',4,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_pages
                  , '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__86__np);
    __Vtask_tb_a2o_loader__DOT__chk__87__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_pages) 
                                                 == 
                                                 (0x0000000fU 
                                                  & __Vtask_tb_a2o_loader__DOT__check_desc__86__np));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__87__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__87__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__check_desc__86__unnamedblk4__DOT__p = 0U;
    __Vtask_tb_a2o_loader__DOT__check_desc__86__unnamedblk4__DOT__p = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__check_desc__86__unnamedblk4__DOT__p, __Vtask_tb_a2o_loader__DOT__check_desc__86__np)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             126);
        vlSelfRef.tb_a2o_loader__DOT__pg_idx = (7U 
                                                & __Vtask_tb_a2o_loader__DOT__check_desc__86__unnamedblk4__DOT__p);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             127);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             127);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__88__what
                      ,"pg%0d start=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__86__unnamedblk4__DOT__p
                      , '#',10,(IData)(vlSelfRef.tb_a2o_loader__DOT__pg_start)
                      , '#',10,__Vtask_tb_a2o_loader__DOT__check_desc__86__egs.at(__Vtask_tb_a2o_loader__DOT__check_desc__86__unnamedblk4__DOT__p));
        __Vtask_tb_a2o_loader__DOT__chk__88__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__pg_start) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__86__egs.at(__Vtask_tb_a2o_loader__DOT__check_desc__86__unnamedblk4__DOT__p));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__88__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__88__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__89__what
                      ,"pg%0d len=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__86__unnamedblk4__DOT__p
                      , '#',10,(IData)(vlSelfRef.tb_a2o_loader__DOT__pg_len)
                      , '#',10,__Vtask_tb_a2o_loader__DOT__check_desc__86__egl.at(__Vtask_tb_a2o_loader__DOT__check_desc__86__unnamedblk4__DOT__p));
        __Vtask_tb_a2o_loader__DOT__chk__89__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__pg_len) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__86__egl.at(__Vtask_tb_a2o_loader__DOT__check_desc__86__unnamedblk4__DOT__p));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__89__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__89__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__90__what
                      ,"pg%0d count=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__86__unnamedblk4__DOT__p
                      , '#',4,(IData)(vlSelfRef.tb_a2o_loader__DOT__pg_count)
                      , '#',4,__Vtask_tb_a2o_loader__DOT__check_desc__86__egc.at(__Vtask_tb_a2o_loader__DOT__check_desc__86__unnamedblk4__DOT__p));
        __Vtask_tb_a2o_loader__DOT__chk__90__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__pg_count) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__86__egc.at(__Vtask_tb_a2o_loader__DOT__check_desc__86__unnamedblk4__DOT__p));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__90__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__90__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__check_desc__86__unnamedblk4__DOT__p 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__check_desc__86__unnamedblk4__DOT__p);
    }
    __Vtask_tb_a2o_loader__DOT__check_desc__86__unnamedblk5__DOT__c = 0U;
    __Vtask_tb_a2o_loader__DOT__check_desc__86__unnamedblk5__DOT__c = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__check_desc__86__unnamedblk5__DOT__c, __Vtask_tb_a2o_loader__DOT__check_desc__86__nc)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             133);
        vlSelfRef.tb_a2o_loader__DOT__cmd_idx = (0x0000007fU 
                                                 & __Vtask_tb_a2o_loader__DOT__check_desc__86__unnamedblk5__DOT__c);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             134);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             134);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__91__what
                      ,"cmd%0d key=%02x exp %02x",3
                      , '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__86__unnamedblk5__DOT__c
                      , '#',7,(IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_key)
                      , '#',7,__Vtask_tb_a2o_loader__DOT__check_desc__86__ek.at(__Vtask_tb_a2o_loader__DOT__check_desc__86__unnamedblk5__DOT__c));
        __Vtask_tb_a2o_loader__DOT__chk__91__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_key) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__86__ek.at(__Vtask_tb_a2o_loader__DOT__check_desc__86__unnamedblk5__DOT__c));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__91__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__91__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__92__what
                      ,"cmd%0d off=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__86__unnamedblk5__DOT__c
                      , '#',10,(IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_off)
                      , '#',10,__Vtask_tb_a2o_loader__DOT__check_desc__86__eo.at(__Vtask_tb_a2o_loader__DOT__check_desc__86__unnamedblk5__DOT__c));
        __Vtask_tb_a2o_loader__DOT__chk__92__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_off) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__86__eo.at(__Vtask_tb_a2o_loader__DOT__check_desc__86__unnamedblk5__DOT__c));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__92__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__92__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__93__what
                      ,"cmd%0d len=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__86__unnamedblk5__DOT__c
                      , '#',5,(IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_len)
                      , '#',5,__Vtask_tb_a2o_loader__DOT__check_desc__86__el.at(__Vtask_tb_a2o_loader__DOT__check_desc__86__unnamedblk5__DOT__c));
        __Vtask_tb_a2o_loader__DOT__chk__93__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_len) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__86__el.at(__Vtask_tb_a2o_loader__DOT__check_desc__86__unnamedblk5__DOT__c));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__93__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__93__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__check_desc__86__unnamedblk5__DOT__c 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__check_desc__86__unnamedblk5__DOT__c);
    }
    __Vtask_tb_a2o_loader__DOT__readback__94__n = 0x000001c8U;
    __Vtask_tb_a2o_loader__DOT__readback__94__unnamedblk3__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__readback__94__unnamedblk3__DOT__i = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__readback__94__unnamedblk3__DOT__i, __Vtask_tb_a2o_loader__DOT__readback__94__n)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             107);
        vlSelfRef.tb_a2o_loader__DOT__byte_addr = (0x000001ffU 
                                                   & __Vtask_tb_a2o_loader__DOT__readback__94__unnamedblk3__DOT__i);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             109);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             110);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__95__what
                      ,"byte[%0d]=%02x expected %02x",3
                      , '~',32,__Vtask_tb_a2o_loader__DOT__readback__94__unnamedblk3__DOT__i
                      , '#',8,(0x000000ffU & ((0U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                               ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                                  >> 0x00000018U)
                                               : ((1U 
                                                   == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                                   ? 
                                                  (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                                   >> 0x00000010U)
                                                   : 
                                                  ((2U 
                                                    == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                                    ? 
                                                   (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                                    >> 8U)
                                                    : vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q))))
                      , '#',8,((0x0200U >= (0x000003ffU 
                                            & __Vtask_tb_a2o_loader__DOT__readback__94__unnamedblk3__DOT__i))
                                ? vlSelfRef.tb_a2o_loader__DOT__img
                               [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__94__unnamedblk3__DOT__i)]
                                : 0U));
        __Vtask_tb_a2o_loader__DOT__chk__95__cond = 
            ((0x000000ffU & ((0U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                              ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                 >> 0x00000018U) : 
                             ((1U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                               ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                  >> 0x00000010U) : 
                              ((2U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                   >> 8U) : vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q)))) 
             == ((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__94__unnamedblk3__DOT__i))
                  ? vlSelfRef.tb_a2o_loader__DOT__img
                 [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__94__unnamedblk3__DOT__i)]
                  : 0U));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__95__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__95__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__readback__94__unnamedblk3__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__readback__94__unnamedblk3__DOT__i);
    }
    VL_WRITEF_NX("TB: T5 maxstr done\n",0);
    __Vtask_tb_a2o_loader__DOT__load_ok__96__n = 0x00000200U;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_ok__96__path = "verilog/tb/a2o_vec/exact512.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__97__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_ok__96__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__97__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__97__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__97__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__97__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__97__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__97__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__97__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__97__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__98__n = __Vtask_tb_a2o_loader__DOT__load_ok__96__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         86);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__98__n;
    __Vtask_tb_a2o_loader__DOT__dma__99__n = __Vtask_tb_a2o_loader__DOT__load_ok__96__n;
    __Vtask_tb_a2o_loader__DOT__dma__99__nw = VL_DIVS_III(32, 
                                                          ((IData)(3U) 
                                                           + __Vtask_tb_a2o_loader__DOT__dma__99__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__99__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__99__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__99__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__99__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             76);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__99__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__99__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__99__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__99__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__99__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__99__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__99__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__99__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__99__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             80);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__99__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__99__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__wait_valid__100__timeout_us = 0x000001f4U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__100__expect_v = 1U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__100__t = 0U;
    while ((((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
             != (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__100__expect_v)) 
            & VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__wait_valid__100__t, 
                         VL_MULS_III(32, (IData)(0x000003e8U), __Vtask_tb_a2o_loader__DOT__wait_valid__100__timeout_us)))) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             93);
        __Vtask_tb_a2o_loader__DOT__wait_valid__100__t 
            = ((IData)(0x00000046U) + __Vtask_tb_a2o_loader__DOT__wait_valid__100__t);
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__101__what
                  ,"profile_valid=%0b expected %0b",2
                  , '#',1,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid
                  , '#',1,(IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__100__expect_v));
    __Vtask_tb_a2o_loader__DOT__chk__101__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__100__expect_v));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__101__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__101__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__settle__102__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__102__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__102__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             102);
        __Vtask_tb_a2o_loader__DOT__settle__102__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__102__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    __Vtask_tb_a2o_loader__DOT__check_desc__103__el 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__EXACT512_LEN);
    __Vtask_tb_a2o_loader__DOT__check_desc__103__eo 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__EXACT512_OFF);
    __Vtask_tb_a2o_loader__DOT__check_desc__103__ek 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__EXACT512_KEY);
    __Vtask_tb_a2o_loader__DOT__check_desc__103__egc 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__EXACT512_PGC);
    __Vtask_tb_a2o_loader__DOT__check_desc__103__egl 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__EXACT512_PGL);
    __Vtask_tb_a2o_loader__DOT__check_desc__103__egs 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__EXACT512_PGS);
    __Vtask_tb_a2o_loader__DOT__check_desc__103__nc = 0x00000018U;
    __Vtask_tb_a2o_loader__DOT__check_desc__103__np = 3U;
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__104__what
                  ,"page_count=%0d exp %0d",2, '#',4,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_pages
                  , '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__103__np);
    __Vtask_tb_a2o_loader__DOT__chk__104__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_pages) 
                                                  == 
                                                  (0x0000000fU 
                                                   & __Vtask_tb_a2o_loader__DOT__check_desc__103__np));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__104__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__104__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__check_desc__103__unnamedblk4__DOT__p = 0U;
    __Vtask_tb_a2o_loader__DOT__check_desc__103__unnamedblk4__DOT__p = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__check_desc__103__unnamedblk4__DOT__p, __Vtask_tb_a2o_loader__DOT__check_desc__103__np)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             126);
        vlSelfRef.tb_a2o_loader__DOT__pg_idx = (7U 
                                                & __Vtask_tb_a2o_loader__DOT__check_desc__103__unnamedblk4__DOT__p);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             127);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             127);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__105__what
                      ,"pg%0d start=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__103__unnamedblk4__DOT__p
                      , '#',10,(IData)(vlSelfRef.tb_a2o_loader__DOT__pg_start)
                      , '#',10,__Vtask_tb_a2o_loader__DOT__check_desc__103__egs.at(__Vtask_tb_a2o_loader__DOT__check_desc__103__unnamedblk4__DOT__p));
        __Vtask_tb_a2o_loader__DOT__chk__105__cond 
            = ((IData)(vlSelfRef.tb_a2o_loader__DOT__pg_start) 
               == __Vtask_tb_a2o_loader__DOT__check_desc__103__egs.at(__Vtask_tb_a2o_loader__DOT__check_desc__103__unnamedblk4__DOT__p));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__105__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__105__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__106__what
                      ,"pg%0d len=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__103__unnamedblk4__DOT__p
                      , '#',10,(IData)(vlSelfRef.tb_a2o_loader__DOT__pg_len)
                      , '#',10,__Vtask_tb_a2o_loader__DOT__check_desc__103__egl.at(__Vtask_tb_a2o_loader__DOT__check_desc__103__unnamedblk4__DOT__p));
        __Vtask_tb_a2o_loader__DOT__chk__106__cond 
            = ((IData)(vlSelfRef.tb_a2o_loader__DOT__pg_len) 
               == __Vtask_tb_a2o_loader__DOT__check_desc__103__egl.at(__Vtask_tb_a2o_loader__DOT__check_desc__103__unnamedblk4__DOT__p));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__106__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__106__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__107__what
                      ,"pg%0d count=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__103__unnamedblk4__DOT__p
                      , '#',4,(IData)(vlSelfRef.tb_a2o_loader__DOT__pg_count)
                      , '#',4,__Vtask_tb_a2o_loader__DOT__check_desc__103__egc.at(__Vtask_tb_a2o_loader__DOT__check_desc__103__unnamedblk4__DOT__p));
        __Vtask_tb_a2o_loader__DOT__chk__107__cond 
            = ((IData)(vlSelfRef.tb_a2o_loader__DOT__pg_count) 
               == __Vtask_tb_a2o_loader__DOT__check_desc__103__egc.at(__Vtask_tb_a2o_loader__DOT__check_desc__103__unnamedblk4__DOT__p));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__107__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__107__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__check_desc__103__unnamedblk4__DOT__p 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__check_desc__103__unnamedblk4__DOT__p);
    }
    __Vtask_tb_a2o_loader__DOT__check_desc__103__unnamedblk5__DOT__c = 0U;
    __Vtask_tb_a2o_loader__DOT__check_desc__103__unnamedblk5__DOT__c = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__check_desc__103__unnamedblk5__DOT__c, __Vtask_tb_a2o_loader__DOT__check_desc__103__nc)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             133);
        vlSelfRef.tb_a2o_loader__DOT__cmd_idx = (0x0000007fU 
                                                 & __Vtask_tb_a2o_loader__DOT__check_desc__103__unnamedblk5__DOT__c);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             134);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             134);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__108__what
                      ,"cmd%0d key=%02x exp %02x",3
                      , '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__103__unnamedblk5__DOT__c
                      , '#',7,(IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_key)
                      , '#',7,__Vtask_tb_a2o_loader__DOT__check_desc__103__ek.at(__Vtask_tb_a2o_loader__DOT__check_desc__103__unnamedblk5__DOT__c));
        __Vtask_tb_a2o_loader__DOT__chk__108__cond 
            = ((IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_key) 
               == __Vtask_tb_a2o_loader__DOT__check_desc__103__ek.at(__Vtask_tb_a2o_loader__DOT__check_desc__103__unnamedblk5__DOT__c));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__108__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__108__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__109__what
                      ,"cmd%0d off=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__103__unnamedblk5__DOT__c
                      , '#',10,(IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_off)
                      , '#',10,__Vtask_tb_a2o_loader__DOT__check_desc__103__eo.at(__Vtask_tb_a2o_loader__DOT__check_desc__103__unnamedblk5__DOT__c));
        __Vtask_tb_a2o_loader__DOT__chk__109__cond 
            = ((IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_off) 
               == __Vtask_tb_a2o_loader__DOT__check_desc__103__eo.at(__Vtask_tb_a2o_loader__DOT__check_desc__103__unnamedblk5__DOT__c));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__109__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__109__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__110__what
                      ,"cmd%0d len=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__103__unnamedblk5__DOT__c
                      , '#',5,(IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_len)
                      , '#',5,__Vtask_tb_a2o_loader__DOT__check_desc__103__el.at(__Vtask_tb_a2o_loader__DOT__check_desc__103__unnamedblk5__DOT__c));
        __Vtask_tb_a2o_loader__DOT__chk__110__cond 
            = ((IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_len) 
               == __Vtask_tb_a2o_loader__DOT__check_desc__103__el.at(__Vtask_tb_a2o_loader__DOT__check_desc__103__unnamedblk5__DOT__c));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__110__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__110__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__check_desc__103__unnamedblk5__DOT__c 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__check_desc__103__unnamedblk5__DOT__c);
    }
    __Vtask_tb_a2o_loader__DOT__readback__111__n = 0x00000200U;
    __Vtask_tb_a2o_loader__DOT__readback__111__unnamedblk3__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__readback__111__unnamedblk3__DOT__i = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__readback__111__unnamedblk3__DOT__i, __Vtask_tb_a2o_loader__DOT__readback__111__n)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             107);
        vlSelfRef.tb_a2o_loader__DOT__byte_addr = (0x000001ffU 
                                                   & __Vtask_tb_a2o_loader__DOT__readback__111__unnamedblk3__DOT__i);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             109);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             110);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__112__what
                      ,"byte[%0d]=%02x expected %02x",3
                      , '~',32,__Vtask_tb_a2o_loader__DOT__readback__111__unnamedblk3__DOT__i
                      , '#',8,(0x000000ffU & ((0U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                               ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                                  >> 0x00000018U)
                                               : ((1U 
                                                   == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                                   ? 
                                                  (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                                   >> 0x00000010U)
                                                   : 
                                                  ((2U 
                                                    == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                                    ? 
                                                   (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                                    >> 8U)
                                                    : vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q))))
                      , '#',8,((0x0200U >= (0x000003ffU 
                                            & __Vtask_tb_a2o_loader__DOT__readback__111__unnamedblk3__DOT__i))
                                ? vlSelfRef.tb_a2o_loader__DOT__img
                               [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__111__unnamedblk3__DOT__i)]
                                : 0U));
        __Vtask_tb_a2o_loader__DOT__chk__112__cond 
            = ((0x000000ffU & ((0U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                   >> 0x00000018U) : 
                               ((1U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                 ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                    >> 0x00000010U)
                                 : ((2U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                     ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                        >> 8U) : vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q)))) 
               == ((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__111__unnamedblk3__DOT__i))
                    ? vlSelfRef.tb_a2o_loader__DOT__img
                   [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__111__unnamedblk3__DOT__i)]
                    : 0U));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__112__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__112__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__readback__111__unnamedblk3__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__readback__111__unnamedblk3__DOT__i);
    }
    VL_WRITEF_NX("TB: T6 exact512 done\n",0);
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__113__path = "verilog/tb/a2o_vec/exact513.hex"s;
    __Vtask_tb_a2o_loader__DOT__load_hex__113__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__113__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__113__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__113__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__113__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__113__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__113__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__113__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__114__n = 0x00000201U;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         86);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__114__n;
    __Vtask_tb_a2o_loader__DOT__dma__115__n = 0x00000201U;
    __Vtask_tb_a2o_loader__DOT__dma__115__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__115__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__115__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__115__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__115__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__115__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             76);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__115__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__115__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__115__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__115__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__115__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__115__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__115__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__115__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__115__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             80);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__115__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__115__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__116__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__116__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__116__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             102);
        __Vtask_tb_a2o_loader__DOT__settle__116__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__116__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__117__what = "513 kept previous profile"s;
    __Vtask_tb_a2o_loader__DOT__chk__117__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__117__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__117__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__118__what = "513 previous page count intact"s;
    __Vtask_tb_a2o_loader__DOT__chk__118__cond = (3U 
                                                  == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_pages));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__118__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__118__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_WRITEF_NX("TB: T6b exact513 done\n",0);
    __Vtask_tb_a2o_loader__DOT__set_size__119__n = 0x00000200U;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         86);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__119__n;
    __Vtask_tb_a2o_loader__DOT__dma__120__n = 0x00000200U;
    __Vtask_tb_a2o_loader__DOT__dma__120__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__120__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__120__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__120__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__120__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__120__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             76);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__120__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__120__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__120__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__120__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__120__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__120__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__120__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__120__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__120__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             80);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__120__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__120__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__wait_valid__121__timeout_us = 0x000001f4U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__121__expect_v = 1U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__121__t = 0U;
    while ((((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
             != (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__121__expect_v)) 
            & VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__wait_valid__121__t, 
                         VL_MULS_III(32, (IData)(0x000003e8U), __Vtask_tb_a2o_loader__DOT__wait_valid__121__timeout_us)))) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             93);
        __Vtask_tb_a2o_loader__DOT__wait_valid__121__t 
            = ((IData)(0x00000046U) + __Vtask_tb_a2o_loader__DOT__wait_valid__121__t);
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__122__what
                  ,"profile_valid=%0b expected %0b",2
                  , '#',1,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid
                  , '#',1,(IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__121__expect_v));
    __Vtask_tb_a2o_loader__DOT__chk__122__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__121__expect_v));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__122__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__122__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__settle__123__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__123__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__123__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             102);
        __Vtask_tb_a2o_loader__DOT__settle__123__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__123__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    __Vtask_tb_a2o_loader__DOT__load_reject__124__reason = 1U;
    __Vtask_tb_a2o_loader__DOT__load_reject__124__n = 0x0000000cU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__124__path = "verilog/tb/a2o_vec/badmagic.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__125__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__124__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__125__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__125__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__125__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__125__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__125__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__125__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__125__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__125__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__126__n = __Vtask_tb_a2o_loader__DOT__load_reject__124__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         86);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__126__n;
    __Vtask_tb_a2o_loader__DOT__dma__127__n = __Vtask_tb_a2o_loader__DOT__load_reject__124__n;
    __Vtask_tb_a2o_loader__DOT__dma__127__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__127__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__127__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__127__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__127__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__127__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             76);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__127__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__127__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__127__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__127__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__127__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__127__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__127__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__127__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__127__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             80);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__127__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__127__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__128__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__128__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__128__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             102);
        __Vtask_tb_a2o_loader__DOT__settle__128__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__128__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__129__what = "reject kept previous profile valid"s;
    __Vtask_tb_a2o_loader__DOT__chk__129__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__129__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__129__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__130__what
                  ,"reject_reason=%0d exp %0d",2, '#',3,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason
                  , '#',3,(IData)(__Vtask_tb_a2o_loader__DOT__load_reject__124__reason));
    __Vtask_tb_a2o_loader__DOT__chk__130__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__load_reject__124__reason));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__130__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__130__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__load_reject__131__reason = 1U;
    __Vtask_tb_a2o_loader__DOT__load_reject__131__n = 0x0000000cU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__131__path = "verilog/tb/a2o_vec/badver.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__132__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__131__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__132__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__132__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__132__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__132__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__132__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__132__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__132__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__132__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__133__n = __Vtask_tb_a2o_loader__DOT__load_reject__131__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         86);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__133__n;
    __Vtask_tb_a2o_loader__DOT__dma__134__n = __Vtask_tb_a2o_loader__DOT__load_reject__131__n;
    __Vtask_tb_a2o_loader__DOT__dma__134__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__134__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__134__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__134__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__134__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__134__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             76);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__134__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__134__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__134__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__134__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__134__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__134__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__134__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__134__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__134__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             80);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__134__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__134__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__135__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__135__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__135__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             102);
        __Vtask_tb_a2o_loader__DOT__settle__135__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__135__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__136__what = "reject kept previous profile valid"s;
    __Vtask_tb_a2o_loader__DOT__chk__136__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__136__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__136__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__137__what
                  ,"reject_reason=%0d exp %0d",2, '#',3,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason
                  , '#',3,(IData)(__Vtask_tb_a2o_loader__DOT__load_reject__131__reason));
    __Vtask_tb_a2o_loader__DOT__chk__137__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__load_reject__131__reason));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__137__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__137__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__load_reject__138__reason = 1U;
    __Vtask_tb_a2o_loader__DOT__load_reject__138__n = 0x0000000cU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__138__path = "verilog/tb/a2o_vec/pages0.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__139__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__138__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__139__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__139__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__139__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__139__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__139__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__139__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__139__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__139__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__140__n = __Vtask_tb_a2o_loader__DOT__load_reject__138__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         86);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__140__n;
    __Vtask_tb_a2o_loader__DOT__dma__141__n = __Vtask_tb_a2o_loader__DOT__load_reject__138__n;
    __Vtask_tb_a2o_loader__DOT__dma__141__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__141__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__141__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__141__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__141__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__141__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             76);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__141__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__141__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__141__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__141__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__141__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__141__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__141__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__141__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__141__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             80);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__141__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__141__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__142__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__142__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__142__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             102);
        __Vtask_tb_a2o_loader__DOT__settle__142__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__142__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__143__what = "reject kept previous profile valid"s;
    __Vtask_tb_a2o_loader__DOT__chk__143__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__143__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__143__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__144__what
                  ,"reject_reason=%0d exp %0d",2, '#',3,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason
                  , '#',3,(IData)(__Vtask_tb_a2o_loader__DOT__load_reject__138__reason));
    __Vtask_tb_a2o_loader__DOT__chk__144__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__load_reject__138__reason));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__144__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__144__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__load_reject__145__reason = 1U;
    __Vtask_tb_a2o_loader__DOT__load_reject__145__n = 0x0000000cU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__145__path = "verilog/tb/a2o_vec/pages9.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__146__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__145__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__146__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__146__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__146__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__146__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__146__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__146__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__146__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__146__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__147__n = __Vtask_tb_a2o_loader__DOT__load_reject__145__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         86);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__147__n;
    __Vtask_tb_a2o_loader__DOT__dma__148__n = __Vtask_tb_a2o_loader__DOT__load_reject__145__n;
    __Vtask_tb_a2o_loader__DOT__dma__148__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__148__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__148__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__148__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__148__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__148__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             76);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__148__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__148__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__148__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__148__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__148__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__148__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__148__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__148__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__148__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             80);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__148__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__148__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__149__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__149__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__149__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             102);
        __Vtask_tb_a2o_loader__DOT__settle__149__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__149__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__150__what = "reject kept previous profile valid"s;
    __Vtask_tb_a2o_loader__DOT__chk__150__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__150__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__150__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__151__what
                  ,"reject_reason=%0d exp %0d",2, '#',3,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason
                  , '#',3,(IData)(__Vtask_tb_a2o_loader__DOT__load_reject__145__reason));
    __Vtask_tb_a2o_loader__DOT__chk__151__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__load_reject__145__reason));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__151__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__151__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__load_reject__152__reason = 2U;
    __Vtask_tb_a2o_loader__DOT__load_reject__152__n = 0x0000000cU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__152__path = "verilog/tb/a2o_vec/nlen0.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__153__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__152__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__153__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__153__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__153__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__153__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__153__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__153__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__153__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__153__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__154__n = __Vtask_tb_a2o_loader__DOT__load_reject__152__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         86);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__154__n;
    __Vtask_tb_a2o_loader__DOT__dma__155__n = __Vtask_tb_a2o_loader__DOT__load_reject__152__n;
    __Vtask_tb_a2o_loader__DOT__dma__155__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__155__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__155__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__155__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__155__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__155__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             76);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__155__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__155__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__155__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__155__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__155__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__155__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__155__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__155__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__155__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             80);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__155__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__155__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__156__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__156__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__156__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             102);
        __Vtask_tb_a2o_loader__DOT__settle__156__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__156__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__157__what = "reject kept previous profile valid"s;
    __Vtask_tb_a2o_loader__DOT__chk__157__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__157__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__157__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__158__what
                  ,"reject_reason=%0d exp %0d",2, '#',3,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason
                  , '#',3,(IData)(__Vtask_tb_a2o_loader__DOT__load_reject__152__reason));
    __Vtask_tb_a2o_loader__DOT__chk__158__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__load_reject__152__reason));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__158__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__158__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__load_reject__159__reason = 2U;
    __Vtask_tb_a2o_loader__DOT__load_reject__159__n = 0x0000000cU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__159__path = "verilog/tb/a2o_vec/nlen17.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__160__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__159__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__160__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__160__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__160__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__160__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__160__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__160__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__160__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__160__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__161__n = __Vtask_tb_a2o_loader__DOT__load_reject__159__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         86);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__161__n;
    __Vtask_tb_a2o_loader__DOT__dma__162__n = __Vtask_tb_a2o_loader__DOT__load_reject__159__n;
    __Vtask_tb_a2o_loader__DOT__dma__162__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__162__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__162__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__162__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__162__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__162__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             76);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__162__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__162__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__162__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__162__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__162__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__162__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__162__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__162__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__162__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             80);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__162__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__162__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__163__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__163__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__163__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             102);
        __Vtask_tb_a2o_loader__DOT__settle__163__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__163__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__164__what = "reject kept previous profile valid"s;
    __Vtask_tb_a2o_loader__DOT__chk__164__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__164__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__164__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__165__what
                  ,"reject_reason=%0d exp %0d",2, '#',3,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason
                  , '#',3,(IData)(__Vtask_tb_a2o_loader__DOT__load_reject__159__reason));
    __Vtask_tb_a2o_loader__DOT__chk__165__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__load_reject__159__reason));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__165__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__165__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__load_reject__166__reason = 2U;
    __Vtask_tb_a2o_loader__DOT__load_reject__166__n = 0x0000000cU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__166__path = "verilog/tb/a2o_vec/cnt0.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__167__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__166__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__167__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__167__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__167__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__167__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__167__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__167__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__167__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__167__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__168__n = __Vtask_tb_a2o_loader__DOT__load_reject__166__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         86);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__168__n;
    __Vtask_tb_a2o_loader__DOT__dma__169__n = __Vtask_tb_a2o_loader__DOT__load_reject__166__n;
    __Vtask_tb_a2o_loader__DOT__dma__169__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__169__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__169__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__169__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__169__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__169__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             76);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__169__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__169__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__169__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__169__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__169__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__169__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__169__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__169__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__169__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             80);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__169__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__169__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__170__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__170__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__170__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             102);
        __Vtask_tb_a2o_loader__DOT__settle__170__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__170__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__171__what = "reject kept previous profile valid"s;
    __Vtask_tb_a2o_loader__DOT__chk__171__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__171__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__171__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__172__what
                  ,"reject_reason=%0d exp %0d",2, '#',3,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason
                  , '#',3,(IData)(__Vtask_tb_a2o_loader__DOT__load_reject__166__reason));
    __Vtask_tb_a2o_loader__DOT__chk__172__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__load_reject__166__reason));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__172__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__172__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__load_reject__173__reason = 2U;
    __Vtask_tb_a2o_loader__DOT__load_reject__173__n = 0x0000000cU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__173__path = "verilog/tb/a2o_vec/cnt10.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__174__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__173__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__174__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__174__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__174__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__174__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__174__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__174__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__174__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__174__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__175__n = __Vtask_tb_a2o_loader__DOT__load_reject__173__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         86);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__175__n;
    __Vtask_tb_a2o_loader__DOT__dma__176__n = __Vtask_tb_a2o_loader__DOT__load_reject__173__n;
    __Vtask_tb_a2o_loader__DOT__dma__176__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__176__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__176__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__176__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__176__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__176__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             76);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__176__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__176__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__176__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__176__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__176__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__176__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__176__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__176__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__176__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             80);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__176__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__176__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__177__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__177__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__177__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             102);
        __Vtask_tb_a2o_loader__DOT__settle__177__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__177__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__178__what = "reject kept previous profile valid"s;
    __Vtask_tb_a2o_loader__DOT__chk__178__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__178__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__178__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__179__what
                  ,"reject_reason=%0d exp %0d",2, '#',3,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason
                  , '#',3,(IData)(__Vtask_tb_a2o_loader__DOT__load_reject__173__reason));
    __Vtask_tb_a2o_loader__DOT__chk__179__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__load_reject__173__reason));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__179__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__179__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__load_reject__180__reason = 2U;
    __Vtask_tb_a2o_loader__DOT__load_reject__180__n = 0x0000000cU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__180__path = "verilog/tb/a2o_vec/klen0.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__181__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__180__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__181__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__181__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__181__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__181__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__181__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__181__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__181__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__181__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__182__n = __Vtask_tb_a2o_loader__DOT__load_reject__180__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         86);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__182__n;
    __Vtask_tb_a2o_loader__DOT__dma__183__n = __Vtask_tb_a2o_loader__DOT__load_reject__180__n;
    __Vtask_tb_a2o_loader__DOT__dma__183__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__183__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__183__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__183__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__183__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__183__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             76);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__183__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__183__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__183__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__183__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__183__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__183__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__183__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__183__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__183__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             80);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__183__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__183__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__184__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__184__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__184__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             102);
        __Vtask_tb_a2o_loader__DOT__settle__184__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__184__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__185__what = "reject kept previous profile valid"s;
    __Vtask_tb_a2o_loader__DOT__chk__185__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__185__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__185__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__186__what
                  ,"reject_reason=%0d exp %0d",2, '#',3,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason
                  , '#',3,(IData)(__Vtask_tb_a2o_loader__DOT__load_reject__180__reason));
    __Vtask_tb_a2o_loader__DOT__chk__186__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__load_reject__180__reason));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__186__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__186__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__load_reject__187__reason = 2U;
    __Vtask_tb_a2o_loader__DOT__load_reject__187__n = 0x0000000cU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__187__path = "verilog/tb/a2o_vec/klen9.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__188__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__187__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__188__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__188__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__188__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__188__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__188__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__188__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__188__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__188__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__189__n = __Vtask_tb_a2o_loader__DOT__load_reject__187__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         86);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__189__n;
    __Vtask_tb_a2o_loader__DOT__dma__190__n = __Vtask_tb_a2o_loader__DOT__load_reject__187__n;
    __Vtask_tb_a2o_loader__DOT__dma__190__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__190__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__190__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__190__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__190__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__190__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             76);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__190__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__190__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__190__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__190__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__190__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__190__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__190__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__190__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__190__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             80);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__190__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__190__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__191__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__191__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__191__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             102);
        __Vtask_tb_a2o_loader__DOT__settle__191__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__191__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__192__what = "reject kept previous profile valid"s;
    __Vtask_tb_a2o_loader__DOT__chk__192__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__192__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__192__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__193__what
                  ,"reject_reason=%0d exp %0d",2, '#',3,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason
                  , '#',3,(IData)(__Vtask_tb_a2o_loader__DOT__load_reject__187__reason));
    __Vtask_tb_a2o_loader__DOT__chk__193__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__load_reject__187__reason));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__193__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__193__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__load_reject__194__reason = 7U;
    __Vtask_tb_a2o_loader__DOT__load_reject__194__n = 0x0000000cU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__194__path = "verilog/tb/a2o_vec/klen2.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__195__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__194__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__195__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__195__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__195__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__195__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__195__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__195__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__195__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__195__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__196__n = __Vtask_tb_a2o_loader__DOT__load_reject__194__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         86);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__196__n;
    __Vtask_tb_a2o_loader__DOT__dma__197__n = __Vtask_tb_a2o_loader__DOT__load_reject__194__n;
    __Vtask_tb_a2o_loader__DOT__dma__197__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__197__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__197__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__197__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__197__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__197__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             76);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__197__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__197__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__197__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__197__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__197__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__197__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__197__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__197__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__197__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             80);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__197__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__197__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__198__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__198__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__198__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             102);
        __Vtask_tb_a2o_loader__DOT__settle__198__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__198__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__199__what = "reject kept previous profile valid"s;
    __Vtask_tb_a2o_loader__DOT__chk__199__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__199__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__199__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__200__what
                  ,"reject_reason=%0d exp %0d",2, '#',3,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason
                  , '#',3,(IData)(__Vtask_tb_a2o_loader__DOT__load_reject__194__reason));
    __Vtask_tb_a2o_loader__DOT__chk__200__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__load_reject__194__reason));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__200__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__200__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__load_reject__201__reason = 7U;
    __Vtask_tb_a2o_loader__DOT__load_reject__201__n = 0x0000000cU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__201__path = "verilog/tb/a2o_vec/klen8.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__202__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__201__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__202__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__202__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__202__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__202__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__202__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__202__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__202__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__202__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__203__n = __Vtask_tb_a2o_loader__DOT__load_reject__201__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         86);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__203__n;
    __Vtask_tb_a2o_loader__DOT__dma__204__n = __Vtask_tb_a2o_loader__DOT__load_reject__201__n;
    __Vtask_tb_a2o_loader__DOT__dma__204__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__204__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__204__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__204__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__204__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__204__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             76);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__204__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__204__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__204__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__204__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__204__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__204__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__204__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__204__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__204__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             80);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__204__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__204__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__205__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__205__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__205__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             102);
        __Vtask_tb_a2o_loader__DOT__settle__205__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__205__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__206__what = "reject kept previous profile valid"s;
    __Vtask_tb_a2o_loader__DOT__chk__206__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__206__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__206__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__207__what
                  ,"reject_reason=%0d exp %0d",2, '#',3,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason
                  , '#',3,(IData)(__Vtask_tb_a2o_loader__DOT__load_reject__201__reason));
    __Vtask_tb_a2o_loader__DOT__chk__207__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__load_reject__201__reason));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__207__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__207__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__load_reject__208__reason = 2U;
    __Vtask_tb_a2o_loader__DOT__load_reject__208__n = 0x0000000cU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__208__path = "verilog/tb/a2o_vec/llen0.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__209__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__208__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__209__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__209__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__209__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__209__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__209__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__209__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__209__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__209__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__210__n = __Vtask_tb_a2o_loader__DOT__load_reject__208__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         86);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__210__n;
    __Vtask_tb_a2o_loader__DOT__dma__211__n = __Vtask_tb_a2o_loader__DOT__load_reject__208__n;
    __Vtask_tb_a2o_loader__DOT__dma__211__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__211__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__211__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__211__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__211__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__211__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             76);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__211__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__211__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__211__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__211__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__211__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__211__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__211__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__211__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__211__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             80);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__211__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__211__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__212__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__212__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__212__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             102);
        __Vtask_tb_a2o_loader__DOT__settle__212__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__212__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__213__what = "reject kept previous profile valid"s;
    __Vtask_tb_a2o_loader__DOT__chk__213__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__213__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__213__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__214__what
                  ,"reject_reason=%0d exp %0d",2, '#',3,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason
                  , '#',3,(IData)(__Vtask_tb_a2o_loader__DOT__load_reject__208__reason));
    __Vtask_tb_a2o_loader__DOT__chk__214__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__load_reject__208__reason));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__214__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__214__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__load_reject__215__reason = 2U;
    __Vtask_tb_a2o_loader__DOT__load_reject__215__n = 0x0000000cU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__215__path = "verilog/tb/a2o_vec/llen17.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__216__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__215__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__216__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__216__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__216__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__216__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__216__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__216__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__216__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__216__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__217__n = __Vtask_tb_a2o_loader__DOT__load_reject__215__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         86);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__217__n;
    __Vtask_tb_a2o_loader__DOT__dma__218__n = __Vtask_tb_a2o_loader__DOT__load_reject__215__n;
    __Vtask_tb_a2o_loader__DOT__dma__218__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__218__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__218__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__218__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__218__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__218__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             76);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__218__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__218__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__218__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__218__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__218__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__218__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__218__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__218__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__218__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             80);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__218__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__218__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__219__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__219__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__219__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             102);
        __Vtask_tb_a2o_loader__DOT__settle__219__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__219__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__220__what = "reject kept previous profile valid"s;
    __Vtask_tb_a2o_loader__DOT__chk__220__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__220__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__220__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__221__what
                  ,"reject_reason=%0d exp %0d",2, '#',3,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason
                  , '#',3,(IData)(__Vtask_tb_a2o_loader__DOT__load_reject__215__reason));
    __Vtask_tb_a2o_loader__DOT__chk__221__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__load_reject__215__reason));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__221__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__221__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__load_reject__222__reason = 3U;
    __Vtask_tb_a2o_loader__DOT__load_reject__222__n = 0x0000000cU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__222__path = "verilog/tb/a2o_vec/badname.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__223__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__222__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__223__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__223__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__223__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__223__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__223__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__223__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__223__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__223__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__224__n = __Vtask_tb_a2o_loader__DOT__load_reject__222__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         86);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__224__n;
    __Vtask_tb_a2o_loader__DOT__dma__225__n = __Vtask_tb_a2o_loader__DOT__load_reject__222__n;
    __Vtask_tb_a2o_loader__DOT__dma__225__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__225__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__225__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__225__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__225__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__225__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             76);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__225__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__225__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__225__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__225__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__225__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__225__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__225__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__225__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__225__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             80);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__225__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__225__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__226__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__226__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__226__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             102);
        __Vtask_tb_a2o_loader__DOT__settle__226__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__226__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__227__what = "reject kept previous profile valid"s;
    __Vtask_tb_a2o_loader__DOT__chk__227__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__227__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__227__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__228__what
                  ,"reject_reason=%0d exp %0d",2, '#',3,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason
                  , '#',3,(IData)(__Vtask_tb_a2o_loader__DOT__load_reject__222__reason));
    __Vtask_tb_a2o_loader__DOT__chk__228__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__load_reject__222__reason));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__228__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__228__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__load_reject__229__reason = 3U;
    __Vtask_tb_a2o_loader__DOT__load_reject__229__n = 0x0000000cU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__229__path = "verilog/tb/a2o_vec/badlabel.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__230__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__229__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__230__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__230__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__230__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__230__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__230__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__230__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__230__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__230__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__231__n = __Vtask_tb_a2o_loader__DOT__load_reject__229__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         86);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__231__n;
    __Vtask_tb_a2o_loader__DOT__dma__232__n = __Vtask_tb_a2o_loader__DOT__load_reject__229__n;
    __Vtask_tb_a2o_loader__DOT__dma__232__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__232__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__232__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__232__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__232__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__232__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             76);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__232__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__232__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__232__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__232__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__232__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__232__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__232__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__232__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__232__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             80);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__232__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__232__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__233__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__233__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__233__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             102);
        __Vtask_tb_a2o_loader__DOT__settle__233__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__233__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__234__what = "reject kept previous profile valid"s;
    __Vtask_tb_a2o_loader__DOT__chk__234__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__234__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__234__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__235__what
                  ,"reject_reason=%0d exp %0d",2, '#',3,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason
                  , '#',3,(IData)(__Vtask_tb_a2o_loader__DOT__load_reject__229__reason));
    __Vtask_tb_a2o_loader__DOT__chk__235__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__load_reject__229__reason));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__235__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__235__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__load_reject__236__reason = 3U;
    __Vtask_tb_a2o_loader__DOT__load_reject__236__n = 0x0000000cU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__236__path = "verilog/tb/a2o_vec/keyhigh.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__237__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__236__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__237__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__237__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__237__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__237__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__237__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__237__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__237__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__237__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__238__n = __Vtask_tb_a2o_loader__DOT__load_reject__236__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         86);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__238__n;
    __Vtask_tb_a2o_loader__DOT__dma__239__n = __Vtask_tb_a2o_loader__DOT__load_reject__236__n;
    __Vtask_tb_a2o_loader__DOT__dma__239__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__239__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__239__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__239__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__239__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__239__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             76);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__239__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__239__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__239__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__239__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__239__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__239__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__239__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__239__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__239__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             80);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__239__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__239__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__240__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__240__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__240__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             102);
        __Vtask_tb_a2o_loader__DOT__settle__240__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__240__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__241__what = "reject kept previous profile valid"s;
    __Vtask_tb_a2o_loader__DOT__chk__241__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__241__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__241__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__242__what
                  ,"reject_reason=%0d exp %0d",2, '#',3,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason
                  , '#',3,(IData)(__Vtask_tb_a2o_loader__DOT__load_reject__236__reason));
    __Vtask_tb_a2o_loader__DOT__chk__242__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__load_reject__236__reason));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__242__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__242__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__load_reject__243__reason = 3U;
    __Vtask_tb_a2o_loader__DOT__load_reject__243__n = 0x0000000cU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__243__path = "verilog/tb/a2o_vec/keyctrl.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__244__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__243__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__244__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__244__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__244__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__244__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__244__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__244__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__244__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__244__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__245__n = __Vtask_tb_a2o_loader__DOT__load_reject__243__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         86);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__245__n;
    __Vtask_tb_a2o_loader__DOT__dma__246__n = __Vtask_tb_a2o_loader__DOT__load_reject__243__n;
    __Vtask_tb_a2o_loader__DOT__dma__246__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__246__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__246__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__246__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__246__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__246__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             76);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__246__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__246__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__246__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__246__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__246__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__246__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__246__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__246__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__246__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             80);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__246__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__246__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__247__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__247__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__247__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             102);
        __Vtask_tb_a2o_loader__DOT__settle__247__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__247__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__248__what = "reject kept previous profile valid"s;
    __Vtask_tb_a2o_loader__DOT__chk__248__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__248__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__248__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__249__what
                  ,"reject_reason=%0d exp %0d",2, '#',3,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason
                  , '#',3,(IData)(__Vtask_tb_a2o_loader__DOT__load_reject__243__reason));
    __Vtask_tb_a2o_loader__DOT__chk__249__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__load_reject__243__reason));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__249__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__249__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__load_reject__250__reason = 4U;
    __Vtask_tb_a2o_loader__DOT__load_reject__250__n = 0x0000000aU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__250__path = "verilog/tb/a2o_vec/trunc10.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__251__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__250__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__251__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__251__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__251__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__251__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__251__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__251__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__251__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__251__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__252__n = __Vtask_tb_a2o_loader__DOT__load_reject__250__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         86);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__252__n;
    __Vtask_tb_a2o_loader__DOT__dma__253__n = __Vtask_tb_a2o_loader__DOT__load_reject__250__n;
    __Vtask_tb_a2o_loader__DOT__dma__253__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__253__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__253__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__253__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__253__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__253__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             76);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__253__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__253__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__253__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__253__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__253__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__253__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__253__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__253__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__253__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             80);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__253__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__253__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__254__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__254__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__254__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             102);
        __Vtask_tb_a2o_loader__DOT__settle__254__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__254__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__255__what = "reject kept previous profile valid"s;
    __Vtask_tb_a2o_loader__DOT__chk__255__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__255__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__255__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__256__what
                  ,"reject_reason=%0d exp %0d",2, '#',3,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason
                  , '#',3,(IData)(__Vtask_tb_a2o_loader__DOT__load_reject__250__reason));
    __Vtask_tb_a2o_loader__DOT__chk__256__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__load_reject__250__reason));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__256__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__256__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__load_reject__257__reason = 4U;
    __Vtask_tb_a2o_loader__DOT__load_reject__257__n = 4U;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__257__path = "verilog/tb/a2o_vec/trunc4.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__258__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__257__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__258__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__258__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__258__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__258__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__258__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__258__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__258__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__258__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__259__n = __Vtask_tb_a2o_loader__DOT__load_reject__257__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         86);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__259__n;
    __Vtask_tb_a2o_loader__DOT__dma__260__n = __Vtask_tb_a2o_loader__DOT__load_reject__257__n;
    __Vtask_tb_a2o_loader__DOT__dma__260__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__260__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__260__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__260__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__260__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__260__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             76);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__260__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__260__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__260__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__260__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__260__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__260__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__260__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__260__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__260__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             80);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__260__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__260__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__261__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__261__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__261__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             102);
        __Vtask_tb_a2o_loader__DOT__settle__261__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__261__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__262__what = "reject kept previous profile valid"s;
    __Vtask_tb_a2o_loader__DOT__chk__262__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__262__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__262__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__263__what
                  ,"reject_reason=%0d exp %0d",2, '#',3,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason
                  , '#',3,(IData)(__Vtask_tb_a2o_loader__DOT__load_reject__257__reason));
    __Vtask_tb_a2o_loader__DOT__chk__263__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__load_reject__257__reason));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__263__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__263__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__load_reject__264__reason = 4U;
    __Vtask_tb_a2o_loader__DOT__load_reject__264__n = 0x00000028U;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__264__path = "verilog/tb/a2o_vec/truncmid.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__265__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__264__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__265__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__265__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__265__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__265__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__265__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__265__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__265__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__265__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__266__n = __Vtask_tb_a2o_loader__DOT__load_reject__264__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         86);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__266__n;
    __Vtask_tb_a2o_loader__DOT__dma__267__n = __Vtask_tb_a2o_loader__DOT__load_reject__264__n;
    __Vtask_tb_a2o_loader__DOT__dma__267__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__267__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__267__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__267__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__267__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__267__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             76);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__267__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__267__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__267__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__267__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__267__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__267__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__267__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__267__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__267__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             80);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__267__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__267__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__268__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__268__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__268__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             102);
        __Vtask_tb_a2o_loader__DOT__settle__268__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__268__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__269__what = "reject kept previous profile valid"s;
    __Vtask_tb_a2o_loader__DOT__chk__269__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__269__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__269__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__270__what
                  ,"reject_reason=%0d exp %0d",2, '#',3,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason
                  , '#',3,(IData)(__Vtask_tb_a2o_loader__DOT__load_reject__264__reason));
    __Vtask_tb_a2o_loader__DOT__chk__270__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__load_reject__264__reason));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__270__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__270__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__load_reject__271__reason = 5U;
    __Vtask_tb_a2o_loader__DOT__load_reject__271__n = 0x0000000dU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__271__path = "verilog/tb/a2o_vec/junk.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__272__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__271__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__272__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__272__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__272__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__272__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__272__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__272__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__272__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__272__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__273__n = __Vtask_tb_a2o_loader__DOT__load_reject__271__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         86);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__273__n;
    __Vtask_tb_a2o_loader__DOT__dma__274__n = __Vtask_tb_a2o_loader__DOT__load_reject__271__n;
    __Vtask_tb_a2o_loader__DOT__dma__274__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__274__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__274__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__274__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__274__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__274__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             76);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__274__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__274__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__274__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__274__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__274__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__274__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__274__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__274__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__274__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             80);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__274__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__274__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__275__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__275__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__275__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             102);
        __Vtask_tb_a2o_loader__DOT__settle__275__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__275__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__276__what = "reject kept previous profile valid"s;
    __Vtask_tb_a2o_loader__DOT__chk__276__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__276__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__276__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__277__what
                  ,"reject_reason=%0d exp %0d",2, '#',3,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason
                  , '#',3,(IData)(__Vtask_tb_a2o_loader__DOT__load_reject__271__reason));
    __Vtask_tb_a2o_loader__DOT__chk__277__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__load_reject__271__reason));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__277__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__277__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__278__path = "verilog/tb/a2o_vec/exact512.hex"s;
    __Vtask_tb_a2o_loader__DOT__load_hex__278__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__278__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__278__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__278__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__278__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__278__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__278__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__278__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__readback__279__n = 0x00000200U;
    __Vtask_tb_a2o_loader__DOT__readback__279__unnamedblk3__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__readback__279__unnamedblk3__DOT__i = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__readback__279__unnamedblk3__DOT__i, __Vtask_tb_a2o_loader__DOT__readback__279__n)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             107);
        vlSelfRef.tb_a2o_loader__DOT__byte_addr = (0x000001ffU 
                                                   & __Vtask_tb_a2o_loader__DOT__readback__279__unnamedblk3__DOT__i);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             109);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             110);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__280__what
                      ,"byte[%0d]=%02x expected %02x",3
                      , '~',32,__Vtask_tb_a2o_loader__DOT__readback__279__unnamedblk3__DOT__i
                      , '#',8,(0x000000ffU & ((0U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                               ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                                  >> 0x00000018U)
                                               : ((1U 
                                                   == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                                   ? 
                                                  (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                                   >> 0x00000010U)
                                                   : 
                                                  ((2U 
                                                    == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                                    ? 
                                                   (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                                    >> 8U)
                                                    : vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q))))
                      , '#',8,((0x0200U >= (0x000003ffU 
                                            & __Vtask_tb_a2o_loader__DOT__readback__279__unnamedblk3__DOT__i))
                                ? vlSelfRef.tb_a2o_loader__DOT__img
                               [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__279__unnamedblk3__DOT__i)]
                                : 0U));
        __Vtask_tb_a2o_loader__DOT__chk__280__cond 
            = ((0x000000ffU & ((0U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                   >> 0x00000018U) : 
                               ((1U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                 ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                    >> 0x00000010U)
                                 : ((2U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                     ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                        >> 8U) : vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q)))) 
               == ((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__279__unnamedblk3__DOT__i))
                    ? vlSelfRef.tb_a2o_loader__DOT__img
                   [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__279__unnamedblk3__DOT__i)]
                    : 0U));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__280__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__280__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__readback__279__unnamedblk3__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__readback__279__unnamedblk3__DOT__i);
    }
    VL_WRITEF_NX("TB: T7-T12 rejects done\n",0);
    __Vtask_tb_a2o_loader__DOT__load_ok__281__n = 0x00000058U;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_ok__281__path = "verilog/tb/a2o_vec/repl_a.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__282__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_ok__281__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__282__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__282__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__282__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__282__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__282__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__282__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__282__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__282__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__283__n = __Vtask_tb_a2o_loader__DOT__load_ok__281__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         86);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__283__n;
    __Vtask_tb_a2o_loader__DOT__dma__284__n = __Vtask_tb_a2o_loader__DOT__load_ok__281__n;
    __Vtask_tb_a2o_loader__DOT__dma__284__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__284__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__284__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__284__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__284__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__284__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             76);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__284__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__284__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__284__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__284__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__284__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__284__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__284__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__284__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__284__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             80);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__284__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__284__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__wait_valid__285__timeout_us = 0x000001f4U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__285__expect_v = 1U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__285__t = 0U;
    while ((((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
             != (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__285__expect_v)) 
            & VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__wait_valid__285__t, 
                         VL_MULS_III(32, (IData)(0x000003e8U), __Vtask_tb_a2o_loader__DOT__wait_valid__285__timeout_us)))) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             93);
        __Vtask_tb_a2o_loader__DOT__wait_valid__285__t 
            = ((IData)(0x00000046U) + __Vtask_tb_a2o_loader__DOT__wait_valid__285__t);
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__286__what
                  ,"profile_valid=%0b expected %0b",2
                  , '#',1,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid
                  , '#',1,(IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__285__expect_v));
    __Vtask_tb_a2o_loader__DOT__chk__286__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__285__expect_v));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__286__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__286__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__settle__287__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__287__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__287__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             102);
        __Vtask_tb_a2o_loader__DOT__settle__287__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__287__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    __Vtask_tb_a2o_loader__DOT__readback__288__n = 0x00000058U;
    __Vtask_tb_a2o_loader__DOT__readback__288__unnamedblk3__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__readback__288__unnamedblk3__DOT__i = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__readback__288__unnamedblk3__DOT__i, __Vtask_tb_a2o_loader__DOT__readback__288__n)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             107);
        vlSelfRef.tb_a2o_loader__DOT__byte_addr = (0x000001ffU 
                                                   & __Vtask_tb_a2o_loader__DOT__readback__288__unnamedblk3__DOT__i);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             109);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             110);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__289__what
                      ,"byte[%0d]=%02x expected %02x",3
                      , '~',32,__Vtask_tb_a2o_loader__DOT__readback__288__unnamedblk3__DOT__i
                      , '#',8,(0x000000ffU & ((0U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                               ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                                  >> 0x00000018U)
                                               : ((1U 
                                                   == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                                   ? 
                                                  (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                                   >> 0x00000010U)
                                                   : 
                                                  ((2U 
                                                    == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                                    ? 
                                                   (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                                    >> 8U)
                                                    : vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q))))
                      , '#',8,((0x0200U >= (0x000003ffU 
                                            & __Vtask_tb_a2o_loader__DOT__readback__288__unnamedblk3__DOT__i))
                                ? vlSelfRef.tb_a2o_loader__DOT__img
                               [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__288__unnamedblk3__DOT__i)]
                                : 0U));
        __Vtask_tb_a2o_loader__DOT__chk__289__cond 
            = ((0x000000ffU & ((0U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                   >> 0x00000018U) : 
                               ((1U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                 ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                    >> 0x00000010U)
                                 : ((2U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                     ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                        >> 8U) : vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q)))) 
               == ((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__288__unnamedblk3__DOT__i))
                    ? vlSelfRef.tb_a2o_loader__DOT__img
                   [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__288__unnamedblk3__DOT__i)]
                    : 0U));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__289__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__289__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__readback__288__unnamedblk3__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__readback__288__unnamedblk3__DOT__i);
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__290__path = "verilog/tb/a2o_vec/repl_b.hex"s;
    __Vtask_tb_a2o_loader__DOT__load_hex__290__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__290__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__290__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__290__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__290__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__290__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__290__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__290__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__291__n = 0x00000058U;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         86);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__291__n;
    __Vtask_tb_a2o_loader__DOT__dma__292__n = 0x00000058U;
    __Vtask_tb_a2o_loader__DOT__dma__292__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__292__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__292__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__292__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__292__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__292__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             76);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__292__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__292__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__292__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__292__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__292__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__292__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__292__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__292__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__292__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             80);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__292__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__292__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__293__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__293__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__293__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             102);
        __Vtask_tb_a2o_loader__DOT__settle__293__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__293__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__294__what = "same-size replacement accepted"s;
    __Vtask_tb_a2o_loader__DOT__chk__294__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
                                                  & (0U 
                                                     == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason)));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__294__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__294__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__readback__295__n = 0x00000058U;
    __Vtask_tb_a2o_loader__DOT__readback__295__unnamedblk3__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__readback__295__unnamedblk3__DOT__i = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__readback__295__unnamedblk3__DOT__i, __Vtask_tb_a2o_loader__DOT__readback__295__n)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             107);
        vlSelfRef.tb_a2o_loader__DOT__byte_addr = (0x000001ffU 
                                                   & __Vtask_tb_a2o_loader__DOT__readback__295__unnamedblk3__DOT__i);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             109);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             110);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__296__what
                      ,"byte[%0d]=%02x expected %02x",3
                      , '~',32,__Vtask_tb_a2o_loader__DOT__readback__295__unnamedblk3__DOT__i
                      , '#',8,(0x000000ffU & ((0U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                               ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                                  >> 0x00000018U)
                                               : ((1U 
                                                   == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                                   ? 
                                                  (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                                   >> 0x00000010U)
                                                   : 
                                                  ((2U 
                                                    == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                                    ? 
                                                   (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                                    >> 8U)
                                                    : vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q))))
                      , '#',8,((0x0200U >= (0x000003ffU 
                                            & __Vtask_tb_a2o_loader__DOT__readback__295__unnamedblk3__DOT__i))
                                ? vlSelfRef.tb_a2o_loader__DOT__img
                               [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__295__unnamedblk3__DOT__i)]
                                : 0U));
        __Vtask_tb_a2o_loader__DOT__chk__296__cond 
            = ((0x000000ffU & ((0U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                   >> 0x00000018U) : 
                               ((1U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                 ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                    >> 0x00000010U)
                                 : ((2U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                     ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                        >> 8U) : vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q)))) 
               == ((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__295__unnamedblk3__DOT__i))
                    ? vlSelfRef.tb_a2o_loader__DOT__img
                   [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__295__unnamedblk3__DOT__i)]
                    : 0U));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__296__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__296__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__readback__295__unnamedblk3__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__readback__295__unnamedblk3__DOT__i);
    }
    VL_WRITEF_NX("TB: T13 same-size replacement done\n",0);
    __Vtask_tb_a2o_loader__DOT__set_size__297__n = 0U;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         86);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__297__n;
    __Vtask_tb_a2o_loader__DOT__wait_valid__298__timeout_us = 0x000000c8U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__298__expect_v = 0U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__298__t = 0U;
    while ((((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
             != (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__298__expect_v)) 
            & VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__wait_valid__298__t, 
                         VL_MULS_III(32, (IData)(0x000003e8U), __Vtask_tb_a2o_loader__DOT__wait_valid__298__timeout_us)))) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             93);
        __Vtask_tb_a2o_loader__DOT__wait_valid__298__t 
            = ((IData)(0x00000046U) + __Vtask_tb_a2o_loader__DOT__wait_valid__298__t);
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__299__what
                  ,"profile_valid=%0b expected %0b",2
                  , '#',1,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid
                  , '#',1,(IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__298__expect_v));
    __Vtask_tb_a2o_loader__DOT__chk__299__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__298__expect_v));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__299__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__299__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__set_size__300__n = 0x00000058U;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         86);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__300__n;
    __Vtask_tb_a2o_loader__DOT__dma__301__n = 0x00000058U;
    __Vtask_tb_a2o_loader__DOT__dma__301__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__301__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__301__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__301__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__301__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__301__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             76);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__301__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__301__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__301__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__301__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__301__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__301__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__301__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__301__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__301__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             80);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__301__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__301__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__wait_valid__302__timeout_us = 0x000001f4U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__302__expect_v = 1U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__302__t = 0U;
    while ((((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
             != (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__302__expect_v)) 
            & VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__wait_valid__302__t, 
                         VL_MULS_III(32, (IData)(0x000003e8U), __Vtask_tb_a2o_loader__DOT__wait_valid__302__timeout_us)))) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             93);
        __Vtask_tb_a2o_loader__DOT__wait_valid__302__t 
            = ((IData)(0x00000046U) + __Vtask_tb_a2o_loader__DOT__wait_valid__302__t);
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__303__what
                  ,"profile_valid=%0b expected %0b",2
                  , '#',1,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid
                  , '#',1,(IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__302__expect_v));
    __Vtask_tb_a2o_loader__DOT__chk__303__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__302__expect_v));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__303__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__303__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__readback__304__n = 0x00000058U;
    __Vtask_tb_a2o_loader__DOT__readback__304__unnamedblk3__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__readback__304__unnamedblk3__DOT__i = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__readback__304__unnamedblk3__DOT__i, __Vtask_tb_a2o_loader__DOT__readback__304__n)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             107);
        vlSelfRef.tb_a2o_loader__DOT__byte_addr = (0x000001ffU 
                                                   & __Vtask_tb_a2o_loader__DOT__readback__304__unnamedblk3__DOT__i);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             109);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             110);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__305__what
                      ,"byte[%0d]=%02x expected %02x",3
                      , '~',32,__Vtask_tb_a2o_loader__DOT__readback__304__unnamedblk3__DOT__i
                      , '#',8,(0x000000ffU & ((0U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                               ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                                  >> 0x00000018U)
                                               : ((1U 
                                                   == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                                   ? 
                                                  (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                                   >> 0x00000010U)
                                                   : 
                                                  ((2U 
                                                    == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                                    ? 
                                                   (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                                    >> 8U)
                                                    : vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q))))
                      , '#',8,((0x0200U >= (0x000003ffU 
                                            & __Vtask_tb_a2o_loader__DOT__readback__304__unnamedblk3__DOT__i))
                                ? vlSelfRef.tb_a2o_loader__DOT__img
                               [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__304__unnamedblk3__DOT__i)]
                                : 0U));
        __Vtask_tb_a2o_loader__DOT__chk__305__cond 
            = ((0x000000ffU & ((0U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                   >> 0x00000018U) : 
                               ((1U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                 ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                    >> 0x00000010U)
                                 : ((2U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                     ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                        >> 8U) : vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q)))) 
               == ((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__304__unnamedblk3__DOT__i))
                    ? vlSelfRef.tb_a2o_loader__DOT__img
                   [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__304__unnamedblk3__DOT__i)]
                    : 0U));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__305__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__305__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__readback__304__unnamedblk3__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__readback__304__unnamedblk3__DOT__i);
    }
    VL_WRITEF_NX("TB: T14 eject/reload done\n",0);
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__306__path = "verilog/tb/a2o_vec/golden.hex"s;
    __Vtask_tb_a2o_loader__DOT__load_hex__306__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__306__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__306__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__306__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__306__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__306__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__306__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__306__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__307__n = 0x0000000cU;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         86);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__307__n;
    __Vtask_tb_a2o_loader__DOT__dma__308__n = 0x0000000cU;
    __Vtask_tb_a2o_loader__DOT__dma__308__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__308__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__308__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__308__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__308__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__308__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             76);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__308__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__308__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__308__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__308__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__308__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__308__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__308__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__308__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__308__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             80);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__308__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__308__unnamedblk2__DOT__w);
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__309__path = "verilog/tb/a2o_vec/dungeon.hex"s;
    __Vtask_tb_a2o_loader__DOT__load_hex__309__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__309__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__309__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__309__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__309__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__309__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__309__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__309__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__310__n = 0x00000058U;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         86);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__310__n;
    __Vtask_tb_a2o_loader__DOT__dma__311__n = 0x00000058U;
    __Vtask_tb_a2o_loader__DOT__dma__311__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__311__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__311__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__311__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__311__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__311__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             76);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__311__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__311__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__311__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__311__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__311__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__311__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__311__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__311__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__311__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             80);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__311__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__311__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__312__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__312__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__312__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             102);
        __Vtask_tb_a2o_loader__DOT__settle__312__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__312__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__313__what = "busy replacement valid"s;
    __Vtask_tb_a2o_loader__DOT__chk__313__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
                                                  & (1U 
                                                     == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_pages)));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__313__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__313__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__readback__314__n = 0x00000058U;
    __Vtask_tb_a2o_loader__DOT__readback__314__unnamedblk3__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__readback__314__unnamedblk3__DOT__i = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__readback__314__unnamedblk3__DOT__i, __Vtask_tb_a2o_loader__DOT__readback__314__n)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             107);
        vlSelfRef.tb_a2o_loader__DOT__byte_addr = (0x000001ffU 
                                                   & __Vtask_tb_a2o_loader__DOT__readback__314__unnamedblk3__DOT__i);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             109);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             110);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__315__what
                      ,"byte[%0d]=%02x expected %02x",3
                      , '~',32,__Vtask_tb_a2o_loader__DOT__readback__314__unnamedblk3__DOT__i
                      , '#',8,(0x000000ffU & ((0U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                               ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                                  >> 0x00000018U)
                                               : ((1U 
                                                   == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                                   ? 
                                                  (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                                   >> 0x00000010U)
                                                   : 
                                                  ((2U 
                                                    == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                                    ? 
                                                   (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                                    >> 8U)
                                                    : vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q))))
                      , '#',8,((0x0200U >= (0x000003ffU 
                                            & __Vtask_tb_a2o_loader__DOT__readback__314__unnamedblk3__DOT__i))
                                ? vlSelfRef.tb_a2o_loader__DOT__img
                               [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__314__unnamedblk3__DOT__i)]
                                : 0U));
        __Vtask_tb_a2o_loader__DOT__chk__315__cond 
            = ((0x000000ffU & ((0U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                   >> 0x00000018U) : 
                               ((1U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                 ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                    >> 0x00000010U)
                                 : ((2U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                     ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                        >> 8U) : vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q)))) 
               == ((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__314__unnamedblk3__DOT__i))
                    ? vlSelfRef.tb_a2o_loader__DOT__img
                   [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__314__unnamedblk3__DOT__i)]
                    : 0U));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__315__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__315__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__readback__314__unnamedblk3__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__readback__314__unnamedblk3__DOT__i);
    }
    __Vtask_tb_a2o_loader__DOT__check_desc__316__el 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__DUNGEON_LEN);
    __Vtask_tb_a2o_loader__DOT__check_desc__316__eo 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__DUNGEON_OFF);
    __Vtask_tb_a2o_loader__DOT__check_desc__316__ek 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__DUNGEON_KEY);
    __Vtask_tb_a2o_loader__DOT__check_desc__316__egc 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__DUNGEON_PGC);
    __Vtask_tb_a2o_loader__DOT__check_desc__316__egl 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__DUNGEON_PGL);
    __Vtask_tb_a2o_loader__DOT__check_desc__316__egs 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__DUNGEON_PGS);
    __Vtask_tb_a2o_loader__DOT__check_desc__316__nc = 6U;
    __Vtask_tb_a2o_loader__DOT__check_desc__316__np = 1U;
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__317__what
                  ,"page_count=%0d exp %0d",2, '#',4,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_pages
                  , '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__316__np);
    __Vtask_tb_a2o_loader__DOT__chk__317__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_pages) 
                                                  == 
                                                  (0x0000000fU 
                                                   & __Vtask_tb_a2o_loader__DOT__check_desc__316__np));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__317__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__317__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__check_desc__316__unnamedblk4__DOT__p = 0U;
    __Vtask_tb_a2o_loader__DOT__check_desc__316__unnamedblk4__DOT__p = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__check_desc__316__unnamedblk4__DOT__p, __Vtask_tb_a2o_loader__DOT__check_desc__316__np)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             126);
        vlSelfRef.tb_a2o_loader__DOT__pg_idx = (7U 
                                                & __Vtask_tb_a2o_loader__DOT__check_desc__316__unnamedblk4__DOT__p);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             127);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             127);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__318__what
                      ,"pg%0d start=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__316__unnamedblk4__DOT__p
                      , '#',10,(IData)(vlSelfRef.tb_a2o_loader__DOT__pg_start)
                      , '#',10,__Vtask_tb_a2o_loader__DOT__check_desc__316__egs.at(__Vtask_tb_a2o_loader__DOT__check_desc__316__unnamedblk4__DOT__p));
        __Vtask_tb_a2o_loader__DOT__chk__318__cond 
            = ((IData)(vlSelfRef.tb_a2o_loader__DOT__pg_start) 
               == __Vtask_tb_a2o_loader__DOT__check_desc__316__egs.at(__Vtask_tb_a2o_loader__DOT__check_desc__316__unnamedblk4__DOT__p));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__318__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__318__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__319__what
                      ,"pg%0d len=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__316__unnamedblk4__DOT__p
                      , '#',10,(IData)(vlSelfRef.tb_a2o_loader__DOT__pg_len)
                      , '#',10,__Vtask_tb_a2o_loader__DOT__check_desc__316__egl.at(__Vtask_tb_a2o_loader__DOT__check_desc__316__unnamedblk4__DOT__p));
        __Vtask_tb_a2o_loader__DOT__chk__319__cond 
            = ((IData)(vlSelfRef.tb_a2o_loader__DOT__pg_len) 
               == __Vtask_tb_a2o_loader__DOT__check_desc__316__egl.at(__Vtask_tb_a2o_loader__DOT__check_desc__316__unnamedblk4__DOT__p));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__319__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__319__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__320__what
                      ,"pg%0d count=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__316__unnamedblk4__DOT__p
                      , '#',4,(IData)(vlSelfRef.tb_a2o_loader__DOT__pg_count)
                      , '#',4,__Vtask_tb_a2o_loader__DOT__check_desc__316__egc.at(__Vtask_tb_a2o_loader__DOT__check_desc__316__unnamedblk4__DOT__p));
        __Vtask_tb_a2o_loader__DOT__chk__320__cond 
            = ((IData)(vlSelfRef.tb_a2o_loader__DOT__pg_count) 
               == __Vtask_tb_a2o_loader__DOT__check_desc__316__egc.at(__Vtask_tb_a2o_loader__DOT__check_desc__316__unnamedblk4__DOT__p));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__320__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__320__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__check_desc__316__unnamedblk4__DOT__p 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__check_desc__316__unnamedblk4__DOT__p);
    }
    __Vtask_tb_a2o_loader__DOT__check_desc__316__unnamedblk5__DOT__c = 0U;
    __Vtask_tb_a2o_loader__DOT__check_desc__316__unnamedblk5__DOT__c = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__check_desc__316__unnamedblk5__DOT__c, __Vtask_tb_a2o_loader__DOT__check_desc__316__nc)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             133);
        vlSelfRef.tb_a2o_loader__DOT__cmd_idx = (0x0000007fU 
                                                 & __Vtask_tb_a2o_loader__DOT__check_desc__316__unnamedblk5__DOT__c);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             134);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             134);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__321__what
                      ,"cmd%0d key=%02x exp %02x",3
                      , '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__316__unnamedblk5__DOT__c
                      , '#',7,(IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_key)
                      , '#',7,__Vtask_tb_a2o_loader__DOT__check_desc__316__ek.at(__Vtask_tb_a2o_loader__DOT__check_desc__316__unnamedblk5__DOT__c));
        __Vtask_tb_a2o_loader__DOT__chk__321__cond 
            = ((IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_key) 
               == __Vtask_tb_a2o_loader__DOT__check_desc__316__ek.at(__Vtask_tb_a2o_loader__DOT__check_desc__316__unnamedblk5__DOT__c));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__321__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__321__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__322__what
                      ,"cmd%0d off=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__316__unnamedblk5__DOT__c
                      , '#',10,(IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_off)
                      , '#',10,__Vtask_tb_a2o_loader__DOT__check_desc__316__eo.at(__Vtask_tb_a2o_loader__DOT__check_desc__316__unnamedblk5__DOT__c));
        __Vtask_tb_a2o_loader__DOT__chk__322__cond 
            = ((IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_off) 
               == __Vtask_tb_a2o_loader__DOT__check_desc__316__eo.at(__Vtask_tb_a2o_loader__DOT__check_desc__316__unnamedblk5__DOT__c));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__322__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__322__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__323__what
                      ,"cmd%0d len=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__316__unnamedblk5__DOT__c
                      , '#',5,(IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_len)
                      , '#',5,__Vtask_tb_a2o_loader__DOT__check_desc__316__el.at(__Vtask_tb_a2o_loader__DOT__check_desc__316__unnamedblk5__DOT__c));
        __Vtask_tb_a2o_loader__DOT__chk__323__cond 
            = ((IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_len) 
               == __Vtask_tb_a2o_loader__DOT__check_desc__316__el.at(__Vtask_tb_a2o_loader__DOT__check_desc__316__unnamedblk5__DOT__c));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__323__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__323__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__check_desc__316__unnamedblk5__DOT__c 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__check_desc__316__unnamedblk5__DOT__c);
    }
    VL_WRITEF_NX("TB: T15 busy replacement done\n",0);
    vlSelfRef.tb_a2o_loader__DOT__reset_m = 1U;
    tb_a2o_loader__DOT__unnamedblk1_4__DOT____Vrepeat3 = 0x00000014U;
    while (VL_LTS_III(32, 0U, tb_a2o_loader__DOT__unnamedblk1_4__DOT____Vrepeat3)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             301);
        tb_a2o_loader__DOT__unnamedblk1_4__DOT____Vrepeat3 
            = (tb_a2o_loader__DOT__unnamedblk1_4__DOT____Vrepeat3 
               - (IData)(1U));
    }
    vlSelfRef.tb_a2o_loader__DOT__reset_m = 0U;
    tb_a2o_loader__DOT__unnamedblk1_5__DOT____Vrepeat4 = 0x00000014U;
    while (VL_LTS_III(32, 0U, tb_a2o_loader__DOT__unnamedblk1_5__DOT____Vrepeat4)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             303);
        tb_a2o_loader__DOT__unnamedblk1_5__DOT____Vrepeat4 
            = (tb_a2o_loader__DOT__unnamedblk1_5__DOT____Vrepeat4 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__324__what = "profile survives guest reset"s;
    __Vtask_tb_a2o_loader__DOT__chk__324__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__324__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__324__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__readback__325__n = 0x00000058U;
    __Vtask_tb_a2o_loader__DOT__readback__325__unnamedblk3__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__readback__325__unnamedblk3__DOT__i = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__readback__325__unnamedblk3__DOT__i, __Vtask_tb_a2o_loader__DOT__readback__325__n)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             107);
        vlSelfRef.tb_a2o_loader__DOT__byte_addr = (0x000001ffU 
                                                   & __Vtask_tb_a2o_loader__DOT__readback__325__unnamedblk3__DOT__i);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             109);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             110);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__326__what
                      ,"byte[%0d]=%02x expected %02x",3
                      , '~',32,__Vtask_tb_a2o_loader__DOT__readback__325__unnamedblk3__DOT__i
                      , '#',8,(0x000000ffU & ((0U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                               ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                                  >> 0x00000018U)
                                               : ((1U 
                                                   == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                                   ? 
                                                  (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                                   >> 0x00000010U)
                                                   : 
                                                  ((2U 
                                                    == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                                    ? 
                                                   (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                                    >> 8U)
                                                    : vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q))))
                      , '#',8,((0x0200U >= (0x000003ffU 
                                            & __Vtask_tb_a2o_loader__DOT__readback__325__unnamedblk3__DOT__i))
                                ? vlSelfRef.tb_a2o_loader__DOT__img
                               [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__325__unnamedblk3__DOT__i)]
                                : 0U));
        __Vtask_tb_a2o_loader__DOT__chk__326__cond 
            = ((0x000000ffU & ((0U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                   >> 0x00000018U) : 
                               ((1U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                 ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                    >> 0x00000010U)
                                 : ((2U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                     ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                        >> 8U) : vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q)))) 
               == ((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__325__unnamedblk3__DOT__i))
                    ? vlSelfRef.tb_a2o_loader__DOT__img
                   [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__325__unnamedblk3__DOT__i)]
                    : 0U));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__326__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__326__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__readback__325__unnamedblk3__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__readback__325__unnamedblk3__DOT__i);
    }
    VL_WRITEF_NX("TB: T16 reset survival done\n",0);
    __Vtask_tb_a2o_loader__DOT__set_size__327__n = 0U;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         86);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__327__n;
    __Vtask_tb_a2o_loader__DOT__wait_valid__328__timeout_us = 0x000000c8U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__328__expect_v = 0U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__328__t = 0U;
    while ((((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
             != (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__328__expect_v)) 
            & VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__wait_valid__328__t, 
                         VL_MULS_III(32, (IData)(0x000003e8U), __Vtask_tb_a2o_loader__DOT__wait_valid__328__timeout_us)))) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             93);
        __Vtask_tb_a2o_loader__DOT__wait_valid__328__t 
            = ((IData)(0x00000046U) + __Vtask_tb_a2o_loader__DOT__wait_valid__328__t);
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__329__what
                  ,"profile_valid=%0b expected %0b",2
                  , '#',1,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid
                  , '#',1,(IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__328__expect_v));
    __Vtask_tb_a2o_loader__DOT__chk__329__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__328__expect_v));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__329__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__329__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.tb_a2o_loader__DOT__reset_m = 1U;
    tb_a2o_loader__DOT__unnamedblk1_6__DOT____Vrepeat5 = 0x0000000aU;
    while (VL_LTS_III(32, 0U, tb_a2o_loader__DOT__unnamedblk1_6__DOT____Vrepeat5)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             312);
        tb_a2o_loader__DOT__unnamedblk1_6__DOT____Vrepeat5 
            = (tb_a2o_loader__DOT__unnamedblk1_6__DOT____Vrepeat5 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__330__path = "verilog/tb/a2o_vec/golden.hex"s;
    __Vtask_tb_a2o_loader__DOT__load_hex__330__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__330__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__330__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__330__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__330__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__330__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__330__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__330__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__331__n = 0x0000000cU;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         86);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__331__n;
    __Vtask_tb_a2o_loader__DOT__dma__332__n = 0x0000000cU;
    __Vtask_tb_a2o_loader__DOT__dma__332__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__332__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__332__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__332__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__332__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__332__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             76);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__332__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__332__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__332__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__332__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__332__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__332__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__332__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__332__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__332__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             80);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__332__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__332__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__333__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__333__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__333__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             102);
        __Vtask_tb_a2o_loader__DOT__settle__333__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__333__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.tb_a2o_loader__DOT__reset_m = 0U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__334__timeout_us = 0x000001f4U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__334__expect_v = 1U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__334__t = 0U;
    while ((((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
             != (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__334__expect_v)) 
            & VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__wait_valid__334__t, 
                         VL_MULS_III(32, (IData)(0x000003e8U), __Vtask_tb_a2o_loader__DOT__wait_valid__334__timeout_us)))) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             93);
        __Vtask_tb_a2o_loader__DOT__wait_valid__334__t 
            = ((IData)(0x00000046U) + __Vtask_tb_a2o_loader__DOT__wait_valid__334__t);
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__335__what
                  ,"profile_valid=%0b expected %0b",2
                  , '#',1,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid
                  , '#',1,(IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__334__expect_v));
    __Vtask_tb_a2o_loader__DOT__chk__335__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__334__expect_v));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__335__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__335__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__readback__336__n = 0x0000000cU;
    __Vtask_tb_a2o_loader__DOT__readback__336__unnamedblk3__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__readback__336__unnamedblk3__DOT__i = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__readback__336__unnamedblk3__DOT__i, __Vtask_tb_a2o_loader__DOT__readback__336__n)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             107);
        vlSelfRef.tb_a2o_loader__DOT__byte_addr = (0x000001ffU 
                                                   & __Vtask_tb_a2o_loader__DOT__readback__336__unnamedblk3__DOT__i);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             109);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             110);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__337__what
                      ,"byte[%0d]=%02x expected %02x",3
                      , '~',32,__Vtask_tb_a2o_loader__DOT__readback__336__unnamedblk3__DOT__i
                      , '#',8,(0x000000ffU & ((0U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                               ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                                  >> 0x00000018U)
                                               : ((1U 
                                                   == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                                   ? 
                                                  (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                                   >> 0x00000010U)
                                                   : 
                                                  ((2U 
                                                    == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                                    ? 
                                                   (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                                    >> 8U)
                                                    : vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q))))
                      , '#',8,((0x0200U >= (0x000003ffU 
                                            & __Vtask_tb_a2o_loader__DOT__readback__336__unnamedblk3__DOT__i))
                                ? vlSelfRef.tb_a2o_loader__DOT__img
                               [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__336__unnamedblk3__DOT__i)]
                                : 0U));
        __Vtask_tb_a2o_loader__DOT__chk__337__cond 
            = ((0x000000ffU & ((0U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                   >> 0x00000018U) : 
                               ((1U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                 ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                    >> 0x00000010U)
                                 : ((2U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                     ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                        >> 8U) : vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q)))) 
               == ((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__336__unnamedblk3__DOT__i))
                    ? vlSelfRef.tb_a2o_loader__DOT__img
                   [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__336__unnamedblk3__DOT__i)]
                    : 0U));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__337__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__337__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__readback__336__unnamedblk3__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__readback__336__unnamedblk3__DOT__i);
    }
    VL_WRITEF_NX("TB: T17 reset-window request done\nTB: A2O-LOADER %s (nfail=%0d checks=%0d)\n",3
                 , '#',32,((0U == vlSelfRef.tb_a2o_loader__DOT__nfail)
                            ? 0x50415353U : 0x4641494cU)
                 , '~',32,vlSelfRef.tb_a2o_loader__DOT__nfail
                 , '~',32,vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((0U == vlSelfRef.tb_a2o_loader__DOT__nfail)))) {
        VL_WRITEF_NX("TB: A2O-LOADER PASS\n",0);
    }
    VL_FINISH_MT("verilog/tb\\tb_a2o_loader.sv", 325, "");
    co_return;
}
