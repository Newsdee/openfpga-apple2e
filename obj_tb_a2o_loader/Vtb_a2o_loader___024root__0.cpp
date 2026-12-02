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
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__9__cond;
    __Vtask_tb_a2o_loader__DOT__chk__9__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__10__n;
    __Vtask_tb_a2o_loader__DOT__readback__10__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__10__unnamedblk3__DOT__i;
    __Vtask_tb_a2o_loader__DOT__readback__10__unnamedblk3__DOT__i = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__11__cond;
    __Vtask_tb_a2o_loader__DOT__chk__11__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_ok__12__n;
    __Vtask_tb_a2o_loader__DOT__load_ok__12__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__13__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__13__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__14__n;
    __Vtask_tb_a2o_loader__DOT__set_size__14__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__15__n;
    __Vtask_tb_a2o_loader__DOT__dma__15__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__15__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__15__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__15__nw;
    __Vtask_tb_a2o_loader__DOT__dma__15__nw = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__16__expect_v;
    __Vtask_tb_a2o_loader__DOT__wait_valid__16__expect_v = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__16__timeout_us;
    __Vtask_tb_a2o_loader__DOT__wait_valid__16__timeout_us = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__16__t;
    __Vtask_tb_a2o_loader__DOT__wait_valid__16__t = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__17__cond;
    __Vtask_tb_a2o_loader__DOT__chk__17__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__18__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__18__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__19__np;
    __Vtask_tb_a2o_loader__DOT__check_desc__19__np = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__19__nc;
    __Vtask_tb_a2o_loader__DOT__check_desc__19__nc = 0;
    VlQueue<SData/*9:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__19__egs;
    __Vtask_tb_a2o_loader__DOT__check_desc__19__egs.atDefault() = 0;
    VlQueue<SData/*9:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__19__egl;
    __Vtask_tb_a2o_loader__DOT__check_desc__19__egl.atDefault() = 0;
    VlQueue<CData/*3:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__19__egc;
    __Vtask_tb_a2o_loader__DOT__check_desc__19__egc.atDefault() = 0;
    VlQueue<CData/*6:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__19__ek;
    __Vtask_tb_a2o_loader__DOT__check_desc__19__ek.atDefault() = 0;
    VlQueue<SData/*9:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__19__eo;
    __Vtask_tb_a2o_loader__DOT__check_desc__19__eo.atDefault() = 0;
    VlQueue<CData/*4:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__19__el;
    __Vtask_tb_a2o_loader__DOT__check_desc__19__el.atDefault() = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__19__unnamedblk4__DOT__p;
    __Vtask_tb_a2o_loader__DOT__check_desc__19__unnamedblk4__DOT__p = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__19__unnamedblk5__DOT__c;
    __Vtask_tb_a2o_loader__DOT__check_desc__19__unnamedblk5__DOT__c = 0;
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
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__26__cond;
    __Vtask_tb_a2o_loader__DOT__chk__26__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__27__n;
    __Vtask_tb_a2o_loader__DOT__readback__27__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__27__unnamedblk3__DOT__i;
    __Vtask_tb_a2o_loader__DOT__readback__27__unnamedblk3__DOT__i = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__28__cond;
    __Vtask_tb_a2o_loader__DOT__chk__28__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_ok__29__n;
    __Vtask_tb_a2o_loader__DOT__load_ok__29__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__30__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__30__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__31__n;
    __Vtask_tb_a2o_loader__DOT__set_size__31__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__32__n;
    __Vtask_tb_a2o_loader__DOT__dma__32__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__32__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__32__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__32__nw;
    __Vtask_tb_a2o_loader__DOT__dma__32__nw = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__33__expect_v;
    __Vtask_tb_a2o_loader__DOT__wait_valid__33__expect_v = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__33__timeout_us;
    __Vtask_tb_a2o_loader__DOT__wait_valid__33__timeout_us = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__33__t;
    __Vtask_tb_a2o_loader__DOT__wait_valid__33__t = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__34__cond;
    __Vtask_tb_a2o_loader__DOT__chk__34__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__35__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__35__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__36__np;
    __Vtask_tb_a2o_loader__DOT__check_desc__36__np = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__36__nc;
    __Vtask_tb_a2o_loader__DOT__check_desc__36__nc = 0;
    VlQueue<SData/*9:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__36__egs;
    __Vtask_tb_a2o_loader__DOT__check_desc__36__egs.atDefault() = 0;
    VlQueue<SData/*9:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__36__egl;
    __Vtask_tb_a2o_loader__DOT__check_desc__36__egl.atDefault() = 0;
    VlQueue<CData/*3:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__36__egc;
    __Vtask_tb_a2o_loader__DOT__check_desc__36__egc.atDefault() = 0;
    VlQueue<CData/*6:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__36__ek;
    __Vtask_tb_a2o_loader__DOT__check_desc__36__ek.atDefault() = 0;
    VlQueue<SData/*9:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__36__eo;
    __Vtask_tb_a2o_loader__DOT__check_desc__36__eo.atDefault() = 0;
    VlQueue<CData/*4:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__36__el;
    __Vtask_tb_a2o_loader__DOT__check_desc__36__el.atDefault() = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__36__unnamedblk4__DOT__p;
    __Vtask_tb_a2o_loader__DOT__check_desc__36__unnamedblk4__DOT__p = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__36__unnamedblk5__DOT__c;
    __Vtask_tb_a2o_loader__DOT__check_desc__36__unnamedblk5__DOT__c = 0;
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
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__43__cond;
    __Vtask_tb_a2o_loader__DOT__chk__43__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__44__n;
    __Vtask_tb_a2o_loader__DOT__readback__44__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__44__unnamedblk3__DOT__i;
    __Vtask_tb_a2o_loader__DOT__readback__44__unnamedblk3__DOT__i = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__45__cond;
    __Vtask_tb_a2o_loader__DOT__chk__45__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_ok__46__n;
    __Vtask_tb_a2o_loader__DOT__load_ok__46__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__47__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__47__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__48__n;
    __Vtask_tb_a2o_loader__DOT__set_size__48__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__49__n;
    __Vtask_tb_a2o_loader__DOT__dma__49__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__49__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__49__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__49__nw;
    __Vtask_tb_a2o_loader__DOT__dma__49__nw = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__50__expect_v;
    __Vtask_tb_a2o_loader__DOT__wait_valid__50__expect_v = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__50__timeout_us;
    __Vtask_tb_a2o_loader__DOT__wait_valid__50__timeout_us = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__50__t;
    __Vtask_tb_a2o_loader__DOT__wait_valid__50__t = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__51__cond;
    __Vtask_tb_a2o_loader__DOT__chk__51__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__52__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__52__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__53__np;
    __Vtask_tb_a2o_loader__DOT__check_desc__53__np = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__53__nc;
    __Vtask_tb_a2o_loader__DOT__check_desc__53__nc = 0;
    VlQueue<SData/*9:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__53__egs;
    __Vtask_tb_a2o_loader__DOT__check_desc__53__egs.atDefault() = 0;
    VlQueue<SData/*9:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__53__egl;
    __Vtask_tb_a2o_loader__DOT__check_desc__53__egl.atDefault() = 0;
    VlQueue<CData/*3:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__53__egc;
    __Vtask_tb_a2o_loader__DOT__check_desc__53__egc.atDefault() = 0;
    VlQueue<CData/*6:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__53__ek;
    __Vtask_tb_a2o_loader__DOT__check_desc__53__ek.atDefault() = 0;
    VlQueue<SData/*9:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__53__eo;
    __Vtask_tb_a2o_loader__DOT__check_desc__53__eo.atDefault() = 0;
    VlQueue<CData/*4:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__53__el;
    __Vtask_tb_a2o_loader__DOT__check_desc__53__el.atDefault() = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__53__unnamedblk4__DOT__p;
    __Vtask_tb_a2o_loader__DOT__check_desc__53__unnamedblk4__DOT__p = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__53__unnamedblk5__DOT__c;
    __Vtask_tb_a2o_loader__DOT__check_desc__53__unnamedblk5__DOT__c = 0;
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
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__60__cond;
    __Vtask_tb_a2o_loader__DOT__chk__60__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__61__n;
    __Vtask_tb_a2o_loader__DOT__readback__61__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__61__unnamedblk3__DOT__i;
    __Vtask_tb_a2o_loader__DOT__readback__61__unnamedblk3__DOT__i = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__62__cond;
    __Vtask_tb_a2o_loader__DOT__chk__62__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_ok__63__n;
    __Vtask_tb_a2o_loader__DOT__load_ok__63__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__64__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__64__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__65__n;
    __Vtask_tb_a2o_loader__DOT__set_size__65__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__66__n;
    __Vtask_tb_a2o_loader__DOT__dma__66__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__66__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__66__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__66__nw;
    __Vtask_tb_a2o_loader__DOT__dma__66__nw = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__67__expect_v;
    __Vtask_tb_a2o_loader__DOT__wait_valid__67__expect_v = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__67__timeout_us;
    __Vtask_tb_a2o_loader__DOT__wait_valid__67__timeout_us = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__67__t;
    __Vtask_tb_a2o_loader__DOT__wait_valid__67__t = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__68__cond;
    __Vtask_tb_a2o_loader__DOT__chk__68__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__69__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__69__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__70__np;
    __Vtask_tb_a2o_loader__DOT__check_desc__70__np = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__70__nc;
    __Vtask_tb_a2o_loader__DOT__check_desc__70__nc = 0;
    VlQueue<SData/*9:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__70__egs;
    __Vtask_tb_a2o_loader__DOT__check_desc__70__egs.atDefault() = 0;
    VlQueue<SData/*9:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__70__egl;
    __Vtask_tb_a2o_loader__DOT__check_desc__70__egl.atDefault() = 0;
    VlQueue<CData/*3:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__70__egc;
    __Vtask_tb_a2o_loader__DOT__check_desc__70__egc.atDefault() = 0;
    VlQueue<CData/*6:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__70__ek;
    __Vtask_tb_a2o_loader__DOT__check_desc__70__ek.atDefault() = 0;
    VlQueue<SData/*9:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__70__eo;
    __Vtask_tb_a2o_loader__DOT__check_desc__70__eo.atDefault() = 0;
    VlQueue<CData/*4:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__70__el;
    __Vtask_tb_a2o_loader__DOT__check_desc__70__el.atDefault() = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__70__unnamedblk4__DOT__p;
    __Vtask_tb_a2o_loader__DOT__check_desc__70__unnamedblk4__DOT__p = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__70__unnamedblk5__DOT__c;
    __Vtask_tb_a2o_loader__DOT__check_desc__70__unnamedblk5__DOT__c = 0;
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
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__77__cond;
    __Vtask_tb_a2o_loader__DOT__chk__77__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__78__n;
    __Vtask_tb_a2o_loader__DOT__readback__78__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__78__unnamedblk3__DOT__i;
    __Vtask_tb_a2o_loader__DOT__readback__78__unnamedblk3__DOT__i = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__79__cond;
    __Vtask_tb_a2o_loader__DOT__chk__79__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_ok__80__n;
    __Vtask_tb_a2o_loader__DOT__load_ok__80__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__81__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__81__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__82__n;
    __Vtask_tb_a2o_loader__DOT__set_size__82__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__83__n;
    __Vtask_tb_a2o_loader__DOT__dma__83__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__83__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__83__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__83__nw;
    __Vtask_tb_a2o_loader__DOT__dma__83__nw = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__84__expect_v;
    __Vtask_tb_a2o_loader__DOT__wait_valid__84__expect_v = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__84__timeout_us;
    __Vtask_tb_a2o_loader__DOT__wait_valid__84__timeout_us = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__84__t;
    __Vtask_tb_a2o_loader__DOT__wait_valid__84__t = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__85__cond;
    __Vtask_tb_a2o_loader__DOT__chk__85__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__86__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__86__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__87__np;
    __Vtask_tb_a2o_loader__DOT__check_desc__87__np = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__87__nc;
    __Vtask_tb_a2o_loader__DOT__check_desc__87__nc = 0;
    VlQueue<SData/*9:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__87__egs;
    __Vtask_tb_a2o_loader__DOT__check_desc__87__egs.atDefault() = 0;
    VlQueue<SData/*9:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__87__egl;
    __Vtask_tb_a2o_loader__DOT__check_desc__87__egl.atDefault() = 0;
    VlQueue<CData/*3:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__87__egc;
    __Vtask_tb_a2o_loader__DOT__check_desc__87__egc.atDefault() = 0;
    VlQueue<CData/*6:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__87__ek;
    __Vtask_tb_a2o_loader__DOT__check_desc__87__ek.atDefault() = 0;
    VlQueue<SData/*9:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__87__eo;
    __Vtask_tb_a2o_loader__DOT__check_desc__87__eo.atDefault() = 0;
    VlQueue<CData/*4:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__87__el;
    __Vtask_tb_a2o_loader__DOT__check_desc__87__el.atDefault() = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__87__unnamedblk4__DOT__p;
    __Vtask_tb_a2o_loader__DOT__check_desc__87__unnamedblk4__DOT__p = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__87__unnamedblk5__DOT__c;
    __Vtask_tb_a2o_loader__DOT__check_desc__87__unnamedblk5__DOT__c = 0;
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
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__94__cond;
    __Vtask_tb_a2o_loader__DOT__chk__94__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__95__n;
    __Vtask_tb_a2o_loader__DOT__readback__95__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__95__unnamedblk3__DOT__i;
    __Vtask_tb_a2o_loader__DOT__readback__95__unnamedblk3__DOT__i = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__96__cond;
    __Vtask_tb_a2o_loader__DOT__chk__96__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_ok__97__n;
    __Vtask_tb_a2o_loader__DOT__load_ok__97__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__98__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__98__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__99__n;
    __Vtask_tb_a2o_loader__DOT__set_size__99__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__100__n;
    __Vtask_tb_a2o_loader__DOT__dma__100__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__100__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__100__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__100__nw;
    __Vtask_tb_a2o_loader__DOT__dma__100__nw = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__101__expect_v;
    __Vtask_tb_a2o_loader__DOT__wait_valid__101__expect_v = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__101__timeout_us;
    __Vtask_tb_a2o_loader__DOT__wait_valid__101__timeout_us = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__101__t;
    __Vtask_tb_a2o_loader__DOT__wait_valid__101__t = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__102__cond;
    __Vtask_tb_a2o_loader__DOT__chk__102__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__103__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__103__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__104__np;
    __Vtask_tb_a2o_loader__DOT__check_desc__104__np = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__104__nc;
    __Vtask_tb_a2o_loader__DOT__check_desc__104__nc = 0;
    VlQueue<SData/*9:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__104__egs;
    __Vtask_tb_a2o_loader__DOT__check_desc__104__egs.atDefault() = 0;
    VlQueue<SData/*9:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__104__egl;
    __Vtask_tb_a2o_loader__DOT__check_desc__104__egl.atDefault() = 0;
    VlQueue<CData/*3:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__104__egc;
    __Vtask_tb_a2o_loader__DOT__check_desc__104__egc.atDefault() = 0;
    VlQueue<CData/*6:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__104__ek;
    __Vtask_tb_a2o_loader__DOT__check_desc__104__ek.atDefault() = 0;
    VlQueue<SData/*9:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__104__eo;
    __Vtask_tb_a2o_loader__DOT__check_desc__104__eo.atDefault() = 0;
    VlQueue<CData/*4:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__104__el;
    __Vtask_tb_a2o_loader__DOT__check_desc__104__el.atDefault() = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__104__unnamedblk4__DOT__p;
    __Vtask_tb_a2o_loader__DOT__check_desc__104__unnamedblk4__DOT__p = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__104__unnamedblk5__DOT__c;
    __Vtask_tb_a2o_loader__DOT__check_desc__104__unnamedblk5__DOT__c = 0;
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
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__111__cond;
    __Vtask_tb_a2o_loader__DOT__chk__111__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__112__n;
    __Vtask_tb_a2o_loader__DOT__readback__112__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__112__unnamedblk3__DOT__i;
    __Vtask_tb_a2o_loader__DOT__readback__112__unnamedblk3__DOT__i = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__113__cond;
    __Vtask_tb_a2o_loader__DOT__chk__113__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__114__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__114__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__115__n;
    __Vtask_tb_a2o_loader__DOT__set_size__115__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__116__n;
    __Vtask_tb_a2o_loader__DOT__dma__116__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__116__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__116__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__116__nw;
    __Vtask_tb_a2o_loader__DOT__dma__116__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__117__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__117__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__118__cond;
    __Vtask_tb_a2o_loader__DOT__chk__118__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__119__cond;
    __Vtask_tb_a2o_loader__DOT__chk__119__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__120__n;
    __Vtask_tb_a2o_loader__DOT__set_size__120__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__121__n;
    __Vtask_tb_a2o_loader__DOT__dma__121__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__121__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__121__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__121__nw;
    __Vtask_tb_a2o_loader__DOT__dma__121__nw = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__122__expect_v;
    __Vtask_tb_a2o_loader__DOT__wait_valid__122__expect_v = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__122__timeout_us;
    __Vtask_tb_a2o_loader__DOT__wait_valid__122__timeout_us = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__122__t;
    __Vtask_tb_a2o_loader__DOT__wait_valid__122__t = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__123__cond;
    __Vtask_tb_a2o_loader__DOT__chk__123__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__124__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__124__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__125__n;
    __Vtask_tb_a2o_loader__DOT__load_reject__125__n = 0;
    CData/*2:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__125__reason;
    __Vtask_tb_a2o_loader__DOT__load_reject__125__reason = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__126__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__126__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__127__n;
    __Vtask_tb_a2o_loader__DOT__set_size__127__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__128__n;
    __Vtask_tb_a2o_loader__DOT__dma__128__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__128__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__128__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__128__nw;
    __Vtask_tb_a2o_loader__DOT__dma__128__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__129__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__129__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__130__cond;
    __Vtask_tb_a2o_loader__DOT__chk__130__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__131__cond;
    __Vtask_tb_a2o_loader__DOT__chk__131__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__132__n;
    __Vtask_tb_a2o_loader__DOT__load_reject__132__n = 0;
    CData/*2:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__132__reason;
    __Vtask_tb_a2o_loader__DOT__load_reject__132__reason = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__133__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__133__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__134__n;
    __Vtask_tb_a2o_loader__DOT__set_size__134__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__135__n;
    __Vtask_tb_a2o_loader__DOT__dma__135__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__135__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__135__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__135__nw;
    __Vtask_tb_a2o_loader__DOT__dma__135__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__136__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__136__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__137__cond;
    __Vtask_tb_a2o_loader__DOT__chk__137__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__138__cond;
    __Vtask_tb_a2o_loader__DOT__chk__138__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__139__n;
    __Vtask_tb_a2o_loader__DOT__load_reject__139__n = 0;
    CData/*2:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__139__reason;
    __Vtask_tb_a2o_loader__DOT__load_reject__139__reason = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__140__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__140__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__141__n;
    __Vtask_tb_a2o_loader__DOT__set_size__141__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__142__n;
    __Vtask_tb_a2o_loader__DOT__dma__142__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__142__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__142__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__142__nw;
    __Vtask_tb_a2o_loader__DOT__dma__142__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__143__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__143__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__144__cond;
    __Vtask_tb_a2o_loader__DOT__chk__144__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__145__cond;
    __Vtask_tb_a2o_loader__DOT__chk__145__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__146__n;
    __Vtask_tb_a2o_loader__DOT__load_reject__146__n = 0;
    CData/*2:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__146__reason;
    __Vtask_tb_a2o_loader__DOT__load_reject__146__reason = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__147__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__147__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__148__n;
    __Vtask_tb_a2o_loader__DOT__set_size__148__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__149__n;
    __Vtask_tb_a2o_loader__DOT__dma__149__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__149__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__149__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__149__nw;
    __Vtask_tb_a2o_loader__DOT__dma__149__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__150__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__150__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__151__cond;
    __Vtask_tb_a2o_loader__DOT__chk__151__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__152__cond;
    __Vtask_tb_a2o_loader__DOT__chk__152__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__153__n;
    __Vtask_tb_a2o_loader__DOT__load_reject__153__n = 0;
    CData/*2:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__153__reason;
    __Vtask_tb_a2o_loader__DOT__load_reject__153__reason = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__154__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__154__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__155__n;
    __Vtask_tb_a2o_loader__DOT__set_size__155__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__156__n;
    __Vtask_tb_a2o_loader__DOT__dma__156__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__156__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__156__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__156__nw;
    __Vtask_tb_a2o_loader__DOT__dma__156__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__157__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__157__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__158__cond;
    __Vtask_tb_a2o_loader__DOT__chk__158__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__159__cond;
    __Vtask_tb_a2o_loader__DOT__chk__159__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__160__n;
    __Vtask_tb_a2o_loader__DOT__load_reject__160__n = 0;
    CData/*2:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__160__reason;
    __Vtask_tb_a2o_loader__DOT__load_reject__160__reason = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__161__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__161__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__162__n;
    __Vtask_tb_a2o_loader__DOT__set_size__162__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__163__n;
    __Vtask_tb_a2o_loader__DOT__dma__163__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__163__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__163__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__163__nw;
    __Vtask_tb_a2o_loader__DOT__dma__163__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__164__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__164__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__165__cond;
    __Vtask_tb_a2o_loader__DOT__chk__165__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__166__cond;
    __Vtask_tb_a2o_loader__DOT__chk__166__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__167__n;
    __Vtask_tb_a2o_loader__DOT__load_reject__167__n = 0;
    CData/*2:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__167__reason;
    __Vtask_tb_a2o_loader__DOT__load_reject__167__reason = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__168__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__168__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__169__n;
    __Vtask_tb_a2o_loader__DOT__set_size__169__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__170__n;
    __Vtask_tb_a2o_loader__DOT__dma__170__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__170__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__170__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__170__nw;
    __Vtask_tb_a2o_loader__DOT__dma__170__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__171__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__171__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__172__cond;
    __Vtask_tb_a2o_loader__DOT__chk__172__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__173__cond;
    __Vtask_tb_a2o_loader__DOT__chk__173__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__174__n;
    __Vtask_tb_a2o_loader__DOT__load_reject__174__n = 0;
    CData/*2:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__174__reason;
    __Vtask_tb_a2o_loader__DOT__load_reject__174__reason = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__175__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__175__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__176__n;
    __Vtask_tb_a2o_loader__DOT__set_size__176__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__177__n;
    __Vtask_tb_a2o_loader__DOT__dma__177__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__177__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__177__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__177__nw;
    __Vtask_tb_a2o_loader__DOT__dma__177__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__178__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__178__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__179__cond;
    __Vtask_tb_a2o_loader__DOT__chk__179__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__180__cond;
    __Vtask_tb_a2o_loader__DOT__chk__180__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__181__n;
    __Vtask_tb_a2o_loader__DOT__load_reject__181__n = 0;
    CData/*2:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__181__reason;
    __Vtask_tb_a2o_loader__DOT__load_reject__181__reason = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__182__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__182__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__183__n;
    __Vtask_tb_a2o_loader__DOT__set_size__183__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__184__n;
    __Vtask_tb_a2o_loader__DOT__dma__184__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__184__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__184__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__184__nw;
    __Vtask_tb_a2o_loader__DOT__dma__184__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__185__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__185__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__186__cond;
    __Vtask_tb_a2o_loader__DOT__chk__186__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__187__cond;
    __Vtask_tb_a2o_loader__DOT__chk__187__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__188__n;
    __Vtask_tb_a2o_loader__DOT__load_reject__188__n = 0;
    CData/*2:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__188__reason;
    __Vtask_tb_a2o_loader__DOT__load_reject__188__reason = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__189__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__189__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__190__n;
    __Vtask_tb_a2o_loader__DOT__set_size__190__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__191__n;
    __Vtask_tb_a2o_loader__DOT__dma__191__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__191__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__191__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__191__nw;
    __Vtask_tb_a2o_loader__DOT__dma__191__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__192__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__192__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__193__cond;
    __Vtask_tb_a2o_loader__DOT__chk__193__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__194__cond;
    __Vtask_tb_a2o_loader__DOT__chk__194__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__195__n;
    __Vtask_tb_a2o_loader__DOT__load_reject__195__n = 0;
    CData/*2:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__195__reason;
    __Vtask_tb_a2o_loader__DOT__load_reject__195__reason = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__196__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__196__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__197__n;
    __Vtask_tb_a2o_loader__DOT__set_size__197__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__198__n;
    __Vtask_tb_a2o_loader__DOT__dma__198__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__198__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__198__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__198__nw;
    __Vtask_tb_a2o_loader__DOT__dma__198__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__199__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__199__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__200__cond;
    __Vtask_tb_a2o_loader__DOT__chk__200__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__201__cond;
    __Vtask_tb_a2o_loader__DOT__chk__201__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__202__n;
    __Vtask_tb_a2o_loader__DOT__load_reject__202__n = 0;
    CData/*2:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__202__reason;
    __Vtask_tb_a2o_loader__DOT__load_reject__202__reason = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__203__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__203__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__204__n;
    __Vtask_tb_a2o_loader__DOT__set_size__204__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__205__n;
    __Vtask_tb_a2o_loader__DOT__dma__205__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__205__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__205__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__205__nw;
    __Vtask_tb_a2o_loader__DOT__dma__205__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__206__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__206__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__207__cond;
    __Vtask_tb_a2o_loader__DOT__chk__207__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__208__cond;
    __Vtask_tb_a2o_loader__DOT__chk__208__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__209__n;
    __Vtask_tb_a2o_loader__DOT__load_reject__209__n = 0;
    CData/*2:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__209__reason;
    __Vtask_tb_a2o_loader__DOT__load_reject__209__reason = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__210__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__210__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__211__n;
    __Vtask_tb_a2o_loader__DOT__set_size__211__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__212__n;
    __Vtask_tb_a2o_loader__DOT__dma__212__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__212__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__212__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__212__nw;
    __Vtask_tb_a2o_loader__DOT__dma__212__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__213__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__213__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__214__cond;
    __Vtask_tb_a2o_loader__DOT__chk__214__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__215__cond;
    __Vtask_tb_a2o_loader__DOT__chk__215__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__216__n;
    __Vtask_tb_a2o_loader__DOT__load_reject__216__n = 0;
    CData/*2:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__216__reason;
    __Vtask_tb_a2o_loader__DOT__load_reject__216__reason = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__217__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__217__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__218__n;
    __Vtask_tb_a2o_loader__DOT__set_size__218__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__219__n;
    __Vtask_tb_a2o_loader__DOT__dma__219__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__219__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__219__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__219__nw;
    __Vtask_tb_a2o_loader__DOT__dma__219__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__220__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__220__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__221__cond;
    __Vtask_tb_a2o_loader__DOT__chk__221__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__222__cond;
    __Vtask_tb_a2o_loader__DOT__chk__222__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__223__n;
    __Vtask_tb_a2o_loader__DOT__load_reject__223__n = 0;
    CData/*2:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__223__reason;
    __Vtask_tb_a2o_loader__DOT__load_reject__223__reason = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__224__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__224__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__225__n;
    __Vtask_tb_a2o_loader__DOT__set_size__225__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__226__n;
    __Vtask_tb_a2o_loader__DOT__dma__226__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__226__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__226__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__226__nw;
    __Vtask_tb_a2o_loader__DOT__dma__226__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__227__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__227__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__228__cond;
    __Vtask_tb_a2o_loader__DOT__chk__228__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__229__cond;
    __Vtask_tb_a2o_loader__DOT__chk__229__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__230__n;
    __Vtask_tb_a2o_loader__DOT__load_reject__230__n = 0;
    CData/*2:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__230__reason;
    __Vtask_tb_a2o_loader__DOT__load_reject__230__reason = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__231__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__231__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__232__n;
    __Vtask_tb_a2o_loader__DOT__set_size__232__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__233__n;
    __Vtask_tb_a2o_loader__DOT__dma__233__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__233__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__233__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__233__nw;
    __Vtask_tb_a2o_loader__DOT__dma__233__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__234__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__234__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__235__cond;
    __Vtask_tb_a2o_loader__DOT__chk__235__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__236__cond;
    __Vtask_tb_a2o_loader__DOT__chk__236__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__237__n;
    __Vtask_tb_a2o_loader__DOT__load_reject__237__n = 0;
    CData/*2:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__237__reason;
    __Vtask_tb_a2o_loader__DOT__load_reject__237__reason = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__238__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__238__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__239__n;
    __Vtask_tb_a2o_loader__DOT__set_size__239__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__240__n;
    __Vtask_tb_a2o_loader__DOT__dma__240__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__240__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__240__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__240__nw;
    __Vtask_tb_a2o_loader__DOT__dma__240__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__241__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__241__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__242__cond;
    __Vtask_tb_a2o_loader__DOT__chk__242__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__243__cond;
    __Vtask_tb_a2o_loader__DOT__chk__243__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__244__n;
    __Vtask_tb_a2o_loader__DOT__load_reject__244__n = 0;
    CData/*2:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__244__reason;
    __Vtask_tb_a2o_loader__DOT__load_reject__244__reason = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__245__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__245__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__246__n;
    __Vtask_tb_a2o_loader__DOT__set_size__246__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__247__n;
    __Vtask_tb_a2o_loader__DOT__dma__247__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__247__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__247__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__247__nw;
    __Vtask_tb_a2o_loader__DOT__dma__247__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__248__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__248__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__249__cond;
    __Vtask_tb_a2o_loader__DOT__chk__249__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__250__cond;
    __Vtask_tb_a2o_loader__DOT__chk__250__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__251__n;
    __Vtask_tb_a2o_loader__DOT__load_reject__251__n = 0;
    CData/*2:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__251__reason;
    __Vtask_tb_a2o_loader__DOT__load_reject__251__reason = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__252__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__252__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__253__n;
    __Vtask_tb_a2o_loader__DOT__set_size__253__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__254__n;
    __Vtask_tb_a2o_loader__DOT__dma__254__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__254__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__254__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__254__nw;
    __Vtask_tb_a2o_loader__DOT__dma__254__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__255__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__255__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__256__cond;
    __Vtask_tb_a2o_loader__DOT__chk__256__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__257__cond;
    __Vtask_tb_a2o_loader__DOT__chk__257__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__258__n;
    __Vtask_tb_a2o_loader__DOT__load_reject__258__n = 0;
    CData/*2:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__258__reason;
    __Vtask_tb_a2o_loader__DOT__load_reject__258__reason = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__259__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__259__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__260__n;
    __Vtask_tb_a2o_loader__DOT__set_size__260__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__261__n;
    __Vtask_tb_a2o_loader__DOT__dma__261__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__261__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__261__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__261__nw;
    __Vtask_tb_a2o_loader__DOT__dma__261__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__262__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__262__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__263__cond;
    __Vtask_tb_a2o_loader__DOT__chk__263__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__264__cond;
    __Vtask_tb_a2o_loader__DOT__chk__264__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__265__n;
    __Vtask_tb_a2o_loader__DOT__load_reject__265__n = 0;
    CData/*2:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__265__reason;
    __Vtask_tb_a2o_loader__DOT__load_reject__265__reason = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__266__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__266__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__267__n;
    __Vtask_tb_a2o_loader__DOT__set_size__267__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__268__n;
    __Vtask_tb_a2o_loader__DOT__dma__268__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__268__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__268__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__268__nw;
    __Vtask_tb_a2o_loader__DOT__dma__268__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__269__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__269__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__270__cond;
    __Vtask_tb_a2o_loader__DOT__chk__270__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__271__cond;
    __Vtask_tb_a2o_loader__DOT__chk__271__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__272__n;
    __Vtask_tb_a2o_loader__DOT__load_reject__272__n = 0;
    CData/*2:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__272__reason;
    __Vtask_tb_a2o_loader__DOT__load_reject__272__reason = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__273__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__273__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__274__n;
    __Vtask_tb_a2o_loader__DOT__set_size__274__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__275__n;
    __Vtask_tb_a2o_loader__DOT__dma__275__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__275__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__275__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__275__nw;
    __Vtask_tb_a2o_loader__DOT__dma__275__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__276__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__276__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__277__cond;
    __Vtask_tb_a2o_loader__DOT__chk__277__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__278__cond;
    __Vtask_tb_a2o_loader__DOT__chk__278__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__279__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__279__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__280__n;
    __Vtask_tb_a2o_loader__DOT__readback__280__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__280__unnamedblk3__DOT__i;
    __Vtask_tb_a2o_loader__DOT__readback__280__unnamedblk3__DOT__i = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__281__cond;
    __Vtask_tb_a2o_loader__DOT__chk__281__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_ok__282__n;
    __Vtask_tb_a2o_loader__DOT__load_ok__282__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__283__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__283__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__284__n;
    __Vtask_tb_a2o_loader__DOT__set_size__284__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__285__n;
    __Vtask_tb_a2o_loader__DOT__dma__285__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__285__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__285__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__285__nw;
    __Vtask_tb_a2o_loader__DOT__dma__285__nw = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__286__expect_v;
    __Vtask_tb_a2o_loader__DOT__wait_valid__286__expect_v = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__286__timeout_us;
    __Vtask_tb_a2o_loader__DOT__wait_valid__286__timeout_us = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__286__t;
    __Vtask_tb_a2o_loader__DOT__wait_valid__286__t = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__287__cond;
    __Vtask_tb_a2o_loader__DOT__chk__287__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__288__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__288__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__289__n;
    __Vtask_tb_a2o_loader__DOT__readback__289__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__289__unnamedblk3__DOT__i;
    __Vtask_tb_a2o_loader__DOT__readback__289__unnamedblk3__DOT__i = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__290__cond;
    __Vtask_tb_a2o_loader__DOT__chk__290__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__291__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__291__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__292__n;
    __Vtask_tb_a2o_loader__DOT__set_size__292__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__293__n;
    __Vtask_tb_a2o_loader__DOT__dma__293__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__293__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__293__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__293__nw;
    __Vtask_tb_a2o_loader__DOT__dma__293__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__294__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__294__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__295__cond;
    __Vtask_tb_a2o_loader__DOT__chk__295__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__296__n;
    __Vtask_tb_a2o_loader__DOT__readback__296__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__296__unnamedblk3__DOT__i;
    __Vtask_tb_a2o_loader__DOT__readback__296__unnamedblk3__DOT__i = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__297__cond;
    __Vtask_tb_a2o_loader__DOT__chk__297__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__298__n;
    __Vtask_tb_a2o_loader__DOT__set_size__298__n = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__299__expect_v;
    __Vtask_tb_a2o_loader__DOT__wait_valid__299__expect_v = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__299__timeout_us;
    __Vtask_tb_a2o_loader__DOT__wait_valid__299__timeout_us = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__299__t;
    __Vtask_tb_a2o_loader__DOT__wait_valid__299__t = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__300__cond;
    __Vtask_tb_a2o_loader__DOT__chk__300__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__301__n;
    __Vtask_tb_a2o_loader__DOT__set_size__301__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__302__n;
    __Vtask_tb_a2o_loader__DOT__dma__302__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__302__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__302__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__302__nw;
    __Vtask_tb_a2o_loader__DOT__dma__302__nw = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__303__expect_v;
    __Vtask_tb_a2o_loader__DOT__wait_valid__303__expect_v = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__303__timeout_us;
    __Vtask_tb_a2o_loader__DOT__wait_valid__303__timeout_us = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__303__t;
    __Vtask_tb_a2o_loader__DOT__wait_valid__303__t = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__304__cond;
    __Vtask_tb_a2o_loader__DOT__chk__304__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__305__n;
    __Vtask_tb_a2o_loader__DOT__readback__305__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__305__unnamedblk3__DOT__i;
    __Vtask_tb_a2o_loader__DOT__readback__305__unnamedblk3__DOT__i = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__306__cond;
    __Vtask_tb_a2o_loader__DOT__chk__306__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__307__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__307__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__308__n;
    __Vtask_tb_a2o_loader__DOT__set_size__308__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__309__n;
    __Vtask_tb_a2o_loader__DOT__dma__309__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__309__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__309__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__309__nw;
    __Vtask_tb_a2o_loader__DOT__dma__309__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__310__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__310__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__311__n;
    __Vtask_tb_a2o_loader__DOT__set_size__311__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__312__n;
    __Vtask_tb_a2o_loader__DOT__dma__312__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__312__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__312__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__312__nw;
    __Vtask_tb_a2o_loader__DOT__dma__312__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__313__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__313__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__314__cond;
    __Vtask_tb_a2o_loader__DOT__chk__314__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__315__n;
    __Vtask_tb_a2o_loader__DOT__readback__315__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__315__unnamedblk3__DOT__i;
    __Vtask_tb_a2o_loader__DOT__readback__315__unnamedblk3__DOT__i = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__316__cond;
    __Vtask_tb_a2o_loader__DOT__chk__316__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__317__np;
    __Vtask_tb_a2o_loader__DOT__check_desc__317__np = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__317__nc;
    __Vtask_tb_a2o_loader__DOT__check_desc__317__nc = 0;
    VlQueue<SData/*9:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__317__egs;
    __Vtask_tb_a2o_loader__DOT__check_desc__317__egs.atDefault() = 0;
    VlQueue<SData/*9:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__317__egl;
    __Vtask_tb_a2o_loader__DOT__check_desc__317__egl.atDefault() = 0;
    VlQueue<CData/*3:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__317__egc;
    __Vtask_tb_a2o_loader__DOT__check_desc__317__egc.atDefault() = 0;
    VlQueue<CData/*6:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__317__ek;
    __Vtask_tb_a2o_loader__DOT__check_desc__317__ek.atDefault() = 0;
    VlQueue<SData/*9:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__317__eo;
    __Vtask_tb_a2o_loader__DOT__check_desc__317__eo.atDefault() = 0;
    VlQueue<CData/*4:0*/> __Vtask_tb_a2o_loader__DOT__check_desc__317__el;
    __Vtask_tb_a2o_loader__DOT__check_desc__317__el.atDefault() = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__317__unnamedblk4__DOT__p;
    __Vtask_tb_a2o_loader__DOT__check_desc__317__unnamedblk4__DOT__p = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__check_desc__317__unnamedblk5__DOT__c;
    __Vtask_tb_a2o_loader__DOT__check_desc__317__unnamedblk5__DOT__c = 0;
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
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__325__cond;
    __Vtask_tb_a2o_loader__DOT__chk__325__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__326__n;
    __Vtask_tb_a2o_loader__DOT__readback__326__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__326__unnamedblk3__DOT__i;
    __Vtask_tb_a2o_loader__DOT__readback__326__unnamedblk3__DOT__i = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__327__cond;
    __Vtask_tb_a2o_loader__DOT__chk__327__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__328__n;
    __Vtask_tb_a2o_loader__DOT__set_size__328__n = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__329__expect_v;
    __Vtask_tb_a2o_loader__DOT__wait_valid__329__expect_v = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__329__timeout_us;
    __Vtask_tb_a2o_loader__DOT__wait_valid__329__timeout_us = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__329__t;
    __Vtask_tb_a2o_loader__DOT__wait_valid__329__t = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__330__cond;
    __Vtask_tb_a2o_loader__DOT__chk__330__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__331__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__331__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__332__n;
    __Vtask_tb_a2o_loader__DOT__set_size__332__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__333__n;
    __Vtask_tb_a2o_loader__DOT__dma__333__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__333__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__333__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__333__nw;
    __Vtask_tb_a2o_loader__DOT__dma__333__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__334__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__334__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__335__expect_v;
    __Vtask_tb_a2o_loader__DOT__wait_valid__335__expect_v = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__335__timeout_us;
    __Vtask_tb_a2o_loader__DOT__wait_valid__335__timeout_us = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__335__t;
    __Vtask_tb_a2o_loader__DOT__wait_valid__335__t = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__336__cond;
    __Vtask_tb_a2o_loader__DOT__chk__336__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__337__n;
    __Vtask_tb_a2o_loader__DOT__readback__337__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__337__unnamedblk3__DOT__i;
    __Vtask_tb_a2o_loader__DOT__readback__337__unnamedblk3__DOT__i = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__338__cond;
    __Vtask_tb_a2o_loader__DOT__chk__338__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__339__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__339__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__340__n;
    __Vtask_tb_a2o_loader__DOT__set_size__340__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__341__n;
    __Vtask_tb_a2o_loader__DOT__dma__341__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__341__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__341__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__341__nw;
    __Vtask_tb_a2o_loader__DOT__dma__341__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__342__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__342__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__343__cond;
    __Vtask_tb_a2o_loader__DOT__chk__343__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__344__cond;
    __Vtask_tb_a2o_loader__DOT__chk__344__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__345__cond;
    __Vtask_tb_a2o_loader__DOT__chk__345__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__346__cond;
    __Vtask_tb_a2o_loader__DOT__chk__346__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__347__n;
    __Vtask_tb_a2o_loader__DOT__readback__347__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__347__unnamedblk3__DOT__i;
    __Vtask_tb_a2o_loader__DOT__readback__347__unnamedblk3__DOT__i = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__348__cond;
    __Vtask_tb_a2o_loader__DOT__chk__348__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_ok__349__n;
    __Vtask_tb_a2o_loader__DOT__load_ok__349__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__350__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__350__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__351__n;
    __Vtask_tb_a2o_loader__DOT__set_size__351__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__352__n;
    __Vtask_tb_a2o_loader__DOT__dma__352__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__352__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__352__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__352__nw;
    __Vtask_tb_a2o_loader__DOT__dma__352__nw = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__353__expect_v;
    __Vtask_tb_a2o_loader__DOT__wait_valid__353__expect_v = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__353__timeout_us;
    __Vtask_tb_a2o_loader__DOT__wait_valid__353__timeout_us = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__353__t;
    __Vtask_tb_a2o_loader__DOT__wait_valid__353__t = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__354__cond;
    __Vtask_tb_a2o_loader__DOT__chk__354__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__355__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__355__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__356__cond;
    __Vtask_tb_a2o_loader__DOT__chk__356__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__357__n;
    __Vtask_tb_a2o_loader__DOT__readback__357__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__357__unnamedblk3__DOT__i;
    __Vtask_tb_a2o_loader__DOT__readback__357__unnamedblk3__DOT__i = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__358__cond;
    __Vtask_tb_a2o_loader__DOT__chk__358__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_ok__359__n;
    __Vtask_tb_a2o_loader__DOT__load_ok__359__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__360__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__360__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__361__n;
    __Vtask_tb_a2o_loader__DOT__set_size__361__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__362__n;
    __Vtask_tb_a2o_loader__DOT__dma__362__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__362__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__362__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__362__nw;
    __Vtask_tb_a2o_loader__DOT__dma__362__nw = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__363__expect_v;
    __Vtask_tb_a2o_loader__DOT__wait_valid__363__expect_v = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__363__timeout_us;
    __Vtask_tb_a2o_loader__DOT__wait_valid__363__timeout_us = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__wait_valid__363__t;
    __Vtask_tb_a2o_loader__DOT__wait_valid__363__t = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__364__cond;
    __Vtask_tb_a2o_loader__DOT__chk__364__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__365__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__365__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__366__cond;
    __Vtask_tb_a2o_loader__DOT__chk__366__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__367__n;
    __Vtask_tb_a2o_loader__DOT__readback__367__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__readback__367__unnamedblk3__DOT__i;
    __Vtask_tb_a2o_loader__DOT__readback__367__unnamedblk3__DOT__i = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__368__cond;
    __Vtask_tb_a2o_loader__DOT__chk__368__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__369__n;
    __Vtask_tb_a2o_loader__DOT__load_reject__369__n = 0;
    CData/*2:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__369__reason;
    __Vtask_tb_a2o_loader__DOT__load_reject__369__reason = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__370__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__370__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__371__n;
    __Vtask_tb_a2o_loader__DOT__set_size__371__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__372__n;
    __Vtask_tb_a2o_loader__DOT__dma__372__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__372__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__372__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__372__nw;
    __Vtask_tb_a2o_loader__DOT__dma__372__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__373__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__373__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__374__cond;
    __Vtask_tb_a2o_loader__DOT__chk__374__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__375__cond;
    __Vtask_tb_a2o_loader__DOT__chk__375__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__376__n;
    __Vtask_tb_a2o_loader__DOT__load_reject__376__n = 0;
    CData/*2:0*/ __Vtask_tb_a2o_loader__DOT__load_reject__376__reason;
    __Vtask_tb_a2o_loader__DOT__load_reject__376__reason = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__load_hex__377__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_loader__DOT__load_hex__377__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__set_size__378__n;
    __Vtask_tb_a2o_loader__DOT__set_size__378__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__379__n;
    __Vtask_tb_a2o_loader__DOT__dma__379__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__379__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_loader__DOT__dma__379__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__dma__379__nw;
    __Vtask_tb_a2o_loader__DOT__dma__379__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_loader__DOT__settle__380__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_loader__DOT__settle__380__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__381__cond;
    __Vtask_tb_a2o_loader__DOT__chk__381__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_loader__DOT__chk__382__cond;
    __Vtask_tb_a2o_loader__DOT__chk__382__cond = 0;
    // Body
    tb_a2o_loader__DOT__unnamedblk1_2__DOT____Vrepeat1 = 0x0000000aU;
    while (VL_LTS_III(32, 0U, tb_a2o_loader__DOT__unnamedblk1_2__DOT____Vrepeat1)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             163);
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
                                                             165);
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
                                                         87);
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
                                                             77);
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
                                                             81);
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
                                                             94);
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
                                                             103);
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
                                                         174);
    vlSelfRef.tb_a2o_loader__DOT__pg_idx = 0U;
    Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                         "@(posedge tb_a2o_loader.clk_m)");
    co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_a2o_loader.clk_m)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         175);
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_loader.sv", 
                                         175);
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
                                                         178);
    vlSelfRef.tb_a2o_loader__DOT__cmd_idx = 0U;
    Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                         "@(posedge tb_a2o_loader.clk_m)");
    co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_a2o_loader.clk_m)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         179);
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_loader.sv", 
                                         179);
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
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__9__what = "golden single-key cmd has cmd_key2 == 0"s;
    __Vtask_tb_a2o_loader__DOT__chk__9__cond = (0U 
                                                == (IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_key2));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__9__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__9__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__readback__10__n = 0x0000000cU;
    __Vtask_tb_a2o_loader__DOT__readback__10__unnamedblk3__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__readback__10__unnamedblk3__DOT__i = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__readback__10__unnamedblk3__DOT__i, __Vtask_tb_a2o_loader__DOT__readback__10__n)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             108);
        vlSelfRef.tb_a2o_loader__DOT__byte_addr = (0x000001ffU 
                                                   & __Vtask_tb_a2o_loader__DOT__readback__10__unnamedblk3__DOT__i);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             110);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             111);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__11__what
                      ,"byte[%0d]=%02x expected %02x",3
                      , '~',32,__Vtask_tb_a2o_loader__DOT__readback__10__unnamedblk3__DOT__i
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
                                            & __Vtask_tb_a2o_loader__DOT__readback__10__unnamedblk3__DOT__i))
                                ? vlSelfRef.tb_a2o_loader__DOT__img
                               [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__10__unnamedblk3__DOT__i)]
                                : 0U));
        __Vtask_tb_a2o_loader__DOT__chk__11__cond = 
            ((0x000000ffU & ((0U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                              ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                 >> 0x00000018U) : 
                             ((1U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                               ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                  >> 0x00000010U) : 
                              ((2U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                   >> 8U) : vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q)))) 
             == ((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__10__unnamedblk3__DOT__i))
                  ? vlSelfRef.tb_a2o_loader__DOT__img
                 [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__10__unnamedblk3__DOT__i)]
                  : 0U));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__11__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__11__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__readback__10__unnamedblk3__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__readback__10__unnamedblk3__DOT__i);
    }
    VL_WRITEF_NX("TB: T1 golden done\n",0);
    __Vtask_tb_a2o_loader__DOT__load_ok__12__n = 0x00000058U;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_ok__12__path = "verilog/tb/a2o_vec/dungeon.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__13__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_ok__12__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__13__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__13__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__13__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__13__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__13__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__13__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__13__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__13__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__14__n = __Vtask_tb_a2o_loader__DOT__load_ok__12__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         87);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__14__n;
    __Vtask_tb_a2o_loader__DOT__dma__15__n = __Vtask_tb_a2o_loader__DOT__load_ok__12__n;
    __Vtask_tb_a2o_loader__DOT__dma__15__nw = VL_DIVS_III(32, 
                                                          ((IData)(3U) 
                                                           + __Vtask_tb_a2o_loader__DOT__dma__15__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__15__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__15__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__15__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__15__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             77);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__15__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__15__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__15__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__15__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__15__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__15__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__15__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__15__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__15__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             81);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__15__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__15__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__wait_valid__16__timeout_us = 0x000001f4U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__16__expect_v = 1U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__16__t = 0U;
    while ((((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
             != (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__16__expect_v)) 
            & VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__wait_valid__16__t, 
                         VL_MULS_III(32, (IData)(0x000003e8U), __Vtask_tb_a2o_loader__DOT__wait_valid__16__timeout_us)))) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             94);
        __Vtask_tb_a2o_loader__DOT__wait_valid__16__t 
            = ((IData)(0x00000046U) + __Vtask_tb_a2o_loader__DOT__wait_valid__16__t);
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__17__what
                  ,"profile_valid=%0b expected %0b",2
                  , '#',1,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid
                  , '#',1,(IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__16__expect_v));
    __Vtask_tb_a2o_loader__DOT__chk__17__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
                                                 == (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__16__expect_v));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__17__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__17__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__settle__18__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__18__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__18__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             103);
        __Vtask_tb_a2o_loader__DOT__settle__18__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__18__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    __Vtask_tb_a2o_loader__DOT__check_desc__19__el 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__DUNGEON_LEN);
    __Vtask_tb_a2o_loader__DOT__check_desc__19__eo 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__DUNGEON_OFF);
    __Vtask_tb_a2o_loader__DOT__check_desc__19__ek 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__DUNGEON_KEY);
    __Vtask_tb_a2o_loader__DOT__check_desc__19__egc 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__DUNGEON_PGC);
    __Vtask_tb_a2o_loader__DOT__check_desc__19__egl 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__DUNGEON_PGL);
    __Vtask_tb_a2o_loader__DOT__check_desc__19__egs 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__DUNGEON_PGS);
    __Vtask_tb_a2o_loader__DOT__check_desc__19__nc = 6U;
    __Vtask_tb_a2o_loader__DOT__check_desc__19__np = 1U;
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__20__what
                  ,"page_count=%0d exp %0d",2, '#',4,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_pages
                  , '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__19__np);
    __Vtask_tb_a2o_loader__DOT__chk__20__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_pages) 
                                                 == 
                                                 (0x0000000fU 
                                                  & __Vtask_tb_a2o_loader__DOT__check_desc__19__np));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__20__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__20__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__check_desc__19__unnamedblk4__DOT__p = 0U;
    __Vtask_tb_a2o_loader__DOT__check_desc__19__unnamedblk4__DOT__p = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__check_desc__19__unnamedblk4__DOT__p, __Vtask_tb_a2o_loader__DOT__check_desc__19__np)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             127);
        vlSelfRef.tb_a2o_loader__DOT__pg_idx = (7U 
                                                & __Vtask_tb_a2o_loader__DOT__check_desc__19__unnamedblk4__DOT__p);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             128);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             128);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__21__what
                      ,"pg%0d start=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__19__unnamedblk4__DOT__p
                      , '#',10,(IData)(vlSelfRef.tb_a2o_loader__DOT__pg_start)
                      , '#',10,__Vtask_tb_a2o_loader__DOT__check_desc__19__egs.at(__Vtask_tb_a2o_loader__DOT__check_desc__19__unnamedblk4__DOT__p));
        __Vtask_tb_a2o_loader__DOT__chk__21__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__pg_start) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__19__egs.at(__Vtask_tb_a2o_loader__DOT__check_desc__19__unnamedblk4__DOT__p));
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
                      ,"pg%0d len=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__19__unnamedblk4__DOT__p
                      , '#',10,(IData)(vlSelfRef.tb_a2o_loader__DOT__pg_len)
                      , '#',10,__Vtask_tb_a2o_loader__DOT__check_desc__19__egl.at(__Vtask_tb_a2o_loader__DOT__check_desc__19__unnamedblk4__DOT__p));
        __Vtask_tb_a2o_loader__DOT__chk__22__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__pg_len) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__19__egl.at(__Vtask_tb_a2o_loader__DOT__check_desc__19__unnamedblk4__DOT__p));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__22__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__22__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__23__what
                      ,"pg%0d count=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__19__unnamedblk4__DOT__p
                      , '#',4,(IData)(vlSelfRef.tb_a2o_loader__DOT__pg_count)
                      , '#',4,__Vtask_tb_a2o_loader__DOT__check_desc__19__egc.at(__Vtask_tb_a2o_loader__DOT__check_desc__19__unnamedblk4__DOT__p));
        __Vtask_tb_a2o_loader__DOT__chk__23__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__pg_count) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__19__egc.at(__Vtask_tb_a2o_loader__DOT__check_desc__19__unnamedblk4__DOT__p));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__23__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__23__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__check_desc__19__unnamedblk4__DOT__p 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__check_desc__19__unnamedblk4__DOT__p);
    }
    __Vtask_tb_a2o_loader__DOT__check_desc__19__unnamedblk5__DOT__c = 0U;
    __Vtask_tb_a2o_loader__DOT__check_desc__19__unnamedblk5__DOT__c = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__check_desc__19__unnamedblk5__DOT__c, __Vtask_tb_a2o_loader__DOT__check_desc__19__nc)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             134);
        vlSelfRef.tb_a2o_loader__DOT__cmd_idx = (0x0000007fU 
                                                 & __Vtask_tb_a2o_loader__DOT__check_desc__19__unnamedblk5__DOT__c);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             135);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             135);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__24__what
                      ,"cmd%0d key=%02x exp %02x",3
                      , '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__19__unnamedblk5__DOT__c
                      , '#',7,(IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_key)
                      , '#',7,__Vtask_tb_a2o_loader__DOT__check_desc__19__ek.at(__Vtask_tb_a2o_loader__DOT__check_desc__19__unnamedblk5__DOT__c));
        __Vtask_tb_a2o_loader__DOT__chk__24__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_key) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__19__ek.at(__Vtask_tb_a2o_loader__DOT__check_desc__19__unnamedblk5__DOT__c));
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
                      ,"cmd%0d off=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__19__unnamedblk5__DOT__c
                      , '#',10,(IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_off)
                      , '#',10,__Vtask_tb_a2o_loader__DOT__check_desc__19__eo.at(__Vtask_tb_a2o_loader__DOT__check_desc__19__unnamedblk5__DOT__c));
        __Vtask_tb_a2o_loader__DOT__chk__25__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_off) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__19__eo.at(__Vtask_tb_a2o_loader__DOT__check_desc__19__unnamedblk5__DOT__c));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__25__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__25__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__26__what
                      ,"cmd%0d len=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__19__unnamedblk5__DOT__c
                      , '#',5,(IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_len)
                      , '#',5,__Vtask_tb_a2o_loader__DOT__check_desc__19__el.at(__Vtask_tb_a2o_loader__DOT__check_desc__19__unnamedblk5__DOT__c));
        __Vtask_tb_a2o_loader__DOT__chk__26__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_len) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__19__el.at(__Vtask_tb_a2o_loader__DOT__check_desc__19__unnamedblk5__DOT__c));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__26__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__26__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__check_desc__19__unnamedblk5__DOT__c 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__check_desc__19__unnamedblk5__DOT__c);
    }
    __Vtask_tb_a2o_loader__DOT__readback__27__n = 0x00000058U;
    __Vtask_tb_a2o_loader__DOT__readback__27__unnamedblk3__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__readback__27__unnamedblk3__DOT__i = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__readback__27__unnamedblk3__DOT__i, __Vtask_tb_a2o_loader__DOT__readback__27__n)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             108);
        vlSelfRef.tb_a2o_loader__DOT__byte_addr = (0x000001ffU 
                                                   & __Vtask_tb_a2o_loader__DOT__readback__27__unnamedblk3__DOT__i);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             110);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             111);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__28__what
                      ,"byte[%0d]=%02x expected %02x",3
                      , '~',32,__Vtask_tb_a2o_loader__DOT__readback__27__unnamedblk3__DOT__i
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
                                            & __Vtask_tb_a2o_loader__DOT__readback__27__unnamedblk3__DOT__i))
                                ? vlSelfRef.tb_a2o_loader__DOT__img
                               [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__27__unnamedblk3__DOT__i)]
                                : 0U));
        __Vtask_tb_a2o_loader__DOT__chk__28__cond = 
            ((0x000000ffU & ((0U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                              ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                 >> 0x00000018U) : 
                             ((1U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                               ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                  >> 0x00000010U) : 
                              ((2U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                   >> 8U) : vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q)))) 
             == ((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__27__unnamedblk3__DOT__i))
                  ? vlSelfRef.tb_a2o_loader__DOT__img
                 [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__27__unnamedblk3__DOT__i)]
                  : 0U));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__28__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__28__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__readback__27__unnamedblk3__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__readback__27__unnamedblk3__DOT__i);
    }
    VL_WRITEF_NX("TB: T2 dungeon done\n",0);
    __Vtask_tb_a2o_loader__DOT__load_ok__29__n = 0x000000efU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_ok__29__path = "verilog/tb/a2o_vec/ultima1.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__30__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_ok__29__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__30__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__30__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__30__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__30__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__30__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__30__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__30__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__30__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__31__n = __Vtask_tb_a2o_loader__DOT__load_ok__29__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         87);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__31__n;
    __Vtask_tb_a2o_loader__DOT__dma__32__n = __Vtask_tb_a2o_loader__DOT__load_ok__29__n;
    __Vtask_tb_a2o_loader__DOT__dma__32__nw = VL_DIVS_III(32, 
                                                          ((IData)(3U) 
                                                           + __Vtask_tb_a2o_loader__DOT__dma__32__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__32__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__32__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__32__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__32__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             77);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__32__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__32__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__32__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__32__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__32__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__32__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__32__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__32__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__32__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             81);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__32__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__32__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__wait_valid__33__timeout_us = 0x000001f4U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__33__expect_v = 1U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__33__t = 0U;
    while ((((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
             != (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__33__expect_v)) 
            & VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__wait_valid__33__t, 
                         VL_MULS_III(32, (IData)(0x000003e8U), __Vtask_tb_a2o_loader__DOT__wait_valid__33__timeout_us)))) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             94);
        __Vtask_tb_a2o_loader__DOT__wait_valid__33__t 
            = ((IData)(0x00000046U) + __Vtask_tb_a2o_loader__DOT__wait_valid__33__t);
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__34__what
                  ,"profile_valid=%0b expected %0b",2
                  , '#',1,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid
                  , '#',1,(IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__33__expect_v));
    __Vtask_tb_a2o_loader__DOT__chk__34__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
                                                 == (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__33__expect_v));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__34__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__34__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__settle__35__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__35__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__35__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             103);
        __Vtask_tb_a2o_loader__DOT__settle__35__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__35__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    __Vtask_tb_a2o_loader__DOT__check_desc__36__el 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__ULTIMA1_LEN);
    __Vtask_tb_a2o_loader__DOT__check_desc__36__eo 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__ULTIMA1_OFF);
    __Vtask_tb_a2o_loader__DOT__check_desc__36__ek 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__ULTIMA1_KEY);
    __Vtask_tb_a2o_loader__DOT__check_desc__36__egc 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__ULTIMA1_PGC);
    __Vtask_tb_a2o_loader__DOT__check_desc__36__egl 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__ULTIMA1_PGL);
    __Vtask_tb_a2o_loader__DOT__check_desc__36__egs 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__ULTIMA1_PGS);
    __Vtask_tb_a2o_loader__DOT__check_desc__36__nc = 0x00000015U;
    __Vtask_tb_a2o_loader__DOT__check_desc__36__np = 4U;
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__37__what
                  ,"page_count=%0d exp %0d",2, '#',4,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_pages
                  , '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__36__np);
    __Vtask_tb_a2o_loader__DOT__chk__37__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_pages) 
                                                 == 
                                                 (0x0000000fU 
                                                  & __Vtask_tb_a2o_loader__DOT__check_desc__36__np));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__37__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__37__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__check_desc__36__unnamedblk4__DOT__p = 0U;
    __Vtask_tb_a2o_loader__DOT__check_desc__36__unnamedblk4__DOT__p = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__check_desc__36__unnamedblk4__DOT__p, __Vtask_tb_a2o_loader__DOT__check_desc__36__np)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             127);
        vlSelfRef.tb_a2o_loader__DOT__pg_idx = (7U 
                                                & __Vtask_tb_a2o_loader__DOT__check_desc__36__unnamedblk4__DOT__p);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             128);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             128);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__38__what
                      ,"pg%0d start=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__36__unnamedblk4__DOT__p
                      , '#',10,(IData)(vlSelfRef.tb_a2o_loader__DOT__pg_start)
                      , '#',10,__Vtask_tb_a2o_loader__DOT__check_desc__36__egs.at(__Vtask_tb_a2o_loader__DOT__check_desc__36__unnamedblk4__DOT__p));
        __Vtask_tb_a2o_loader__DOT__chk__38__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__pg_start) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__36__egs.at(__Vtask_tb_a2o_loader__DOT__check_desc__36__unnamedblk4__DOT__p));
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
                      ,"pg%0d len=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__36__unnamedblk4__DOT__p
                      , '#',10,(IData)(vlSelfRef.tb_a2o_loader__DOT__pg_len)
                      , '#',10,__Vtask_tb_a2o_loader__DOT__check_desc__36__egl.at(__Vtask_tb_a2o_loader__DOT__check_desc__36__unnamedblk4__DOT__p));
        __Vtask_tb_a2o_loader__DOT__chk__39__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__pg_len) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__36__egl.at(__Vtask_tb_a2o_loader__DOT__check_desc__36__unnamedblk4__DOT__p));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__39__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__39__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__40__what
                      ,"pg%0d count=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__36__unnamedblk4__DOT__p
                      , '#',4,(IData)(vlSelfRef.tb_a2o_loader__DOT__pg_count)
                      , '#',4,__Vtask_tb_a2o_loader__DOT__check_desc__36__egc.at(__Vtask_tb_a2o_loader__DOT__check_desc__36__unnamedblk4__DOT__p));
        __Vtask_tb_a2o_loader__DOT__chk__40__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__pg_count) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__36__egc.at(__Vtask_tb_a2o_loader__DOT__check_desc__36__unnamedblk4__DOT__p));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__40__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__40__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__check_desc__36__unnamedblk4__DOT__p 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__check_desc__36__unnamedblk4__DOT__p);
    }
    __Vtask_tb_a2o_loader__DOT__check_desc__36__unnamedblk5__DOT__c = 0U;
    __Vtask_tb_a2o_loader__DOT__check_desc__36__unnamedblk5__DOT__c = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__check_desc__36__unnamedblk5__DOT__c, __Vtask_tb_a2o_loader__DOT__check_desc__36__nc)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             134);
        vlSelfRef.tb_a2o_loader__DOT__cmd_idx = (0x0000007fU 
                                                 & __Vtask_tb_a2o_loader__DOT__check_desc__36__unnamedblk5__DOT__c);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             135);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             135);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__41__what
                      ,"cmd%0d key=%02x exp %02x",3
                      , '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__36__unnamedblk5__DOT__c
                      , '#',7,(IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_key)
                      , '#',7,__Vtask_tb_a2o_loader__DOT__check_desc__36__ek.at(__Vtask_tb_a2o_loader__DOT__check_desc__36__unnamedblk5__DOT__c));
        __Vtask_tb_a2o_loader__DOT__chk__41__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_key) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__36__ek.at(__Vtask_tb_a2o_loader__DOT__check_desc__36__unnamedblk5__DOT__c));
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
                      ,"cmd%0d off=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__36__unnamedblk5__DOT__c
                      , '#',10,(IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_off)
                      , '#',10,__Vtask_tb_a2o_loader__DOT__check_desc__36__eo.at(__Vtask_tb_a2o_loader__DOT__check_desc__36__unnamedblk5__DOT__c));
        __Vtask_tb_a2o_loader__DOT__chk__42__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_off) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__36__eo.at(__Vtask_tb_a2o_loader__DOT__check_desc__36__unnamedblk5__DOT__c));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__42__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__42__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__43__what
                      ,"cmd%0d len=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__36__unnamedblk5__DOT__c
                      , '#',5,(IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_len)
                      , '#',5,__Vtask_tb_a2o_loader__DOT__check_desc__36__el.at(__Vtask_tb_a2o_loader__DOT__check_desc__36__unnamedblk5__DOT__c));
        __Vtask_tb_a2o_loader__DOT__chk__43__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_len) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__36__el.at(__Vtask_tb_a2o_loader__DOT__check_desc__36__unnamedblk5__DOT__c));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__43__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__43__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__check_desc__36__unnamedblk5__DOT__c 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__check_desc__36__unnamedblk5__DOT__c);
    }
    __Vtask_tb_a2o_loader__DOT__readback__44__n = 0x000000efU;
    __Vtask_tb_a2o_loader__DOT__readback__44__unnamedblk3__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__readback__44__unnamedblk3__DOT__i = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__readback__44__unnamedblk3__DOT__i, __Vtask_tb_a2o_loader__DOT__readback__44__n)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             108);
        vlSelfRef.tb_a2o_loader__DOT__byte_addr = (0x000001ffU 
                                                   & __Vtask_tb_a2o_loader__DOT__readback__44__unnamedblk3__DOT__i);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             110);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             111);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__45__what
                      ,"byte[%0d]=%02x expected %02x",3
                      , '~',32,__Vtask_tb_a2o_loader__DOT__readback__44__unnamedblk3__DOT__i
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
                                            & __Vtask_tb_a2o_loader__DOT__readback__44__unnamedblk3__DOT__i))
                                ? vlSelfRef.tb_a2o_loader__DOT__img
                               [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__44__unnamedblk3__DOT__i)]
                                : 0U));
        __Vtask_tb_a2o_loader__DOT__chk__45__cond = 
            ((0x000000ffU & ((0U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                              ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                 >> 0x00000018U) : 
                             ((1U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                               ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                  >> 0x00000010U) : 
                              ((2U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                   >> 8U) : vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q)))) 
             == ((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__44__unnamedblk3__DOT__i))
                  ? vlSelfRef.tb_a2o_loader__DOT__img
                 [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__44__unnamedblk3__DOT__i)]
                  : 0U));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__45__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__45__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__readback__44__unnamedblk3__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__readback__44__unnamedblk3__DOT__i);
    }
    VL_WRITEF_NX("TB: T3 ultima1 done\n",0);
    __Vtask_tb_a2o_loader__DOT__load_ok__46__n = 0x0000006dU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_ok__46__path = "verilog/tb/a2o_vec/regr.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__47__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_ok__46__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__47__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__47__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__47__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__47__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__47__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__47__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__47__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__47__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__48__n = __Vtask_tb_a2o_loader__DOT__load_ok__46__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         87);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__48__n;
    __Vtask_tb_a2o_loader__DOT__dma__49__n = __Vtask_tb_a2o_loader__DOT__load_ok__46__n;
    __Vtask_tb_a2o_loader__DOT__dma__49__nw = VL_DIVS_III(32, 
                                                          ((IData)(3U) 
                                                           + __Vtask_tb_a2o_loader__DOT__dma__49__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__49__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__49__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__49__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__49__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             77);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__49__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__49__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__49__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__49__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__49__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__49__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__49__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__49__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__49__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             81);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__49__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__49__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__wait_valid__50__timeout_us = 0x000001f4U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__50__expect_v = 1U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__50__t = 0U;
    while ((((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
             != (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__50__expect_v)) 
            & VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__wait_valid__50__t, 
                         VL_MULS_III(32, (IData)(0x000003e8U), __Vtask_tb_a2o_loader__DOT__wait_valid__50__timeout_us)))) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             94);
        __Vtask_tb_a2o_loader__DOT__wait_valid__50__t 
            = ((IData)(0x00000046U) + __Vtask_tb_a2o_loader__DOT__wait_valid__50__t);
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__51__what
                  ,"profile_valid=%0b expected %0b",2
                  , '#',1,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid
                  , '#',1,(IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__50__expect_v));
    __Vtask_tb_a2o_loader__DOT__chk__51__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
                                                 == (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__50__expect_v));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__51__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__51__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__settle__52__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__52__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__52__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             103);
        __Vtask_tb_a2o_loader__DOT__settle__52__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__52__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    __Vtask_tb_a2o_loader__DOT__check_desc__53__el 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__REGR_LEN);
    __Vtask_tb_a2o_loader__DOT__check_desc__53__eo 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__REGR_OFF);
    __Vtask_tb_a2o_loader__DOT__check_desc__53__ek 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__REGR_KEY);
    __Vtask_tb_a2o_loader__DOT__check_desc__53__egc 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__REGR_PGC);
    __Vtask_tb_a2o_loader__DOT__check_desc__53__egl 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__REGR_PGL);
    __Vtask_tb_a2o_loader__DOT__check_desc__53__egs 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__REGR_PGS);
    __Vtask_tb_a2o_loader__DOT__check_desc__53__nc = 0x0000000bU;
    __Vtask_tb_a2o_loader__DOT__check_desc__53__np = 2U;
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__54__what
                  ,"page_count=%0d exp %0d",2, '#',4,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_pages
                  , '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__53__np);
    __Vtask_tb_a2o_loader__DOT__chk__54__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_pages) 
                                                 == 
                                                 (0x0000000fU 
                                                  & __Vtask_tb_a2o_loader__DOT__check_desc__53__np));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__54__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__54__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__check_desc__53__unnamedblk4__DOT__p = 0U;
    __Vtask_tb_a2o_loader__DOT__check_desc__53__unnamedblk4__DOT__p = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__check_desc__53__unnamedblk4__DOT__p, __Vtask_tb_a2o_loader__DOT__check_desc__53__np)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             127);
        vlSelfRef.tb_a2o_loader__DOT__pg_idx = (7U 
                                                & __Vtask_tb_a2o_loader__DOT__check_desc__53__unnamedblk4__DOT__p);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             128);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             128);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__55__what
                      ,"pg%0d start=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__53__unnamedblk4__DOT__p
                      , '#',10,(IData)(vlSelfRef.tb_a2o_loader__DOT__pg_start)
                      , '#',10,__Vtask_tb_a2o_loader__DOT__check_desc__53__egs.at(__Vtask_tb_a2o_loader__DOT__check_desc__53__unnamedblk4__DOT__p));
        __Vtask_tb_a2o_loader__DOT__chk__55__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__pg_start) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__53__egs.at(__Vtask_tb_a2o_loader__DOT__check_desc__53__unnamedblk4__DOT__p));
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
                      ,"pg%0d len=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__53__unnamedblk4__DOT__p
                      , '#',10,(IData)(vlSelfRef.tb_a2o_loader__DOT__pg_len)
                      , '#',10,__Vtask_tb_a2o_loader__DOT__check_desc__53__egl.at(__Vtask_tb_a2o_loader__DOT__check_desc__53__unnamedblk4__DOT__p));
        __Vtask_tb_a2o_loader__DOT__chk__56__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__pg_len) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__53__egl.at(__Vtask_tb_a2o_loader__DOT__check_desc__53__unnamedblk4__DOT__p));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__56__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__56__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__57__what
                      ,"pg%0d count=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__53__unnamedblk4__DOT__p
                      , '#',4,(IData)(vlSelfRef.tb_a2o_loader__DOT__pg_count)
                      , '#',4,__Vtask_tb_a2o_loader__DOT__check_desc__53__egc.at(__Vtask_tb_a2o_loader__DOT__check_desc__53__unnamedblk4__DOT__p));
        __Vtask_tb_a2o_loader__DOT__chk__57__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__pg_count) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__53__egc.at(__Vtask_tb_a2o_loader__DOT__check_desc__53__unnamedblk4__DOT__p));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__57__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__57__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__check_desc__53__unnamedblk4__DOT__p 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__check_desc__53__unnamedblk4__DOT__p);
    }
    __Vtask_tb_a2o_loader__DOT__check_desc__53__unnamedblk5__DOT__c = 0U;
    __Vtask_tb_a2o_loader__DOT__check_desc__53__unnamedblk5__DOT__c = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__check_desc__53__unnamedblk5__DOT__c, __Vtask_tb_a2o_loader__DOT__check_desc__53__nc)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             134);
        vlSelfRef.tb_a2o_loader__DOT__cmd_idx = (0x0000007fU 
                                                 & __Vtask_tb_a2o_loader__DOT__check_desc__53__unnamedblk5__DOT__c);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             135);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             135);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__58__what
                      ,"cmd%0d key=%02x exp %02x",3
                      , '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__53__unnamedblk5__DOT__c
                      , '#',7,(IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_key)
                      , '#',7,__Vtask_tb_a2o_loader__DOT__check_desc__53__ek.at(__Vtask_tb_a2o_loader__DOT__check_desc__53__unnamedblk5__DOT__c));
        __Vtask_tb_a2o_loader__DOT__chk__58__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_key) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__53__ek.at(__Vtask_tb_a2o_loader__DOT__check_desc__53__unnamedblk5__DOT__c));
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
                      ,"cmd%0d off=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__53__unnamedblk5__DOT__c
                      , '#',10,(IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_off)
                      , '#',10,__Vtask_tb_a2o_loader__DOT__check_desc__53__eo.at(__Vtask_tb_a2o_loader__DOT__check_desc__53__unnamedblk5__DOT__c));
        __Vtask_tb_a2o_loader__DOT__chk__59__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_off) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__53__eo.at(__Vtask_tb_a2o_loader__DOT__check_desc__53__unnamedblk5__DOT__c));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__59__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__59__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__60__what
                      ,"cmd%0d len=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__53__unnamedblk5__DOT__c
                      , '#',5,(IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_len)
                      , '#',5,__Vtask_tb_a2o_loader__DOT__check_desc__53__el.at(__Vtask_tb_a2o_loader__DOT__check_desc__53__unnamedblk5__DOT__c));
        __Vtask_tb_a2o_loader__DOT__chk__60__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_len) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__53__el.at(__Vtask_tb_a2o_loader__DOT__check_desc__53__unnamedblk5__DOT__c));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__60__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__60__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__check_desc__53__unnamedblk5__DOT__c 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__check_desc__53__unnamedblk5__DOT__c);
    }
    __Vtask_tb_a2o_loader__DOT__readback__61__n = 0x0000006dU;
    __Vtask_tb_a2o_loader__DOT__readback__61__unnamedblk3__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__readback__61__unnamedblk3__DOT__i = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__readback__61__unnamedblk3__DOT__i, __Vtask_tb_a2o_loader__DOT__readback__61__n)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             108);
        vlSelfRef.tb_a2o_loader__DOT__byte_addr = (0x000001ffU 
                                                   & __Vtask_tb_a2o_loader__DOT__readback__61__unnamedblk3__DOT__i);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             110);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             111);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__62__what
                      ,"byte[%0d]=%02x expected %02x",3
                      , '~',32,__Vtask_tb_a2o_loader__DOT__readback__61__unnamedblk3__DOT__i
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
                                            & __Vtask_tb_a2o_loader__DOT__readback__61__unnamedblk3__DOT__i))
                                ? vlSelfRef.tb_a2o_loader__DOT__img
                               [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__61__unnamedblk3__DOT__i)]
                                : 0U));
        __Vtask_tb_a2o_loader__DOT__chk__62__cond = 
            ((0x000000ffU & ((0U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                              ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                 >> 0x00000018U) : 
                             ((1U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                               ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                  >> 0x00000010U) : 
                              ((2U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                   >> 8U) : vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q)))) 
             == ((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__61__unnamedblk3__DOT__i))
                  ? vlSelfRef.tb_a2o_loader__DOT__img
                 [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__61__unnamedblk3__DOT__i)]
                  : 0U));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__62__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__62__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__readback__61__unnamedblk3__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__readback__61__unnamedblk3__DOT__i);
    }
    VL_WRITEF_NX("TB: T3b regr (2+9 cmds) done\n",0);
    __Vtask_tb_a2o_loader__DOT__load_ok__63__n = 0x0000013cU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_ok__63__path = "verilog/tb/a2o_vec/maxcnt.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__64__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_ok__63__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__64__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__64__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__64__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__64__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__64__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__64__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__64__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__64__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__65__n = __Vtask_tb_a2o_loader__DOT__load_ok__63__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         87);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__65__n;
    __Vtask_tb_a2o_loader__DOT__dma__66__n = __Vtask_tb_a2o_loader__DOT__load_ok__63__n;
    __Vtask_tb_a2o_loader__DOT__dma__66__nw = VL_DIVS_III(32, 
                                                          ((IData)(3U) 
                                                           + __Vtask_tb_a2o_loader__DOT__dma__66__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__66__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__66__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__66__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__66__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             77);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__66__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__66__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__66__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__66__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__66__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__66__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__66__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__66__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__66__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             81);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__66__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__66__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__wait_valid__67__timeout_us = 0x000001f4U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__67__expect_v = 1U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__67__t = 0U;
    while ((((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
             != (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__67__expect_v)) 
            & VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__wait_valid__67__t, 
                         VL_MULS_III(32, (IData)(0x000003e8U), __Vtask_tb_a2o_loader__DOT__wait_valid__67__timeout_us)))) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             94);
        __Vtask_tb_a2o_loader__DOT__wait_valid__67__t 
            = ((IData)(0x00000046U) + __Vtask_tb_a2o_loader__DOT__wait_valid__67__t);
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__68__what
                  ,"profile_valid=%0b expected %0b",2
                  , '#',1,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid
                  , '#',1,(IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__67__expect_v));
    __Vtask_tb_a2o_loader__DOT__chk__68__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
                                                 == (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__67__expect_v));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__68__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__68__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__settle__69__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__69__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__69__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             103);
        __Vtask_tb_a2o_loader__DOT__settle__69__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__69__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    __Vtask_tb_a2o_loader__DOT__check_desc__70__el 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__MAXCNT_LEN);
    __Vtask_tb_a2o_loader__DOT__check_desc__70__eo 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__MAXCNT_OFF);
    __Vtask_tb_a2o_loader__DOT__check_desc__70__ek 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__MAXCNT_KEY);
    __Vtask_tb_a2o_loader__DOT__check_desc__70__egc 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__MAXCNT_PGC);
    __Vtask_tb_a2o_loader__DOT__check_desc__70__egl 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__MAXCNT_PGL);
    __Vtask_tb_a2o_loader__DOT__check_desc__70__egs 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__MAXCNT_PGS);
    __Vtask_tb_a2o_loader__DOT__check_desc__70__nc = 0x00000048U;
    __Vtask_tb_a2o_loader__DOT__check_desc__70__np = 8U;
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__71__what
                  ,"page_count=%0d exp %0d",2, '#',4,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_pages
                  , '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__70__np);
    __Vtask_tb_a2o_loader__DOT__chk__71__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_pages) 
                                                 == 
                                                 (0x0000000fU 
                                                  & __Vtask_tb_a2o_loader__DOT__check_desc__70__np));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__71__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__71__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__check_desc__70__unnamedblk4__DOT__p = 0U;
    __Vtask_tb_a2o_loader__DOT__check_desc__70__unnamedblk4__DOT__p = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__check_desc__70__unnamedblk4__DOT__p, __Vtask_tb_a2o_loader__DOT__check_desc__70__np)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             127);
        vlSelfRef.tb_a2o_loader__DOT__pg_idx = (7U 
                                                & __Vtask_tb_a2o_loader__DOT__check_desc__70__unnamedblk4__DOT__p);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             128);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             128);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__72__what
                      ,"pg%0d start=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__70__unnamedblk4__DOT__p
                      , '#',10,(IData)(vlSelfRef.tb_a2o_loader__DOT__pg_start)
                      , '#',10,__Vtask_tb_a2o_loader__DOT__check_desc__70__egs.at(__Vtask_tb_a2o_loader__DOT__check_desc__70__unnamedblk4__DOT__p));
        __Vtask_tb_a2o_loader__DOT__chk__72__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__pg_start) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__70__egs.at(__Vtask_tb_a2o_loader__DOT__check_desc__70__unnamedblk4__DOT__p));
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
                      ,"pg%0d len=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__70__unnamedblk4__DOT__p
                      , '#',10,(IData)(vlSelfRef.tb_a2o_loader__DOT__pg_len)
                      , '#',10,__Vtask_tb_a2o_loader__DOT__check_desc__70__egl.at(__Vtask_tb_a2o_loader__DOT__check_desc__70__unnamedblk4__DOT__p));
        __Vtask_tb_a2o_loader__DOT__chk__73__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__pg_len) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__70__egl.at(__Vtask_tb_a2o_loader__DOT__check_desc__70__unnamedblk4__DOT__p));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__73__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__73__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__74__what
                      ,"pg%0d count=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__70__unnamedblk4__DOT__p
                      , '#',4,(IData)(vlSelfRef.tb_a2o_loader__DOT__pg_count)
                      , '#',4,__Vtask_tb_a2o_loader__DOT__check_desc__70__egc.at(__Vtask_tb_a2o_loader__DOT__check_desc__70__unnamedblk4__DOT__p));
        __Vtask_tb_a2o_loader__DOT__chk__74__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__pg_count) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__70__egc.at(__Vtask_tb_a2o_loader__DOT__check_desc__70__unnamedblk4__DOT__p));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__74__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__74__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__check_desc__70__unnamedblk4__DOT__p 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__check_desc__70__unnamedblk4__DOT__p);
    }
    __Vtask_tb_a2o_loader__DOT__check_desc__70__unnamedblk5__DOT__c = 0U;
    __Vtask_tb_a2o_loader__DOT__check_desc__70__unnamedblk5__DOT__c = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__check_desc__70__unnamedblk5__DOT__c, __Vtask_tb_a2o_loader__DOT__check_desc__70__nc)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             134);
        vlSelfRef.tb_a2o_loader__DOT__cmd_idx = (0x0000007fU 
                                                 & __Vtask_tb_a2o_loader__DOT__check_desc__70__unnamedblk5__DOT__c);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             135);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             135);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__75__what
                      ,"cmd%0d key=%02x exp %02x",3
                      , '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__70__unnamedblk5__DOT__c
                      , '#',7,(IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_key)
                      , '#',7,__Vtask_tb_a2o_loader__DOT__check_desc__70__ek.at(__Vtask_tb_a2o_loader__DOT__check_desc__70__unnamedblk5__DOT__c));
        __Vtask_tb_a2o_loader__DOT__chk__75__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_key) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__70__ek.at(__Vtask_tb_a2o_loader__DOT__check_desc__70__unnamedblk5__DOT__c));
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
                      ,"cmd%0d off=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__70__unnamedblk5__DOT__c
                      , '#',10,(IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_off)
                      , '#',10,__Vtask_tb_a2o_loader__DOT__check_desc__70__eo.at(__Vtask_tb_a2o_loader__DOT__check_desc__70__unnamedblk5__DOT__c));
        __Vtask_tb_a2o_loader__DOT__chk__76__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_off) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__70__eo.at(__Vtask_tb_a2o_loader__DOT__check_desc__70__unnamedblk5__DOT__c));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__76__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__76__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__77__what
                      ,"cmd%0d len=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__70__unnamedblk5__DOT__c
                      , '#',5,(IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_len)
                      , '#',5,__Vtask_tb_a2o_loader__DOT__check_desc__70__el.at(__Vtask_tb_a2o_loader__DOT__check_desc__70__unnamedblk5__DOT__c));
        __Vtask_tb_a2o_loader__DOT__chk__77__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_len) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__70__el.at(__Vtask_tb_a2o_loader__DOT__check_desc__70__unnamedblk5__DOT__c));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__77__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__77__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__check_desc__70__unnamedblk5__DOT__c 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__check_desc__70__unnamedblk5__DOT__c);
    }
    __Vtask_tb_a2o_loader__DOT__readback__78__n = 0x0000013cU;
    __Vtask_tb_a2o_loader__DOT__readback__78__unnamedblk3__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__readback__78__unnamedblk3__DOT__i = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__readback__78__unnamedblk3__DOT__i, __Vtask_tb_a2o_loader__DOT__readback__78__n)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             108);
        vlSelfRef.tb_a2o_loader__DOT__byte_addr = (0x000001ffU 
                                                   & __Vtask_tb_a2o_loader__DOT__readback__78__unnamedblk3__DOT__i);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             110);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             111);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__79__what
                      ,"byte[%0d]=%02x expected %02x",3
                      , '~',32,__Vtask_tb_a2o_loader__DOT__readback__78__unnamedblk3__DOT__i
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
                                            & __Vtask_tb_a2o_loader__DOT__readback__78__unnamedblk3__DOT__i))
                                ? vlSelfRef.tb_a2o_loader__DOT__img
                               [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__78__unnamedblk3__DOT__i)]
                                : 0U));
        __Vtask_tb_a2o_loader__DOT__chk__79__cond = 
            ((0x000000ffU & ((0U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                              ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                 >> 0x00000018U) : 
                             ((1U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                               ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                  >> 0x00000010U) : 
                              ((2U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                   >> 8U) : vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q)))) 
             == ((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__78__unnamedblk3__DOT__i))
                  ? vlSelfRef.tb_a2o_loader__DOT__img
                 [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__78__unnamedblk3__DOT__i)]
                  : 0U));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__79__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__79__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__readback__78__unnamedblk3__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__readback__78__unnamedblk3__DOT__i);
    }
    VL_WRITEF_NX("TB: T4 maxcnt done\n",0);
    __Vtask_tb_a2o_loader__DOT__load_ok__80__n = 0x000001c8U;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_ok__80__path = "verilog/tb/a2o_vec/maxstr.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__81__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_ok__80__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__81__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__81__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__81__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__81__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__81__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__81__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__81__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__81__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__82__n = __Vtask_tb_a2o_loader__DOT__load_ok__80__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         87);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__82__n;
    __Vtask_tb_a2o_loader__DOT__dma__83__n = __Vtask_tb_a2o_loader__DOT__load_ok__80__n;
    __Vtask_tb_a2o_loader__DOT__dma__83__nw = VL_DIVS_III(32, 
                                                          ((IData)(3U) 
                                                           + __Vtask_tb_a2o_loader__DOT__dma__83__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__83__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__83__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__83__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__83__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             77);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__83__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__83__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__83__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__83__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__83__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__83__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__83__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__83__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__83__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             81);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__83__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__83__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__wait_valid__84__timeout_us = 0x000001f4U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__84__expect_v = 1U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__84__t = 0U;
    while ((((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
             != (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__84__expect_v)) 
            & VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__wait_valid__84__t, 
                         VL_MULS_III(32, (IData)(0x000003e8U), __Vtask_tb_a2o_loader__DOT__wait_valid__84__timeout_us)))) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             94);
        __Vtask_tb_a2o_loader__DOT__wait_valid__84__t 
            = ((IData)(0x00000046U) + __Vtask_tb_a2o_loader__DOT__wait_valid__84__t);
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__85__what
                  ,"profile_valid=%0b expected %0b",2
                  , '#',1,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid
                  , '#',1,(IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__84__expect_v));
    __Vtask_tb_a2o_loader__DOT__chk__85__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
                                                 == (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__84__expect_v));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__85__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__85__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__settle__86__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__86__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__86__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             103);
        __Vtask_tb_a2o_loader__DOT__settle__86__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__86__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    __Vtask_tb_a2o_loader__DOT__check_desc__87__el 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__MAXSTR_LEN);
    __Vtask_tb_a2o_loader__DOT__check_desc__87__eo 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__MAXSTR_OFF);
    __Vtask_tb_a2o_loader__DOT__check_desc__87__ek 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__MAXSTR_KEY);
    __Vtask_tb_a2o_loader__DOT__check_desc__87__egc 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__MAXSTR_PGC);
    __Vtask_tb_a2o_loader__DOT__check_desc__87__egl 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__MAXSTR_PGL);
    __Vtask_tb_a2o_loader__DOT__check_desc__87__egs 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__MAXSTR_PGS);
    __Vtask_tb_a2o_loader__DOT__check_desc__87__nc = 0x00000014U;
    __Vtask_tb_a2o_loader__DOT__check_desc__87__np = 4U;
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__88__what
                  ,"page_count=%0d exp %0d",2, '#',4,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_pages
                  , '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__87__np);
    __Vtask_tb_a2o_loader__DOT__chk__88__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_pages) 
                                                 == 
                                                 (0x0000000fU 
                                                  & __Vtask_tb_a2o_loader__DOT__check_desc__87__np));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__88__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__88__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__check_desc__87__unnamedblk4__DOT__p = 0U;
    __Vtask_tb_a2o_loader__DOT__check_desc__87__unnamedblk4__DOT__p = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__check_desc__87__unnamedblk4__DOT__p, __Vtask_tb_a2o_loader__DOT__check_desc__87__np)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             127);
        vlSelfRef.tb_a2o_loader__DOT__pg_idx = (7U 
                                                & __Vtask_tb_a2o_loader__DOT__check_desc__87__unnamedblk4__DOT__p);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             128);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             128);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__89__what
                      ,"pg%0d start=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__87__unnamedblk4__DOT__p
                      , '#',10,(IData)(vlSelfRef.tb_a2o_loader__DOT__pg_start)
                      , '#',10,__Vtask_tb_a2o_loader__DOT__check_desc__87__egs.at(__Vtask_tb_a2o_loader__DOT__check_desc__87__unnamedblk4__DOT__p));
        __Vtask_tb_a2o_loader__DOT__chk__89__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__pg_start) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__87__egs.at(__Vtask_tb_a2o_loader__DOT__check_desc__87__unnamedblk4__DOT__p));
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
                      ,"pg%0d len=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__87__unnamedblk4__DOT__p
                      , '#',10,(IData)(vlSelfRef.tb_a2o_loader__DOT__pg_len)
                      , '#',10,__Vtask_tb_a2o_loader__DOT__check_desc__87__egl.at(__Vtask_tb_a2o_loader__DOT__check_desc__87__unnamedblk4__DOT__p));
        __Vtask_tb_a2o_loader__DOT__chk__90__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__pg_len) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__87__egl.at(__Vtask_tb_a2o_loader__DOT__check_desc__87__unnamedblk4__DOT__p));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__90__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__90__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__91__what
                      ,"pg%0d count=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__87__unnamedblk4__DOT__p
                      , '#',4,(IData)(vlSelfRef.tb_a2o_loader__DOT__pg_count)
                      , '#',4,__Vtask_tb_a2o_loader__DOT__check_desc__87__egc.at(__Vtask_tb_a2o_loader__DOT__check_desc__87__unnamedblk4__DOT__p));
        __Vtask_tb_a2o_loader__DOT__chk__91__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__pg_count) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__87__egc.at(__Vtask_tb_a2o_loader__DOT__check_desc__87__unnamedblk4__DOT__p));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__91__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__91__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__check_desc__87__unnamedblk4__DOT__p 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__check_desc__87__unnamedblk4__DOT__p);
    }
    __Vtask_tb_a2o_loader__DOT__check_desc__87__unnamedblk5__DOT__c = 0U;
    __Vtask_tb_a2o_loader__DOT__check_desc__87__unnamedblk5__DOT__c = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__check_desc__87__unnamedblk5__DOT__c, __Vtask_tb_a2o_loader__DOT__check_desc__87__nc)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             134);
        vlSelfRef.tb_a2o_loader__DOT__cmd_idx = (0x0000007fU 
                                                 & __Vtask_tb_a2o_loader__DOT__check_desc__87__unnamedblk5__DOT__c);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             135);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             135);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__92__what
                      ,"cmd%0d key=%02x exp %02x",3
                      , '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__87__unnamedblk5__DOT__c
                      , '#',7,(IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_key)
                      , '#',7,__Vtask_tb_a2o_loader__DOT__check_desc__87__ek.at(__Vtask_tb_a2o_loader__DOT__check_desc__87__unnamedblk5__DOT__c));
        __Vtask_tb_a2o_loader__DOT__chk__92__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_key) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__87__ek.at(__Vtask_tb_a2o_loader__DOT__check_desc__87__unnamedblk5__DOT__c));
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
                      ,"cmd%0d off=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__87__unnamedblk5__DOT__c
                      , '#',10,(IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_off)
                      , '#',10,__Vtask_tb_a2o_loader__DOT__check_desc__87__eo.at(__Vtask_tb_a2o_loader__DOT__check_desc__87__unnamedblk5__DOT__c));
        __Vtask_tb_a2o_loader__DOT__chk__93__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_off) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__87__eo.at(__Vtask_tb_a2o_loader__DOT__check_desc__87__unnamedblk5__DOT__c));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__93__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__93__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__94__what
                      ,"cmd%0d len=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__87__unnamedblk5__DOT__c
                      , '#',5,(IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_len)
                      , '#',5,__Vtask_tb_a2o_loader__DOT__check_desc__87__el.at(__Vtask_tb_a2o_loader__DOT__check_desc__87__unnamedblk5__DOT__c));
        __Vtask_tb_a2o_loader__DOT__chk__94__cond = 
            ((IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_len) 
             == __Vtask_tb_a2o_loader__DOT__check_desc__87__el.at(__Vtask_tb_a2o_loader__DOT__check_desc__87__unnamedblk5__DOT__c));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__94__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__94__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__check_desc__87__unnamedblk5__DOT__c 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__check_desc__87__unnamedblk5__DOT__c);
    }
    __Vtask_tb_a2o_loader__DOT__readback__95__n = 0x000001c8U;
    __Vtask_tb_a2o_loader__DOT__readback__95__unnamedblk3__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__readback__95__unnamedblk3__DOT__i = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__readback__95__unnamedblk3__DOT__i, __Vtask_tb_a2o_loader__DOT__readback__95__n)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             108);
        vlSelfRef.tb_a2o_loader__DOT__byte_addr = (0x000001ffU 
                                                   & __Vtask_tb_a2o_loader__DOT__readback__95__unnamedblk3__DOT__i);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             110);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             111);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__96__what
                      ,"byte[%0d]=%02x expected %02x",3
                      , '~',32,__Vtask_tb_a2o_loader__DOT__readback__95__unnamedblk3__DOT__i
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
                                            & __Vtask_tb_a2o_loader__DOT__readback__95__unnamedblk3__DOT__i))
                                ? vlSelfRef.tb_a2o_loader__DOT__img
                               [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__95__unnamedblk3__DOT__i)]
                                : 0U));
        __Vtask_tb_a2o_loader__DOT__chk__96__cond = 
            ((0x000000ffU & ((0U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                              ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                 >> 0x00000018U) : 
                             ((1U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                               ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                  >> 0x00000010U) : 
                              ((2U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                   >> 8U) : vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q)))) 
             == ((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__95__unnamedblk3__DOT__i))
                  ? vlSelfRef.tb_a2o_loader__DOT__img
                 [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__95__unnamedblk3__DOT__i)]
                  : 0U));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__96__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__96__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__readback__95__unnamedblk3__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__readback__95__unnamedblk3__DOT__i);
    }
    VL_WRITEF_NX("TB: T5 maxstr done\n",0);
    __Vtask_tb_a2o_loader__DOT__load_ok__97__n = 0x00000200U;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_ok__97__path = "verilog/tb/a2o_vec/exact512.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__98__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_ok__97__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__98__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__98__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__98__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__98__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__98__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__98__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__98__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__98__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__99__n = __Vtask_tb_a2o_loader__DOT__load_ok__97__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         87);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__99__n;
    __Vtask_tb_a2o_loader__DOT__dma__100__n = __Vtask_tb_a2o_loader__DOT__load_ok__97__n;
    __Vtask_tb_a2o_loader__DOT__dma__100__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__100__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__100__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__100__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__100__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__100__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             77);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__100__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__100__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__100__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__100__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__100__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__100__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__100__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__100__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__100__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             81);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__100__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__100__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__wait_valid__101__timeout_us = 0x000001f4U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__101__expect_v = 1U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__101__t = 0U;
    while ((((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
             != (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__101__expect_v)) 
            & VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__wait_valid__101__t, 
                         VL_MULS_III(32, (IData)(0x000003e8U), __Vtask_tb_a2o_loader__DOT__wait_valid__101__timeout_us)))) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             94);
        __Vtask_tb_a2o_loader__DOT__wait_valid__101__t 
            = ((IData)(0x00000046U) + __Vtask_tb_a2o_loader__DOT__wait_valid__101__t);
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__102__what
                  ,"profile_valid=%0b expected %0b",2
                  , '#',1,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid
                  , '#',1,(IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__101__expect_v));
    __Vtask_tb_a2o_loader__DOT__chk__102__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__101__expect_v));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__102__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__102__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__settle__103__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__103__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__103__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             103);
        __Vtask_tb_a2o_loader__DOT__settle__103__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__103__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    __Vtask_tb_a2o_loader__DOT__check_desc__104__el 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__EXACT512_LEN);
    __Vtask_tb_a2o_loader__DOT__check_desc__104__eo 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__EXACT512_OFF);
    __Vtask_tb_a2o_loader__DOT__check_desc__104__ek 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__EXACT512_KEY);
    __Vtask_tb_a2o_loader__DOT__check_desc__104__egc 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__EXACT512_PGC);
    __Vtask_tb_a2o_loader__DOT__check_desc__104__egl 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__EXACT512_PGL);
    __Vtask_tb_a2o_loader__DOT__check_desc__104__egs 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__EXACT512_PGS);
    __Vtask_tb_a2o_loader__DOT__check_desc__104__nc = 0x00000018U;
    __Vtask_tb_a2o_loader__DOT__check_desc__104__np = 3U;
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__105__what
                  ,"page_count=%0d exp %0d",2, '#',4,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_pages
                  , '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__104__np);
    __Vtask_tb_a2o_loader__DOT__chk__105__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_pages) 
                                                  == 
                                                  (0x0000000fU 
                                                   & __Vtask_tb_a2o_loader__DOT__check_desc__104__np));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__105__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__105__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__check_desc__104__unnamedblk4__DOT__p = 0U;
    __Vtask_tb_a2o_loader__DOT__check_desc__104__unnamedblk4__DOT__p = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__check_desc__104__unnamedblk4__DOT__p, __Vtask_tb_a2o_loader__DOT__check_desc__104__np)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             127);
        vlSelfRef.tb_a2o_loader__DOT__pg_idx = (7U 
                                                & __Vtask_tb_a2o_loader__DOT__check_desc__104__unnamedblk4__DOT__p);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             128);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             128);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__106__what
                      ,"pg%0d start=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__104__unnamedblk4__DOT__p
                      , '#',10,(IData)(vlSelfRef.tb_a2o_loader__DOT__pg_start)
                      , '#',10,__Vtask_tb_a2o_loader__DOT__check_desc__104__egs.at(__Vtask_tb_a2o_loader__DOT__check_desc__104__unnamedblk4__DOT__p));
        __Vtask_tb_a2o_loader__DOT__chk__106__cond 
            = ((IData)(vlSelfRef.tb_a2o_loader__DOT__pg_start) 
               == __Vtask_tb_a2o_loader__DOT__check_desc__104__egs.at(__Vtask_tb_a2o_loader__DOT__check_desc__104__unnamedblk4__DOT__p));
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
                      ,"pg%0d len=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__104__unnamedblk4__DOT__p
                      , '#',10,(IData)(vlSelfRef.tb_a2o_loader__DOT__pg_len)
                      , '#',10,__Vtask_tb_a2o_loader__DOT__check_desc__104__egl.at(__Vtask_tb_a2o_loader__DOT__check_desc__104__unnamedblk4__DOT__p));
        __Vtask_tb_a2o_loader__DOT__chk__107__cond 
            = ((IData)(vlSelfRef.tb_a2o_loader__DOT__pg_len) 
               == __Vtask_tb_a2o_loader__DOT__check_desc__104__egl.at(__Vtask_tb_a2o_loader__DOT__check_desc__104__unnamedblk4__DOT__p));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__107__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__107__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__108__what
                      ,"pg%0d count=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__104__unnamedblk4__DOT__p
                      , '#',4,(IData)(vlSelfRef.tb_a2o_loader__DOT__pg_count)
                      , '#',4,__Vtask_tb_a2o_loader__DOT__check_desc__104__egc.at(__Vtask_tb_a2o_loader__DOT__check_desc__104__unnamedblk4__DOT__p));
        __Vtask_tb_a2o_loader__DOT__chk__108__cond 
            = ((IData)(vlSelfRef.tb_a2o_loader__DOT__pg_count) 
               == __Vtask_tb_a2o_loader__DOT__check_desc__104__egc.at(__Vtask_tb_a2o_loader__DOT__check_desc__104__unnamedblk4__DOT__p));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__108__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__108__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__check_desc__104__unnamedblk4__DOT__p 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__check_desc__104__unnamedblk4__DOT__p);
    }
    __Vtask_tb_a2o_loader__DOT__check_desc__104__unnamedblk5__DOT__c = 0U;
    __Vtask_tb_a2o_loader__DOT__check_desc__104__unnamedblk5__DOT__c = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__check_desc__104__unnamedblk5__DOT__c, __Vtask_tb_a2o_loader__DOT__check_desc__104__nc)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             134);
        vlSelfRef.tb_a2o_loader__DOT__cmd_idx = (0x0000007fU 
                                                 & __Vtask_tb_a2o_loader__DOT__check_desc__104__unnamedblk5__DOT__c);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             135);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             135);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__109__what
                      ,"cmd%0d key=%02x exp %02x",3
                      , '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__104__unnamedblk5__DOT__c
                      , '#',7,(IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_key)
                      , '#',7,__Vtask_tb_a2o_loader__DOT__check_desc__104__ek.at(__Vtask_tb_a2o_loader__DOT__check_desc__104__unnamedblk5__DOT__c));
        __Vtask_tb_a2o_loader__DOT__chk__109__cond 
            = ((IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_key) 
               == __Vtask_tb_a2o_loader__DOT__check_desc__104__ek.at(__Vtask_tb_a2o_loader__DOT__check_desc__104__unnamedblk5__DOT__c));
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
                      ,"cmd%0d off=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__104__unnamedblk5__DOT__c
                      , '#',10,(IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_off)
                      , '#',10,__Vtask_tb_a2o_loader__DOT__check_desc__104__eo.at(__Vtask_tb_a2o_loader__DOT__check_desc__104__unnamedblk5__DOT__c));
        __Vtask_tb_a2o_loader__DOT__chk__110__cond 
            = ((IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_off) 
               == __Vtask_tb_a2o_loader__DOT__check_desc__104__eo.at(__Vtask_tb_a2o_loader__DOT__check_desc__104__unnamedblk5__DOT__c));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__110__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__110__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__111__what
                      ,"cmd%0d len=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__104__unnamedblk5__DOT__c
                      , '#',5,(IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_len)
                      , '#',5,__Vtask_tb_a2o_loader__DOT__check_desc__104__el.at(__Vtask_tb_a2o_loader__DOT__check_desc__104__unnamedblk5__DOT__c));
        __Vtask_tb_a2o_loader__DOT__chk__111__cond 
            = ((IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_len) 
               == __Vtask_tb_a2o_loader__DOT__check_desc__104__el.at(__Vtask_tb_a2o_loader__DOT__check_desc__104__unnamedblk5__DOT__c));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__111__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__111__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__check_desc__104__unnamedblk5__DOT__c 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__check_desc__104__unnamedblk5__DOT__c);
    }
    __Vtask_tb_a2o_loader__DOT__readback__112__n = 0x00000200U;
    __Vtask_tb_a2o_loader__DOT__readback__112__unnamedblk3__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__readback__112__unnamedblk3__DOT__i = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__readback__112__unnamedblk3__DOT__i, __Vtask_tb_a2o_loader__DOT__readback__112__n)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             108);
        vlSelfRef.tb_a2o_loader__DOT__byte_addr = (0x000001ffU 
                                                   & __Vtask_tb_a2o_loader__DOT__readback__112__unnamedblk3__DOT__i);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             110);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             111);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__113__what
                      ,"byte[%0d]=%02x expected %02x",3
                      , '~',32,__Vtask_tb_a2o_loader__DOT__readback__112__unnamedblk3__DOT__i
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
                                            & __Vtask_tb_a2o_loader__DOT__readback__112__unnamedblk3__DOT__i))
                                ? vlSelfRef.tb_a2o_loader__DOT__img
                               [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__112__unnamedblk3__DOT__i)]
                                : 0U));
        __Vtask_tb_a2o_loader__DOT__chk__113__cond 
            = ((0x000000ffU & ((0U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                   >> 0x00000018U) : 
                               ((1U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                 ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                    >> 0x00000010U)
                                 : ((2U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                     ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                        >> 8U) : vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q)))) 
               == ((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__112__unnamedblk3__DOT__i))
                    ? vlSelfRef.tb_a2o_loader__DOT__img
                   [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__112__unnamedblk3__DOT__i)]
                    : 0U));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__113__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__113__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__readback__112__unnamedblk3__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__readback__112__unnamedblk3__DOT__i);
    }
    VL_WRITEF_NX("TB: T6 exact512 done\n",0);
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__114__path = "verilog/tb/a2o_vec/exact513.hex"s;
    __Vtask_tb_a2o_loader__DOT__load_hex__114__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__114__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__114__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__114__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__114__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__114__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__114__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__114__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__115__n = 0x00000201U;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         87);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__115__n;
    __Vtask_tb_a2o_loader__DOT__dma__116__n = 0x00000201U;
    __Vtask_tb_a2o_loader__DOT__dma__116__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__116__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__116__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__116__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__116__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__116__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             77);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__116__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__116__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__116__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__116__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__116__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__116__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__116__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__116__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__116__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             81);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__116__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__116__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__117__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__117__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__117__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             103);
        __Vtask_tb_a2o_loader__DOT__settle__117__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__117__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__118__what = "513 kept previous profile"s;
    __Vtask_tb_a2o_loader__DOT__chk__118__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__118__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__118__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__119__what = "513 previous page count intact"s;
    __Vtask_tb_a2o_loader__DOT__chk__119__cond = (3U 
                                                  == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_pages));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__119__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__119__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_WRITEF_NX("TB: T6b exact513 done\n",0);
    __Vtask_tb_a2o_loader__DOT__set_size__120__n = 0x00000200U;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         87);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__120__n;
    __Vtask_tb_a2o_loader__DOT__dma__121__n = 0x00000200U;
    __Vtask_tb_a2o_loader__DOT__dma__121__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__121__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__121__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__121__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__121__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__121__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             77);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__121__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__121__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__121__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__121__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__121__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__121__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__121__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__121__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__121__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             81);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__121__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__121__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__wait_valid__122__timeout_us = 0x000001f4U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__122__expect_v = 1U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__122__t = 0U;
    while ((((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
             != (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__122__expect_v)) 
            & VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__wait_valid__122__t, 
                         VL_MULS_III(32, (IData)(0x000003e8U), __Vtask_tb_a2o_loader__DOT__wait_valid__122__timeout_us)))) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             94);
        __Vtask_tb_a2o_loader__DOT__wait_valid__122__t 
            = ((IData)(0x00000046U) + __Vtask_tb_a2o_loader__DOT__wait_valid__122__t);
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__123__what
                  ,"profile_valid=%0b expected %0b",2
                  , '#',1,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid
                  , '#',1,(IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__122__expect_v));
    __Vtask_tb_a2o_loader__DOT__chk__123__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__122__expect_v));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__123__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__123__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__settle__124__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__124__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__124__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             103);
        __Vtask_tb_a2o_loader__DOT__settle__124__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__124__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    __Vtask_tb_a2o_loader__DOT__load_reject__125__reason = 1U;
    __Vtask_tb_a2o_loader__DOT__load_reject__125__n = 0x0000000cU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__125__path = "verilog/tb/a2o_vec/badmagic.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__126__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__125__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__126__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__126__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__126__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__126__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__126__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__126__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__126__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__126__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__127__n = __Vtask_tb_a2o_loader__DOT__load_reject__125__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         87);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__127__n;
    __Vtask_tb_a2o_loader__DOT__dma__128__n = __Vtask_tb_a2o_loader__DOT__load_reject__125__n;
    __Vtask_tb_a2o_loader__DOT__dma__128__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__128__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__128__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__128__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__128__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__128__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             77);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__128__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__128__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__128__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__128__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__128__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__128__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__128__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__128__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__128__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             81);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__128__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__128__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__129__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__129__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__129__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             103);
        __Vtask_tb_a2o_loader__DOT__settle__129__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__129__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__130__what = "reject kept previous profile valid"s;
    __Vtask_tb_a2o_loader__DOT__chk__130__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__130__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__130__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__131__what
                  ,"reject_reason=%0d exp %0d",2, '#',3,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason
                  , '#',3,(IData)(__Vtask_tb_a2o_loader__DOT__load_reject__125__reason));
    __Vtask_tb_a2o_loader__DOT__chk__131__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__load_reject__125__reason));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__131__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__131__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__load_reject__132__reason = 1U;
    __Vtask_tb_a2o_loader__DOT__load_reject__132__n = 0x0000000cU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__132__path = "verilog/tb/a2o_vec/badver.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__133__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__132__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__133__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__133__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__133__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__133__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__133__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__133__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__133__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__133__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__134__n = __Vtask_tb_a2o_loader__DOT__load_reject__132__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         87);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__134__n;
    __Vtask_tb_a2o_loader__DOT__dma__135__n = __Vtask_tb_a2o_loader__DOT__load_reject__132__n;
    __Vtask_tb_a2o_loader__DOT__dma__135__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__135__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__135__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__135__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__135__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__135__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             77);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__135__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__135__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__135__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__135__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__135__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__135__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__135__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__135__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__135__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             81);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__135__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__135__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__136__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__136__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__136__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             103);
        __Vtask_tb_a2o_loader__DOT__settle__136__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__136__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__137__what = "reject kept previous profile valid"s;
    __Vtask_tb_a2o_loader__DOT__chk__137__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__137__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__137__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__138__what
                  ,"reject_reason=%0d exp %0d",2, '#',3,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason
                  , '#',3,(IData)(__Vtask_tb_a2o_loader__DOT__load_reject__132__reason));
    __Vtask_tb_a2o_loader__DOT__chk__138__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__load_reject__132__reason));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__138__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__138__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__load_reject__139__reason = 1U;
    __Vtask_tb_a2o_loader__DOT__load_reject__139__n = 0x0000000cU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__139__path = "verilog/tb/a2o_vec/pages0.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__140__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__139__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__140__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__140__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__140__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__140__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__140__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__140__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__140__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__140__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__141__n = __Vtask_tb_a2o_loader__DOT__load_reject__139__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         87);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__141__n;
    __Vtask_tb_a2o_loader__DOT__dma__142__n = __Vtask_tb_a2o_loader__DOT__load_reject__139__n;
    __Vtask_tb_a2o_loader__DOT__dma__142__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__142__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__142__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__142__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__142__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__142__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             77);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__142__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__142__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__142__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__142__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__142__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__142__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__142__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__142__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__142__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             81);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__142__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__142__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__143__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__143__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__143__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             103);
        __Vtask_tb_a2o_loader__DOT__settle__143__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__143__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__144__what = "reject kept previous profile valid"s;
    __Vtask_tb_a2o_loader__DOT__chk__144__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__144__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__144__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__145__what
                  ,"reject_reason=%0d exp %0d",2, '#',3,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason
                  , '#',3,(IData)(__Vtask_tb_a2o_loader__DOT__load_reject__139__reason));
    __Vtask_tb_a2o_loader__DOT__chk__145__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__load_reject__139__reason));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__145__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__145__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__load_reject__146__reason = 1U;
    __Vtask_tb_a2o_loader__DOT__load_reject__146__n = 0x0000000cU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__146__path = "verilog/tb/a2o_vec/pages9.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__147__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__146__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__147__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__147__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__147__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__147__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__147__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__147__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__147__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__147__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__148__n = __Vtask_tb_a2o_loader__DOT__load_reject__146__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         87);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__148__n;
    __Vtask_tb_a2o_loader__DOT__dma__149__n = __Vtask_tb_a2o_loader__DOT__load_reject__146__n;
    __Vtask_tb_a2o_loader__DOT__dma__149__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__149__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__149__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__149__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__149__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__149__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             77);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__149__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__149__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__149__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__149__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__149__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__149__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__149__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__149__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__149__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             81);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__149__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__149__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__150__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__150__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__150__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             103);
        __Vtask_tb_a2o_loader__DOT__settle__150__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__150__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__151__what = "reject kept previous profile valid"s;
    __Vtask_tb_a2o_loader__DOT__chk__151__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__151__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__151__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__152__what
                  ,"reject_reason=%0d exp %0d",2, '#',3,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason
                  , '#',3,(IData)(__Vtask_tb_a2o_loader__DOT__load_reject__146__reason));
    __Vtask_tb_a2o_loader__DOT__chk__152__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__load_reject__146__reason));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__152__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__152__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__load_reject__153__reason = 2U;
    __Vtask_tb_a2o_loader__DOT__load_reject__153__n = 0x0000000cU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__153__path = "verilog/tb/a2o_vec/nlen0.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__154__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__153__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__154__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__154__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__154__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__154__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__154__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__154__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__154__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__154__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__155__n = __Vtask_tb_a2o_loader__DOT__load_reject__153__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         87);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__155__n;
    __Vtask_tb_a2o_loader__DOT__dma__156__n = __Vtask_tb_a2o_loader__DOT__load_reject__153__n;
    __Vtask_tb_a2o_loader__DOT__dma__156__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__156__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__156__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__156__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__156__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__156__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             77);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__156__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__156__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__156__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__156__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__156__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__156__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__156__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__156__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__156__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             81);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__156__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__156__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__157__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__157__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__157__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             103);
        __Vtask_tb_a2o_loader__DOT__settle__157__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__157__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__158__what = "reject kept previous profile valid"s;
    __Vtask_tb_a2o_loader__DOT__chk__158__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__158__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__158__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__159__what
                  ,"reject_reason=%0d exp %0d",2, '#',3,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason
                  , '#',3,(IData)(__Vtask_tb_a2o_loader__DOT__load_reject__153__reason));
    __Vtask_tb_a2o_loader__DOT__chk__159__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__load_reject__153__reason));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__159__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__159__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__load_reject__160__reason = 2U;
    __Vtask_tb_a2o_loader__DOT__load_reject__160__n = 0x0000000cU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__160__path = "verilog/tb/a2o_vec/nlen17.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__161__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__160__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__161__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__161__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__161__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__161__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__161__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__161__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__161__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__161__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__162__n = __Vtask_tb_a2o_loader__DOT__load_reject__160__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         87);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__162__n;
    __Vtask_tb_a2o_loader__DOT__dma__163__n = __Vtask_tb_a2o_loader__DOT__load_reject__160__n;
    __Vtask_tb_a2o_loader__DOT__dma__163__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__163__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__163__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__163__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__163__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__163__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             77);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__163__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__163__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__163__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__163__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__163__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__163__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__163__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__163__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__163__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             81);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__163__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__163__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__164__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__164__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__164__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             103);
        __Vtask_tb_a2o_loader__DOT__settle__164__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__164__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__165__what = "reject kept previous profile valid"s;
    __Vtask_tb_a2o_loader__DOT__chk__165__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__165__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__165__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__166__what
                  ,"reject_reason=%0d exp %0d",2, '#',3,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason
                  , '#',3,(IData)(__Vtask_tb_a2o_loader__DOT__load_reject__160__reason));
    __Vtask_tb_a2o_loader__DOT__chk__166__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__load_reject__160__reason));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__166__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__166__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__load_reject__167__reason = 2U;
    __Vtask_tb_a2o_loader__DOT__load_reject__167__n = 0x0000000cU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__167__path = "verilog/tb/a2o_vec/cnt0.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__168__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__167__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__168__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__168__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__168__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__168__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__168__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__168__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__168__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__168__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__169__n = __Vtask_tb_a2o_loader__DOT__load_reject__167__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         87);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__169__n;
    __Vtask_tb_a2o_loader__DOT__dma__170__n = __Vtask_tb_a2o_loader__DOT__load_reject__167__n;
    __Vtask_tb_a2o_loader__DOT__dma__170__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__170__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__170__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__170__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__170__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__170__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             77);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__170__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__170__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__170__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__170__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__170__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__170__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__170__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__170__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__170__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             81);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__170__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__170__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__171__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__171__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__171__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             103);
        __Vtask_tb_a2o_loader__DOT__settle__171__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__171__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__172__what = "reject kept previous profile valid"s;
    __Vtask_tb_a2o_loader__DOT__chk__172__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__172__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__172__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__173__what
                  ,"reject_reason=%0d exp %0d",2, '#',3,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason
                  , '#',3,(IData)(__Vtask_tb_a2o_loader__DOT__load_reject__167__reason));
    __Vtask_tb_a2o_loader__DOT__chk__173__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__load_reject__167__reason));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__173__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__173__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__load_reject__174__reason = 2U;
    __Vtask_tb_a2o_loader__DOT__load_reject__174__n = 0x0000000cU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__174__path = "verilog/tb/a2o_vec/cnt10.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__175__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__174__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__175__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__175__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__175__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__175__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__175__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__175__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__175__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__175__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__176__n = __Vtask_tb_a2o_loader__DOT__load_reject__174__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         87);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__176__n;
    __Vtask_tb_a2o_loader__DOT__dma__177__n = __Vtask_tb_a2o_loader__DOT__load_reject__174__n;
    __Vtask_tb_a2o_loader__DOT__dma__177__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__177__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__177__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__177__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__177__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__177__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             77);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__177__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__177__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__177__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__177__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__177__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__177__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__177__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__177__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__177__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             81);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__177__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__177__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__178__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__178__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__178__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             103);
        __Vtask_tb_a2o_loader__DOT__settle__178__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__178__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__179__what = "reject kept previous profile valid"s;
    __Vtask_tb_a2o_loader__DOT__chk__179__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__179__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__179__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__180__what
                  ,"reject_reason=%0d exp %0d",2, '#',3,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason
                  , '#',3,(IData)(__Vtask_tb_a2o_loader__DOT__load_reject__174__reason));
    __Vtask_tb_a2o_loader__DOT__chk__180__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__load_reject__174__reason));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__180__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__180__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__load_reject__181__reason = 2U;
    __Vtask_tb_a2o_loader__DOT__load_reject__181__n = 0x0000000cU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__181__path = "verilog/tb/a2o_vec/klen0.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__182__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__181__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__182__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__182__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__182__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__182__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__182__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__182__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__182__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__182__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__183__n = __Vtask_tb_a2o_loader__DOT__load_reject__181__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         87);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__183__n;
    __Vtask_tb_a2o_loader__DOT__dma__184__n = __Vtask_tb_a2o_loader__DOT__load_reject__181__n;
    __Vtask_tb_a2o_loader__DOT__dma__184__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__184__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__184__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__184__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__184__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__184__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             77);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__184__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__184__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__184__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__184__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__184__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__184__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__184__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__184__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__184__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             81);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__184__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__184__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__185__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__185__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__185__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             103);
        __Vtask_tb_a2o_loader__DOT__settle__185__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__185__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__186__what = "reject kept previous profile valid"s;
    __Vtask_tb_a2o_loader__DOT__chk__186__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__186__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__186__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__187__what
                  ,"reject_reason=%0d exp %0d",2, '#',3,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason
                  , '#',3,(IData)(__Vtask_tb_a2o_loader__DOT__load_reject__181__reason));
    __Vtask_tb_a2o_loader__DOT__chk__187__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__load_reject__181__reason));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__187__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__187__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__load_reject__188__reason = 2U;
    __Vtask_tb_a2o_loader__DOT__load_reject__188__n = 0x0000000cU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__188__path = "verilog/tb/a2o_vec/klen9.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__189__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__188__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__189__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__189__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__189__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__189__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__189__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__189__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__189__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__189__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__190__n = __Vtask_tb_a2o_loader__DOT__load_reject__188__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         87);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__190__n;
    __Vtask_tb_a2o_loader__DOT__dma__191__n = __Vtask_tb_a2o_loader__DOT__load_reject__188__n;
    __Vtask_tb_a2o_loader__DOT__dma__191__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__191__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__191__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__191__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__191__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__191__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             77);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__191__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__191__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__191__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__191__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__191__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__191__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__191__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__191__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__191__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             81);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__191__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__191__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__192__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__192__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__192__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             103);
        __Vtask_tb_a2o_loader__DOT__settle__192__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__192__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__193__what = "reject kept previous profile valid"s;
    __Vtask_tb_a2o_loader__DOT__chk__193__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__193__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__193__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__194__what
                  ,"reject_reason=%0d exp %0d",2, '#',3,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason
                  , '#',3,(IData)(__Vtask_tb_a2o_loader__DOT__load_reject__188__reason));
    __Vtask_tb_a2o_loader__DOT__chk__194__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__load_reject__188__reason));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__194__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__194__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__load_reject__195__reason = 2U;
    __Vtask_tb_a2o_loader__DOT__load_reject__195__n = 0x0000000cU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__195__path = "verilog/tb/a2o_vec/klen2.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__196__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__195__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__196__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__196__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__196__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__196__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__196__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__196__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__196__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__196__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__197__n = __Vtask_tb_a2o_loader__DOT__load_reject__195__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         87);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__197__n;
    __Vtask_tb_a2o_loader__DOT__dma__198__n = __Vtask_tb_a2o_loader__DOT__load_reject__195__n;
    __Vtask_tb_a2o_loader__DOT__dma__198__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__198__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__198__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__198__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__198__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__198__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             77);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__198__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__198__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__198__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__198__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__198__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__198__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__198__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__198__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__198__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             81);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__198__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__198__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__199__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__199__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__199__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             103);
        __Vtask_tb_a2o_loader__DOT__settle__199__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__199__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__200__what = "reject kept previous profile valid"s;
    __Vtask_tb_a2o_loader__DOT__chk__200__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__200__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__200__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__201__what
                  ,"reject_reason=%0d exp %0d",2, '#',3,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason
                  , '#',3,(IData)(__Vtask_tb_a2o_loader__DOT__load_reject__195__reason));
    __Vtask_tb_a2o_loader__DOT__chk__201__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__load_reject__195__reason));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__201__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__201__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__load_reject__202__reason = 7U;
    __Vtask_tb_a2o_loader__DOT__load_reject__202__n = 0x0000000dU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__202__path = "verilog/tb/a2o_vec/klen3.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__203__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__202__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__203__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__203__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__203__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__203__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__203__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__203__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__203__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__203__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__204__n = __Vtask_tb_a2o_loader__DOT__load_reject__202__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         87);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__204__n;
    __Vtask_tb_a2o_loader__DOT__dma__205__n = __Vtask_tb_a2o_loader__DOT__load_reject__202__n;
    __Vtask_tb_a2o_loader__DOT__dma__205__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__205__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__205__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__205__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__205__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__205__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             77);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__205__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__205__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__205__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__205__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__205__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__205__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__205__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__205__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__205__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             81);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__205__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__205__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__206__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__206__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__206__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             103);
        __Vtask_tb_a2o_loader__DOT__settle__206__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__206__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__207__what = "reject kept previous profile valid"s;
    __Vtask_tb_a2o_loader__DOT__chk__207__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__207__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__207__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__208__what
                  ,"reject_reason=%0d exp %0d",2, '#',3,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason
                  , '#',3,(IData)(__Vtask_tb_a2o_loader__DOT__load_reject__202__reason));
    __Vtask_tb_a2o_loader__DOT__chk__208__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__load_reject__202__reason));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__208__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__208__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__load_reject__209__reason = 7U;
    __Vtask_tb_a2o_loader__DOT__load_reject__209__n = 0x0000000cU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__209__path = "verilog/tb/a2o_vec/klen8.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__210__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__209__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__210__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__210__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__210__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__210__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__210__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__210__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__210__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__210__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__211__n = __Vtask_tb_a2o_loader__DOT__load_reject__209__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         87);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__211__n;
    __Vtask_tb_a2o_loader__DOT__dma__212__n = __Vtask_tb_a2o_loader__DOT__load_reject__209__n;
    __Vtask_tb_a2o_loader__DOT__dma__212__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__212__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__212__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__212__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__212__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__212__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             77);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__212__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__212__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__212__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__212__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__212__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__212__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__212__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__212__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__212__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             81);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__212__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__212__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__213__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__213__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__213__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             103);
        __Vtask_tb_a2o_loader__DOT__settle__213__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__213__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__214__what = "reject kept previous profile valid"s;
    __Vtask_tb_a2o_loader__DOT__chk__214__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__214__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__214__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__215__what
                  ,"reject_reason=%0d exp %0d",2, '#',3,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason
                  , '#',3,(IData)(__Vtask_tb_a2o_loader__DOT__load_reject__209__reason));
    __Vtask_tb_a2o_loader__DOT__chk__215__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__load_reject__209__reason));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__215__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__215__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__load_reject__216__reason = 2U;
    __Vtask_tb_a2o_loader__DOT__load_reject__216__n = 0x0000000cU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__216__path = "verilog/tb/a2o_vec/llen0.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__217__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__216__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__217__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__217__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__217__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__217__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__217__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__217__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__217__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__217__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__218__n = __Vtask_tb_a2o_loader__DOT__load_reject__216__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         87);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__218__n;
    __Vtask_tb_a2o_loader__DOT__dma__219__n = __Vtask_tb_a2o_loader__DOT__load_reject__216__n;
    __Vtask_tb_a2o_loader__DOT__dma__219__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__219__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__219__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__219__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__219__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__219__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             77);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__219__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__219__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__219__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__219__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__219__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__219__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__219__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__219__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__219__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             81);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__219__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__219__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__220__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__220__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__220__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             103);
        __Vtask_tb_a2o_loader__DOT__settle__220__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__220__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__221__what = "reject kept previous profile valid"s;
    __Vtask_tb_a2o_loader__DOT__chk__221__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__221__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__221__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__222__what
                  ,"reject_reason=%0d exp %0d",2, '#',3,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason
                  , '#',3,(IData)(__Vtask_tb_a2o_loader__DOT__load_reject__216__reason));
    __Vtask_tb_a2o_loader__DOT__chk__222__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__load_reject__216__reason));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__222__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__222__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__load_reject__223__reason = 2U;
    __Vtask_tb_a2o_loader__DOT__load_reject__223__n = 0x0000000cU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__223__path = "verilog/tb/a2o_vec/llen17.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__224__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__223__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__224__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__224__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__224__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__224__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__224__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__224__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__224__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__224__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__225__n = __Vtask_tb_a2o_loader__DOT__load_reject__223__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         87);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__225__n;
    __Vtask_tb_a2o_loader__DOT__dma__226__n = __Vtask_tb_a2o_loader__DOT__load_reject__223__n;
    __Vtask_tb_a2o_loader__DOT__dma__226__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__226__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__226__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__226__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__226__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__226__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             77);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__226__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__226__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__226__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__226__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__226__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__226__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__226__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__226__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__226__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             81);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__226__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__226__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__227__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__227__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__227__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             103);
        __Vtask_tb_a2o_loader__DOT__settle__227__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__227__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__228__what = "reject kept previous profile valid"s;
    __Vtask_tb_a2o_loader__DOT__chk__228__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__228__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__228__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__229__what
                  ,"reject_reason=%0d exp %0d",2, '#',3,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason
                  , '#',3,(IData)(__Vtask_tb_a2o_loader__DOT__load_reject__223__reason));
    __Vtask_tb_a2o_loader__DOT__chk__229__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__load_reject__223__reason));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__229__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__229__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__load_reject__230__reason = 3U;
    __Vtask_tb_a2o_loader__DOT__load_reject__230__n = 0x0000000cU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__230__path = "verilog/tb/a2o_vec/badname.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__231__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__230__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__231__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__231__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__231__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__231__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__231__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__231__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__231__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__231__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__232__n = __Vtask_tb_a2o_loader__DOT__load_reject__230__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         87);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__232__n;
    __Vtask_tb_a2o_loader__DOT__dma__233__n = __Vtask_tb_a2o_loader__DOT__load_reject__230__n;
    __Vtask_tb_a2o_loader__DOT__dma__233__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__233__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__233__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__233__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__233__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__233__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             77);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__233__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__233__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__233__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__233__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__233__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__233__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__233__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__233__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__233__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             81);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__233__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__233__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__234__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__234__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__234__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             103);
        __Vtask_tb_a2o_loader__DOT__settle__234__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__234__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__235__what = "reject kept previous profile valid"s;
    __Vtask_tb_a2o_loader__DOT__chk__235__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__235__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__235__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__236__what
                  ,"reject_reason=%0d exp %0d",2, '#',3,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason
                  , '#',3,(IData)(__Vtask_tb_a2o_loader__DOT__load_reject__230__reason));
    __Vtask_tb_a2o_loader__DOT__chk__236__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__load_reject__230__reason));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__236__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__236__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__load_reject__237__reason = 3U;
    __Vtask_tb_a2o_loader__DOT__load_reject__237__n = 0x0000000cU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__237__path = "verilog/tb/a2o_vec/badlabel.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__238__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__237__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__238__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__238__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__238__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__238__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__238__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__238__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__238__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__238__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__239__n = __Vtask_tb_a2o_loader__DOT__load_reject__237__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         87);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__239__n;
    __Vtask_tb_a2o_loader__DOT__dma__240__n = __Vtask_tb_a2o_loader__DOT__load_reject__237__n;
    __Vtask_tb_a2o_loader__DOT__dma__240__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__240__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__240__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__240__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__240__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__240__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             77);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__240__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__240__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__240__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__240__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__240__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__240__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__240__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__240__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__240__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             81);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__240__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__240__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__241__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__241__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__241__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             103);
        __Vtask_tb_a2o_loader__DOT__settle__241__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__241__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__242__what = "reject kept previous profile valid"s;
    __Vtask_tb_a2o_loader__DOT__chk__242__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__242__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__242__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__243__what
                  ,"reject_reason=%0d exp %0d",2, '#',3,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason
                  , '#',3,(IData)(__Vtask_tb_a2o_loader__DOT__load_reject__237__reason));
    __Vtask_tb_a2o_loader__DOT__chk__243__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__load_reject__237__reason));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__243__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__243__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__load_reject__244__reason = 3U;
    __Vtask_tb_a2o_loader__DOT__load_reject__244__n = 0x0000000cU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__244__path = "verilog/tb/a2o_vec/keyhigh.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__245__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__244__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__245__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__245__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__245__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__245__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__245__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__245__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__245__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__245__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__246__n = __Vtask_tb_a2o_loader__DOT__load_reject__244__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         87);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__246__n;
    __Vtask_tb_a2o_loader__DOT__dma__247__n = __Vtask_tb_a2o_loader__DOT__load_reject__244__n;
    __Vtask_tb_a2o_loader__DOT__dma__247__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__247__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__247__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__247__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__247__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__247__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             77);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__247__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__247__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__247__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__247__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__247__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__247__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__247__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__247__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__247__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             81);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__247__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__247__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__248__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__248__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__248__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             103);
        __Vtask_tb_a2o_loader__DOT__settle__248__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__248__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__249__what = "reject kept previous profile valid"s;
    __Vtask_tb_a2o_loader__DOT__chk__249__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__249__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__249__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__250__what
                  ,"reject_reason=%0d exp %0d",2, '#',3,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason
                  , '#',3,(IData)(__Vtask_tb_a2o_loader__DOT__load_reject__244__reason));
    __Vtask_tb_a2o_loader__DOT__chk__250__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__load_reject__244__reason));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__250__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__250__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__load_reject__251__reason = 4U;
    __Vtask_tb_a2o_loader__DOT__load_reject__251__n = 0x0000000aU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__251__path = "verilog/tb/a2o_vec/trunc10.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__252__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__251__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__252__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__252__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__252__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__252__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__252__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__252__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__252__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__252__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__253__n = __Vtask_tb_a2o_loader__DOT__load_reject__251__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         87);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__253__n;
    __Vtask_tb_a2o_loader__DOT__dma__254__n = __Vtask_tb_a2o_loader__DOT__load_reject__251__n;
    __Vtask_tb_a2o_loader__DOT__dma__254__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__254__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__254__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__254__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__254__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__254__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             77);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__254__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__254__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__254__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__254__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__254__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__254__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__254__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__254__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__254__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             81);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__254__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__254__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__255__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__255__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__255__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             103);
        __Vtask_tb_a2o_loader__DOT__settle__255__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__255__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__256__what = "reject kept previous profile valid"s;
    __Vtask_tb_a2o_loader__DOT__chk__256__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__256__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__256__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__257__what
                  ,"reject_reason=%0d exp %0d",2, '#',3,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason
                  , '#',3,(IData)(__Vtask_tb_a2o_loader__DOT__load_reject__251__reason));
    __Vtask_tb_a2o_loader__DOT__chk__257__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__load_reject__251__reason));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__257__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__257__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__load_reject__258__reason = 4U;
    __Vtask_tb_a2o_loader__DOT__load_reject__258__n = 4U;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__258__path = "verilog/tb/a2o_vec/trunc4.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__259__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__258__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__259__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__259__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__259__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__259__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__259__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__259__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__259__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__259__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__260__n = __Vtask_tb_a2o_loader__DOT__load_reject__258__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         87);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__260__n;
    __Vtask_tb_a2o_loader__DOT__dma__261__n = __Vtask_tb_a2o_loader__DOT__load_reject__258__n;
    __Vtask_tb_a2o_loader__DOT__dma__261__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__261__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__261__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__261__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__261__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__261__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             77);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__261__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__261__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__261__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__261__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__261__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__261__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__261__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__261__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__261__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             81);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__261__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__261__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__262__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__262__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__262__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             103);
        __Vtask_tb_a2o_loader__DOT__settle__262__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__262__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__263__what = "reject kept previous profile valid"s;
    __Vtask_tb_a2o_loader__DOT__chk__263__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__263__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__263__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__264__what
                  ,"reject_reason=%0d exp %0d",2, '#',3,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason
                  , '#',3,(IData)(__Vtask_tb_a2o_loader__DOT__load_reject__258__reason));
    __Vtask_tb_a2o_loader__DOT__chk__264__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__load_reject__258__reason));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__264__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__264__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__load_reject__265__reason = 4U;
    __Vtask_tb_a2o_loader__DOT__load_reject__265__n = 0x00000028U;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__265__path = "verilog/tb/a2o_vec/truncmid.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__266__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__265__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__266__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__266__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__266__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__266__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__266__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__266__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__266__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__266__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__267__n = __Vtask_tb_a2o_loader__DOT__load_reject__265__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         87);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__267__n;
    __Vtask_tb_a2o_loader__DOT__dma__268__n = __Vtask_tb_a2o_loader__DOT__load_reject__265__n;
    __Vtask_tb_a2o_loader__DOT__dma__268__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__268__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__268__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__268__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__268__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__268__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             77);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__268__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__268__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__268__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__268__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__268__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__268__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__268__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__268__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__268__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             81);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__268__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__268__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__269__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__269__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__269__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             103);
        __Vtask_tb_a2o_loader__DOT__settle__269__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__269__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__270__what = "reject kept previous profile valid"s;
    __Vtask_tb_a2o_loader__DOT__chk__270__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__270__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__270__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__271__what
                  ,"reject_reason=%0d exp %0d",2, '#',3,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason
                  , '#',3,(IData)(__Vtask_tb_a2o_loader__DOT__load_reject__265__reason));
    __Vtask_tb_a2o_loader__DOT__chk__271__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__load_reject__265__reason));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__271__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__271__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__load_reject__272__reason = 5U;
    __Vtask_tb_a2o_loader__DOT__load_reject__272__n = 0x0000000dU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__272__path = "verilog/tb/a2o_vec/junk.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__273__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__272__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__273__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__273__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__273__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__273__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__273__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__273__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__273__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__273__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__274__n = __Vtask_tb_a2o_loader__DOT__load_reject__272__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         87);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__274__n;
    __Vtask_tb_a2o_loader__DOT__dma__275__n = __Vtask_tb_a2o_loader__DOT__load_reject__272__n;
    __Vtask_tb_a2o_loader__DOT__dma__275__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__275__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__275__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__275__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__275__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__275__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             77);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__275__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__275__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__275__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__275__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__275__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__275__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__275__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__275__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__275__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             81);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__275__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__275__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__276__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__276__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__276__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             103);
        __Vtask_tb_a2o_loader__DOT__settle__276__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__276__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__277__what = "reject kept previous profile valid"s;
    __Vtask_tb_a2o_loader__DOT__chk__277__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__277__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__277__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__278__what
                  ,"reject_reason=%0d exp %0d",2, '#',3,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason
                  , '#',3,(IData)(__Vtask_tb_a2o_loader__DOT__load_reject__272__reason));
    __Vtask_tb_a2o_loader__DOT__chk__278__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__load_reject__272__reason));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__278__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__278__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__279__path = "verilog/tb/a2o_vec/exact512.hex"s;
    __Vtask_tb_a2o_loader__DOT__load_hex__279__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__279__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__279__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__279__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__279__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__279__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__279__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__279__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__readback__280__n = 0x00000200U;
    __Vtask_tb_a2o_loader__DOT__readback__280__unnamedblk3__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__readback__280__unnamedblk3__DOT__i = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__readback__280__unnamedblk3__DOT__i, __Vtask_tb_a2o_loader__DOT__readback__280__n)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             108);
        vlSelfRef.tb_a2o_loader__DOT__byte_addr = (0x000001ffU 
                                                   & __Vtask_tb_a2o_loader__DOT__readback__280__unnamedblk3__DOT__i);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             110);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             111);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__281__what
                      ,"byte[%0d]=%02x expected %02x",3
                      , '~',32,__Vtask_tb_a2o_loader__DOT__readback__280__unnamedblk3__DOT__i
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
                                            & __Vtask_tb_a2o_loader__DOT__readback__280__unnamedblk3__DOT__i))
                                ? vlSelfRef.tb_a2o_loader__DOT__img
                               [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__280__unnamedblk3__DOT__i)]
                                : 0U));
        __Vtask_tb_a2o_loader__DOT__chk__281__cond 
            = ((0x000000ffU & ((0U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                   >> 0x00000018U) : 
                               ((1U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                 ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                    >> 0x00000010U)
                                 : ((2U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                     ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                        >> 8U) : vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q)))) 
               == ((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__280__unnamedblk3__DOT__i))
                    ? vlSelfRef.tb_a2o_loader__DOT__img
                   [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__280__unnamedblk3__DOT__i)]
                    : 0U));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__281__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__281__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__readback__280__unnamedblk3__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__readback__280__unnamedblk3__DOT__i);
    }
    VL_WRITEF_NX("TB: T7-T12 rejects done\n",0);
    __Vtask_tb_a2o_loader__DOT__load_ok__282__n = 0x00000058U;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_ok__282__path = "verilog/tb/a2o_vec/repl_a.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__283__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_ok__282__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__283__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__283__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__283__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__283__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__283__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__283__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__283__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__283__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__284__n = __Vtask_tb_a2o_loader__DOT__load_ok__282__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         87);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__284__n;
    __Vtask_tb_a2o_loader__DOT__dma__285__n = __Vtask_tb_a2o_loader__DOT__load_ok__282__n;
    __Vtask_tb_a2o_loader__DOT__dma__285__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__285__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__285__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__285__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__285__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__285__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             77);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__285__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__285__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__285__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__285__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__285__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__285__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__285__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__285__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__285__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             81);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__285__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__285__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__wait_valid__286__timeout_us = 0x000001f4U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__286__expect_v = 1U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__286__t = 0U;
    while ((((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
             != (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__286__expect_v)) 
            & VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__wait_valid__286__t, 
                         VL_MULS_III(32, (IData)(0x000003e8U), __Vtask_tb_a2o_loader__DOT__wait_valid__286__timeout_us)))) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             94);
        __Vtask_tb_a2o_loader__DOT__wait_valid__286__t 
            = ((IData)(0x00000046U) + __Vtask_tb_a2o_loader__DOT__wait_valid__286__t);
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__287__what
                  ,"profile_valid=%0b expected %0b",2
                  , '#',1,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid
                  , '#',1,(IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__286__expect_v));
    __Vtask_tb_a2o_loader__DOT__chk__287__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__286__expect_v));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__287__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__287__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__settle__288__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__288__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__288__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             103);
        __Vtask_tb_a2o_loader__DOT__settle__288__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__288__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    __Vtask_tb_a2o_loader__DOT__readback__289__n = 0x00000058U;
    __Vtask_tb_a2o_loader__DOT__readback__289__unnamedblk3__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__readback__289__unnamedblk3__DOT__i = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__readback__289__unnamedblk3__DOT__i, __Vtask_tb_a2o_loader__DOT__readback__289__n)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             108);
        vlSelfRef.tb_a2o_loader__DOT__byte_addr = (0x000001ffU 
                                                   & __Vtask_tb_a2o_loader__DOT__readback__289__unnamedblk3__DOT__i);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             110);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             111);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__290__what
                      ,"byte[%0d]=%02x expected %02x",3
                      , '~',32,__Vtask_tb_a2o_loader__DOT__readback__289__unnamedblk3__DOT__i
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
                                            & __Vtask_tb_a2o_loader__DOT__readback__289__unnamedblk3__DOT__i))
                                ? vlSelfRef.tb_a2o_loader__DOT__img
                               [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__289__unnamedblk3__DOT__i)]
                                : 0U));
        __Vtask_tb_a2o_loader__DOT__chk__290__cond 
            = ((0x000000ffU & ((0U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                   >> 0x00000018U) : 
                               ((1U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                 ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                    >> 0x00000010U)
                                 : ((2U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                     ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                        >> 8U) : vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q)))) 
               == ((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__289__unnamedblk3__DOT__i))
                    ? vlSelfRef.tb_a2o_loader__DOT__img
                   [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__289__unnamedblk3__DOT__i)]
                    : 0U));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__290__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__290__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__readback__289__unnamedblk3__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__readback__289__unnamedblk3__DOT__i);
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__291__path = "verilog/tb/a2o_vec/repl_b.hex"s;
    __Vtask_tb_a2o_loader__DOT__load_hex__291__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__291__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__291__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__291__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__291__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__291__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__291__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__291__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__292__n = 0x00000058U;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         87);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__292__n;
    __Vtask_tb_a2o_loader__DOT__dma__293__n = 0x00000058U;
    __Vtask_tb_a2o_loader__DOT__dma__293__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__293__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__293__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__293__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__293__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__293__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             77);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__293__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__293__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__293__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__293__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__293__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__293__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__293__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__293__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__293__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             81);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__293__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__293__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__294__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__294__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__294__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             103);
        __Vtask_tb_a2o_loader__DOT__settle__294__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__294__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__295__what = "same-size replacement accepted"s;
    __Vtask_tb_a2o_loader__DOT__chk__295__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
                                                  & (0U 
                                                     == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason)));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__295__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__295__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__readback__296__n = 0x00000058U;
    __Vtask_tb_a2o_loader__DOT__readback__296__unnamedblk3__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__readback__296__unnamedblk3__DOT__i = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__readback__296__unnamedblk3__DOT__i, __Vtask_tb_a2o_loader__DOT__readback__296__n)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             108);
        vlSelfRef.tb_a2o_loader__DOT__byte_addr = (0x000001ffU 
                                                   & __Vtask_tb_a2o_loader__DOT__readback__296__unnamedblk3__DOT__i);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             110);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             111);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__297__what
                      ,"byte[%0d]=%02x expected %02x",3
                      , '~',32,__Vtask_tb_a2o_loader__DOT__readback__296__unnamedblk3__DOT__i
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
                                            & __Vtask_tb_a2o_loader__DOT__readback__296__unnamedblk3__DOT__i))
                                ? vlSelfRef.tb_a2o_loader__DOT__img
                               [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__296__unnamedblk3__DOT__i)]
                                : 0U));
        __Vtask_tb_a2o_loader__DOT__chk__297__cond 
            = ((0x000000ffU & ((0U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                   >> 0x00000018U) : 
                               ((1U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                 ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                    >> 0x00000010U)
                                 : ((2U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                     ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                        >> 8U) : vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q)))) 
               == ((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__296__unnamedblk3__DOT__i))
                    ? vlSelfRef.tb_a2o_loader__DOT__img
                   [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__296__unnamedblk3__DOT__i)]
                    : 0U));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__297__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__297__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__readback__296__unnamedblk3__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__readback__296__unnamedblk3__DOT__i);
    }
    VL_WRITEF_NX("TB: T13 same-size replacement done\n",0);
    __Vtask_tb_a2o_loader__DOT__set_size__298__n = 0U;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         87);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__298__n;
    __Vtask_tb_a2o_loader__DOT__wait_valid__299__timeout_us = 0x000000c8U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__299__expect_v = 0U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__299__t = 0U;
    while ((((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
             != (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__299__expect_v)) 
            & VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__wait_valid__299__t, 
                         VL_MULS_III(32, (IData)(0x000003e8U), __Vtask_tb_a2o_loader__DOT__wait_valid__299__timeout_us)))) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             94);
        __Vtask_tb_a2o_loader__DOT__wait_valid__299__t 
            = ((IData)(0x00000046U) + __Vtask_tb_a2o_loader__DOT__wait_valid__299__t);
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__300__what
                  ,"profile_valid=%0b expected %0b",2
                  , '#',1,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid
                  , '#',1,(IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__299__expect_v));
    __Vtask_tb_a2o_loader__DOT__chk__300__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__299__expect_v));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__300__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__300__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__set_size__301__n = 0x00000058U;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         87);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__301__n;
    __Vtask_tb_a2o_loader__DOT__dma__302__n = 0x00000058U;
    __Vtask_tb_a2o_loader__DOT__dma__302__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__302__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__302__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__302__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__302__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__302__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             77);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__302__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__302__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__302__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__302__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__302__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__302__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__302__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__302__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__302__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             81);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__302__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__302__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__wait_valid__303__timeout_us = 0x000001f4U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__303__expect_v = 1U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__303__t = 0U;
    while ((((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
             != (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__303__expect_v)) 
            & VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__wait_valid__303__t, 
                         VL_MULS_III(32, (IData)(0x000003e8U), __Vtask_tb_a2o_loader__DOT__wait_valid__303__timeout_us)))) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             94);
        __Vtask_tb_a2o_loader__DOT__wait_valid__303__t 
            = ((IData)(0x00000046U) + __Vtask_tb_a2o_loader__DOT__wait_valid__303__t);
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__304__what
                  ,"profile_valid=%0b expected %0b",2
                  , '#',1,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid
                  , '#',1,(IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__303__expect_v));
    __Vtask_tb_a2o_loader__DOT__chk__304__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__303__expect_v));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__304__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__304__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__readback__305__n = 0x00000058U;
    __Vtask_tb_a2o_loader__DOT__readback__305__unnamedblk3__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__readback__305__unnamedblk3__DOT__i = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__readback__305__unnamedblk3__DOT__i, __Vtask_tb_a2o_loader__DOT__readback__305__n)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             108);
        vlSelfRef.tb_a2o_loader__DOT__byte_addr = (0x000001ffU 
                                                   & __Vtask_tb_a2o_loader__DOT__readback__305__unnamedblk3__DOT__i);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             110);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             111);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__306__what
                      ,"byte[%0d]=%02x expected %02x",3
                      , '~',32,__Vtask_tb_a2o_loader__DOT__readback__305__unnamedblk3__DOT__i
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
                                            & __Vtask_tb_a2o_loader__DOT__readback__305__unnamedblk3__DOT__i))
                                ? vlSelfRef.tb_a2o_loader__DOT__img
                               [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__305__unnamedblk3__DOT__i)]
                                : 0U));
        __Vtask_tb_a2o_loader__DOT__chk__306__cond 
            = ((0x000000ffU & ((0U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                   >> 0x00000018U) : 
                               ((1U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                 ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                    >> 0x00000010U)
                                 : ((2U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                     ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                        >> 8U) : vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q)))) 
               == ((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__305__unnamedblk3__DOT__i))
                    ? vlSelfRef.tb_a2o_loader__DOT__img
                   [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__305__unnamedblk3__DOT__i)]
                    : 0U));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__306__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__306__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__readback__305__unnamedblk3__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__readback__305__unnamedblk3__DOT__i);
    }
    VL_WRITEF_NX("TB: T14 eject/reload done\n",0);
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__307__path = "verilog/tb/a2o_vec/golden.hex"s;
    __Vtask_tb_a2o_loader__DOT__load_hex__307__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__307__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__307__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__307__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__307__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__307__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__307__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__307__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__308__n = 0x0000000cU;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         87);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__308__n;
    __Vtask_tb_a2o_loader__DOT__dma__309__n = 0x0000000cU;
    __Vtask_tb_a2o_loader__DOT__dma__309__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__309__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__309__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__309__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__309__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__309__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             77);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__309__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__309__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__309__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__309__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__309__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__309__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__309__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__309__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__309__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             81);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__309__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__309__unnamedblk2__DOT__w);
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__310__path = "verilog/tb/a2o_vec/dungeon.hex"s;
    __Vtask_tb_a2o_loader__DOT__load_hex__310__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__310__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__310__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__310__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__310__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__310__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__310__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__310__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__311__n = 0x00000058U;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         87);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__311__n;
    __Vtask_tb_a2o_loader__DOT__dma__312__n = 0x00000058U;
    __Vtask_tb_a2o_loader__DOT__dma__312__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__312__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__312__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__312__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__312__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__312__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             77);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__312__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__312__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__312__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__312__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__312__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__312__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__312__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__312__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__312__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             81);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__312__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__312__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__313__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__313__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__313__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             103);
        __Vtask_tb_a2o_loader__DOT__settle__313__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__313__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__314__what = "busy replacement valid"s;
    __Vtask_tb_a2o_loader__DOT__chk__314__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
                                                  & (1U 
                                                     == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_pages)));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__314__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__314__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__readback__315__n = 0x00000058U;
    __Vtask_tb_a2o_loader__DOT__readback__315__unnamedblk3__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__readback__315__unnamedblk3__DOT__i = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__readback__315__unnamedblk3__DOT__i, __Vtask_tb_a2o_loader__DOT__readback__315__n)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             108);
        vlSelfRef.tb_a2o_loader__DOT__byte_addr = (0x000001ffU 
                                                   & __Vtask_tb_a2o_loader__DOT__readback__315__unnamedblk3__DOT__i);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             110);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             111);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__316__what
                      ,"byte[%0d]=%02x expected %02x",3
                      , '~',32,__Vtask_tb_a2o_loader__DOT__readback__315__unnamedblk3__DOT__i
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
                                            & __Vtask_tb_a2o_loader__DOT__readback__315__unnamedblk3__DOT__i))
                                ? vlSelfRef.tb_a2o_loader__DOT__img
                               [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__315__unnamedblk3__DOT__i)]
                                : 0U));
        __Vtask_tb_a2o_loader__DOT__chk__316__cond 
            = ((0x000000ffU & ((0U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                   >> 0x00000018U) : 
                               ((1U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                 ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                    >> 0x00000010U)
                                 : ((2U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                     ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                        >> 8U) : vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q)))) 
               == ((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__315__unnamedblk3__DOT__i))
                    ? vlSelfRef.tb_a2o_loader__DOT__img
                   [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__315__unnamedblk3__DOT__i)]
                    : 0U));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__316__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__316__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__readback__315__unnamedblk3__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__readback__315__unnamedblk3__DOT__i);
    }
    __Vtask_tb_a2o_loader__DOT__check_desc__317__el 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__DUNGEON_LEN);
    __Vtask_tb_a2o_loader__DOT__check_desc__317__eo 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__DUNGEON_OFF);
    __Vtask_tb_a2o_loader__DOT__check_desc__317__ek 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__DUNGEON_KEY);
    __Vtask_tb_a2o_loader__DOT__check_desc__317__egc 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__DUNGEON_PGC);
    __Vtask_tb_a2o_loader__DOT__check_desc__317__egl 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__DUNGEON_PGL);
    __Vtask_tb_a2o_loader__DOT__check_desc__317__egs 
        = VL_CVT_UNPACK_TO_Q(vlSelfRef.tb_a2o_loader__DOT__DUNGEON_PGS);
    __Vtask_tb_a2o_loader__DOT__check_desc__317__nc = 6U;
    __Vtask_tb_a2o_loader__DOT__check_desc__317__np = 1U;
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__318__what
                  ,"page_count=%0d exp %0d",2, '#',4,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_pages
                  , '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__317__np);
    __Vtask_tb_a2o_loader__DOT__chk__318__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_pages) 
                                                  == 
                                                  (0x0000000fU 
                                                   & __Vtask_tb_a2o_loader__DOT__check_desc__317__np));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__318__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__318__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__check_desc__317__unnamedblk4__DOT__p = 0U;
    __Vtask_tb_a2o_loader__DOT__check_desc__317__unnamedblk4__DOT__p = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__check_desc__317__unnamedblk4__DOT__p, __Vtask_tb_a2o_loader__DOT__check_desc__317__np)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             127);
        vlSelfRef.tb_a2o_loader__DOT__pg_idx = (7U 
                                                & __Vtask_tb_a2o_loader__DOT__check_desc__317__unnamedblk4__DOT__p);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             128);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             128);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__319__what
                      ,"pg%0d start=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__317__unnamedblk4__DOT__p
                      , '#',10,(IData)(vlSelfRef.tb_a2o_loader__DOT__pg_start)
                      , '#',10,__Vtask_tb_a2o_loader__DOT__check_desc__317__egs.at(__Vtask_tb_a2o_loader__DOT__check_desc__317__unnamedblk4__DOT__p));
        __Vtask_tb_a2o_loader__DOT__chk__319__cond 
            = ((IData)(vlSelfRef.tb_a2o_loader__DOT__pg_start) 
               == __Vtask_tb_a2o_loader__DOT__check_desc__317__egs.at(__Vtask_tb_a2o_loader__DOT__check_desc__317__unnamedblk4__DOT__p));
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
                      ,"pg%0d len=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__317__unnamedblk4__DOT__p
                      , '#',10,(IData)(vlSelfRef.tb_a2o_loader__DOT__pg_len)
                      , '#',10,__Vtask_tb_a2o_loader__DOT__check_desc__317__egl.at(__Vtask_tb_a2o_loader__DOT__check_desc__317__unnamedblk4__DOT__p));
        __Vtask_tb_a2o_loader__DOT__chk__320__cond 
            = ((IData)(vlSelfRef.tb_a2o_loader__DOT__pg_len) 
               == __Vtask_tb_a2o_loader__DOT__check_desc__317__egl.at(__Vtask_tb_a2o_loader__DOT__check_desc__317__unnamedblk4__DOT__p));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__320__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__320__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__321__what
                      ,"pg%0d count=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__317__unnamedblk4__DOT__p
                      , '#',4,(IData)(vlSelfRef.tb_a2o_loader__DOT__pg_count)
                      , '#',4,__Vtask_tb_a2o_loader__DOT__check_desc__317__egc.at(__Vtask_tb_a2o_loader__DOT__check_desc__317__unnamedblk4__DOT__p));
        __Vtask_tb_a2o_loader__DOT__chk__321__cond 
            = ((IData)(vlSelfRef.tb_a2o_loader__DOT__pg_count) 
               == __Vtask_tb_a2o_loader__DOT__check_desc__317__egc.at(__Vtask_tb_a2o_loader__DOT__check_desc__317__unnamedblk4__DOT__p));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__321__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__321__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__check_desc__317__unnamedblk4__DOT__p 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__check_desc__317__unnamedblk4__DOT__p);
    }
    __Vtask_tb_a2o_loader__DOT__check_desc__317__unnamedblk5__DOT__c = 0U;
    __Vtask_tb_a2o_loader__DOT__check_desc__317__unnamedblk5__DOT__c = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__check_desc__317__unnamedblk5__DOT__c, __Vtask_tb_a2o_loader__DOT__check_desc__317__nc)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             134);
        vlSelfRef.tb_a2o_loader__DOT__cmd_idx = (0x0000007fU 
                                                 & __Vtask_tb_a2o_loader__DOT__check_desc__317__unnamedblk5__DOT__c);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             135);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             135);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__322__what
                      ,"cmd%0d key=%02x exp %02x",3
                      , '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__317__unnamedblk5__DOT__c
                      , '#',7,(IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_key)
                      , '#',7,__Vtask_tb_a2o_loader__DOT__check_desc__317__ek.at(__Vtask_tb_a2o_loader__DOT__check_desc__317__unnamedblk5__DOT__c));
        __Vtask_tb_a2o_loader__DOT__chk__322__cond 
            = ((IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_key) 
               == __Vtask_tb_a2o_loader__DOT__check_desc__317__ek.at(__Vtask_tb_a2o_loader__DOT__check_desc__317__unnamedblk5__DOT__c));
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
                      ,"cmd%0d off=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__317__unnamedblk5__DOT__c
                      , '#',10,(IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_off)
                      , '#',10,__Vtask_tb_a2o_loader__DOT__check_desc__317__eo.at(__Vtask_tb_a2o_loader__DOT__check_desc__317__unnamedblk5__DOT__c));
        __Vtask_tb_a2o_loader__DOT__chk__323__cond 
            = ((IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_off) 
               == __Vtask_tb_a2o_loader__DOT__check_desc__317__eo.at(__Vtask_tb_a2o_loader__DOT__check_desc__317__unnamedblk5__DOT__c));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__323__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__323__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__324__what
                      ,"cmd%0d len=%0d exp %0d",3, '~',32,__Vtask_tb_a2o_loader__DOT__check_desc__317__unnamedblk5__DOT__c
                      , '#',5,(IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_len)
                      , '#',5,__Vtask_tb_a2o_loader__DOT__check_desc__317__el.at(__Vtask_tb_a2o_loader__DOT__check_desc__317__unnamedblk5__DOT__c));
        __Vtask_tb_a2o_loader__DOT__chk__324__cond 
            = ((IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_len) 
               == __Vtask_tb_a2o_loader__DOT__check_desc__317__el.at(__Vtask_tb_a2o_loader__DOT__check_desc__317__unnamedblk5__DOT__c));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__324__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__324__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__check_desc__317__unnamedblk5__DOT__c 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__check_desc__317__unnamedblk5__DOT__c);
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
                                                             307);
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
                                                             309);
        tb_a2o_loader__DOT__unnamedblk1_5__DOT____Vrepeat4 
            = (tb_a2o_loader__DOT__unnamedblk1_5__DOT____Vrepeat4 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__325__what = "profile survives guest reset"s;
    __Vtask_tb_a2o_loader__DOT__chk__325__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__325__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__325__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__readback__326__n = 0x00000058U;
    __Vtask_tb_a2o_loader__DOT__readback__326__unnamedblk3__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__readback__326__unnamedblk3__DOT__i = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__readback__326__unnamedblk3__DOT__i, __Vtask_tb_a2o_loader__DOT__readback__326__n)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             108);
        vlSelfRef.tb_a2o_loader__DOT__byte_addr = (0x000001ffU 
                                                   & __Vtask_tb_a2o_loader__DOT__readback__326__unnamedblk3__DOT__i);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             110);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             111);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__327__what
                      ,"byte[%0d]=%02x expected %02x",3
                      , '~',32,__Vtask_tb_a2o_loader__DOT__readback__326__unnamedblk3__DOT__i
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
                                            & __Vtask_tb_a2o_loader__DOT__readback__326__unnamedblk3__DOT__i))
                                ? vlSelfRef.tb_a2o_loader__DOT__img
                               [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__326__unnamedblk3__DOT__i)]
                                : 0U));
        __Vtask_tb_a2o_loader__DOT__chk__327__cond 
            = ((0x000000ffU & ((0U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                   >> 0x00000018U) : 
                               ((1U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                 ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                    >> 0x00000010U)
                                 : ((2U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                     ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                        >> 8U) : vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q)))) 
               == ((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__326__unnamedblk3__DOT__i))
                    ? vlSelfRef.tb_a2o_loader__DOT__img
                   [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__326__unnamedblk3__DOT__i)]
                    : 0U));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__327__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__327__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__readback__326__unnamedblk3__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__readback__326__unnamedblk3__DOT__i);
    }
    VL_WRITEF_NX("TB: T16 reset survival done\n",0);
    __Vtask_tb_a2o_loader__DOT__set_size__328__n = 0U;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         87);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__328__n;
    __Vtask_tb_a2o_loader__DOT__wait_valid__329__timeout_us = 0x000000c8U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__329__expect_v = 0U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__329__t = 0U;
    while ((((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
             != (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__329__expect_v)) 
            & VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__wait_valid__329__t, 
                         VL_MULS_III(32, (IData)(0x000003e8U), __Vtask_tb_a2o_loader__DOT__wait_valid__329__timeout_us)))) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             94);
        __Vtask_tb_a2o_loader__DOT__wait_valid__329__t 
            = ((IData)(0x00000046U) + __Vtask_tb_a2o_loader__DOT__wait_valid__329__t);
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__330__what
                  ,"profile_valid=%0b expected %0b",2
                  , '#',1,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid
                  , '#',1,(IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__329__expect_v));
    __Vtask_tb_a2o_loader__DOT__chk__330__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__329__expect_v));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__330__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__330__what)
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
                                                             318);
        tb_a2o_loader__DOT__unnamedblk1_6__DOT____Vrepeat5 
            = (tb_a2o_loader__DOT__unnamedblk1_6__DOT____Vrepeat5 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__331__path = "verilog/tb/a2o_vec/golden.hex"s;
    __Vtask_tb_a2o_loader__DOT__load_hex__331__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__331__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__331__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__331__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__331__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__331__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__331__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__331__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__332__n = 0x0000000cU;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         87);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__332__n;
    __Vtask_tb_a2o_loader__DOT__dma__333__n = 0x0000000cU;
    __Vtask_tb_a2o_loader__DOT__dma__333__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__333__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__333__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__333__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__333__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__333__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             77);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__333__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__333__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__333__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__333__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__333__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__333__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__333__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__333__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__333__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             81);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__333__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__333__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__334__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__334__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__334__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             103);
        __Vtask_tb_a2o_loader__DOT__settle__334__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__334__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.tb_a2o_loader__DOT__reset_m = 0U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__335__timeout_us = 0x000001f4U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__335__expect_v = 1U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__335__t = 0U;
    while ((((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
             != (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__335__expect_v)) 
            & VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__wait_valid__335__t, 
                         VL_MULS_III(32, (IData)(0x000003e8U), __Vtask_tb_a2o_loader__DOT__wait_valid__335__timeout_us)))) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             94);
        __Vtask_tb_a2o_loader__DOT__wait_valid__335__t 
            = ((IData)(0x00000046U) + __Vtask_tb_a2o_loader__DOT__wait_valid__335__t);
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__336__what
                  ,"profile_valid=%0b expected %0b",2
                  , '#',1,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid
                  , '#',1,(IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__335__expect_v));
    __Vtask_tb_a2o_loader__DOT__chk__336__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__335__expect_v));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__336__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__336__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__readback__337__n = 0x0000000cU;
    __Vtask_tb_a2o_loader__DOT__readback__337__unnamedblk3__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__readback__337__unnamedblk3__DOT__i = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__readback__337__unnamedblk3__DOT__i, __Vtask_tb_a2o_loader__DOT__readback__337__n)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             108);
        vlSelfRef.tb_a2o_loader__DOT__byte_addr = (0x000001ffU 
                                                   & __Vtask_tb_a2o_loader__DOT__readback__337__unnamedblk3__DOT__i);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             110);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             111);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__338__what
                      ,"byte[%0d]=%02x expected %02x",3
                      , '~',32,__Vtask_tb_a2o_loader__DOT__readback__337__unnamedblk3__DOT__i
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
                                            & __Vtask_tb_a2o_loader__DOT__readback__337__unnamedblk3__DOT__i))
                                ? vlSelfRef.tb_a2o_loader__DOT__img
                               [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__337__unnamedblk3__DOT__i)]
                                : 0U));
        __Vtask_tb_a2o_loader__DOT__chk__338__cond 
            = ((0x000000ffU & ((0U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                   >> 0x00000018U) : 
                               ((1U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                 ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                    >> 0x00000010U)
                                 : ((2U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                     ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                        >> 8U) : vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q)))) 
               == ((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__337__unnamedblk3__DOT__i))
                    ? vlSelfRef.tb_a2o_loader__DOT__img
                   [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__337__unnamedblk3__DOT__i)]
                    : 0U));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__338__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__338__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__readback__337__unnamedblk3__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__readback__337__unnamedblk3__DOT__i);
    }
    VL_WRITEF_NX("TB: T17 reset-window request done\n",0);
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__339__path = "verilog/tb/a2o_vec/klen2ok.hex"s;
    __Vtask_tb_a2o_loader__DOT__load_hex__339__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__339__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__339__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__339__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__339__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__339__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__339__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__339__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__340__n = 0x0000000dU;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         87);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__340__n;
    __Vtask_tb_a2o_loader__DOT__dma__341__n = 0x0000000dU;
    __Vtask_tb_a2o_loader__DOT__dma__341__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__341__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__341__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__341__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__341__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__341__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             77);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__341__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__341__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__341__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__341__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__341__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__341__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__341__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__341__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__341__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             81);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__341__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__341__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__342__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__342__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__342__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             103);
        __Vtask_tb_a2o_loader__DOT__settle__342__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__342__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__343__what = "T18 two-key profile accepted"s;
    __Vtask_tb_a2o_loader__DOT__chk__343__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
                                                  & (0U 
                                                     == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason)));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__343__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__343__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_m)");
    co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_m)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         335);
    vlSelfRef.tb_a2o_loader__DOT__pg_idx = 0U;
    Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                         "@(posedge tb_a2o_loader.clk_m)");
    co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_a2o_loader.clk_m)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         336);
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_loader.sv", 
                                         336);
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__344__what = "T18 two-key page descriptor"s;
    __Vtask_tb_a2o_loader__DOT__chk__344__cond = (1U 
                                                  == (IData)(vlSelfRef.tb_a2o_loader__DOT__pg_count));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__344__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__344__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_m)");
    co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_m)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         338);
    vlSelfRef.tb_a2o_loader__DOT__cmd_idx = 0U;
    Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                         "@(posedge tb_a2o_loader.clk_m)");
    co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_a2o_loader.clk_m)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         339);
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_loader.sv", 
                                         339);
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__345__what = "T18 two-key command descriptors (T then B)"s;
    __Vtask_tb_a2o_loader__DOT__chk__345__cond = ((0x54U 
                                                   == (IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_key)) 
                                                  & (0x42U 
                                                     == (IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_key2)));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__345__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__345__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__346__what = "T18 two-key label descriptor"s;
    __Vtask_tb_a2o_loader__DOT__chk__346__cond = ((0x000bU 
                                                   == (IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_off)) 
                                                  & (2U 
                                                     == (IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_len)));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__346__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__346__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__readback__347__n = 0x0000000dU;
    __Vtask_tb_a2o_loader__DOT__readback__347__unnamedblk3__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__readback__347__unnamedblk3__DOT__i = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__readback__347__unnamedblk3__DOT__i, __Vtask_tb_a2o_loader__DOT__readback__347__n)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             108);
        vlSelfRef.tb_a2o_loader__DOT__byte_addr = (0x000001ffU 
                                                   & __Vtask_tb_a2o_loader__DOT__readback__347__unnamedblk3__DOT__i);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             110);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             111);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__348__what
                      ,"byte[%0d]=%02x expected %02x",3
                      , '~',32,__Vtask_tb_a2o_loader__DOT__readback__347__unnamedblk3__DOT__i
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
                                            & __Vtask_tb_a2o_loader__DOT__readback__347__unnamedblk3__DOT__i))
                                ? vlSelfRef.tb_a2o_loader__DOT__img
                               [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__347__unnamedblk3__DOT__i)]
                                : 0U));
        __Vtask_tb_a2o_loader__DOT__chk__348__cond 
            = ((0x000000ffU & ((0U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                   >> 0x00000018U) : 
                               ((1U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                 ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                    >> 0x00000010U)
                                 : ((2U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                     ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                        >> 8U) : vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q)))) 
               == ((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__347__unnamedblk3__DOT__i))
                    ? vlSelfRef.tb_a2o_loader__DOT__img
                   [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__347__unnamedblk3__DOT__i)]
                    : 0U));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__348__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__348__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__readback__347__unnamedblk3__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__readback__347__unnamedblk3__DOT__i);
    }
    VL_WRITEF_NX("TB: T18 two-key accept done\n",0);
    __Vtask_tb_a2o_loader__DOT__load_ok__349__n = 0x0000000cU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_ok__349__path = "verilog/tb/a2o_vec/keyctrl.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__350__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_ok__349__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__350__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__350__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__350__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__350__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__350__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__350__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__350__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__350__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__351__n = __Vtask_tb_a2o_loader__DOT__load_ok__349__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         87);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__351__n;
    __Vtask_tb_a2o_loader__DOT__dma__352__n = __Vtask_tb_a2o_loader__DOT__load_ok__349__n;
    __Vtask_tb_a2o_loader__DOT__dma__352__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__352__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__352__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__352__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__352__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__352__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             77);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__352__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__352__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__352__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__352__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__352__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__352__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__352__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__352__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__352__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             81);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__352__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__352__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__wait_valid__353__timeout_us = 0x000001f4U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__353__expect_v = 1U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__353__t = 0U;
    while ((((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
             != (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__353__expect_v)) 
            & VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__wait_valid__353__t, 
                         VL_MULS_III(32, (IData)(0x000003e8U), __Vtask_tb_a2o_loader__DOT__wait_valid__353__timeout_us)))) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             94);
        __Vtask_tb_a2o_loader__DOT__wait_valid__353__t 
            = ((IData)(0x00000046U) + __Vtask_tb_a2o_loader__DOT__wait_valid__353__t);
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__354__what
                  ,"profile_valid=%0b expected %0b",2
                  , '#',1,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid
                  , '#',1,(IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__353__expect_v));
    __Vtask_tb_a2o_loader__DOT__chk__354__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__353__expect_v));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__354__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__354__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__settle__355__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__355__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__355__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             103);
        __Vtask_tb_a2o_loader__DOT__settle__355__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__355__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_m)");
    co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_m)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         351);
    vlSelfRef.tb_a2o_loader__DOT__pg_idx = 0U;
    Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                         "@(posedge tb_a2o_loader.clk_m)");
    co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_a2o_loader.clk_m)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         352);
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_loader.sv", 
                                         352);
    Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_m)");
    co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_m)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         353);
    vlSelfRef.tb_a2o_loader__DOT__cmd_idx = 0U;
    Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                         "@(posedge tb_a2o_loader.clk_m)");
    co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_a2o_loader.clk_m)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         354);
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_loader.sv", 
                                         354);
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__356__what = "T19 Ctrl+A descriptor (0x01)"s;
    __Vtask_tb_a2o_loader__DOT__chk__356__cond = ((1U 
                                                   == (IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_key)) 
                                                  & (0U 
                                                     == (IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_key2)));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__356__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__356__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__readback__357__n = 0x0000000cU;
    __Vtask_tb_a2o_loader__DOT__readback__357__unnamedblk3__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__readback__357__unnamedblk3__DOT__i = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__readback__357__unnamedblk3__DOT__i, __Vtask_tb_a2o_loader__DOT__readback__357__n)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             108);
        vlSelfRef.tb_a2o_loader__DOT__byte_addr = (0x000001ffU 
                                                   & __Vtask_tb_a2o_loader__DOT__readback__357__unnamedblk3__DOT__i);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             110);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             111);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__358__what
                      ,"byte[%0d]=%02x expected %02x",3
                      , '~',32,__Vtask_tb_a2o_loader__DOT__readback__357__unnamedblk3__DOT__i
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
                                            & __Vtask_tb_a2o_loader__DOT__readback__357__unnamedblk3__DOT__i))
                                ? vlSelfRef.tb_a2o_loader__DOT__img
                               [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__357__unnamedblk3__DOT__i)]
                                : 0U));
        __Vtask_tb_a2o_loader__DOT__chk__358__cond 
            = ((0x000000ffU & ((0U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                   >> 0x00000018U) : 
                               ((1U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                 ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                    >> 0x00000010U)
                                 : ((2U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                     ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                        >> 8U) : vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q)))) 
               == ((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__357__unnamedblk3__DOT__i))
                    ? vlSelfRef.tb_a2o_loader__DOT__img
                   [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__357__unnamedblk3__DOT__i)]
                    : 0U));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__358__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__358__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__readback__357__unnamedblk3__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__readback__357__unnamedblk3__DOT__i);
    }
    __Vtask_tb_a2o_loader__DOT__load_ok__359__n = 0x0000000cU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_ok__359__path = "verilog/tb/a2o_vec/keynul.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__360__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_ok__359__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__360__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__360__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__360__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__360__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__360__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__360__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__360__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__360__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__361__n = __Vtask_tb_a2o_loader__DOT__load_ok__359__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         87);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__361__n;
    __Vtask_tb_a2o_loader__DOT__dma__362__n = __Vtask_tb_a2o_loader__DOT__load_ok__359__n;
    __Vtask_tb_a2o_loader__DOT__dma__362__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__362__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__362__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__362__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__362__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__362__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             77);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__362__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__362__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__362__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__362__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__362__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__362__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__362__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__362__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__362__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             81);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__362__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__362__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__wait_valid__363__timeout_us = 0x000001f4U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__363__expect_v = 1U;
    __Vtask_tb_a2o_loader__DOT__wait_valid__363__t = 0U;
    while ((((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
             != (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__363__expect_v)) 
            & VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__wait_valid__363__t, 
                         VL_MULS_III(32, (IData)(0x000003e8U), __Vtask_tb_a2o_loader__DOT__wait_valid__363__timeout_us)))) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             94);
        __Vtask_tb_a2o_loader__DOT__wait_valid__363__t 
            = ((IData)(0x00000046U) + __Vtask_tb_a2o_loader__DOT__wait_valid__363__t);
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__364__what
                  ,"profile_valid=%0b expected %0b",2
                  , '#',1,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid
                  , '#',1,(IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__363__expect_v));
    __Vtask_tb_a2o_loader__DOT__chk__364__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__wait_valid__363__expect_v));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__364__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__364__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__settle__365__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__365__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__365__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             103);
        __Vtask_tb_a2o_loader__DOT__settle__365__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__365__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_m)");
    co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_m)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         358);
    vlSelfRef.tb_a2o_loader__DOT__cmd_idx = 0U;
    Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                         "@(posedge tb_a2o_loader.clk_m)");
    co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_a2o_loader.clk_m)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         359);
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_loader.sv", 
                                         359);
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__366__what = "T19 NUL legal as first key (0x00)"s;
    __Vtask_tb_a2o_loader__DOT__chk__366__cond = (0U 
                                                  == (IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_key));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__366__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__366__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__readback__367__n = 0x0000000cU;
    __Vtask_tb_a2o_loader__DOT__readback__367__unnamedblk3__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__readback__367__unnamedblk3__DOT__i = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__readback__367__unnamedblk3__DOT__i, __Vtask_tb_a2o_loader__DOT__readback__367__n)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972c9f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             108);
        vlSelfRef.tb_a2o_loader__DOT__byte_addr = (0x000001ffU 
                                                   & __Vtask_tb_a2o_loader__DOT__readback__367__unnamedblk3__DOT__i);
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             110);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_loader.sv", 
                                             111);
        VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__368__what
                      ,"byte[%0d]=%02x expected %02x",3
                      , '~',32,__Vtask_tb_a2o_loader__DOT__readback__367__unnamedblk3__DOT__i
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
                                            & __Vtask_tb_a2o_loader__DOT__readback__367__unnamedblk3__DOT__i))
                                ? vlSelfRef.tb_a2o_loader__DOT__img
                               [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__367__unnamedblk3__DOT__i)]
                                : 0U));
        __Vtask_tb_a2o_loader__DOT__chk__368__cond 
            = ((0x000000ffU & ((0U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                   >> 0x00000018U) : 
                               ((1U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                 ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                    >> 0x00000010U)
                                 : ((2U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane))
                                     ? (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q 
                                        >> 8U) : vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q)))) 
               == ((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__367__unnamedblk3__DOT__i))
                    ? vlSelfRef.tb_a2o_loader__DOT__img
                   [(0x000003ffU & __Vtask_tb_a2o_loader__DOT__readback__367__unnamedblk3__DOT__i)]
                    : 0U));
        vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                                + vlSelfRef.tb_a2o_loader__DOT__ncheck);
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__368__cond)))))) {
            vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                                   + vlSelfRef.tb_a2o_loader__DOT__nfail);
            VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                         , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__368__what)
                         , '#',64,VL_TIME_UNITED_Q(1000));
        }
        __Vtask_tb_a2o_loader__DOT__readback__367__unnamedblk3__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__readback__367__unnamedblk3__DOT__i);
    }
    __Vtask_tb_a2o_loader__DOT__load_reject__369__reason = 3U;
    __Vtask_tb_a2o_loader__DOT__load_reject__369__n = 0x0000000dU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__369__path = "verilog/tb/a2o_vec/key2nul.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__370__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__369__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__370__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__370__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__370__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__370__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__370__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__370__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__370__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__370__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__371__n = __Vtask_tb_a2o_loader__DOT__load_reject__369__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         87);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__371__n;
    __Vtask_tb_a2o_loader__DOT__dma__372__n = __Vtask_tb_a2o_loader__DOT__load_reject__369__n;
    __Vtask_tb_a2o_loader__DOT__dma__372__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__372__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__372__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__372__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__372__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__372__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             77);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__372__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__372__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__372__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__372__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__372__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__372__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__372__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__372__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__372__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             81);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__372__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__372__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__373__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__373__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__373__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             103);
        __Vtask_tb_a2o_loader__DOT__settle__373__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__373__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__374__what = "reject kept previous profile valid"s;
    __Vtask_tb_a2o_loader__DOT__chk__374__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__374__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__374__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__375__what
                  ,"reject_reason=%0d exp %0d",2, '#',3,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason
                  , '#',3,(IData)(__Vtask_tb_a2o_loader__DOT__load_reject__369__reason));
    __Vtask_tb_a2o_loader__DOT__chk__375__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__load_reject__369__reason));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__375__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__375__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_loader__DOT__load_reject__376__reason = 3U;
    __Vtask_tb_a2o_loader__DOT__load_reject__376__n = 0x0000000cU;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__376__path = "verilog/tb/a2o_vec/keydel.hex"s;
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__377__path 
        = vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_reject__376__path;
    __Vtask_tb_a2o_loader__DOT__load_hex__377__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_loader__DOT__load_hex__377__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_loader__DOT__load_hex__377__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_loader__DOT__load_hex__377__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_loader__DOT__img[(0x000003ffU 
                                               & __Vtask_tb_a2o_loader__DOT__load_hex__377__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_loader__DOT__load_hex__377__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__load_hex__377__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_loader__DOT__load_hex__377__path
                 ,  &(vlSelfRef.tb_a2o_loader__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_loader__DOT__set_size__378__n = __Vtask_tb_a2o_loader__DOT__load_reject__376__n;
    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                         "@(negedge tb_a2o_loader.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_loader.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_loader.sv", 
                                                         87);
    vlSelfRef.tb_a2o_loader__DOT__slot_size = __Vtask_tb_a2o_loader__DOT__set_size__378__n;
    __Vtask_tb_a2o_loader__DOT__dma__379__n = __Vtask_tb_a2o_loader__DOT__load_reject__376__n;
    __Vtask_tb_a2o_loader__DOT__dma__379__nw = VL_DIVS_III(32, 
                                                           ((IData)(3U) 
                                                            + __Vtask_tb_a2o_loader__DOT__dma__379__n), (IData)(4U));
    __Vtask_tb_a2o_loader__DOT__dma__379__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_loader__DOT__dma__379__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_loader__DOT__dma__379__unnamedblk2__DOT__w, __Vtask_tb_a2o_loader__DOT__dma__379__nw)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             77);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_loader__DOT__bridge_addr = 
            ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__379__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__379__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_loader__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__379__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__379__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_loader__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__379__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__379__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_loader__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__379__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__379__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_loader__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_loader__DOT__dma__379__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(vlSelf, 
                                                             "@(negedge tb_a2o_loader.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h6344d524__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_loader.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             81);
        vlSelfRef.tb_a2o_loader__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_loader__DOT__dma__379__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_loader__DOT__dma__379__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_loader__DOT__settle__380__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_loader__DOT__settle__380__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000007d0U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_loader__DOT__settle__380__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(vlSelf, 
                                                             "@(posedge tb_a2o_loader.clk_m)");
        co_await vlSelfRef.__VtrigSched_h31972cde__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_loader.clk_m)", 
                                                             "verilog/tb\\tb_a2o_loader.sv", 
                                                             103);
        __Vtask_tb_a2o_loader__DOT__settle__380__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_loader__DOT__settle__380__tb_a2o_loader__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__381__what = "reject kept previous profile valid"s;
    __Vtask_tb_a2o_loader__DOT__chk__381__cond = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__381__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__381__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_SFORMAT_NX(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__382__what
                  ,"reject_reason=%0d exp %0d",2, '#',3,vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason
                  , '#',3,(IData)(__Vtask_tb_a2o_loader__DOT__load_reject__376__reason));
    __Vtask_tb_a2o_loader__DOT__chk__382__cond = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason) 
                                                  == (IData)(__Vtask_tb_a2o_loader__DOT__load_reject__376__reason));
    vlSelfRef.tb_a2o_loader__DOT__ncheck = ((IData)(1U) 
                                            + vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_loader__DOT__chk__382__cond)))))) {
        vlSelfRef.tb_a2o_loader__DOT__nfail = ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_loader__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_loader__DOT__chk__382__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_WRITEF_NX("TB: T19 Ctrl keys done\nTB: A2O-LOADER %s (nfail=%0d checks=%0d)\n",3
                 , '#',32,((0U == vlSelfRef.tb_a2o_loader__DOT__nfail)
                            ? 0x50415353U : 0x4641494cU)
                 , '~',32,vlSelfRef.tb_a2o_loader__DOT__nfail
                 , '~',32,vlSelfRef.tb_a2o_loader__DOT__ncheck);
    if (VL_UNLIKELY(((0U == vlSelfRef.tb_a2o_loader__DOT__nfail)))) {
        VL_WRITEF_NX("TB: A2O-LOADER PASS\n",0);
    }
    VL_FINISH_MT("verilog/tb\\tb_a2o_loader.sv", 369, "");
    co_return;
}
