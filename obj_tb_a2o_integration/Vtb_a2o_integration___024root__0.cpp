// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_a2o_integration.h for the primary calling header

#include "Vtb_a2o_integration__pch.h"

VlCoroutine Vtb_a2o_integration___024root___eval_initial__TOP__Vtiming__0(Vtb_a2o_integration___024root* vlSelf);
VlCoroutine Vtb_a2o_integration___024root___eval_initial__TOP__Vtiming__1(Vtb_a2o_integration___024root* vlSelf);
VlCoroutine Vtb_a2o_integration___024root___eval_initial__TOP__Vtiming__2(Vtb_a2o_integration___024root* vlSelf);
VlCoroutine Vtb_a2o_integration___024root___eval_initial__TOP__Vtiming__3(Vtb_a2o_integration___024root* vlSelf);

void Vtb_a2o_integration___024root___eval_initial(Vtb_a2o_integration___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_integration___024root___eval_initial\n"); );
    Vtb_a2o_integration__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_a2o_integration___024root___eval_initial__TOP__Vtiming__0(vlSelf);
    Vtb_a2o_integration___024root___eval_initial__TOP__Vtiming__1(vlSelf);
    Vtb_a2o_integration___024root___eval_initial__TOP__Vtiming__2(vlSelf);
    Vtb_a2o_integration___024root___eval_initial__TOP__Vtiming__3(vlSelf);
}

VlCoroutine Vtb_a2o_integration___024root___eval_initial__TOP__Vtiming__0(Vtb_a2o_integration___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_integration___024root___eval_initial__TOP__Vtiming__0\n"); );
    Vtb_a2o_integration__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    while (true) {
        co_await vlSelfRef.__VdlySched.delay(0x0000000000001a4eULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_integration.sv", 
                                             37);
        vlSelfRef.tb_a2o_integration__DOT__clk_74a 
            = (1U & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__clk_74a)));
    }
    co_return;
}

VlCoroutine Vtb_a2o_integration___024root___eval_initial__TOP__Vtiming__1(Vtb_a2o_integration___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_integration___024root___eval_initial__TOP__Vtiming__1\n"); );
    Vtb_a2o_integration__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    while (true) {
        co_await vlSelfRef.__VdlySched.delay(0x000000000000886aULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_integration.sv", 
                                             38);
        vlSelfRef.tb_a2o_integration__DOT__clk_m = 
            (1U & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__clk_m)));
    }
    co_return;
}

void Vtb_a2o_integration___024root____VbeforeTrig_h11c1d375__0(Vtb_a2o_integration___024root* vlSelf, const char* __VeventDescription);
void Vtb_a2o_integration___024root____VbeforeTrig_h1831e350__0(Vtb_a2o_integration___024root* vlSelf, const char* __VeventDescription);
void Vtb_a2o_integration___024root____VbeforeTrig_h11c1d434__0(Vtb_a2o_integration___024root* vlSelf, const char* __VeventDescription);

VlCoroutine Vtb_a2o_integration___024root___eval_initial__TOP__Vtiming__2(Vtb_a2o_integration___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_integration___024root___eval_initial__TOP__Vtiming__2\n"); );
    Vtb_a2o_integration__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ tb_a2o_integration__DOT__unnamedblk3__DOT__i;
    tb_a2o_integration__DOT__unnamedblk3__DOT__i = 0;
    IData/*31:0*/ tb_a2o_integration__DOT__unnamedblk5__DOT__i;
    tb_a2o_integration__DOT__unnamedblk5__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__0__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_integration__DOT__settle__0__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__1__n;
    __Vtask_tb_a2o_integration__DOT__settle__1__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__1__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_integration__DOT__settle__1__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__2__n;
    __Vtask_tb_a2o_integration__DOT__settle__2__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__2__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_integration__DOT__settle__2__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__3__n;
    __Vtask_tb_a2o_integration__DOT__settle__3__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__3__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_integration__DOT__settle__3__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_integration__DOT__chk__4__cond;
    __Vtask_tb_a2o_integration__DOT__chk__4__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__load_hex__5__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_integration__DOT__load_hex__5__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__set_size__6__n;
    __Vtask_tb_a2o_integration__DOT__set_size__6__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__dma__7__n;
    __Vtask_tb_a2o_integration__DOT__dma__7__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__dma__7__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_integration__DOT__dma__7__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__dma__7__nw;
    __Vtask_tb_a2o_integration__DOT__dma__7__nw = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__8__n;
    __Vtask_tb_a2o_integration__DOT__settle__8__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__8__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_integration__DOT__settle__8__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_integration__DOT__chk__9__cond;
    __Vtask_tb_a2o_integration__DOT__chk__9__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_integration__DOT__chk__10__cond;
    __Vtask_tb_a2o_integration__DOT__chk__10__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__dpad__11__b;
    __Vtask_tb_a2o_integration__DOT__dpad__11__b = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__12__n;
    __Vtask_tb_a2o_integration__DOT__settle__12__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__12__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_integration__DOT__settle__12__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__13__n;
    __Vtask_tb_a2o_integration__DOT__settle__13__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__13__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_integration__DOT__settle__13__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__dpad__14__b;
    __Vtask_tb_a2o_integration__DOT__dpad__14__b = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__15__n;
    __Vtask_tb_a2o_integration__DOT__settle__15__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__15__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_integration__DOT__settle__15__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__16__n;
    __Vtask_tb_a2o_integration__DOT__settle__16__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__16__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_integration__DOT__settle__16__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_integration__DOT__chk__17__cond;
    __Vtask_tb_a2o_integration__DOT__chk__17__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__20__n;
    __Vtask_tb_a2o_integration__DOT__settle__20__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__20__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_integration__DOT__settle__20__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__22__n;
    __Vtask_tb_a2o_integration__DOT__settle__22__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__22__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_integration__DOT__settle__22__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__23__n;
    __Vtask_tb_a2o_integration__DOT__settle__23__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__23__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_integration__DOT__settle__23__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_integration__DOT__chk__24__cond;
    __Vtask_tb_a2o_integration__DOT__chk__24__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__27__n;
    __Vtask_tb_a2o_integration__DOT__settle__27__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__27__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_integration__DOT__settle__27__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__29__n;
    __Vtask_tb_a2o_integration__DOT__settle__29__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__29__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_integration__DOT__settle__29__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__30__n;
    __Vtask_tb_a2o_integration__DOT__settle__30__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__30__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_integration__DOT__settle__30__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_integration__DOT__chk__31__cond;
    __Vtask_tb_a2o_integration__DOT__chk__31__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_integration__DOT__chk__32__cond;
    __Vtask_tb_a2o_integration__DOT__chk__32__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__dpad__33__b;
    __Vtask_tb_a2o_integration__DOT__dpad__33__b = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__34__n;
    __Vtask_tb_a2o_integration__DOT__settle__34__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__34__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_integration__DOT__settle__34__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__35__n;
    __Vtask_tb_a2o_integration__DOT__settle__35__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__35__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_integration__DOT__settle__35__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__36__n;
    __Vtask_tb_a2o_integration__DOT__settle__36__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__36__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_integration__DOT__settle__36__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_integration__DOT__chk__37__cond;
    __Vtask_tb_a2o_integration__DOT__chk__37__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__40__n;
    __Vtask_tb_a2o_integration__DOT__settle__40__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__40__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_integration__DOT__settle__40__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__42__n;
    __Vtask_tb_a2o_integration__DOT__settle__42__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__42__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_integration__DOT__settle__42__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__43__n;
    __Vtask_tb_a2o_integration__DOT__settle__43__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__43__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_integration__DOT__settle__43__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_integration__DOT__chk__44__cond;
    __Vtask_tb_a2o_integration__DOT__chk__44__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__wait_cache__45__t;
    __Vtask_tb_a2o_integration__DOT__wait_cache__45__t = 0;
    CData/*0:0*/ __Vtask_tb_a2o_integration__DOT__chk__46__cond;
    __Vtask_tb_a2o_integration__DOT__chk__46__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_integration__DOT__chk__47__cond;
    __Vtask_tb_a2o_integration__DOT__chk__47__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__dpad__48__b;
    __Vtask_tb_a2o_integration__DOT__dpad__48__b = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__49__n;
    __Vtask_tb_a2o_integration__DOT__settle__49__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__49__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_integration__DOT__settle__49__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__50__n;
    __Vtask_tb_a2o_integration__DOT__settle__50__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__50__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_integration__DOT__settle__50__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__51__n;
    __Vtask_tb_a2o_integration__DOT__settle__51__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__51__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_integration__DOT__settle__51__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_integration__DOT__chk__52__cond;
    __Vtask_tb_a2o_integration__DOT__chk__52__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__55__n;
    __Vtask_tb_a2o_integration__DOT__settle__55__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__55__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_integration__DOT__settle__55__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__57__n;
    __Vtask_tb_a2o_integration__DOT__settle__57__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__57__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_integration__DOT__settle__57__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__58__n;
    __Vtask_tb_a2o_integration__DOT__settle__58__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__58__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_integration__DOT__settle__58__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_integration__DOT__chk__59__cond;
    __Vtask_tb_a2o_integration__DOT__chk__59__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_integration__DOT__chk__60__cond;
    __Vtask_tb_a2o_integration__DOT__chk__60__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_integration__DOT__chk__61__cond;
    __Vtask_tb_a2o_integration__DOT__chk__61__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__load_hex__62__unnamedblk1__DOT__i;
    __Vtask_tb_a2o_integration__DOT__load_hex__62__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__dma__63__n;
    __Vtask_tb_a2o_integration__DOT__dma__63__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__dma__63__unnamedblk2__DOT__w;
    __Vtask_tb_a2o_integration__DOT__dma__63__unnamedblk2__DOT__w = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__dma__63__nw;
    __Vtask_tb_a2o_integration__DOT__dma__63__nw = 0;
    CData/*0:0*/ __Vtask_tb_a2o_integration__DOT__chk__64__cond;
    __Vtask_tb_a2o_integration__DOT__chk__64__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__66__n;
    __Vtask_tb_a2o_integration__DOT__settle__66__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__66__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_integration__DOT__settle__66__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_integration__DOT__chk__67__cond;
    __Vtask_tb_a2o_integration__DOT__chk__67__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__69__n;
    __Vtask_tb_a2o_integration__DOT__settle__69__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__69__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_integration__DOT__settle__69__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__70__n;
    __Vtask_tb_a2o_integration__DOT__settle__70__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__70__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_integration__DOT__settle__70__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_integration__DOT__chk__71__cond;
    __Vtask_tb_a2o_integration__DOT__chk__71__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__74__n;
    __Vtask_tb_a2o_integration__DOT__settle__74__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__74__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_integration__DOT__settle__74__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__76__n;
    __Vtask_tb_a2o_integration__DOT__settle__76__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__76__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_integration__DOT__settle__76__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__77__n;
    __Vtask_tb_a2o_integration__DOT__settle__77__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_integration__DOT__settle__77__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_integration__DOT__settle__77__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_integration__DOT__chk__78__cond;
    __Vtask_tb_a2o_integration__DOT__chk__78__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_integration__DOT__chk__79__cond;
    __Vtask_tb_a2o_integration__DOT__chk__79__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_integration__DOT__chk__80__cond;
    __Vtask_tb_a2o_integration__DOT__chk__80__cond = 0;
    // Body
    __Vtask_tb_a2o_integration__DOT__settle__0__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x00000014U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_integration__DOT__settle__0__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_integration___024root____VbeforeTrig_h11c1d375__0(vlSelf, 
                                                                  "@(posedge tb_a2o_integration.clk_m)");
        co_await vlSelfRef.__VtrigSched_h11c1d375__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_integration.clk_m)", 
                                                             "verilog/tb\\tb_a2o_integration.sv", 
                                                             173);
        __Vtask_tb_a2o_integration__DOT__settle__0__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_integration__DOT__settle__0__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_integration.sv", 
                                         173);
    vlSelfRef.tb_a2o_integration__DOT__reset_m = 0U;
    __Vtask_tb_a2o_integration__DOT__settle__1__n = 0x00000014U;
    __Vtask_tb_a2o_integration__DOT__settle__1__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_integration__DOT__settle__1__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = __Vtask_tb_a2o_integration__DOT__settle__1__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_integration__DOT__settle__1__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_integration___024root____VbeforeTrig_h11c1d375__0(vlSelf, 
                                                                  "@(posedge tb_a2o_integration.clk_m)");
        co_await vlSelfRef.__VtrigSched_h11c1d375__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_integration.clk_m)", 
                                                             "verilog/tb\\tb_a2o_integration.sv", 
                                                             173);
        __Vtask_tb_a2o_integration__DOT__settle__1__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_integration__DOT__settle__1__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_integration.sv", 
                                         173);
    vlSelfRef.tb_a2o_integration__DOT__en_set = 1U;
    __Vtask_tb_a2o_integration__DOT__settle__2__n = 3U;
    __Vtask_tb_a2o_integration__DOT__settle__2__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_integration__DOT__settle__2__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = __Vtask_tb_a2o_integration__DOT__settle__2__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_integration__DOT__settle__2__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_integration___024root____VbeforeTrig_h11c1d375__0(vlSelf, 
                                                                  "@(posedge tb_a2o_integration.clk_m)");
        co_await vlSelfRef.__VtrigSched_h11c1d375__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_integration.clk_m)", 
                                                             "verilog/tb\\tb_a2o_integration.sv", 
                                                             173);
        __Vtask_tb_a2o_integration__DOT__settle__2__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_integration__DOT__settle__2__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_integration.sv", 
                                         173);
    vlSelfRef.tb_a2o_integration__DOT__en_set = 0U;
    __Vtask_tb_a2o_integration__DOT__settle__3__n = 0x0000000aU;
    __Vtask_tb_a2o_integration__DOT__settle__3__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_integration__DOT__settle__3__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = __Vtask_tb_a2o_integration__DOT__settle__3__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_integration__DOT__settle__3__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_integration___024root____VbeforeTrig_h11c1d375__0(vlSelf, 
                                                                  "@(posedge tb_a2o_integration.clk_m)");
        co_await vlSelfRef.__VtrigSched_h11c1d375__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_integration.clk_m)", 
                                                             "verilog/tb\\tb_a2o_integration.sv", 
                                                             173);
        __Vtask_tb_a2o_integration__DOT__settle__3__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_integration__DOT__settle__3__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_integration.sv", 
                                         173);
    vlSelfRef.__Vtask_tb_a2o_integration__DOT__chk__4__what = "overlay opens"s;
    __Vtask_tb_a2o_integration__DOT__chk__4__cond = vlSelfRef.tb_a2o_integration__DOT__active;
    vlSelfRef.tb_a2o_integration__DOT__ncheck = ((IData)(1U) 
                                                 + vlSelfRef.tb_a2o_integration__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_integration__DOT__chk__4__cond)))))) {
        vlSelfRef.tb_a2o_integration__DOT__nfail = 
            ((IData)(1U) + vlSelfRef.tb_a2o_integration__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_integration__DOT__chk__4__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.__Vtask_tb_a2o_integration__DOT__load_hex__5__path = "verilog/tb/a2o_vec/regr.hex"s;
    __Vtask_tb_a2o_integration__DOT__load_hex__5__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_integration__DOT__load_hex__5__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_integration__DOT__load_hex__5__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_integration__DOT__load_hex__5__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_integration__DOT__img[(0x000003ffU 
                                                    & __Vtask_tb_a2o_integration__DOT__load_hex__5__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_integration__DOT__load_hex__5__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_integration__DOT__load_hex__5__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_integration__DOT__load_hex__5__path
                 ,  &(vlSelfRef.tb_a2o_integration__DOT__img)
                 , 0, ~0ULL);
    __Vtask_tb_a2o_integration__DOT__set_size__6__n = 0x0000006dU;
    Vtb_a2o_integration___024root____VbeforeTrig_h1831e350__0(vlSelf, 
                                                              "@(negedge tb_a2o_integration.clk_74a)");
    co_await vlSelfRef.__VtrigSched_h1831e350__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_integration.clk_74a)", 
                                                         "verilog/tb\\tb_a2o_integration.sv", 
                                                         172);
    vlSelfRef.tb_a2o_integration__DOT__slot_size = __Vtask_tb_a2o_integration__DOT__set_size__6__n;
    __Vtask_tb_a2o_integration__DOT__dma__7__n = 0x0000006dU;
    __Vtask_tb_a2o_integration__DOT__dma__7__nw = VL_DIVS_III(32, 
                                                              ((IData)(3U) 
                                                               + __Vtask_tb_a2o_integration__DOT__dma__7__n), (IData)(4U));
    __Vtask_tb_a2o_integration__DOT__dma__7__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_integration__DOT__dma__7__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_integration__DOT__dma__7__unnamedblk2__DOT__w, __Vtask_tb_a2o_integration__DOT__dma__7__nw)) {
        Vtb_a2o_integration___024root____VbeforeTrig_h1831e350__0(vlSelf, 
                                                                  "@(negedge tb_a2o_integration.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h1831e350__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_integration.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_integration.sv", 
                                                             164);
        vlSelfRef.tb_a2o_integration__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_integration__DOT__bridge_addr 
            = ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_integration__DOT__dma__7__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_integration__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_integration__DOT__dma__7__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_integration__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_integration__DOT__dma__7__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_integration__DOT__dma__7__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_integration__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_integration__DOT__dma__7__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_integration__DOT__dma__7__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_integration__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_integration__DOT__dma__7__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_integration__DOT__dma__7__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_integration__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_integration__DOT__dma__7__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_integration___024root____VbeforeTrig_h1831e350__0(vlSelf, 
                                                                  "@(negedge tb_a2o_integration.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h1831e350__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_integration.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_integration.sv", 
                                                             168);
        vlSelfRef.tb_a2o_integration__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_integration__DOT__dma__7__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_integration__DOT__dma__7__unnamedblk2__DOT__w);
    }
    __Vtask_tb_a2o_integration__DOT__settle__8__n = 0x0000012cU;
    __Vtask_tb_a2o_integration__DOT__settle__8__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_integration__DOT__settle__8__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = __Vtask_tb_a2o_integration__DOT__settle__8__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_integration__DOT__settle__8__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_integration___024root____VbeforeTrig_h11c1d375__0(vlSelf, 
                                                                  "@(posedge tb_a2o_integration.clk_m)");
        co_await vlSelfRef.__VtrigSched_h11c1d375__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_integration.clk_m)", 
                                                             "verilog/tb\\tb_a2o_integration.sv", 
                                                             173);
        __Vtask_tb_a2o_integration__DOT__settle__8__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_integration__DOT__settle__8__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_integration.sv", 
                                         173);
    vlSelfRef.__Vtask_tb_a2o_integration__DOT__chk__9__what = "profile valid"s;
    __Vtask_tb_a2o_integration__DOT__chk__9__cond = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pub_valid;
    vlSelfRef.tb_a2o_integration__DOT__ncheck = ((IData)(1U) 
                                                 + vlSelfRef.tb_a2o_integration__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_integration__DOT__chk__9__cond)))))) {
        vlSelfRef.tb_a2o_integration__DOT__nfail = 
            ((IData)(1U) + vlSelfRef.tb_a2o_integration__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_integration__DOT__chk__9__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.__Vtask_tb_a2o_integration__DOT__chk__10__what = "page count 2"s;
    __Vtask_tb_a2o_integration__DOT__chk__10__cond 
        = (2U == (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pub_pages));
    vlSelfRef.tb_a2o_integration__DOT__ncheck = ((IData)(1U) 
                                                 + vlSelfRef.tb_a2o_integration__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_integration__DOT__chk__10__cond)))))) {
        vlSelfRef.tb_a2o_integration__DOT__nfail = 
            ((IData)(1U) + vlSelfRef.tb_a2o_integration__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_integration__DOT__chk__10__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_integration__DOT__dpad__11__b = 3U;
    Vtb_a2o_integration___024root____VbeforeTrig_h11c1d434__0(vlSelf, 
                                                              "@(negedge tb_a2o_integration.clk_m)");
    co_await vlSelfRef.__VtrigSched_h11c1d434__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_integration.clk_m)", 
                                                         "verilog/tb\\tb_a2o_integration.sv", 
                                                         175);
    vlSelfRef.tb_a2o_integration__DOT__joystick = ((IData)(vlSelfRef.tb_a2o_integration__DOT__joystick) 
                                                   | (0x0000ffffU 
                                                      & ((IData)(1U) 
                                                         << 
                                                         (0x0000000fU 
                                                          & __Vtask_tb_a2o_integration__DOT__dpad__11__b))));
    __Vtask_tb_a2o_integration__DOT__settle__12__n = 4U;
    __Vtask_tb_a2o_integration__DOT__settle__12__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_integration__DOT__settle__12__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = __Vtask_tb_a2o_integration__DOT__settle__12__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_integration__DOT__settle__12__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_integration___024root____VbeforeTrig_h11c1d375__0(vlSelf, 
                                                                  "@(posedge tb_a2o_integration.clk_m)");
        co_await vlSelfRef.__VtrigSched_h11c1d375__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_integration.clk_m)", 
                                                             "verilog/tb\\tb_a2o_integration.sv", 
                                                             173);
        __Vtask_tb_a2o_integration__DOT__settle__12__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_integration__DOT__settle__12__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_integration.sv", 
                                         173);
    Vtb_a2o_integration___024root____VbeforeTrig_h11c1d434__0(vlSelf, 
                                                              "@(negedge tb_a2o_integration.clk_m)");
    co_await vlSelfRef.__VtrigSched_h11c1d434__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_integration.clk_m)", 
                                                         "verilog/tb\\tb_a2o_integration.sv", 
                                                         176);
    vlSelfRef.tb_a2o_integration__DOT__joystick = (
                                                   (~ 
                                                    ((IData)(1U) 
                                                     << 
                                                     (0x0000000fU 
                                                      & __Vtask_tb_a2o_integration__DOT__dpad__11__b))) 
                                                   & (IData)(vlSelfRef.tb_a2o_integration__DOT__joystick));
    __Vtask_tb_a2o_integration__DOT__settle__13__n = 4U;
    __Vtask_tb_a2o_integration__DOT__settle__13__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_integration__DOT__settle__13__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = __Vtask_tb_a2o_integration__DOT__settle__13__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_integration__DOT__settle__13__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_integration___024root____VbeforeTrig_h11c1d375__0(vlSelf, 
                                                                  "@(posedge tb_a2o_integration.clk_m)");
        co_await vlSelfRef.__VtrigSched_h11c1d375__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_integration.clk_m)", 
                                                             "verilog/tb\\tb_a2o_integration.sv", 
                                                             173);
        __Vtask_tb_a2o_integration__DOT__settle__13__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_integration__DOT__settle__13__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_integration.sv", 
                                         173);
    tb_a2o_integration__DOT__unnamedblk3__DOT__i = 0U;
    while (VL_GTS_III(32, 0x0000000dU, tb_a2o_integration__DOT__unnamedblk3__DOT__i)) {
        __Vtask_tb_a2o_integration__DOT__dpad__14__b = 0U;
        Vtb_a2o_integration___024root____VbeforeTrig_h11c1d434__0(vlSelf, 
                                                                  "@(negedge tb_a2o_integration.clk_m)");
        co_await vlSelfRef.__VtrigSched_h11c1d434__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_integration.clk_m)", 
                                                             "verilog/tb\\tb_a2o_integration.sv", 
                                                             175);
        vlSelfRef.tb_a2o_integration__DOT__joystick 
            = ((IData)(vlSelfRef.tb_a2o_integration__DOT__joystick) 
               | (0x0000ffffU & ((IData)(1U) << (0x0000000fU 
                                                 & __Vtask_tb_a2o_integration__DOT__dpad__14__b))));
        __Vtask_tb_a2o_integration__DOT__settle__15__n = 4U;
        __Vtask_tb_a2o_integration__DOT__settle__15__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
        __Vtask_tb_a2o_integration__DOT__settle__15__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = __Vtask_tb_a2o_integration__DOT__settle__15__n;
        while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_integration__DOT__settle__15__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
            Vtb_a2o_integration___024root____VbeforeTrig_h11c1d375__0(vlSelf, 
                                                                      "@(posedge tb_a2o_integration.clk_m)");
            co_await vlSelfRef.__VtrigSched_h11c1d375__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(posedge tb_a2o_integration.clk_m)", 
                                                                 "verilog/tb\\tb_a2o_integration.sv", 
                                                                 173);
            __Vtask_tb_a2o_integration__DOT__settle__15__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
                = (__Vtask_tb_a2o_integration__DOT__settle__15__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
                   - (IData)(1U));
        }
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_integration.sv", 
                                             173);
        Vtb_a2o_integration___024root____VbeforeTrig_h11c1d434__0(vlSelf, 
                                                                  "@(negedge tb_a2o_integration.clk_m)");
        co_await vlSelfRef.__VtrigSched_h11c1d434__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_integration.clk_m)", 
                                                             "verilog/tb\\tb_a2o_integration.sv", 
                                                             176);
        vlSelfRef.tb_a2o_integration__DOT__joystick 
            = ((~ ((IData)(1U) << (0x0000000fU & __Vtask_tb_a2o_integration__DOT__dpad__14__b))) 
               & (IData)(vlSelfRef.tb_a2o_integration__DOT__joystick));
        __Vtask_tb_a2o_integration__DOT__settle__16__n = 4U;
        __Vtask_tb_a2o_integration__DOT__settle__16__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
        __Vtask_tb_a2o_integration__DOT__settle__16__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = __Vtask_tb_a2o_integration__DOT__settle__16__n;
        while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_integration__DOT__settle__16__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
            Vtb_a2o_integration___024root____VbeforeTrig_h11c1d375__0(vlSelf, 
                                                                      "@(posedge tb_a2o_integration.clk_m)");
            co_await vlSelfRef.__VtrigSched_h11c1d375__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(posedge tb_a2o_integration.clk_m)", 
                                                                 "verilog/tb\\tb_a2o_integration.sv", 
                                                                 173);
            __Vtask_tb_a2o_integration__DOT__settle__16__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
                = (__Vtask_tb_a2o_integration__DOT__settle__16__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
                   - (IData)(1U));
        }
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_integration.sv", 
                                             173);
        tb_a2o_integration__DOT__unnamedblk3__DOT__i 
            = ((IData)(1U) + tb_a2o_integration__DOT__unnamedblk3__DOT__i);
    }
    vlSelfRef.__Vtask_tb_a2o_integration__DOT__chk__17__what = "focused CMD key (0,14)"s;
    __Vtask_tb_a2o_integration__DOT__chk__17__cond 
        = ((0U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_row)) 
           & (0x0eU == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_col)));
    vlSelfRef.tb_a2o_integration__DOT__ncheck = ((IData)(1U) 
                                                 + vlSelfRef.tb_a2o_integration__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_integration__DOT__chk__17__cond)))))) {
        vlSelfRef.tb_a2o_integration__DOT__nfail = 
            ((IData)(1U) + vlSelfRef.tb_a2o_integration__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_integration__DOT__chk__17__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    Vtb_a2o_integration___024root____VbeforeTrig_h11c1d434__0(vlSelf, 
                                                              "@(negedge tb_a2o_integration.clk_m)");
    co_await vlSelfRef.__VtrigSched_h11c1d434__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_integration.clk_m)", 
                                                         "verilog/tb\\tb_a2o_integration.sv", 
                                                         178);
    vlSelfRef.tb_a2o_integration__DOT__joystick = (0x00000010U 
                                                   | (IData)(vlSelfRef.tb_a2o_integration__DOT__joystick));
    __Vtask_tb_a2o_integration__DOT__settle__20__n = 3U;
    __Vtask_tb_a2o_integration__DOT__settle__20__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_integration__DOT__settle__20__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = __Vtask_tb_a2o_integration__DOT__settle__20__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_integration__DOT__settle__20__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_integration___024root____VbeforeTrig_h11c1d375__0(vlSelf, 
                                                                  "@(posedge tb_a2o_integration.clk_m)");
        co_await vlSelfRef.__VtrigSched_h11c1d375__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_integration.clk_m)", 
                                                             "verilog/tb\\tb_a2o_integration.sv", 
                                                             173);
        __Vtask_tb_a2o_integration__DOT__settle__20__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_integration__DOT__settle__20__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_integration.sv", 
                                         173);
    Vtb_a2o_integration___024root____VbeforeTrig_h11c1d434__0(vlSelf, 
                                                              "@(negedge tb_a2o_integration.clk_m)");
    co_await vlSelfRef.__VtrigSched_h11c1d434__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_integration.clk_m)", 
                                                         "verilog/tb\\tb_a2o_integration.sv", 
                                                         179);
    vlSelfRef.tb_a2o_integration__DOT__joystick = (0xffefU 
                                                   & (IData)(vlSelfRef.tb_a2o_integration__DOT__joystick));
    __Vtask_tb_a2o_integration__DOT__settle__22__n = 3U;
    __Vtask_tb_a2o_integration__DOT__settle__22__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_integration__DOT__settle__22__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = __Vtask_tb_a2o_integration__DOT__settle__22__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_integration__DOT__settle__22__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_integration___024root____VbeforeTrig_h11c1d375__0(vlSelf, 
                                                                  "@(posedge tb_a2o_integration.clk_m)");
        co_await vlSelfRef.__VtrigSched_h11c1d375__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_integration.clk_m)", 
                                                             "verilog/tb\\tb_a2o_integration.sv", 
                                                             173);
        __Vtask_tb_a2o_integration__DOT__settle__22__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_integration__DOT__settle__22__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_integration.sv", 
                                         173);
    __Vtask_tb_a2o_integration__DOT__settle__23__n = 5U;
    __Vtask_tb_a2o_integration__DOT__settle__23__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_integration__DOT__settle__23__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = __Vtask_tb_a2o_integration__DOT__settle__23__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_integration__DOT__settle__23__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_integration___024root____VbeforeTrig_h11c1d375__0(vlSelf, 
                                                                  "@(posedge tb_a2o_integration.clk_m)");
        co_await vlSelfRef.__VtrigSched_h11c1d375__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_integration.clk_m)", 
                                                             "verilog/tb\\tb_a2o_integration.sv", 
                                                             173);
        __Vtask_tb_a2o_integration__DOT__settle__23__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_integration__DOT__settle__23__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_integration.sv", 
                                         173);
    vlSelfRef.__Vtask_tb_a2o_integration__DOT__chk__24__what = "CMD->System"s;
    __Vtask_tb_a2o_integration__DOT__chk__24__cond 
        = vlSelfRef.tb_a2o_integration__DOT__commands_page;
    vlSelfRef.tb_a2o_integration__DOT__ncheck = ((IData)(1U) 
                                                 + vlSelfRef.tb_a2o_integration__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_integration__DOT__chk__24__cond)))))) {
        vlSelfRef.tb_a2o_integration__DOT__nfail = 
            ((IData)(1U) + vlSelfRef.tb_a2o_integration__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_integration__DOT__chk__24__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    Vtb_a2o_integration___024root____VbeforeTrig_h11c1d434__0(vlSelf, 
                                                              "@(negedge tb_a2o_integration.clk_m)");
    co_await vlSelfRef.__VtrigSched_h11c1d434__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_integration.clk_m)", 
                                                         "verilog/tb\\tb_a2o_integration.sv", 
                                                         178);
    vlSelfRef.tb_a2o_integration__DOT__joystick = (0x00000010U 
                                                   | (IData)(vlSelfRef.tb_a2o_integration__DOT__joystick));
    __Vtask_tb_a2o_integration__DOT__settle__27__n = 3U;
    __Vtask_tb_a2o_integration__DOT__settle__27__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_integration__DOT__settle__27__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = __Vtask_tb_a2o_integration__DOT__settle__27__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_integration__DOT__settle__27__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_integration___024root____VbeforeTrig_h11c1d375__0(vlSelf, 
                                                                  "@(posedge tb_a2o_integration.clk_m)");
        co_await vlSelfRef.__VtrigSched_h11c1d375__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_integration.clk_m)", 
                                                             "verilog/tb\\tb_a2o_integration.sv", 
                                                             173);
        __Vtask_tb_a2o_integration__DOT__settle__27__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_integration__DOT__settle__27__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_integration.sv", 
                                         173);
    Vtb_a2o_integration___024root____VbeforeTrig_h11c1d434__0(vlSelf, 
                                                              "@(negedge tb_a2o_integration.clk_m)");
    co_await vlSelfRef.__VtrigSched_h11c1d434__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_integration.clk_m)", 
                                                         "verilog/tb\\tb_a2o_integration.sv", 
                                                         179);
    vlSelfRef.tb_a2o_integration__DOT__joystick = (0xffefU 
                                                   & (IData)(vlSelfRef.tb_a2o_integration__DOT__joystick));
    __Vtask_tb_a2o_integration__DOT__settle__29__n = 3U;
    __Vtask_tb_a2o_integration__DOT__settle__29__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_integration__DOT__settle__29__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = __Vtask_tb_a2o_integration__DOT__settle__29__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_integration__DOT__settle__29__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_integration___024root____VbeforeTrig_h11c1d375__0(vlSelf, 
                                                                  "@(posedge tb_a2o_integration.clk_m)");
        co_await vlSelfRef.__VtrigSched_h11c1d375__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_integration.clk_m)", 
                                                             "verilog/tb\\tb_a2o_integration.sv", 
                                                             173);
        __Vtask_tb_a2o_integration__DOT__settle__29__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_integration__DOT__settle__29__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_integration.sv", 
                                         173);
    __Vtask_tb_a2o_integration__DOT__settle__30__n = 5U;
    __Vtask_tb_a2o_integration__DOT__settle__30__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_integration__DOT__settle__30__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = __Vtask_tb_a2o_integration__DOT__settle__30__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_integration__DOT__settle__30__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_integration___024root____VbeforeTrig_h11c1d375__0(vlSelf, 
                                                                  "@(posedge tb_a2o_integration.clk_m)");
        co_await vlSelfRef.__VtrigSched_h11c1d375__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_integration.clk_m)", 
                                                             "verilog/tb\\tb_a2o_integration.sv", 
                                                             173);
        __Vtask_tb_a2o_integration__DOT__settle__30__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_integration__DOT__settle__30__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_integration.sv", 
                                         173);
    vlSelfRef.__Vtask_tb_a2o_integration__DOT__chk__31__what = "System->Game"s;
    __Vtask_tb_a2o_integration__DOT__chk__31__cond 
        = ((IData)(vlSelfRef.tb_a2o_integration__DOT__game_active) 
           & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__commands_page)));
    vlSelfRef.tb_a2o_integration__DOT__ncheck = ((IData)(1U) 
                                                 + vlSelfRef.tb_a2o_integration__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_integration__DOT__chk__31__cond)))))) {
        vlSelfRef.tb_a2o_integration__DOT__nfail = 
            ((IData)(1U) + vlSelfRef.tb_a2o_integration__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_integration__DOT__chk__31__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.__Vtask_tb_a2o_integration__DOT__chk__32__what = "enter at BACK"s;
    __Vtask_tb_a2o_integration__DOT__chk__32__cond 
        = (0x0aU == (IData)(vlSelfRef.tb_a2o_integration__DOT__gcell));
    vlSelfRef.tb_a2o_integration__DOT__ncheck = ((IData)(1U) 
                                                 + vlSelfRef.tb_a2o_integration__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_integration__DOT__chk__32__cond)))))) {
        vlSelfRef.tb_a2o_integration__DOT__nfail = 
            ((IData)(1U) + vlSelfRef.tb_a2o_integration__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_integration__DOT__chk__32__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_integration__DOT__dpad__33__b = 0U;
    Vtb_a2o_integration___024root____VbeforeTrig_h11c1d434__0(vlSelf, 
                                                              "@(negedge tb_a2o_integration.clk_m)");
    co_await vlSelfRef.__VtrigSched_h11c1d434__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_integration.clk_m)", 
                                                         "verilog/tb\\tb_a2o_integration.sv", 
                                                         175);
    vlSelfRef.tb_a2o_integration__DOT__joystick = ((IData)(vlSelfRef.tb_a2o_integration__DOT__joystick) 
                                                   | (0x0000ffffU 
                                                      & ((IData)(1U) 
                                                         << 
                                                         (0x0000000fU 
                                                          & __Vtask_tb_a2o_integration__DOT__dpad__33__b))));
    __Vtask_tb_a2o_integration__DOT__settle__34__n = 4U;
    __Vtask_tb_a2o_integration__DOT__settle__34__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_integration__DOT__settle__34__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = __Vtask_tb_a2o_integration__DOT__settle__34__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_integration__DOT__settle__34__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_integration___024root____VbeforeTrig_h11c1d375__0(vlSelf, 
                                                                  "@(posedge tb_a2o_integration.clk_m)");
        co_await vlSelfRef.__VtrigSched_h11c1d375__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_integration.clk_m)", 
                                                             "verilog/tb\\tb_a2o_integration.sv", 
                                                             173);
        __Vtask_tb_a2o_integration__DOT__settle__34__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_integration__DOT__settle__34__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_integration.sv", 
                                         173);
    Vtb_a2o_integration___024root____VbeforeTrig_h11c1d434__0(vlSelf, 
                                                              "@(negedge tb_a2o_integration.clk_m)");
    co_await vlSelfRef.__VtrigSched_h11c1d434__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_integration.clk_m)", 
                                                         "verilog/tb\\tb_a2o_integration.sv", 
                                                         176);
    vlSelfRef.tb_a2o_integration__DOT__joystick = (
                                                   (~ 
                                                    ((IData)(1U) 
                                                     << 
                                                     (0x0000000fU 
                                                      & __Vtask_tb_a2o_integration__DOT__dpad__33__b))) 
                                                   & (IData)(vlSelfRef.tb_a2o_integration__DOT__joystick));
    __Vtask_tb_a2o_integration__DOT__settle__35__n = 4U;
    __Vtask_tb_a2o_integration__DOT__settle__35__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_integration__DOT__settle__35__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = __Vtask_tb_a2o_integration__DOT__settle__35__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_integration__DOT__settle__35__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_integration___024root____VbeforeTrig_h11c1d375__0(vlSelf, 
                                                                  "@(posedge tb_a2o_integration.clk_m)");
        co_await vlSelfRef.__VtrigSched_h11c1d375__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_integration.clk_m)", 
                                                             "verilog/tb\\tb_a2o_integration.sv", 
                                                             173);
        __Vtask_tb_a2o_integration__DOT__settle__35__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_integration__DOT__settle__35__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_integration.sv", 
                                         173);
    __Vtask_tb_a2o_integration__DOT__settle__36__n = 5U;
    __Vtask_tb_a2o_integration__DOT__settle__36__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_integration__DOT__settle__36__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = __Vtask_tb_a2o_integration__DOT__settle__36__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_integration__DOT__settle__36__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_integration___024root____VbeforeTrig_h11c1d375__0(vlSelf, 
                                                                  "@(posedge tb_a2o_integration.clk_m)");
        co_await vlSelfRef.__VtrigSched_h11c1d375__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_integration.clk_m)", 
                                                             "verilog/tb\\tb_a2o_integration.sv", 
                                                             173);
        __Vtask_tb_a2o_integration__DOT__settle__36__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_integration__DOT__settle__36__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_integration.sv", 
                                         173);
    vlSelfRef.__Vtask_tb_a2o_integration__DOT__chk__37__what = "reached Next"s;
    __Vtask_tb_a2o_integration__DOT__chk__37__cond 
        = (0x0bU == (IData)(vlSelfRef.tb_a2o_integration__DOT__gcell));
    vlSelfRef.tb_a2o_integration__DOT__ncheck = ((IData)(1U) 
                                                 + vlSelfRef.tb_a2o_integration__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_integration__DOT__chk__37__cond)))))) {
        vlSelfRef.tb_a2o_integration__DOT__nfail = 
            ((IData)(1U) + vlSelfRef.tb_a2o_integration__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_integration__DOT__chk__37__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    Vtb_a2o_integration___024root____VbeforeTrig_h11c1d434__0(vlSelf, 
                                                              "@(negedge tb_a2o_integration.clk_m)");
    co_await vlSelfRef.__VtrigSched_h11c1d434__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_integration.clk_m)", 
                                                         "verilog/tb\\tb_a2o_integration.sv", 
                                                         178);
    vlSelfRef.tb_a2o_integration__DOT__joystick = (0x00000010U 
                                                   | (IData)(vlSelfRef.tb_a2o_integration__DOT__joystick));
    __Vtask_tb_a2o_integration__DOT__settle__40__n = 3U;
    __Vtask_tb_a2o_integration__DOT__settle__40__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_integration__DOT__settle__40__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = __Vtask_tb_a2o_integration__DOT__settle__40__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_integration__DOT__settle__40__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_integration___024root____VbeforeTrig_h11c1d375__0(vlSelf, 
                                                                  "@(posedge tb_a2o_integration.clk_m)");
        co_await vlSelfRef.__VtrigSched_h11c1d375__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_integration.clk_m)", 
                                                             "verilog/tb\\tb_a2o_integration.sv", 
                                                             173);
        __Vtask_tb_a2o_integration__DOT__settle__40__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_integration__DOT__settle__40__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_integration.sv", 
                                         173);
    Vtb_a2o_integration___024root____VbeforeTrig_h11c1d434__0(vlSelf, 
                                                              "@(negedge tb_a2o_integration.clk_m)");
    co_await vlSelfRef.__VtrigSched_h11c1d434__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_integration.clk_m)", 
                                                         "verilog/tb\\tb_a2o_integration.sv", 
                                                         179);
    vlSelfRef.tb_a2o_integration__DOT__joystick = (0xffefU 
                                                   & (IData)(vlSelfRef.tb_a2o_integration__DOT__joystick));
    __Vtask_tb_a2o_integration__DOT__settle__42__n = 3U;
    __Vtask_tb_a2o_integration__DOT__settle__42__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_integration__DOT__settle__42__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = __Vtask_tb_a2o_integration__DOT__settle__42__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_integration__DOT__settle__42__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_integration___024root____VbeforeTrig_h11c1d375__0(vlSelf, 
                                                                  "@(posedge tb_a2o_integration.clk_m)");
        co_await vlSelfRef.__VtrigSched_h11c1d375__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_integration.clk_m)", 
                                                             "verilog/tb\\tb_a2o_integration.sv", 
                                                             173);
        __Vtask_tb_a2o_integration__DOT__settle__42__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_integration__DOT__settle__42__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_integration.sv", 
                                         173);
    __Vtask_tb_a2o_integration__DOT__settle__43__n = 0x0000000aU;
    __Vtask_tb_a2o_integration__DOT__settle__43__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_integration__DOT__settle__43__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = __Vtask_tb_a2o_integration__DOT__settle__43__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_integration__DOT__settle__43__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_integration___024root____VbeforeTrig_h11c1d375__0(vlSelf, 
                                                                  "@(posedge tb_a2o_integration.clk_m)");
        co_await vlSelfRef.__VtrigSched_h11c1d375__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_integration.clk_m)", 
                                                             "verilog/tb\\tb_a2o_integration.sv", 
                                                             173);
        __Vtask_tb_a2o_integration__DOT__settle__43__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_integration__DOT__settle__43__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_integration.sv", 
                                         173);
    vlSelfRef.__Vtask_tb_a2o_integration__DOT__chk__44__what = "A on NEXT paged to page2"s;
    __Vtask_tb_a2o_integration__DOT__chk__44__cond 
        = (1U == (IData)(vlSelfRef.tb_a2o_integration__DOT__page_idx));
    vlSelfRef.tb_a2o_integration__DOT__ncheck = ((IData)(1U) 
                                                 + vlSelfRef.tb_a2o_integration__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_integration__DOT__chk__44__cond)))))) {
        vlSelfRef.tb_a2o_integration__DOT__nfail = 
            ((IData)(1U) + vlSelfRef.tb_a2o_integration__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_integration__DOT__chk__44__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_integration__DOT__wait_cache__45__t = 0U;
    while (((~ (IData)(vlSelfRef.tb_a2o_integration__DOT__cache_valid)) 
            & VL_GTS_III(32, 0x00000bb8U, __Vtask_tb_a2o_integration__DOT__wait_cache__45__t))) {
        Vtb_a2o_integration___024root____VbeforeTrig_h11c1d375__0(vlSelf, 
                                                                  "@(posedge tb_a2o_integration.clk_m)");
        co_await vlSelfRef.__VtrigSched_h11c1d375__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_integration.clk_m)", 
                                                             "verilog/tb\\tb_a2o_integration.sv", 
                                                             185);
        __Vtask_tb_a2o_integration__DOT__wait_cache__45__t 
            = ((IData)(1U) + __Vtask_tb_a2o_integration__DOT__wait_cache__45__t);
    }
    vlSelfRef.__Vtask_tb_a2o_integration__DOT__chk__46__what = "cache valid"s;
    __Vtask_tb_a2o_integration__DOT__chk__46__cond 
        = vlSelfRef.tb_a2o_integration__DOT__cache_valid;
    vlSelfRef.tb_a2o_integration__DOT__ncheck = ((IData)(1U) 
                                                 + vlSelfRef.tb_a2o_integration__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_integration__DOT__chk__46__cond)))))) {
        vlSelfRef.tb_a2o_integration__DOT__nfail = 
            ((IData)(1U) + vlSelfRef.tb_a2o_integration__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_integration__DOT__chk__46__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.__Vtask_tb_a2o_integration__DOT__chk__47__what = "page2 has 9 commands"s;
    __Vtask_tb_a2o_integration__DOT__chk__47__cond 
        = (9U == (IData)(vlSelfRef.tb_a2o_integration__DOT__cmd_count));
    vlSelfRef.tb_a2o_integration__DOT__ncheck = ((IData)(1U) 
                                                 + vlSelfRef.tb_a2o_integration__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_integration__DOT__chk__47__cond)))))) {
        vlSelfRef.tb_a2o_integration__DOT__nfail = 
            ((IData)(1U) + vlSelfRef.tb_a2o_integration__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_integration__DOT__chk__47__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_integration__DOT__dpad__48__b = 3U;
    Vtb_a2o_integration___024root____VbeforeTrig_h11c1d434__0(vlSelf, 
                                                              "@(negedge tb_a2o_integration.clk_m)");
    co_await vlSelfRef.__VtrigSched_h11c1d434__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_integration.clk_m)", 
                                                         "verilog/tb\\tb_a2o_integration.sv", 
                                                         175);
    vlSelfRef.tb_a2o_integration__DOT__joystick = ((IData)(vlSelfRef.tb_a2o_integration__DOT__joystick) 
                                                   | (0x0000ffffU 
                                                      & ((IData)(1U) 
                                                         << 
                                                         (0x0000000fU 
                                                          & __Vtask_tb_a2o_integration__DOT__dpad__48__b))));
    __Vtask_tb_a2o_integration__DOT__settle__49__n = 4U;
    __Vtask_tb_a2o_integration__DOT__settle__49__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_integration__DOT__settle__49__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = __Vtask_tb_a2o_integration__DOT__settle__49__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_integration__DOT__settle__49__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_integration___024root____VbeforeTrig_h11c1d375__0(vlSelf, 
                                                                  "@(posedge tb_a2o_integration.clk_m)");
        co_await vlSelfRef.__VtrigSched_h11c1d375__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_integration.clk_m)", 
                                                             "verilog/tb\\tb_a2o_integration.sv", 
                                                             173);
        __Vtask_tb_a2o_integration__DOT__settle__49__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_integration__DOT__settle__49__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_integration.sv", 
                                         173);
    Vtb_a2o_integration___024root____VbeforeTrig_h11c1d434__0(vlSelf, 
                                                              "@(negedge tb_a2o_integration.clk_m)");
    co_await vlSelfRef.__VtrigSched_h11c1d434__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_integration.clk_m)", 
                                                         "verilog/tb\\tb_a2o_integration.sv", 
                                                         176);
    vlSelfRef.tb_a2o_integration__DOT__joystick = (
                                                   (~ 
                                                    ((IData)(1U) 
                                                     << 
                                                     (0x0000000fU 
                                                      & __Vtask_tb_a2o_integration__DOT__dpad__48__b))) 
                                                   & (IData)(vlSelfRef.tb_a2o_integration__DOT__joystick));
    __Vtask_tb_a2o_integration__DOT__settle__50__n = 4U;
    __Vtask_tb_a2o_integration__DOT__settle__50__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_integration__DOT__settle__50__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = __Vtask_tb_a2o_integration__DOT__settle__50__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_integration__DOT__settle__50__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_integration___024root____VbeforeTrig_h11c1d375__0(vlSelf, 
                                                                  "@(posedge tb_a2o_integration.clk_m)");
        co_await vlSelfRef.__VtrigSched_h11c1d375__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_integration.clk_m)", 
                                                             "verilog/tb\\tb_a2o_integration.sv", 
                                                             173);
        __Vtask_tb_a2o_integration__DOT__settle__50__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_integration__DOT__settle__50__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_integration.sv", 
                                         173);
    __Vtask_tb_a2o_integration__DOT__settle__51__n = 5U;
    __Vtask_tb_a2o_integration__DOT__settle__51__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_integration__DOT__settle__51__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = __Vtask_tb_a2o_integration__DOT__settle__51__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_integration__DOT__settle__51__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_integration___024root____VbeforeTrig_h11c1d375__0(vlSelf, 
                                                                  "@(posedge tb_a2o_integration.clk_m)");
        co_await vlSelfRef.__VtrigSched_h11c1d375__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_integration.clk_m)", 
                                                             "verilog/tb\\tb_a2o_integration.sv", 
                                                             173);
        __Vtask_tb_a2o_integration__DOT__settle__51__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_integration__DOT__settle__51__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_integration.sv", 
                                         173);
    vlSelfRef.__Vtask_tb_a2o_integration__DOT__chk__52__what = "reached cell8 (9th command)"s;
    __Vtask_tb_a2o_integration__DOT__chk__52__cond 
        = (8U == (IData)(vlSelfRef.tb_a2o_integration__DOT__gcell));
    vlSelfRef.tb_a2o_integration__DOT__ncheck = ((IData)(1U) 
                                                 + vlSelfRef.tb_a2o_integration__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_integration__DOT__chk__52__cond)))))) {
        vlSelfRef.tb_a2o_integration__DOT__nfail = 
            ((IData)(1U) + vlSelfRef.tb_a2o_integration__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_integration__DOT__chk__52__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.tb_a2o_integration__DOT__unnamedblk4__DOT__e0 
        = vlSelfRef.tb_a2o_integration__DOT__ev_count;
    Vtb_a2o_integration___024root____VbeforeTrig_h11c1d434__0(vlSelf, 
                                                              "@(negedge tb_a2o_integration.clk_m)");
    co_await vlSelfRef.__VtrigSched_h11c1d434__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_integration.clk_m)", 
                                                         "verilog/tb\\tb_a2o_integration.sv", 
                                                         178);
    vlSelfRef.tb_a2o_integration__DOT__joystick = (0x00000010U 
                                                   | (IData)(vlSelfRef.tb_a2o_integration__DOT__joystick));
    __Vtask_tb_a2o_integration__DOT__settle__55__n = 3U;
    __Vtask_tb_a2o_integration__DOT__settle__55__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_integration__DOT__settle__55__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = __Vtask_tb_a2o_integration__DOT__settle__55__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_integration__DOT__settle__55__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_integration___024root____VbeforeTrig_h11c1d375__0(vlSelf, 
                                                                  "@(posedge tb_a2o_integration.clk_m)");
        co_await vlSelfRef.__VtrigSched_h11c1d375__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_integration.clk_m)", 
                                                             "verilog/tb\\tb_a2o_integration.sv", 
                                                             173);
        __Vtask_tb_a2o_integration__DOT__settle__55__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_integration__DOT__settle__55__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_integration.sv", 
                                         173);
    Vtb_a2o_integration___024root____VbeforeTrig_h11c1d434__0(vlSelf, 
                                                              "@(negedge tb_a2o_integration.clk_m)");
    co_await vlSelfRef.__VtrigSched_h11c1d434__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_integration.clk_m)", 
                                                         "verilog/tb\\tb_a2o_integration.sv", 
                                                         179);
    vlSelfRef.tb_a2o_integration__DOT__joystick = (0xffefU 
                                                   & (IData)(vlSelfRef.tb_a2o_integration__DOT__joystick));
    __Vtask_tb_a2o_integration__DOT__settle__57__n = 3U;
    __Vtask_tb_a2o_integration__DOT__settle__57__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_integration__DOT__settle__57__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = __Vtask_tb_a2o_integration__DOT__settle__57__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_integration__DOT__settle__57__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_integration___024root____VbeforeTrig_h11c1d375__0(vlSelf, 
                                                                  "@(posedge tb_a2o_integration.clk_m)");
        co_await vlSelfRef.__VtrigSched_h11c1d375__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_integration.clk_m)", 
                                                             "verilog/tb\\tb_a2o_integration.sv", 
                                                             173);
        __Vtask_tb_a2o_integration__DOT__settle__57__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_integration__DOT__settle__57__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_integration.sv", 
                                         173);
    __Vtask_tb_a2o_integration__DOT__settle__58__n = 6U;
    __Vtask_tb_a2o_integration__DOT__settle__58__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_integration__DOT__settle__58__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = __Vtask_tb_a2o_integration__DOT__settle__58__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_integration__DOT__settle__58__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_integration___024root____VbeforeTrig_h11c1d375__0(vlSelf, 
                                                                  "@(posedge tb_a2o_integration.clk_m)");
        co_await vlSelfRef.__VtrigSched_h11c1d375__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_integration.clk_m)", 
                                                             "verilog/tb\\tb_a2o_integration.sv", 
                                                             173);
        __Vtask_tb_a2o_integration__DOT__settle__58__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_integration__DOT__settle__58__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_integration.sv", 
                                         173);
    vlSelfRef.__Vtask_tb_a2o_integration__DOT__chk__59__what = "A1 exactly one press+release"s;
    __Vtask_tb_a2o_integration__DOT__chk__59__cond 
        = (2U == (vlSelfRef.tb_a2o_integration__DOT__ev_count 
                  - vlSelfRef.tb_a2o_integration__DOT__unnamedblk4__DOT__e0));
    vlSelfRef.tb_a2o_integration__DOT__ncheck = ((IData)(1U) 
                                                 + vlSelfRef.tb_a2o_integration__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_integration__DOT__chk__59__cond)))))) {
        vlSelfRef.tb_a2o_integration__DOT__nfail = 
            ((IData)(1U) + vlSelfRef.tb_a2o_integration__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_integration__DOT__chk__59__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.__Vtask_tb_a2o_integration__DOT__chk__60__what = "A1 dispatched key I (0x49), the 9th command's key"s;
    __Vtask_tb_a2o_integration__DOT__chk__60__cond 
        = (0x49U == (IData)(vlSelfRef.tb_a2o_integration__DOT__virtual_code));
    vlSelfRef.tb_a2o_integration__DOT__ncheck = ((IData)(1U) 
                                                 + vlSelfRef.tb_a2o_integration__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_integration__DOT__chk__60__cond)))))) {
        vlSelfRef.tb_a2o_integration__DOT__nfail = 
            ((IData)(1U) + vlSelfRef.tb_a2o_integration__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_integration__DOT__chk__60__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.__Vtask_tb_a2o_integration__DOT__chk__61__what = "A1 key released"s;
    __Vtask_tb_a2o_integration__DOT__chk__61__cond 
        = (1U & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__virtual_pressed)));
    vlSelfRef.tb_a2o_integration__DOT__ncheck = ((IData)(1U) 
                                                 + vlSelfRef.tb_a2o_integration__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_integration__DOT__chk__61__cond)))))) {
        vlSelfRef.tb_a2o_integration__DOT__nfail = 
            ((IData)(1U) + vlSelfRef.tb_a2o_integration__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_integration__DOT__chk__61__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.__Vtask_tb_a2o_integration__DOT__load_hex__62__path = "verilog/tb/a2o_vec/regr.hex"s;
    __Vtask_tb_a2o_integration__DOT__load_hex__62__unnamedblk1__DOT__i = 0U;
    __Vtask_tb_a2o_integration__DOT__load_hex__62__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, __Vtask_tb_a2o_integration__DOT__load_hex__62__unnamedblk1__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & __Vtask_tb_a2o_integration__DOT__load_hex__62__unnamedblk1__DOT__i))))) {
            vlSelfRef.tb_a2o_integration__DOT__img[(0x000003ffU 
                                                    & __Vtask_tb_a2o_integration__DOT__load_hex__62__unnamedblk1__DOT__i)] = 0xaaU;
        }
        __Vtask_tb_a2o_integration__DOT__load_hex__62__unnamedblk1__DOT__i 
            = ((IData)(1U) + __Vtask_tb_a2o_integration__DOT__load_hex__62__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, vlSelfRef.__Vtask_tb_a2o_integration__DOT__load_hex__62__path
                 ,  &(vlSelfRef.tb_a2o_integration__DOT__img)
                 , 0, ~0ULL);
    tb_a2o_integration__DOT__unnamedblk5__DOT__i = 0U;
    while (VL_GTES_III(32, 0x00000200U, tb_a2o_integration__DOT__unnamedblk5__DOT__i)) {
        if (VL_LIKELY(((0x0200U >= (0x000003ffU & tb_a2o_integration__DOT__unnamedblk5__DOT__i))))) {
            vlSelfRef.tb_a2o_integration__DOT__img[(0x000003ffU 
                                                    & tb_a2o_integration__DOT__unnamedblk5__DOT__i)] = 0xaaU;
        }
        tb_a2o_integration__DOT__unnamedblk5__DOT__i 
            = ((IData)(1U) + tb_a2o_integration__DOT__unnamedblk5__DOT__i);
    }
    VL_READMEM_N(true, 8, 513, 0, "verilog/tb/a2o_vec/regr.hex"s
                 ,  &(vlSelfRef.tb_a2o_integration__DOT__img)
                 , 0, ~0ULL);
    vlSelfRef.tb_a2o_integration__DOT__unnamedblk6__DOT__j = 0x0000006cU;
    {
        while (VL_LTES_III(32, 0U, vlSelfRef.tb_a2o_integration__DOT__unnamedblk6__DOT__j)) {
            if ((0x49U == ((0x0200U >= (0x000003ffU 
                                        & vlSelfRef.tb_a2o_integration__DOT__unnamedblk6__DOT__j))
                            ? vlSelfRef.tb_a2o_integration__DOT__img
                           [(0x000003ffU & vlSelfRef.tb_a2o_integration__DOT__unnamedblk6__DOT__j)]
                            : 0U))) {
                if (VL_LIKELY(((0x0200U >= (0x000003ffU 
                                            & vlSelfRef.tb_a2o_integration__DOT__unnamedblk6__DOT__j))))) {
                    vlSelfRef.tb_a2o_integration__DOT__img[(0x000003ffU 
                                                            & vlSelfRef.tb_a2o_integration__DOT__unnamedblk6__DOT__j)] = 0x5aU;
                }
                goto __Vlabel0;
            }
            vlSelfRef.tb_a2o_integration__DOT__unnamedblk6__DOT__j 
                = (vlSelfRef.tb_a2o_integration__DOT__unnamedblk6__DOT__j 
                   - (IData)(1U));
        }
        __Vlabel0: ;
    }
    __Vtask_tb_a2o_integration__DOT__dma__63__n = 0x0000006dU;
    __Vtask_tb_a2o_integration__DOT__dma__63__nw = 
        VL_DIVS_III(32, ((IData)(3U) + __Vtask_tb_a2o_integration__DOT__dma__63__n), (IData)(4U));
    __Vtask_tb_a2o_integration__DOT__dma__63__unnamedblk2__DOT__w = 0U;
    __Vtask_tb_a2o_integration__DOT__dma__63__unnamedblk2__DOT__w = 0U;
    while (VL_LTS_III(32, __Vtask_tb_a2o_integration__DOT__dma__63__unnamedblk2__DOT__w, __Vtask_tb_a2o_integration__DOT__dma__63__nw)) {
        Vtb_a2o_integration___024root____VbeforeTrig_h1831e350__0(vlSelf, 
                                                                  "@(negedge tb_a2o_integration.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h1831e350__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_integration.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_integration.sv", 
                                                             164);
        vlSelfRef.tb_a2o_integration__DOT__bridge_wr = 1U;
        vlSelfRef.tb_a2o_integration__DOT__bridge_addr 
            = ((IData)(0x01f20000U) + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_integration__DOT__dma__63__unnamedblk2__DOT__w));
        vlSelfRef.tb_a2o_integration__DOT__bridge_wr_data 
            = (((((0x0200U >= (0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_integration__DOT__dma__63__unnamedblk2__DOT__w)))
                   ? vlSelfRef.tb_a2o_integration__DOT__img
                  [(0x000003ffU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_integration__DOT__dma__63__unnamedblk2__DOT__w))]
                   : 0U) << 0x00000018U) | (((0x0200U 
                                              >= (0x000003ffU 
                                                  & ((IData)(1U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_integration__DOT__dma__63__unnamedblk2__DOT__w))))
                                              ? vlSelfRef.tb_a2o_integration__DOT__img
                                             [(0x000003ffU 
                                               & ((IData)(1U) 
                                                  + 
                                                  VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_integration__DOT__dma__63__unnamedblk2__DOT__w)))]
                                              : 0U) 
                                            << 0x00000010U)) 
               | ((((0x0200U >= (0x000003ffU & ((IData)(2U) 
                                                + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_integration__DOT__dma__63__unnamedblk2__DOT__w))))
                     ? vlSelfRef.tb_a2o_integration__DOT__img
                    [(0x000003ffU & ((IData)(2U) + 
                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_integration__DOT__dma__63__unnamedblk2__DOT__w)))]
                     : 0U) << 8U) | ((0x0200U >= (0x000003ffU 
                                                  & ((IData)(3U) 
                                                     + 
                                                     VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_integration__DOT__dma__63__unnamedblk2__DOT__w))))
                                      ? vlSelfRef.tb_a2o_integration__DOT__img
                                     [(0x000003ffU 
                                       & ((IData)(3U) 
                                          + VL_MULS_III(32, (IData)(4U), __Vtask_tb_a2o_integration__DOT__dma__63__unnamedblk2__DOT__w)))]
                                      : 0U)));
        Vtb_a2o_integration___024root____VbeforeTrig_h1831e350__0(vlSelf, 
                                                                  "@(negedge tb_a2o_integration.clk_74a)");
        co_await vlSelfRef.__VtrigSched_h1831e350__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_integration.clk_74a)", 
                                                             "verilog/tb\\tb_a2o_integration.sv", 
                                                             168);
        vlSelfRef.tb_a2o_integration__DOT__bridge_wr = 0U;
        __Vtask_tb_a2o_integration__DOT__dma__63__unnamedblk2__DOT__w 
            = ((IData)(1U) + __Vtask_tb_a2o_integration__DOT__dma__63__unnamedblk2__DOT__w);
    }
    while (((IData)(vlSelfRef.tb_a2o_integration__DOT__cache_valid) 
            & VL_GTS_III(32, 0x00001388U, vlSelfRef.tb_a2o_integration__DOT__unnamedblk7__DOT__t))) {
        Vtb_a2o_integration___024root____VbeforeTrig_h11c1d375__0(vlSelf, 
                                                                  "@(posedge tb_a2o_integration.clk_m)");
        co_await vlSelfRef.__VtrigSched_h11c1d375__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_integration.clk_m)", 
                                                             "verilog/tb\\tb_a2o_integration.sv", 
                                                             263);
        vlSelfRef.tb_a2o_integration__DOT__unnamedblk7__DOT__t 
            = ((IData)(1U) + vlSelfRef.tb_a2o_integration__DOT__unnamedblk7__DOT__t);
    }
    vlSelfRef.__Vtask_tb_a2o_integration__DOT__chk__64__what = "A2 cache invalidated on replacement"s;
    __Vtask_tb_a2o_integration__DOT__chk__64__cond 
        = (1U & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__cache_valid)));
    vlSelfRef.tb_a2o_integration__DOT__ncheck = ((IData)(1U) 
                                                 + vlSelfRef.tb_a2o_integration__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_integration__DOT__chk__64__cond)))))) {
        vlSelfRef.tb_a2o_integration__DOT__nfail = 
            ((IData)(1U) + vlSelfRef.tb_a2o_integration__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_integration__DOT__chk__64__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.tb_a2o_integration__DOT__unnamedblk8__DOT__e0 
        = vlSelfRef.tb_a2o_integration__DOT__ev_count;
    Vtb_a2o_integration___024root____VbeforeTrig_h11c1d434__0(vlSelf, 
                                                              "@(negedge tb_a2o_integration.clk_m)");
    co_await vlSelfRef.__VtrigSched_h11c1d434__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_integration.clk_m)", 
                                                         "verilog/tb\\tb_a2o_integration.sv", 
                                                         178);
    vlSelfRef.tb_a2o_integration__DOT__joystick = (0x00000010U 
                                                   | (IData)(vlSelfRef.tb_a2o_integration__DOT__joystick));
    __Vtask_tb_a2o_integration__DOT__settle__66__n = 3U;
    __Vtask_tb_a2o_integration__DOT__settle__66__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_integration__DOT__settle__66__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = __Vtask_tb_a2o_integration__DOT__settle__66__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_integration__DOT__settle__66__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_integration___024root____VbeforeTrig_h11c1d375__0(vlSelf, 
                                                                  "@(posedge tb_a2o_integration.clk_m)");
        co_await vlSelfRef.__VtrigSched_h11c1d375__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_integration.clk_m)", 
                                                             "verilog/tb\\tb_a2o_integration.sv", 
                                                             173);
        __Vtask_tb_a2o_integration__DOT__settle__66__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_integration__DOT__settle__66__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_integration.sv", 
                                         173);
    while (((~ (IData)(vlSelfRef.tb_a2o_integration__DOT__cache_valid)) 
            & VL_GTS_III(32, 0x00001388U, vlSelfRef.tb_a2o_integration__DOT__unnamedblk8__DOT__t))) {
        Vtb_a2o_integration___024root____VbeforeTrig_h11c1d375__0(vlSelf, 
                                                                  "@(posedge tb_a2o_integration.clk_m)");
        co_await vlSelfRef.__VtrigSched_h11c1d375__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_integration.clk_m)", 
                                                             "verilog/tb\\tb_a2o_integration.sv", 
                                                             273);
        vlSelfRef.tb_a2o_integration__DOT__unnamedblk8__DOT__t 
            = ((IData)(1U) + vlSelfRef.tb_a2o_integration__DOT__unnamedblk8__DOT__t);
    }
    vlSelfRef.__Vtask_tb_a2o_integration__DOT__chk__67__what = "A2 refill done"s;
    __Vtask_tb_a2o_integration__DOT__chk__67__cond 
        = vlSelfRef.tb_a2o_integration__DOT__cache_valid;
    vlSelfRef.tb_a2o_integration__DOT__ncheck = ((IData)(1U) 
                                                 + vlSelfRef.tb_a2o_integration__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_integration__DOT__chk__67__cond)))))) {
        vlSelfRef.tb_a2o_integration__DOT__nfail = 
            ((IData)(1U) + vlSelfRef.tb_a2o_integration__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_integration__DOT__chk__67__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    Vtb_a2o_integration___024root____VbeforeTrig_h11c1d434__0(vlSelf, 
                                                              "@(negedge tb_a2o_integration.clk_m)");
    co_await vlSelfRef.__VtrigSched_h11c1d434__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_integration.clk_m)", 
                                                         "verilog/tb\\tb_a2o_integration.sv", 
                                                         179);
    vlSelfRef.tb_a2o_integration__DOT__joystick = (0xffefU 
                                                   & (IData)(vlSelfRef.tb_a2o_integration__DOT__joystick));
    __Vtask_tb_a2o_integration__DOT__settle__69__n = 3U;
    __Vtask_tb_a2o_integration__DOT__settle__69__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_integration__DOT__settle__69__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = __Vtask_tb_a2o_integration__DOT__settle__69__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_integration__DOT__settle__69__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_integration___024root____VbeforeTrig_h11c1d375__0(vlSelf, 
                                                                  "@(posedge tb_a2o_integration.clk_m)");
        co_await vlSelfRef.__VtrigSched_h11c1d375__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_integration.clk_m)", 
                                                             "verilog/tb\\tb_a2o_integration.sv", 
                                                             173);
        __Vtask_tb_a2o_integration__DOT__settle__69__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_integration__DOT__settle__69__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_integration.sv", 
                                         173);
    __Vtask_tb_a2o_integration__DOT__settle__70__n = 0x0000000aU;
    __Vtask_tb_a2o_integration__DOT__settle__70__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_integration__DOT__settle__70__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = __Vtask_tb_a2o_integration__DOT__settle__70__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_integration__DOT__settle__70__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_integration___024root____VbeforeTrig_h11c1d375__0(vlSelf, 
                                                                  "@(posedge tb_a2o_integration.clk_m)");
        co_await vlSelfRef.__VtrigSched_h11c1d375__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_integration.clk_m)", 
                                                             "verilog/tb\\tb_a2o_integration.sv", 
                                                             173);
        __Vtask_tb_a2o_integration__DOT__settle__70__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_integration__DOT__settle__70__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_integration.sv", 
                                         173);
    vlSelfRef.__Vtask_tb_a2o_integration__DOT__chk__71__what = "A2 zero virtual events across the replacement window"s;
    __Vtask_tb_a2o_integration__DOT__chk__71__cond 
        = (vlSelfRef.tb_a2o_integration__DOT__ev_count 
           == vlSelfRef.tb_a2o_integration__DOT__unnamedblk8__DOT__e0);
    vlSelfRef.tb_a2o_integration__DOT__ncheck = ((IData)(1U) 
                                                 + vlSelfRef.tb_a2o_integration__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_integration__DOT__chk__71__cond)))))) {
        vlSelfRef.tb_a2o_integration__DOT__nfail = 
            ((IData)(1U) + vlSelfRef.tb_a2o_integration__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_integration__DOT__chk__71__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.tb_a2o_integration__DOT__unnamedblk9__DOT__e0 
        = vlSelfRef.tb_a2o_integration__DOT__ev_count;
    Vtb_a2o_integration___024root____VbeforeTrig_h11c1d434__0(vlSelf, 
                                                              "@(negedge tb_a2o_integration.clk_m)");
    co_await vlSelfRef.__VtrigSched_h11c1d434__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_integration.clk_m)", 
                                                         "verilog/tb\\tb_a2o_integration.sv", 
                                                         178);
    vlSelfRef.tb_a2o_integration__DOT__joystick = (0x00000010U 
                                                   | (IData)(vlSelfRef.tb_a2o_integration__DOT__joystick));
    __Vtask_tb_a2o_integration__DOT__settle__74__n = 3U;
    __Vtask_tb_a2o_integration__DOT__settle__74__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_integration__DOT__settle__74__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = __Vtask_tb_a2o_integration__DOT__settle__74__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_integration__DOT__settle__74__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_integration___024root____VbeforeTrig_h11c1d375__0(vlSelf, 
                                                                  "@(posedge tb_a2o_integration.clk_m)");
        co_await vlSelfRef.__VtrigSched_h11c1d375__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_integration.clk_m)", 
                                                             "verilog/tb\\tb_a2o_integration.sv", 
                                                             173);
        __Vtask_tb_a2o_integration__DOT__settle__74__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_integration__DOT__settle__74__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_integration.sv", 
                                         173);
    Vtb_a2o_integration___024root____VbeforeTrig_h11c1d434__0(vlSelf, 
                                                              "@(negedge tb_a2o_integration.clk_m)");
    co_await vlSelfRef.__VtrigSched_h11c1d434__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_integration.clk_m)", 
                                                         "verilog/tb\\tb_a2o_integration.sv", 
                                                         179);
    vlSelfRef.tb_a2o_integration__DOT__joystick = (0xffefU 
                                                   & (IData)(vlSelfRef.tb_a2o_integration__DOT__joystick));
    __Vtask_tb_a2o_integration__DOT__settle__76__n = 3U;
    __Vtask_tb_a2o_integration__DOT__settle__76__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_integration__DOT__settle__76__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = __Vtask_tb_a2o_integration__DOT__settle__76__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_integration__DOT__settle__76__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_integration___024root____VbeforeTrig_h11c1d375__0(vlSelf, 
                                                                  "@(posedge tb_a2o_integration.clk_m)");
        co_await vlSelfRef.__VtrigSched_h11c1d375__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_integration.clk_m)", 
                                                             "verilog/tb\\tb_a2o_integration.sv", 
                                                             173);
        __Vtask_tb_a2o_integration__DOT__settle__76__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_integration__DOT__settle__76__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_integration.sv", 
                                         173);
    __Vtask_tb_a2o_integration__DOT__settle__77__n = 6U;
    __Vtask_tb_a2o_integration__DOT__settle__77__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    __Vtask_tb_a2o_integration__DOT__settle__77__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = __Vtask_tb_a2o_integration__DOT__settle__77__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_integration__DOT__settle__77__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_integration___024root____VbeforeTrig_h11c1d375__0(vlSelf, 
                                                                  "@(posedge tb_a2o_integration.clk_m)");
        co_await vlSelfRef.__VtrigSched_h11c1d375__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_integration.clk_m)", 
                                                             "verilog/tb\\tb_a2o_integration.sv", 
                                                             173);
        __Vtask_tb_a2o_integration__DOT__settle__77__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_integration__DOT__settle__77__tb_a2o_integration__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_integration.sv", 
                                         173);
    vlSelfRef.__Vtask_tb_a2o_integration__DOT__chk__78__what = "A2 exactly one press+release after refill"s;
    __Vtask_tb_a2o_integration__DOT__chk__78__cond 
        = (2U == (vlSelfRef.tb_a2o_integration__DOT__ev_count 
                  - vlSelfRef.tb_a2o_integration__DOT__unnamedblk9__DOT__e0));
    vlSelfRef.tb_a2o_integration__DOT__ncheck = ((IData)(1U) 
                                                 + vlSelfRef.tb_a2o_integration__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_integration__DOT__chk__78__cond)))))) {
        vlSelfRef.tb_a2o_integration__DOT__nfail = 
            ((IData)(1U) + vlSelfRef.tb_a2o_integration__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_integration__DOT__chk__78__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.__Vtask_tb_a2o_integration__DOT__chk__79__what = "A2 dispatched NEW key Z (0x5A) after refill"s;
    __Vtask_tb_a2o_integration__DOT__chk__79__cond 
        = (0x5aU == (IData)(vlSelfRef.tb_a2o_integration__DOT__virtual_code));
    vlSelfRef.tb_a2o_integration__DOT__ncheck = ((IData)(1U) 
                                                 + vlSelfRef.tb_a2o_integration__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_integration__DOT__chk__79__cond)))))) {
        vlSelfRef.tb_a2o_integration__DOT__nfail = 
            ((IData)(1U) + vlSelfRef.tb_a2o_integration__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_integration__DOT__chk__79__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.__Vtask_tb_a2o_integration__DOT__chk__80__what = "A2 key released"s;
    __Vtask_tb_a2o_integration__DOT__chk__80__cond 
        = (1U & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__virtual_pressed)));
    vlSelfRef.tb_a2o_integration__DOT__ncheck = ((IData)(1U) 
                                                 + vlSelfRef.tb_a2o_integration__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_integration__DOT__chk__80__cond)))))) {
        vlSelfRef.tb_a2o_integration__DOT__nfail = 
            ((IData)(1U) + vlSelfRef.tb_a2o_integration__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_integration__DOT__chk__80__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    VL_WRITEF_NX("TB: A2O-INTEGRATION %s (nfail=%0d checks=%0d)\n",3
                 , '#',32,((0U == vlSelfRef.tb_a2o_integration__DOT__nfail)
                            ? 0x50415353U : 0x4641494cU)
                 , '~',32,vlSelfRef.tb_a2o_integration__DOT__nfail
                 , '~',32,vlSelfRef.tb_a2o_integration__DOT__ncheck);
    if (VL_UNLIKELY(((0U == vlSelfRef.tb_a2o_integration__DOT__nfail)))) {
        VL_WRITEF_NX("TB: A2O-INTEGRATION PASS\n",0);
    }
    VL_FINISH_MT("verilog/tb\\tb_a2o_integration.sv", 290, "");
    co_return;
}

VlCoroutine Vtb_a2o_integration___024root___eval_initial__TOP__Vtiming__3(Vtb_a2o_integration___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_integration___024root___eval_initial__TOP__Vtiming__3\n"); );
    Vtb_a2o_integration__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    co_await vlSelfRef.__VdlySched.delay(0x0000000df8475800ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_integration.sv", 
                                         293);
    VL_WRITEF_NX("TB: A2O-INTEGRATION FAIL (watchdog)\n",0);
    VL_FINISH_MT("verilog/tb\\tb_a2o_integration.sv", 293, "");
    co_return;
}

void Vtb_a2o_integration___024root___eval_triggers_ext__act(Vtb_a2o_integration___024root* vlSelf, const VlUnpacked<QData/*63:0*/, 2> &latched) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_integration___024root___eval_triggers_ext__act\n"); );
    Vtb_a2o_integration__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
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

bool Vtb_a2o_integration___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 2> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_integration___024root___trigger_anySet__act\n"); );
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

void Vtb_a2o_integration___024root___act_sequent__TOP__0(Vtb_a2o_integration___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_integration___024root___act_sequent__TOP__0\n"); );
    Vtb_a2o_integration__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__pt_sync 
        = vlSelfRef.tb_a2o_integration__DOT__cache__DOT__pt_sync;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__sz_s3 
        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sz_s3;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__ms_divider 
        = vlSelfRef.tb_a2o_integration__DOT__kb__DOT__ms_divider;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__state 
        = vlSelfRef.tb_a2o_integration__DOT__cache__DOT__state;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache_valid 
        = vlSelfRef.tb_a2o_integration__DOT__cache_valid;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__cached_page 
        = vlSelfRef.tb_a2o_integration__DOT__cache__DOT__cached_page;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__coff 
        = vlSelfRef.tb_a2o_integration__DOT__cache__DOT__coff;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__ci 
        = vlSelfRef.tb_a2o_integration__DOT__cache__DOT__ci;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__lj 
        = vlSelfRef.tb_a2o_integration__DOT__cache__DOT__lj;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__llen 
        = vlSelfRef.tb_a2o_integration__DOT__cache__DOT__llen;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__ki 
        = vlSelfRef.tb_a2o_integration__DOT__cache__DOT__ki;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__klen 
        = vlSelfRef.tb_a2o_integration__DOT__cache__DOT__klen;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__cc 
        = vlSelfRef.tb_a2o_integration__DOT__cache__DOT__cc;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__ni 
        = vlSelfRef.tb_a2o_integration__DOT__cache__DOT__ni;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__nlen 
        = vlSelfRef.tb_a2o_integration__DOT__cache__DOT__nlen;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__base 
        = vlSelfRef.tb_a2o_integration__DOT__cache__DOT__base;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__vstate 
        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__vstate;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_wait 
        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_wait;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__prot_bank_m 
        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__prot_bank_m;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__ack_tgl 
        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__ack_tgl;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__pub_toggle 
        = vlSelfRef.tb_a2o_integration__DOT__pub_toggle;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__pub_bank 
        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pub_bank;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__pub_valid 
        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pub_valid;
    vlSelfRef.__VdlySet__tb_a2o_integration__DOT__loader__DOT__pt_start__v0 = 0U;
    vlSelfRef.__VdlySet__tb_a2o_integration__DOT__loader__DOT__pt_start__v1 = 0U;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_ci 
        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_ci;
    vlSelfRef.__VdlySet__tb_a2o_integration__DOT__loader__DOT__sh_len__v0 = 0U;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_pi 
        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_pi;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__val_lane 
        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_lane;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_rem 
        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_rem;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__cursor 
        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__cursor;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__val_word 
        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_word;
    vlSelfRef.__VdlySet__tb_a2o_integration__DOT__loader__DOT__sh_off__v0 = 0U;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_cmd_total 
        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_cmd_total;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_cmd_off 
        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_cmd_off;
    vlSelfRef.__VdlySet__tb_a2o_integration__DOT__loader__DOT__sh_key__v0 = 0U;
    vlSelfRef.__VdlySet__tb_a2o_integration__DOT__loader__DOT__sh_key2__v0 = 0U;
    vlSelfRef.__VdlySet__tb_a2o_integration__DOT__loader__DOT__sh_llen__v0 = 0U;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_key2 
        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_key2;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_key 
        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_key;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_ki 
        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_ki;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_klen 
        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_klen;
    vlSelfRef.__VdlySet__tb_a2o_integration__DOT__loader__DOT__sh_start__v0 = 0U;
    vlSelfRef.__VdlySet__tb_a2o_integration__DOT__loader__DOT__sh_count__v0 = 0U;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_rec_start 
        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_rec_start;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_pages 
        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_pages;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_len 
        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_len;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_bank 
        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_bank;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_req 
        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_req;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__gcell 
        = vlSelfRef.tb_a2o_integration__DOT__gcell;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__page_idx 
        = vlSelfRef.tb_a2o_integration__DOT__page_idx;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__pending 
        = vlSelfRef.tb_a2o_integration__DOT__game__DOT__pending;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__seq 
        = vlSelfRef.tb_a2o_integration__DOT__game__DOT__seq;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__saved_page 
        = vlSelfRef.tb_a2o_integration__DOT__game__DOT__saved_page;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__have_profile 
        = vlSelfRef.tb_a2o_integration__DOT__game__DOT__have_profile;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__k2_q 
        = vlSelfRef.tb_a2o_integration__DOT__game__DOT__k2_q;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__gap_cnt 
        = vlSelfRef.tb_a2o_integration__DOT__game__DOT__gap_cnt;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__rel_cnt 
        = vlSelfRef.tb_a2o_integration__DOT__game__DOT__rel_cnt;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__filtered_ps2_key 
        = vlSelfRef.tb_a2o_integration__DOT__kb__DOT__filtered_ps2_key;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__active 
        = vlSelfRef.tb_a2o_integration__DOT__active;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__commands_page 
        = vlSelfRef.tb_a2o_integration__DOT__commands_page;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__game_page 
        = vlSelfRef.tb_a2o_integration__DOT__kb__DOT__game_page;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__saved_game 
        = vlSelfRef.tb_a2o_integration__DOT__kb__DOT__saved_game;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_row 
        = vlSelfRef.tb_a2o_integration__DOT__selected_row;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_col 
        = vlSelfRef.tb_a2o_integration__DOT__selected_col;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__saved_row 
        = vlSelfRef.tb_a2o_integration__DOT__kb__DOT__saved_row;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__saved_col 
        = vlSelfRef.tb_a2o_integration__DOT__kb__DOT__saved_col;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__shift_latched 
        = vlSelfRef.tb_a2o_integration__DOT__kb__DOT__shift_latched;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__control_latched 
        = vlSelfRef.tb_a2o_integration__DOT__kb__DOT__control_latched;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__caps_latched 
        = vlSelfRef.tb_a2o_integration__DOT__kb__DOT__caps_latched;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__open_apple 
        = vlSelfRef.tb_a2o_integration__DOT__kb__DOT__open_apple;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__closed_apple 
        = vlSelfRef.tb_a2o_integration__DOT__kb__DOT__closed_apple;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__overlay_top 
        = vlSelfRef.tb_a2o_integration__DOT__kb__DOT__overlay_top;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__virtual_event 
        = vlSelfRef.tb_a2o_integration__DOT__virtual_event;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__virtual_key_down 
        = vlSelfRef.tb_a2o_integration__DOT__kb__DOT__virtual_key_down;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__virtual_key_source 
        = vlSelfRef.tb_a2o_integration__DOT__kb__DOT__virtual_key_source;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__reset_counter 
        = vlSelfRef.tb_a2o_integration__DOT__kb__DOT__reset_counter;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__hold_counter 
        = vlSelfRef.tb_a2o_integration__DOT__kb__DOT__hold_counter;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__command 
        = vlSelfRef.tb_a2o_integration__DOT__kb__DOT__command;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__repeat_active 
        = vlSelfRef.tb_a2o_integration__DOT__kb__DOT__repeat_active;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__back_repeat_active 
        = vlSelfRef.tb_a2o_integration__DOT__kb__DOT__back_repeat_active;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__en_r 
        = vlSelfRef.tb_a2o_integration__DOT__en_r;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__b1_q 
        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__b1_q;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__b0_q 
        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__b0_q;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__physical_left_shift 
        = vlSelfRef.tb_a2o_integration__DOT__kb__DOT__physical_left_shift;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__physical_control 
        = vlSelfRef.tb_a2o_integration__DOT__kb__DOT__physical_control;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__physical_right_shift 
        = vlSelfRef.tb_a2o_integration__DOT__kb__DOT__physical_right_shift;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[0U] 
        = vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[0U];
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[1U] 
        = vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[1U];
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[2U] 
        = vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[2U];
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[3U] 
        = vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[3U];
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[4U] 
        = vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[4U];
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[5U] 
        = vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[5U];
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[6U] 
        = vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[6U];
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[7U] 
        = vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[7U];
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[8U] 
        = vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[8U];
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[9U] 
        = vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[9U];
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[10U] 
        = vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[10U];
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[11U] 
        = vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[11U];
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[12U] 
        = vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[12U];
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[13U] 
        = vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[13U];
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[14U] 
        = vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[14U];
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[15U] 
        = vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[15U];
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[16U] 
        = vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[16U];
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[17U] 
        = vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[17U];
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[18U] 
        = vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[18U];
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[19U] 
        = vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[19U];
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[20U] 
        = vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[20U];
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[21U] 
        = vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[21U];
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[22U] 
        = vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[22U];
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[23U] 
        = vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[23U];
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[24U] 
        = vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[24U];
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[25U] 
        = vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[25U];
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[26U] 
        = vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[26U];
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[27U] 
        = vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[27U];
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[28U] 
        = vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[28U];
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[29U] 
        = vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[29U];
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[30U] 
        = vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[30U];
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[31U] 
        = vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[31U];
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[32U] 
        = vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[32U];
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[33U] 
        = vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[33U];
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[34U] 
        = vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[34U];
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[35U] 
        = vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[35U];
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_len_b 
        = vlSelfRef.tb_a2o_integration__DOT__cmd_len_b;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_key2_b[0U] 
        = vlSelfRef.tb_a2o_integration__DOT__cmd_key2_b[0U];
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_key2_b[1U] 
        = vlSelfRef.tb_a2o_integration__DOT__cmd_key2_b[1U];
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_key2_b[2U] 
        = vlSelfRef.tb_a2o_integration__DOT__cmd_key2_b[2U];
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__name_b[0U] 
        = vlSelfRef.tb_a2o_integration__DOT__name_b[0U];
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__name_b[1U] 
        = vlSelfRef.tb_a2o_integration__DOT__name_b[1U];
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__name_b[2U] 
        = vlSelfRef.tb_a2o_integration__DOT__name_b[2U];
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__name_b[3U] 
        = vlSelfRef.tb_a2o_integration__DOT__name_b[3U];
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__byte_lane_q 
        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__byte_lane_q;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_reason 
        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_reason;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__virtual_pressed 
        = vlSelfRef.tb_a2o_integration__DOT__virtual_pressed;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__virtual_code 
        = vlSelfRef.tb_a2o_integration__DOT__virtual_code;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__direction 
        = vlSelfRef.tb_a2o_integration__DOT__kb__DOT__direction;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__first_step_done 
        = vlSelfRef.tb_a2o_integration__DOT__kb__DOT__first_step_done;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__hold_elapsed_ms 
        = vlSelfRef.tb_a2o_integration__DOT__kb__DOT__hold_elapsed_ms;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__step_elapsed_ms 
        = vlSelfRef.tb_a2o_integration__DOT__kb__DOT__step_elapsed_ms;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__repeat_stage 
        = vlSelfRef.tb_a2o_integration__DOT__kb__DOT__repeat_stage;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__snapped 
        = vlSelfRef.tb_a2o_integration__DOT__kb__DOT__snapped;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__back_hold_elapsed_ms 
        = vlSelfRef.tb_a2o_integration__DOT__kb__DOT__back_hold_elapsed_ms;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__back_step_elapsed_ms 
        = vlSelfRef.tb_a2o_integration__DOT__kb__DOT__back_step_elapsed_ms;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__back_repeat_stage 
        = vlSelfRef.tb_a2o_integration__DOT__kb__DOT__back_repeat_stage;
}

extern const VlWide<10>/*319:0*/ Vtb_a2o_integration__ConstPool__CONST_hb4617e49_0;
extern const VlUnpacked<CData/*3:0*/, 5> Vtb_a2o_integration__ConstPool__TABLE_hc4d32ac8_0;
extern const VlWide<18>/*575:0*/ Vtb_a2o_integration__ConstPool__CONST_h16553e74_0;
extern const VlUnpacked<CData/*3:0*/, 9> Vtb_a2o_integration__ConstPool__TABLE_hc879ab93_0;
extern const VlWide<30>/*959:0*/ Vtb_a2o_integration__ConstPool__CONST_h868761d5_0;
extern const VlUnpacked<CData/*7:0*/, 15> Vtb_a2o_integration__ConstPool__TABLE_h2900d083_0;
extern const VlWide<26>/*831:0*/ Vtb_a2o_integration__ConstPool__CONST_ha43f0273_0;
extern const VlUnpacked<CData/*7:0*/, 13> Vtb_a2o_integration__ConstPool__TABLE_h94812359_0;
extern const VlWide<24>/*767:0*/ Vtb_a2o_integration__ConstPool__CONST_h28073b5a_0;
extern const VlUnpacked<CData/*7:0*/, 12> Vtb_a2o_integration__ConstPool__TABLE_hec430cdd_0;
extern const VlWide<12>/*383:0*/ Vtb_a2o_integration__ConstPool__CONST_h937b6e48_0;
extern const VlUnpacked<CData/*7:0*/, 6> Vtb_a2o_integration__ConstPool__TABLE_hc34f9b85_0;

void Vtb_a2o_integration___024root___act_sequent__TOP__7(Vtb_a2o_integration___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_integration___024root___act_sequent__TOP__7\n"); );
    Vtb_a2o_integration__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*6:0*/ __Vtask_tb_a2o_integration__DOT__kb__DOT__press_virtual_key__115__code;
    __Vtask_tb_a2o_integration__DOT__kb__DOT__press_virtual_key__115__code = 0;
    CData/*3:0*/ __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_last_col__128__Vfuncout;
    __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_last_col__128__Vfuncout = 0;
    CData/*2:0*/ __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_last_col__128__row;
    __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_last_col__128__row = 0;
    CData/*3:0*/ __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_snap_up_col__129__Vfuncout;
    __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_snap_up_col__129__Vfuncout = 0;
    CData/*2:0*/ __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_snap_up_col__129__row;
    __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_snap_up_col__129__row = 0;
    CData/*3:0*/ __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_snap_up_col__129__col;
    __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_snap_up_col__129__col = 0;
    CData/*3:0*/ __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_snap_down_col__130__Vfuncout;
    __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_snap_down_col__130__Vfuncout = 0;
    CData/*2:0*/ __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_snap_down_col__130__row;
    __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_snap_down_col__130__row = 0;
    CData/*3:0*/ __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_snap_down_col__130__col;
    __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_snap_down_col__130__col = 0;
    CData/*2:0*/ __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_last_col__131__row;
    __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_last_col__131__row = 0;
    CData/*2:0*/ __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_last_col__132__row;
    __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_last_col__132__row = 0;
    CData/*3:0*/ __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_last_col__133__Vfuncout;
    __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_last_col__133__Vfuncout = 0;
    CData/*2:0*/ __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_last_col__133__row;
    __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_last_col__133__row = 0;
    CData/*2:0*/ __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_last_col__134__row;
    __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_last_col__134__row = 0;
    CData/*3:0*/ __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_last_col__135__Vfuncout;
    __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_last_col__135__Vfuncout = 0;
    CData/*2:0*/ __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_last_col__135__row;
    __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_last_col__135__row = 0;
    CData/*0:0*/ __Vtask_tb_a2o_integration__DOT__kb__DOT__activate_selected_key__137____VlefCall_0__is_letter;
    __Vtask_tb_a2o_integration__DOT__kb__DOT__activate_selected_key__137____VlefCall_0__is_letter = 0;
    CData/*7:0*/ __Vtask_tb_a2o_integration__DOT__kb__DOT__activate_selected_key__137__code;
    __Vtask_tb_a2o_integration__DOT__kb__DOT__activate_selected_key__137__code = 0;
    CData/*7:0*/ __Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__Vfuncout;
    __Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__Vfuncout = 0;
    CData/*2:0*/ __Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__row;
    __Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__row = 0;
    CData/*3:0*/ __Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__col;
    __Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__col = 0;
    CData/*0:0*/ __Vfunc_tb_a2o_integration__DOT__kb__DOT__is_letter__139__Vfuncout;
    __Vfunc_tb_a2o_integration__DOT__kb__DOT__is_letter__139__Vfuncout = 0;
    CData/*7:0*/ __Vfunc_tb_a2o_integration__DOT__kb__DOT__is_letter__139__code;
    __Vfunc_tb_a2o_integration__DOT__kb__DOT__is_letter__139__code = 0;
    CData/*7:0*/ __Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__Vfuncout;
    __Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__Vfuncout = 0;
    CData/*2:0*/ __Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__row;
    __Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__row = 0;
    CData/*3:0*/ __Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__col;
    __Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__col = 0;
    CData/*7:0*/ __Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__Vfuncout;
    __Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__Vfuncout = 0;
    CData/*2:0*/ __Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__row;
    __Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__row = 0;
    CData/*3:0*/ __Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__col;
    __Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__col = 0;
    CData/*6:0*/ __Vtask_tb_a2o_integration__DOT__kb__DOT__press_virtual_key__142__code;
    __Vtask_tb_a2o_integration__DOT__kb__DOT__press_virtual_key__142__code = 0;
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
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__enabled_toggle = 0U;
    if (vlSelfRef.tb_a2o_integration__DOT__reset_m) {
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__filtered_ps2_key = 0U;
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__active = 0U;
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__commands_page = 0U;
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__game_page = 0U;
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__saved_game = 0U;
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_row = 1U;
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_col = 1U;
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__saved_row = 1U;
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__saved_col = 1U;
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__shift_latched = 0U;
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__control_latched = 0U;
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__caps_latched = 1U;
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__enabled_toggle = 0U;
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__open_apple = 0U;
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__closed_apple = 0U;
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__overlay_top = 0U;
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__virtual_event = 0U;
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__virtual_pressed = 0U;
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__virtual_code = 0U;
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__virtual_key_down = 0U;
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__virtual_key_source = 0U;
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__reset_counter = 0U;
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__hold_counter = 0U;
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__command = 0U;
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__direction = 0U;
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__first_step_done = 0U;
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__repeat_active = 0U;
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__hold_elapsed_ms = 0U;
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__step_elapsed_ms = 0U;
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__repeat_stage = 0U;
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__snapped = 0U;
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__back_repeat_active = 0U;
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__back_hold_elapsed_ms = 0U;
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__back_step_elapsed_ms = 0U;
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__back_repeat_stage = 0U;
    } else {
        if ((((IData)(vlSelfRef.tb_a2o_integration__DOT__game_active) 
              & (IData)(vlSelfRef.tb_a2o_integration__DOT__a2o_press)) 
             & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__virtual_key_down)))) {
            __Vtask_tb_a2o_integration__DOT__kb__DOT__press_virtual_key__115__code 
                = vlSelfRef.tb_a2o_integration__DOT__a2o_key;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__virtual_event 
                = (1U & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__virtual_event)));
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__virtual_code 
                = __Vtask_tb_a2o_integration__DOT__kb__DOT__press_virtual_key__115__code;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__virtual_pressed = 1U;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__virtual_key_down = 1U;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__virtual_key_source = 1U;
        } else if (((IData)(vlSelfRef.tb_a2o_integration__DOT__game_active) 
                    & (IData)(vlSelfRef.tb_a2o_integration__DOT__a2o_release))) {
            if (vlSelfRef.tb_a2o_integration__DOT__kb__DOT__virtual_key_down) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__virtual_event 
                    = (1U & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__virtual_event)));
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__virtual_pressed = 0U;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__virtual_key_down = 0U;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__virtual_key_source = 0U;
            }
        }
        if (vlSelfRef.tb_a2o_integration__DOT__kb__DOT__direction_press) {
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__direction 
                = vlSelfRef.tb_a2o_integration__DOT__kb__DOT__next_direction;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__first_step_done = 1U;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__repeat_active = 0U;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__hold_elapsed_ms = 0U;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__step_elapsed_ms = 0U;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__repeat_stage = 0U;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__snapped = 0U;
        } else if ((1U & ((~ (IData)(vlSelfRef.tb_a2o_integration__DOT__active)) 
                          | (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__locked_direction_held))))) {
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__direction = 0U;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__first_step_done = 0U;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__repeat_active = 0U;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__hold_elapsed_ms = 0U;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__step_elapsed_ms = 0U;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__repeat_stage = 0U;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__snapped = 0U;
        } else if ((0x37edU == (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__ms_divider))) {
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__hold_elapsed_ms 
                = vlSelfRef.tb_a2o_integration__DOT__kb__DOT__next_hold_elapsed_ms;
            if ((0x00000640U <= vlSelfRef.tb_a2o_integration__DOT__kb__DOT__next_hold_elapsed_ms)) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__repeat_stage = 3U;
            } else if ((0x00000384U <= vlSelfRef.tb_a2o_integration__DOT__kb__DOT__next_hold_elapsed_ms)) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__repeat_stage = 2U;
            } else if (vlSelfRef.tb_a2o_integration__DOT__kb__DOT__repeat_active) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__repeat_stage = 1U;
            }
            if (vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_snap_due) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__snapped = 1U;
            }
            if (vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_first_repeat_due) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__repeat_active = 1U;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__repeat_stage = 1U;
            }
            if ((((IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_snap_due) 
                  | (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_first_repeat_due)) 
                 | (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_repeat_due))) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__step_elapsed_ms = 0U;
            } else if (vlSelfRef.tb_a2o_integration__DOT__kb__DOT__repeat_active) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__step_elapsed_ms 
                    = vlSelfRef.tb_a2o_integration__DOT__kb__DOT__next_step_elapsed_ms;
            }
        }
        if ((1U & ((~ (IData)(vlSelfRef.tb_a2o_integration__DOT__active)) 
                   | (~ ((IData)(vlSelfRef.tb_a2o_integration__DOT__joystick) 
                         >> 5U))))) {
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__back_repeat_active = 0U;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__back_hold_elapsed_ms = 0U;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__back_step_elapsed_ms = 0U;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__back_repeat_stage = 0U;
        } else if (vlSelfRef.tb_a2o_integration__DOT__kb__DOT__back_pressed) {
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__back_repeat_active = 0U;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__back_hold_elapsed_ms = 0U;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__back_step_elapsed_ms = 0U;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__back_repeat_stage = 0U;
        } else if ((0x37edU == (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__ms_divider))) {
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__back_hold_elapsed_ms 
                = vlSelfRef.tb_a2o_integration__DOT__kb__DOT__next_back_hold_elapsed_ms;
            if ((0x00000640U <= vlSelfRef.tb_a2o_integration__DOT__kb__DOT__next_back_hold_elapsed_ms)) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__back_repeat_stage = 3U;
            } else if ((0x00000384U <= vlSelfRef.tb_a2o_integration__DOT__kb__DOT__next_back_hold_elapsed_ms)) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__back_repeat_stage = 2U;
            } else if (vlSelfRef.tb_a2o_integration__DOT__kb__DOT__back_repeat_active) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__back_repeat_stage = 1U;
            }
            if (vlSelfRef.tb_a2o_integration__DOT__kb__DOT__back_first_repeat_due) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__back_repeat_active = 1U;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__back_repeat_stage = 1U;
            }
            if (((IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__back_first_repeat_due) 
                 | (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__back_repeat_due))) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__back_step_elapsed_ms = 0U;
            } else if (vlSelfRef.tb_a2o_integration__DOT__kb__DOT__back_repeat_active) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__back_step_elapsed_ms 
                    = vlSelfRef.tb_a2o_integration__DOT__kb__DOT__next_back_step_elapsed_ms;
            }
        }
        if ((0U != (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__command))) {
            if ((0U != (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__reset_counter))) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__reset_counter 
                    = (0x000007ffU & ((IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__reset_counter) 
                                      - (IData)(1U)));
            } else if ((0U != vlSelfRef.tb_a2o_integration__DOT__kb__DOT__hold_counter)) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__hold_counter 
                    = (0x0001ffffU & (vlSelfRef.tb_a2o_integration__DOT__kb__DOT__hold_counter 
                                      - (IData)(1U)));
            } else {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__command = 0U;
                if (((1U == (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__virtual_key_source)) 
                     | (2U == (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__virtual_key_source)))) {
                    if (vlSelfRef.tb_a2o_integration__DOT__kb__DOT__virtual_key_down) {
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__virtual_event 
                            = (1U & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__virtual_event)));
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__virtual_pressed = 0U;
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__virtual_key_down = 0U;
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__virtual_key_source = 0U;
                    }
                }
                if ((1U & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__commands_page)))) {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__saved_row 
                        = vlSelfRef.tb_a2o_integration__DOT__selected_row;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__saved_col 
                        = vlSelfRef.tb_a2o_integration__DOT__selected_col;
                }
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__active = 0U;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__saved_game 
                    = vlSelfRef.tb_a2o_integration__DOT__kb__DOT__game_page;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__shift_latched = 0U;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__control_latched = 0U;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__open_apple = 0U;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__closed_apple = 0U;
                if (vlSelfRef.tb_a2o_integration__DOT__en_r) {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__enabled_toggle = 1U;
                }
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__commands_page = 0U;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__game_page = 0U;
            }
        } else if (((~ (IData)(vlSelfRef.tb_a2o_integration__DOT__en_r)) 
                    & (IData)(vlSelfRef.tb_a2o_integration__DOT__active))) {
            if (((1U == (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__virtual_key_source)) 
                 | (2U == (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__virtual_key_source)))) {
                if (vlSelfRef.tb_a2o_integration__DOT__kb__DOT__virtual_key_down) {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__virtual_event 
                        = (1U & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__virtual_event)));
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__virtual_pressed = 0U;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__virtual_key_down = 0U;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__virtual_key_source = 0U;
                }
            }
            if ((1U & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__commands_page)))) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__saved_row 
                    = vlSelfRef.tb_a2o_integration__DOT__selected_row;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__saved_col 
                    = vlSelfRef.tb_a2o_integration__DOT__selected_col;
            }
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__active = 0U;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__saved_game 
                = vlSelfRef.tb_a2o_integration__DOT__kb__DOT__game_page;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__shift_latched = 0U;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__control_latched = 0U;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__open_apple = 0U;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__closed_apple = 0U;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__commands_page = 0U;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__game_page = 0U;
        } else if (((IData)(vlSelfRef.tb_a2o_integration__DOT__en_r) 
                    & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__enabled_d)))) {
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__active = 1U;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__commands_page = 0U;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__game_page 
                = ((IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pub_valid) 
                   & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__saved_game));
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_row 
                = vlSelfRef.tb_a2o_integration__DOT__kb__DOT__saved_row;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_col 
                = vlSelfRef.tb_a2o_integration__DOT__kb__DOT__saved_col;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__shift_latched = 0U;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__control_latched = 0U;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__open_apple = 0U;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__closed_apple = 0U;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__saved_game = 0U;
        } else if ((1U & ((~ ((IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__joystick_buttons_d) 
                              >> 2U)) & ((IData)(vlSelfRef.tb_a2o_integration__DOT__joystick) 
                                         >> 6U)))) {
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__enabled_toggle = 1U;
        } else if ((1U & (~ ((IData)(vlSelfRef.tb_a2o_integration__DOT__active) 
                             & ((~ ((IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__joystick_buttons_d) 
                                    >> 3U)) & ((IData)(vlSelfRef.tb_a2o_integration__DOT__joystick) 
                                               >> 7U)))))) {
            if (((IData)(vlSelfRef.tb_a2o_integration__DOT__active) 
                 & ((~ ((IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__joystick_buttons_d) 
                        >> 4U)) & ((IData)(vlSelfRef.tb_a2o_integration__DOT__joystick) 
                                   >> 8U)))) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__overlay_top 
                    = (1U & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__overlay_top)));
            } else if ((1U & (((~ ((IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__joystick_buttons_d) 
                                   >> 5U)) & ((IData)(vlSelfRef.tb_a2o_integration__DOT__joystick) 
                                              >> 9U)) 
                              & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__virtual_key_down))))) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__virtual_event 
                    = (1U & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__virtual_event)));
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__virtual_code = 0x0dU;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__virtual_pressed = 1U;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__virtual_key_down = 1U;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__virtual_key_source = 3U;
            } else if ((((~ ((IData)(vlSelfRef.tb_a2o_integration__DOT__joystick) 
                             >> 9U)) & ((IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__joystick_buttons_d) 
                                        >> 5U)) & (3U 
                                                   == (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__virtual_key_source)))) {
                if (vlSelfRef.tb_a2o_integration__DOT__kb__DOT__virtual_key_down) {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__virtual_event 
                        = (1U & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__virtual_event)));
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__virtual_pressed = 0U;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__virtual_key_down = 0U;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__virtual_key_source = 0U;
                }
            } else if ((1U & (((~ ((IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__joystick_buttons_d) 
                                   >> 6U)) & ((IData)(vlSelfRef.tb_a2o_integration__DOT__joystick) 
                                              >> 0x0000000aU)) 
                              & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__virtual_key_down))))) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__virtual_event 
                    = (1U & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__virtual_event)));
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__virtual_code = 0x20U;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__virtual_pressed = 1U;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__virtual_key_down = 1U;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__virtual_key_source = 4U;
            } else if ((((~ ((IData)(vlSelfRef.tb_a2o_integration__DOT__joystick) 
                             >> 0x0000000aU)) & ((IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__joystick_buttons_d) 
                                                 >> 6U)) 
                        & (4U == (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__virtual_key_source)))) {
                if (vlSelfRef.tb_a2o_integration__DOT__kb__DOT__virtual_key_down) {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__virtual_event 
                        = (1U & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__virtual_event)));
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__virtual_pressed = 0U;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__virtual_key_down = 0U;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__virtual_key_source = 0U;
                }
            } else if ((((IData)(vlSelfRef.tb_a2o_integration__DOT__active) 
                         & ((IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__back_pressed) 
                            | ((IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__back_repeat_due) 
                               | (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__back_first_repeat_due)))) 
                        & ((~ (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__virtual_key_down)) 
                           | (2U == (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__virtual_key_source))))) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__virtual_event 
                    = (1U & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__virtual_event)));
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__virtual_code = 8U;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__virtual_pressed = 1U;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__virtual_key_down = 1U;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__virtual_key_source = 2U;
            } else if ((((IData)(vlSelfRef.tb_a2o_integration__DOT__active) 
                         & ((~ ((IData)(vlSelfRef.tb_a2o_integration__DOT__joystick) 
                                >> 5U)) & ((IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__joystick_buttons_d) 
                                           >> 1U))) 
                        & (2U == (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__virtual_key_source)))) {
                if (vlSelfRef.tb_a2o_integration__DOT__kb__DOT__virtual_key_down) {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__virtual_event 
                        = (1U & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__virtual_event)));
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__virtual_pressed = 0U;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__virtual_key_down = 0U;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__virtual_key_source = 0U;
                }
            } else if ((((IData)(vlSelfRef.tb_a2o_integration__DOT__active) 
                         & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pub_valid))) 
                        & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__game_page))) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__game_page = 0U;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_row = 0U;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_col = 0x0eU;
            } else if (vlSelfRef.tb_a2o_integration__DOT__game_active) {
                if ((((IData)(vlSelfRef.tb_a2o_integration__DOT__game_confirm_pressed) 
                      & (IData)(vlSelfRef.tb_a2o_integration__DOT__on_cmd)) 
                     & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__virtual_key_down)))) {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__game_page = 0U;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_row = 0U;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_col = 0x0eU;
                }
            } else if ((((((IData)(vlSelfRef.tb_a2o_integration__DOT__active) 
                           & (IData)(vlSelfRef.tb_a2o_integration__DOT__commands_page)) 
                          & (0U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_row))) 
                         & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_snap_due)) 
                        & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_left))) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_col = 0U;
            } else if ((((((IData)(vlSelfRef.tb_a2o_integration__DOT__active) 
                           & (IData)(vlSelfRef.tb_a2o_integration__DOT__commands_page)) 
                          & (0U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_row))) 
                         & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_snap_due)) 
                        & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_right))) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_col = 3U;
            } else if (((((IData)(vlSelfRef.tb_a2o_integration__DOT__active) 
                          & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__commands_page))) 
                         & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_snap_due)) 
                        & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_left))) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_col = 0U;
            } else if (((((IData)(vlSelfRef.tb_a2o_integration__DOT__active) 
                          & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__commands_page))) 
                         & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_snap_due)) 
                        & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_right))) {
                __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_last_col__128__row 
                    = vlSelfRef.tb_a2o_integration__DOT__selected_row;
                __Vtemp_1 = VL_MATCHMASKED_I(32, (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__row_last_col__128__row), Vtb_a2o_integration__ConstPool__CONST_hb4617e49_0);
                __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_last_col__128__Vfuncout 
                    = Vtb_a2o_integration__ConstPool__TABLE_hc4d32ac8_0
                    [__Vtemp_1];
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_col 
                    = __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_last_col__128__Vfuncout;
            } else if (((((IData)(vlSelfRef.tb_a2o_integration__DOT__active) 
                          & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__commands_page))) 
                         & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_snap_due)) 
                        & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_up))) {
                __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_snap_up_col__129__col 
                    = vlSelfRef.tb_a2o_integration__DOT__selected_col;
                __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_snap_up_col__129__row 
                    = vlSelfRef.tb_a2o_integration__DOT__selected_row;
                __Vtemp_2 = VL_MATCHMASKED_I(32, (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__row_snap_up_col__129__col), Vtb_a2o_integration__ConstPool__CONST_h16553e74_0);
                __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_snap_up_col__129__Vfuncout 
                    = (((2U == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__row_snap_up_col__129__row)) 
                        & (0x0dU == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__row_snap_up_col__129__col)))
                        ? 0x0eU : ((4U == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__row_snap_up_col__129__row))
                                    ? Vtb_a2o_integration__ConstPool__TABLE_hc879ab93_0
                                   [__Vtemp_2] : (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__row_snap_up_col__129__col)));
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_col 
                    = __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_snap_up_col__129__Vfuncout;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_row = 0U;
            } else if (((((IData)(vlSelfRef.tb_a2o_integration__DOT__active) 
                          & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__commands_page))) 
                         & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_snap_due)) 
                        & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_down))) {
                __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_snap_down_col__130__col 
                    = vlSelfRef.tb_a2o_integration__DOT__selected_col;
                __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_snap_down_col__130__row 
                    = vlSelfRef.tb_a2o_integration__DOT__selected_row;
                __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_snap_down_col__130__Vfuncout 
                    = ((4U == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__row_snap_down_col__130__row))
                        ? (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__row_snap_down_col__130__col)
                        : ((((0U == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__row_snap_down_col__130__row)) 
                             & (0x0eU == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__row_snap_down_col__130__col))) 
                            | ((2U == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__row_snap_down_col__130__row)) 
                               & (0x0dU == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__row_snap_down_col__130__col))))
                            ? 8U : ((2U >= (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__row_snap_down_col__130__col))
                                     ? (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__row_snap_down_col__130__col)
                                     : ((7U >= (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__row_snap_down_col__130__col))
                                         ? 2U : ((0x0bU 
                                                  >= (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__row_snap_down_col__130__col))
                                                  ? 8U
                                                  : 7U)))));
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_col 
                    = __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_snap_down_col__130__Vfuncout;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_row = 4U;
            } else if ((((((IData)(vlSelfRef.tb_a2o_integration__DOT__active) 
                           & (IData)(vlSelfRef.tb_a2o_integration__DOT__commands_page)) 
                          & (0U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_row))) 
                         & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_left)) 
                        & (0U != (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_col)))) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_col 
                    = (0x0000000fU & ((IData)(vlSelfRef.tb_a2o_integration__DOT__selected_col) 
                                      - (IData)(1U)));
            } else if ((((((IData)(vlSelfRef.tb_a2o_integration__DOT__active) 
                           & (IData)(vlSelfRef.tb_a2o_integration__DOT__commands_page)) 
                          & (0U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_row))) 
                         & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_right)) 
                        & (3U != (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_col)))) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_col 
                    = (0x0000000fU & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_col)));
            } else if ((((((IData)(vlSelfRef.tb_a2o_integration__DOT__active) 
                           & (IData)(vlSelfRef.tb_a2o_integration__DOT__commands_page)) 
                          & (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pub_valid)) 
                         & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_down)) 
                        & (0U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_row)))) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_row = 1U;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_col = 0U;
            } else if ((((((IData)(vlSelfRef.tb_a2o_integration__DOT__active) 
                           & (IData)(vlSelfRef.tb_a2o_integration__DOT__commands_page)) 
                          & (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pub_valid)) 
                         & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_up)) 
                        & (1U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_row)))) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_row = 0U;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_col = 0U;
            } else if (((((IData)(vlSelfRef.tb_a2o_integration__DOT__active) 
                          & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__commands_page))) 
                         & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_left)) 
                        & (0U != (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_col)))) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_col 
                    = (0x0000000fU & ((IData)(vlSelfRef.tb_a2o_integration__DOT__selected_col) 
                                      - (IData)(1U)));
            } else if ((((((IData)(vlSelfRef.tb_a2o_integration__DOT__active) 
                           & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__commands_page))) 
                          & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_right)) 
                         & (1U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_row))) 
                        & (0x0dU == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_col)))) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_row = 2U;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_col = 0x0dU;
            } else if ((((((IData)(vlSelfRef.tb_a2o_integration__DOT__active) 
                           & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__commands_page))) 
                          & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_right)) 
                         & (3U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_row))) 
                        & (0x0cU == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_col)))) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_row = 4U;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_col = 8U;
            } else if ((((((IData)(vlSelfRef.tb_a2o_integration__DOT__active) 
                           & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__commands_page))) 
                          & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_right)) 
                         & (2U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_row))) 
                        & (0x0cU == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_col)))) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_row = 1U;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_col = 0x0dU;
            } else {
                __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_last_col__131__row 
                    = vlSelfRef.tb_a2o_integration__DOT__selected_row;
                __Vtemp_3 = VL_MATCHMASKED_I(32, (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__row_last_col__131__row), Vtb_a2o_integration__ConstPool__CONST_hb4617e49_0);
                vlSelfRef.tb_a2o_integration__DOT__kb__DOT____VlemCall_0__row_last_col 
                    = Vtb_a2o_integration__ConstPool__TABLE_hc4d32ac8_0
                    [__Vtemp_3];
                if (((((IData)(vlSelfRef.tb_a2o_integration__DOT__active) 
                       & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__commands_page))) 
                      & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_right)) 
                     & ((IData)(vlSelfRef.tb_a2o_integration__DOT__selected_col) 
                        < (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT____VlemCall_0__row_last_col)))) {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_col 
                        = (0x0000000fU & ((IData)(1U) 
                                          + (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_col)));
                } else if ((((((IData)(vlSelfRef.tb_a2o_integration__DOT__active) 
                               & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__commands_page))) 
                              & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_up)) 
                             & (2U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_row))) 
                            & (0x0dU == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_col)))) {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_row = 0U;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_col = 0x0eU;
                } else if ((((((IData)(vlSelfRef.tb_a2o_integration__DOT__active) 
                               & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__commands_page))) 
                              & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_up)) 
                             & (4U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_row))) 
                            & (8U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_col)))) {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_row = 2U;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_col = 0x0dU;
                } else if ((((((IData)(vlSelfRef.tb_a2o_integration__DOT__active) 
                               & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__commands_page))) 
                              & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_up)) 
                             & (4U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_row))) 
                            & (2U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_col)))) {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_row = 3U;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_col = 6U;
                } else if ((((((IData)(vlSelfRef.tb_a2o_integration__DOT__active) 
                               & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__commands_page))) 
                              & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_up)) 
                             & (4U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_row))) 
                            & (1U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_col)))) {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_row = 3U;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_col = 2U;
                } else if ((((((IData)(vlSelfRef.tb_a2o_integration__DOT__active) 
                               & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__commands_page))) 
                              & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_up)) 
                             & (4U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_row))) 
                            & (3U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_col)))) {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_row = 3U;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_col = 8U;
                } else if ((((((IData)(vlSelfRef.tb_a2o_integration__DOT__active) 
                               & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__commands_page))) 
                              & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_up)) 
                             & (4U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_row))) 
                            & (4U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_col)))) {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_row = 3U;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_col = 9U;
                } else if ((((((IData)(vlSelfRef.tb_a2o_integration__DOT__active) 
                               & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__commands_page))) 
                              & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_up)) 
                             & (4U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_row))) 
                            & (5U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_col)))) {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_row = 3U;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_col = 0x0aU;
                } else if ((((((IData)(vlSelfRef.tb_a2o_integration__DOT__active) 
                               & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__commands_page))) 
                              & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_up)) 
                             & (4U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_row))) 
                            & (6U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_col)))) {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_row = 3U;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_col = 0x0bU;
                } else if ((((((IData)(vlSelfRef.tb_a2o_integration__DOT__active) 
                               & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__commands_page))) 
                              & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_up)) 
                             & (4U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_row))) 
                            & (7U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_col)))) {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_row = 3U;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_col = 0x0cU;
                } else if (((((IData)(vlSelfRef.tb_a2o_integration__DOT__active) 
                              & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__commands_page))) 
                             & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_up)) 
                            & (0U != (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_row)))) {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_row 
                        = (7U & ((IData)(vlSelfRef.tb_a2o_integration__DOT__selected_row) 
                                 - (IData)(1U)));
                    __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_last_col__132__row 
                        = (7U & ((IData)(vlSelfRef.tb_a2o_integration__DOT__selected_row) 
                                 - (IData)(1U)));
                    __Vtemp_4 = VL_MATCHMASKED_I(32, (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__row_last_col__132__row), Vtb_a2o_integration__ConstPool__CONST_hb4617e49_0);
                    vlSelfRef.tb_a2o_integration__DOT__kb__DOT____VlemCall_1__row_last_col 
                        = Vtb_a2o_integration__ConstPool__TABLE_hc4d32ac8_0
                        [__Vtemp_4];
                    if (((IData)(vlSelfRef.tb_a2o_integration__DOT__selected_col) 
                         > (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT____VlemCall_1__row_last_col))) {
                        __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_last_col__133__row 
                            = (7U & ((IData)(vlSelfRef.tb_a2o_integration__DOT__selected_row) 
                                     - (IData)(1U)));
                        __Vtemp_5 = VL_MATCHMASKED_I(32, (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__row_last_col__133__row), Vtb_a2o_integration__ConstPool__CONST_hb4617e49_0);
                        __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_last_col__133__Vfuncout 
                            = Vtb_a2o_integration__ConstPool__TABLE_hc4d32ac8_0
                            [__Vtemp_5];
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_col 
                            = __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_last_col__133__Vfuncout;
                    }
                } else if ((((((IData)(vlSelfRef.tb_a2o_integration__DOT__active) 
                               & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__commands_page))) 
                              & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_down)) 
                             & (1U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_row))) 
                            & (0x0dU == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_col)))) {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_row = 3U;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_col = 0x0cU;
                } else if ((((((IData)(vlSelfRef.tb_a2o_integration__DOT__active) 
                               & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__commands_page))) 
                              & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_down)) 
                             & (3U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_row))) 
                            & (0x0cU == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_col)))) {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_row = 4U;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_col = 7U;
                } else if (((((((IData)(vlSelfRef.tb_a2o_integration__DOT__active) 
                                & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__commands_page))) 
                               & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_down)) 
                              & (3U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_row))) 
                             & (3U <= (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_col))) 
                            & (7U >= (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_col)))) {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_row = 4U;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_col = 2U;
                } else if ((((((IData)(vlSelfRef.tb_a2o_integration__DOT__active) 
                               & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__commands_page))) 
                              & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_down)) 
                             & (0U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_row))) 
                            & (0x0eU == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_col)))) {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_row = 2U;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_col = 0x0dU;
                } else if ((((((IData)(vlSelfRef.tb_a2o_integration__DOT__active) 
                               & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__commands_page))) 
                              & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_down)) 
                             & (2U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_row))) 
                            & (0x0dU == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_col)))) {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_row = 4U;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_col = 8U;
                } else if (((((IData)(vlSelfRef.tb_a2o_integration__DOT__active) 
                              & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__commands_page))) 
                             & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_down)) 
                            & (4U != (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_row)))) {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_row 
                        = (7U & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_row)));
                    __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_last_col__134__row 
                        = (7U & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_row)));
                    __Vtemp_6 = VL_MATCHMASKED_I(32, (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__row_last_col__134__row), Vtb_a2o_integration__ConstPool__CONST_hb4617e49_0);
                    vlSelfRef.tb_a2o_integration__DOT__kb__DOT____VlemCall_2__row_last_col 
                        = Vtb_a2o_integration__ConstPool__TABLE_hc4d32ac8_0
                        [__Vtemp_6];
                    if (((IData)(vlSelfRef.tb_a2o_integration__DOT__selected_col) 
                         > (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT____VlemCall_2__row_last_col))) {
                        __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_last_col__135__row 
                            = (7U & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_row)));
                        __Vtemp_7 = VL_MATCHMASKED_I(32, (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__row_last_col__135__row), Vtb_a2o_integration__ConstPool__CONST_hb4617e49_0);
                        __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_last_col__135__Vfuncout 
                            = Vtb_a2o_integration__ConstPool__TABLE_hc4d32ac8_0
                            [__Vtemp_7];
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_col 
                            = __Vfunc_tb_a2o_integration__DOT__kb__DOT__row_last_col__135__Vfuncout;
                    }
                } else if ((((IData)(vlSelfRef.tb_a2o_integration__DOT__active) 
                             & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__joystick_fire_pressed)) 
                            & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__virtual_key_down)))) {
                    if (vlSelfRef.tb_a2o_integration__DOT__commands_page) {
                        if (((1U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_row)) 
                             & (0U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_col)))) {
                            if (vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pub_valid) {
                                vlSelfRef.__Vdly__tb_a2o_integration__DOT__commands_page = 0U;
                                vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__game_page = 1U;
                            }
                        } else if ((0U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_col))) {
                            if (vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pub_valid) {
                                vlSelfRef.__Vdly__tb_a2o_integration__DOT__commands_page = 0U;
                                vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__game_page = 1U;
                            } else {
                                vlSelfRef.__Vdly__tb_a2o_integration__DOT__commands_page = 0U;
                                vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_row = 0U;
                                vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_col = 0x0eU;
                            }
                        } else {
                            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__command 
                                = (7U & (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_col));
                            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__reset_counter = 0x0400U;
                            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__hold_counter = 0x00010000U;
                            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__control_latched 
                                = (1U != (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_col));
                            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__open_apple 
                                = (2U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_col));
                            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__closed_apple 
                                = (3U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_col));
                        }
                    } else {
                        __Vtask_tb_a2o_integration__DOT__kb__DOT__activate_selected_key__137__code = 0U;
                        if (((0U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_row)) 
                             & (0x0eU == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_col)))) {
                            vlSelfRef.__Vdly__tb_a2o_integration__DOT__commands_page = 1U;
                            vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_col = 0U;
                        } else if (((2U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_row)) 
                                    & (0x0dU == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_col)))) {
                            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__overlay_top 
                                = (1U & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__overlay_top)));
                        } else if (((2U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_row)) 
                                    & (0U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_col)))) {
                            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__control_latched 
                                = (1U & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__control_latched)));
                        } else if (((3U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_row)) 
                                    & ((0U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_col)) 
                                       | (0x0cU == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_col))))) {
                            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__shift_latched 
                                = (1U & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__shift_latched)));
                        } else if (((4U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_row)) 
                                    & (0U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_col)))) {
                            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__caps_latched 
                                = (1U & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__caps_latched)));
                        } else if (((4U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_row)) 
                                    & (1U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_col)))) {
                            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__open_apple 
                                = (1U & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__open_apple)));
                        } else if (((4U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_row)) 
                                    & (3U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_col)))) {
                            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__closed_apple 
                                = (1U & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__closed_apple)));
                        } else if ((1U & (~ ((4U == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_row)) 
                                             & (8U 
                                                == (IData)(vlSelfRef.tb_a2o_integration__DOT__selected_col)))))) {
                            __Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__col 
                                = vlSelfRef.tb_a2o_integration__DOT__selected_col;
                            __Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__row 
                                = vlSelfRef.tb_a2o_integration__DOT__selected_row;
                            __Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__Vfuncout = 0U;
                            if ((0U == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__row))) {
                                __Vtemp_8 = VL_MATCHMASKED_I(32, (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__col), Vtb_a2o_integration__ConstPool__CONST_h868761d5_0);
                                __Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__Vfuncout 
                                    = Vtb_a2o_integration__ConstPool__TABLE_h2900d083_0
                                    [__Vtemp_8];
                            } else if ((1U == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__row))) {
                                if (((((((((0U == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__col)) 
                                           | (1U == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__col))) 
                                          | (2U == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__col))) 
                                         | (3U == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__col))) 
                                        | (4U == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__col))) 
                                       | (5U == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__col))) 
                                      | (6U == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__col))) 
                                     | (7U == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__col)))) {
                                    __Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__Vfuncout 
                                        = ((0U == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__col))
                                            ? 9U : 
                                           ((1U == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__col))
                                             ? 0x51U
                                             : ((2U 
                                                 == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__col))
                                                 ? 0x57U
                                                 : 
                                                ((3U 
                                                  == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__col))
                                                  ? 0x45U
                                                  : 
                                                 ((4U 
                                                   == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__col))
                                                   ? 0x52U
                                                   : 
                                                  ((5U 
                                                    == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__col))
                                                    ? 0x54U
                                                    : 
                                                   ((6U 
                                                     == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__col))
                                                     ? 0x59U
                                                     : 0x55U)))))));
                                } else if ((8U == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__col))) {
                                    __Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__Vfuncout = 0x49U;
                                } else if ((9U == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__col))) {
                                    __Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__Vfuncout = 0x4fU;
                                } else if ((0x0aU == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__col))) {
                                    __Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__Vfuncout = 0x50U;
                                } else if ((0x0bU == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__col))) {
                                    __Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__Vfuncout = 0x5bU;
                                } else if ((0x0cU == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__col))) {
                                    __Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__Vfuncout = 0x5dU;
                                } else if ((0x0dU == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__col))) {
                                    __Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__Vfuncout = 0x0dU;
                                }
                            } else if ((2U == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__row))) {
                                __Vtemp_9 = VL_MATCHMASKED_I(32, (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__col), Vtb_a2o_integration__ConstPool__CONST_ha43f0273_0);
                                __Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__Vfuncout 
                                    = Vtb_a2o_integration__ConstPool__TABLE_h94812359_0
                                    [__Vtemp_9];
                            } else if ((3U == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__row))) {
                                __Vtemp_10 = VL_MATCHMASKED_I(32, (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__col), Vtb_a2o_integration__ConstPool__CONST_h28073b5a_0);
                                __Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__Vfuncout 
                                    = Vtb_a2o_integration__ConstPool__TABLE_hec430cdd_0
                                    [__Vtemp_10];
                            } else if ((4U == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__row))) {
                                __Vtemp_11 = VL_MATCHMASKED_I(32, (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__col), Vtb_a2o_integration__ConstPool__CONST_h937b6e48_0);
                                __Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__Vfuncout 
                                    = Vtb_a2o_integration__ConstPool__TABLE_hc34f9b85_0
                                    [__Vtemp_11];
                            }
                            __Vtask_tb_a2o_integration__DOT__kb__DOT__activate_selected_key__137__code 
                                = __Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__138__Vfuncout;
                            __Vfunc_tb_a2o_integration__DOT__kb__DOT__is_letter__139__code 
                                = __Vtask_tb_a2o_integration__DOT__kb__DOT__activate_selected_key__137__code;
                            __Vfunc_tb_a2o_integration__DOT__kb__DOT__is_letter__139__Vfuncout 
                                = ((0x41U <= (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__is_letter__139__code)) 
                                   & (0x5aU >= (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__is_letter__139__code)));
                            __Vtask_tb_a2o_integration__DOT__kb__DOT__activate_selected_key__137____VlefCall_0__is_letter 
                                = __Vfunc_tb_a2o_integration__DOT__kb__DOT__is_letter__139__Vfuncout;
                            if (__Vtask_tb_a2o_integration__DOT__kb__DOT__activate_selected_key__137____VlefCall_0__is_letter) {
                                if ((1U & (~ ((IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__shift_active) 
                                              ^ (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__caps_latched))))) {
                                    __Vtask_tb_a2o_integration__DOT__kb__DOT__activate_selected_key__137__code 
                                        = (0x000000ffU 
                                           & ((IData)(0x20U) 
                                              + (IData)(__Vtask_tb_a2o_integration__DOT__kb__DOT__activate_selected_key__137__code)));
                                }
                            } else if (vlSelfRef.tb_a2o_integration__DOT__kb__DOT__shift_active) {
                                __Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__col 
                                    = vlSelfRef.tb_a2o_integration__DOT__selected_col;
                                __Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__row 
                                    = vlSelfRef.tb_a2o_integration__DOT__selected_row;
                                __Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__col 
                                    = __Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__col;
                                __Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__row 
                                    = __Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__row;
                                __Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__Vfuncout = 0U;
                                if ((0U == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__row))) {
                                    __Vtemp_12 = VL_MATCHMASKED_I(32, (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__col), Vtb_a2o_integration__ConstPool__CONST_h868761d5_0);
                                    __Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__Vfuncout 
                                        = Vtb_a2o_integration__ConstPool__TABLE_h2900d083_0
                                        [__Vtemp_12];
                                } else if ((1U == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__row))) {
                                    if (((((((((0U 
                                                == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__col)) 
                                               | (1U 
                                                  == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__col))) 
                                              | (2U 
                                                 == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__col))) 
                                             | (3U 
                                                == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__col))) 
                                            | (4U == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__col))) 
                                           | (5U == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__col))) 
                                          | (6U == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__col))) 
                                         | (7U == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__col)))) {
                                        __Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__Vfuncout 
                                            = ((0U 
                                                == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__col))
                                                ? 9U
                                                : (
                                                   (1U 
                                                    == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__col))
                                                    ? 0x51U
                                                    : 
                                                   ((2U 
                                                     == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__col))
                                                     ? 0x57U
                                                     : 
                                                    ((3U 
                                                      == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__col))
                                                      ? 0x45U
                                                      : 
                                                     ((4U 
                                                       == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__col))
                                                       ? 0x52U
                                                       : 
                                                      ((5U 
                                                        == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__col))
                                                        ? 0x54U
                                                        : 
                                                       ((6U 
                                                         == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__col))
                                                         ? 0x59U
                                                         : 0x55U)))))));
                                    } else if ((8U 
                                                == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__col))) {
                                        __Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__Vfuncout = 0x49U;
                                    } else if ((9U 
                                                == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__col))) {
                                        __Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__Vfuncout = 0x4fU;
                                    } else if ((0x0aU 
                                                == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__col))) {
                                        __Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__Vfuncout = 0x50U;
                                    } else if ((0x0bU 
                                                == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__col))) {
                                        __Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__Vfuncout = 0x5bU;
                                    } else if ((0x0cU 
                                                == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__col))) {
                                        __Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__Vfuncout = 0x5dU;
                                    } else if ((0x0dU 
                                                == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__col))) {
                                        __Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__Vfuncout = 0x0dU;
                                    }
                                } else if ((2U == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__row))) {
                                    __Vtemp_13 = VL_MATCHMASKED_I(32, (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__col), Vtb_a2o_integration__ConstPool__CONST_ha43f0273_0);
                                    __Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__Vfuncout 
                                        = Vtb_a2o_integration__ConstPool__TABLE_h94812359_0
                                        [__Vtemp_13];
                                } else if ((3U == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__row))) {
                                    __Vtemp_14 = VL_MATCHMASKED_I(32, (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__col), Vtb_a2o_integration__ConstPool__CONST_h28073b5a_0);
                                    __Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__Vfuncout 
                                        = Vtb_a2o_integration__ConstPool__TABLE_hec430cdd_0
                                        [__Vtemp_14];
                                } else if ((4U == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__row))) {
                                    __Vtemp_15 = VL_MATCHMASKED_I(32, (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__col), Vtb_a2o_integration__ConstPool__CONST_h937b6e48_0);
                                    __Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__Vfuncout 
                                        = Vtb_a2o_integration__ConstPool__TABLE_hc34f9b85_0
                                        [__Vtemp_15];
                                }
                                __Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__Vfuncout 
                                    = __Vfunc_tb_a2o_integration__DOT__kb__DOT__normal_code__141__Vfuncout;
                                if ((0U == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__row))) {
                                    if (((((((((1U 
                                                == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__col)) 
                                               | (2U 
                                                  == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__col))) 
                                              | (3U 
                                                 == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__col))) 
                                             | (4U 
                                                == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__col))) 
                                            | (5U == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__col))) 
                                           | (6U == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__col))) 
                                          | (7U == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__col))) 
                                         | (8U == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__col)))) {
                                        __Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__Vfuncout 
                                            = ((1U 
                                                == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__col))
                                                ? 0x21U
                                                : (
                                                   (2U 
                                                    == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__col))
                                                    ? 0x40U
                                                    : 
                                                   ((3U 
                                                     == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__col))
                                                     ? 0x23U
                                                     : 
                                                    ((4U 
                                                      == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__col))
                                                      ? 0x24U
                                                      : 
                                                     ((5U 
                                                       == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__col))
                                                       ? 0x25U
                                                       : 
                                                      ((6U 
                                                        == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__col))
                                                        ? 0x5eU
                                                        : 
                                                       ((7U 
                                                         == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__col))
                                                         ? 0x26U
                                                         : 0x2aU)))))));
                                    } else if ((9U 
                                                == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__col))) {
                                        __Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__Vfuncout = 0x28U;
                                    } else if ((0x0aU 
                                                == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__col))) {
                                        __Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__Vfuncout = 0x29U;
                                    } else if ((0x0bU 
                                                == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__col))) {
                                        __Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__Vfuncout = 0x5fU;
                                    } else if ((0x0cU 
                                                == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__col))) {
                                        __Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__Vfuncout = 0x2bU;
                                    }
                                } else if ((1U == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__row))) {
                                    if ((0x0bU == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__col))) {
                                        __Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__Vfuncout = 0x7bU;
                                    } else if ((0x0cU 
                                                == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__col))) {
                                        __Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__Vfuncout = 0x7dU;
                                    }
                                } else if ((2U == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__row))) {
                                    if ((0x0aU == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__col))) {
                                        __Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__Vfuncout = 0x3aU;
                                    } else if ((0x0bU 
                                                == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__col))) {
                                        __Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__Vfuncout = 0x22U;
                                    } else if ((0x0cU 
                                                == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__col))) {
                                        __Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__Vfuncout = 0x7eU;
                                    }
                                } else if ((3U == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__row))) {
                                    if ((1U == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__col))) {
                                        __Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__Vfuncout = 0x7cU;
                                    } else if ((9U 
                                                == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__col))) {
                                        __Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__Vfuncout = 0x3cU;
                                    } else if ((0x0aU 
                                                == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__col))) {
                                        __Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__Vfuncout = 0x3eU;
                                    } else if ((0x0bU 
                                                == (IData)(__Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__col))) {
                                        __Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__Vfuncout = 0x3fU;
                                    }
                                }
                                __Vtask_tb_a2o_integration__DOT__kb__DOT__activate_selected_key__137__code 
                                    = __Vfunc_tb_a2o_integration__DOT__kb__DOT__shifted_code__140__Vfuncout;
                            }
                            if (((IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__control_active) 
                                 & (0x40U <= (IData)(__Vtask_tb_a2o_integration__DOT__kb__DOT__activate_selected_key__137__code)))) {
                                __Vtask_tb_a2o_integration__DOT__kb__DOT__activate_selected_key__137__code 
                                    = (0x1fU & (IData)(__Vtask_tb_a2o_integration__DOT__kb__DOT__activate_selected_key__137__code));
                            }
                            if ((0U != (IData)(__Vtask_tb_a2o_integration__DOT__kb__DOT__activate_selected_key__137__code))) {
                                __Vtask_tb_a2o_integration__DOT__kb__DOT__press_virtual_key__142__code 
                                    = (0x0000007fU 
                                       & (IData)(__Vtask_tb_a2o_integration__DOT__kb__DOT__activate_selected_key__137__code));
                                vlSelfRef.__Vdly__tb_a2o_integration__DOT__virtual_event 
                                    = (1U & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__virtual_event)));
                                vlSelfRef.__Vdly__tb_a2o_integration__DOT__virtual_code 
                                    = __Vtask_tb_a2o_integration__DOT__kb__DOT__press_virtual_key__142__code;
                                vlSelfRef.__Vdly__tb_a2o_integration__DOT__virtual_pressed = 1U;
                                vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__virtual_key_down = 1U;
                                vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__virtual_key_source = 1U;
                            }
                        }
                    }
                } else if ((((IData)(vlSelfRef.tb_a2o_integration__DOT__active) 
                             & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__joystick_fire_released)) 
                            & (1U == (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__virtual_key_source)))) {
                    if (vlSelfRef.tb_a2o_integration__DOT__kb__DOT__virtual_key_down) {
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__virtual_event 
                            = (1U & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__virtual_event)));
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__virtual_pressed = 0U;
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__virtual_key_down = 0U;
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__virtual_key_source = 0U;
                    }
                } else if (vlSelfRef.tb_a2o_integration__DOT__kb__DOT__raw_toggle) {
                    if ((! (IData)(vlSelfRef.tb_a2o_integration__DOT__active))) {
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__filtered_ps2_key 
                            = (0x00000400U & ((~ ((IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__filtered_ps2_key) 
                                                  >> 0x0aU)) 
                                              << 0x0000000aU));
                    }
                }
            }
        }
    }
}

void Vtb_a2o_integration___024root___act_comb__TOP__2(Vtb_a2o_integration___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_integration___024root___act_comb__TOP__2\n"); );
    Vtb_a2o_integration__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ tb_a2o_integration__DOT__kb__DOT__navigation_step;
    tb_a2o_integration__DOT__kb__DOT__navigation_step = 0;
    CData/*2:0*/ tb_a2o_integration__DOT__kb__DOT__navigation_direction;
    tb_a2o_integration__DOT__kb__DOT__navigation_direction = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_0;
    __VdfgRegularize_h6e95ff9d_0_0 = 0;
    // Body
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__back_pressed 
        = ((IData)(vlSelfRef.tb_a2o_integration__DOT__active) 
           & ((~ ((IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__joystick_buttons_d) 
                  >> 1U)) & ((IData)(vlSelfRef.tb_a2o_integration__DOT__joystick) 
                             >> 5U)));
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
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__joystick_fire_pressed 
        = (1U & ((~ (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__joystick_buttons_d)) 
                 & ((IData)(vlSelfRef.tb_a2o_integration__DOT__joystick) 
                    >> 4U)));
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
    vlSelfRef.tb_a2o_integration__DOT__game_nav_up 
        = ((IData)(vlSelfRef.tb_a2o_integration__DOT__game_active) 
           & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_up));
}

void Vtb_a2o_integration___024root___act_sequent__TOP__10(Vtb_a2o_integration___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_integration___024root___act_sequent__TOP__10\n"); );
    Vtb_a2o_integration__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__enabled_d 
        = ((1U & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__reset_m))) 
           && (IData)(vlSelfRef.tb_a2o_integration__DOT__en_r));
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__a2o_press = 0U;
    vlSelfRef.__Vdly__tb_a2o_integration__DOT__a2o_release = 0U;
    if (vlSelfRef.tb_a2o_integration__DOT__reset_m) {
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__joystick_buttons_d 
            = (0x0000007fU & ((IData)(vlSelfRef.tb_a2o_integration__DOT__joystick) 
                              >> 4U));
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__raw_toggle = 0U;
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__gcell = 0U;
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__page_idx = 0U;
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__on_cmd = 0U;
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__pending = 0U;
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__seq = 0U;
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__saved_page = 0U;
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__have_profile = 0U;
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__a2o_key = 0U;
    } else {
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__joystick_buttons_d 
            = (0x0000007fU & ((IData)(vlSelfRef.tb_a2o_integration__DOT__joystick) 
                              >> 4U));
        if (vlSelfRef.tb_a2o_integration__DOT__kb__DOT__new_event) {
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__raw_toggle = 0U;
        }
        if (vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pub_valid) {
            if ((1U & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__have_profile)))) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__have_profile = 1U;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__saved_page = 0U;
            }
        } else {
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__have_profile = 0U;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__saved_page = 0U;
            if ((((IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__pending) 
                  | (1U == (IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__seq))) 
                 | (3U == (IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__seq)))) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__a2o_release = 1U;
            }
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__pending = 0U;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__seq = 0U;
        }
        if ((((IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__saved_page) 
              >= (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pub_pages)) 
             & (0U != (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pub_pages)))) {
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__saved_page = 0U;
        }
        if (((~ (IData)(vlSelfRef.tb_a2o_integration__DOT__cache_valid)) 
             & ((IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__pending) 
                | (0U != (IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__seq))))) {
            if ((((IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__pending) 
                  | (1U == (IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__seq))) 
                 | (3U == (IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__seq)))) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__a2o_release = 1U;
            }
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__pending = 0U;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__seq = 0U;
        }
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__page_idx 
            = vlSelfRef.tb_a2o_integration__DOT__game__DOT__saved_page;
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__on_cmd 
            = (0x0aU == (IData)(vlSelfRef.tb_a2o_integration__DOT__gcell));
        if (vlSelfRef.tb_a2o_integration__DOT__game_active) {
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__gcell 
                = (0x0000000fU & ((((IData)(vlSelfRef.tb_a2o_integration__DOT__cache_valid) 
                                    & (9U > (IData)(vlSelfRef.tb_a2o_integration__DOT__gcell))) 
                                   & ((IData)(vlSelfRef.tb_a2o_integration__DOT__gcell) 
                                      >= (IData)(vlSelfRef.tb_a2o_integration__DOT__cmd_count)))
                                   ? ((IData)(vlSelfRef.tb_a2o_integration__DOT__cmd_count) 
                                      - (IData)(1U))
                                   : (IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__ncell)));
            if ((((((((IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__multipage) 
                      & (IData)(vlSelfRef.tb_a2o_integration__DOT__cache_valid)) 
                     & (9U > (IData)(vlSelfRef.tb_a2o_integration__DOT__gcell))) 
                    & ((IData)(vlSelfRef.tb_a2o_integration__DOT__gcell) 
                       < (IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__np))) 
                   & (IData)(vlSelfRef.tb_a2o_integration__DOT__game_nav_left)) 
                  & (0U == (IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__gcell_col))) 
                 & (0U != (IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__saved_page)))) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__saved_page 
                    = (7U & ((IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__saved_page) 
                             - (IData)(1U)));
            }
            if (((((((IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__can_page_fwd) 
                     & (IData)(vlSelfRef.tb_a2o_integration__DOT__cache_valid)) 
                    & (9U > (IData)(vlSelfRef.tb_a2o_integration__DOT__gcell))) 
                   & ((IData)(vlSelfRef.tb_a2o_integration__DOT__gcell) 
                      < (IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__np))) 
                  & (IData)(vlSelfRef.tb_a2o_integration__DOT__game_nav_right)) 
                 & (2U == (IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__gcell_col)))) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__saved_page 
                    = (7U & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__saved_page)));
            }
            if ((((((IData)(vlSelfRef.tb_a2o_integration__DOT__game_confirm_pressed) 
                    & (0U == (IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__seq))) 
                   & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__pending))) 
                  & (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pub_valid)) 
                 & (IData)(vlSelfRef.tb_a2o_integration__DOT__cache_valid))) {
                if ((0x0aU == (IData)(vlSelfRef.tb_a2o_integration__DOT__gcell))) {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__on_cmd = 1U;
                } else if ((((9U == (IData)(vlSelfRef.tb_a2o_integration__DOT__gcell)) 
                             & (IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__multipage)) 
                            & (0U != (IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__saved_page)))) {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__saved_page 
                        = (7U & ((IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__saved_page) 
                                 - (IData)(1U)));
                } else if (((0x0bU == (IData)(vlSelfRef.tb_a2o_integration__DOT__gcell)) 
                            & (IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__can_page_fwd))) {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__saved_page 
                        = (7U & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__saved_page)));
                } else if (((9U > (IData)(vlSelfRef.tb_a2o_integration__DOT__gcell)) 
                            & ((IData)(vlSelfRef.tb_a2o_integration__DOT__gcell) 
                               < (IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__np)))) {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__a2o_key 
                        = (0x0000007fU & ((((0U == 
                                             (0x0000001fU 
                                              & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_1)))
                                             ? 0U : 
                                            (vlSelfRef.tb_a2o_integration__DOT__cmd_key_b
                                             [(((IData)(6U) 
                                                + (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_1)) 
                                               >> 5U)] 
                                             << ((IData)(0x00000020U) 
                                                 - 
                                                 (0x0000001fU 
                                                  & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_1))))) 
                                           | (vlSelfRef.tb_a2o_integration__DOT__cmd_key_b
                                              [((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_1) 
                                                >> 5U)] 
                                              >> (0x0000001fU 
                                                  & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_1)))) 
                                          & (- (IData)(
                                                       (0x47U 
                                                        >= (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_1))))));
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__a2o_press = 1U;
                    if ((0U != (IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__cmd_key2_sel))) {
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__k2_q 
                            = (0x0000007fU & (IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__cmd_key2_sel));
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__seq = 1U;
                    } else {
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__pending = 1U;
                    }
                }
            }
            if (((IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__joystick_fire_released) 
                 & (IData)(vlSelfRef.tb_a2o_integration__DOT__game_active))) {
                if (vlSelfRef.tb_a2o_integration__DOT__game__DOT__pending) {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__a2o_release = 1U;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__pending = 0U;
                } else if ((1U == (IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__seq))) {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__a2o_release = 1U;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__seq = 2U;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__gap_cnt = 0x00045e98U;
                }
            }
            if ((2U == (IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__seq))) {
                if ((0U == vlSelfRef.tb_a2o_integration__DOT__game__DOT__gap_cnt)) {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__a2o_key 
                        = vlSelfRef.tb_a2o_integration__DOT__game__DOT__k2_q;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__a2o_press = 1U;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__rel_cnt = 0x00022f4cU;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__seq = 3U;
                } else {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__gap_cnt 
                        = (0x000fffffU & (vlSelfRef.tb_a2o_integration__DOT__game__DOT__gap_cnt 
                                          - (IData)(1U)));
                }
            } else if ((3U == (IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__seq))) {
                if ((0U == vlSelfRef.tb_a2o_integration__DOT__game__DOT__rel_cnt)) {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__a2o_release = 1U;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__seq = 0U;
                } else {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__rel_cnt 
                        = (0x000fffffU & (vlSelfRef.tb_a2o_integration__DOT__game__DOT__rel_cnt 
                                          - (IData)(1U)));
                }
            }
        } else {
            if ((((IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__pending) 
                  | (1U == (IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__seq))) 
                 | (3U == (IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__seq)))) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__a2o_release = 1U;
            }
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__gcell = 0x0aU;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__on_cmd = 1U;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__pending = 0U;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__seq = 0U;
        }
    }
}

void Vtb_a2o_integration___024root___act_comb__TOP__3(Vtb_a2o_integration___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_integration___024root___act_comb__TOP__3\n"); );
    Vtb_a2o_integration__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_a2o_integration__DOT__game_confirm_pressed 
        = ((IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__joystick_fire_pressed) 
           & (IData)(vlSelfRef.tb_a2o_integration__DOT__game_active));
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__joystick_fire_released 
        = (1U & ((~ ((IData)(vlSelfRef.tb_a2o_integration__DOT__joystick) 
                     >> 4U)) & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__joystick_buttons_d)));
    vlSelfRef.tb_a2o_integration__DOT__game_nav_left 
        = ((IData)(vlSelfRef.tb_a2o_integration__DOT__game_active) 
           & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_left));
    vlSelfRef.tb_a2o_integration__DOT__game_nav_right 
        = ((IData)(vlSelfRef.tb_a2o_integration__DOT__game_active) 
           & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__navigation_right));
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

void Vtb_a2o_integration___024root___act_sequent__TOP__14(Vtb_a2o_integration___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_integration___024root___act_sequent__TOP__14\n"); );
    Vtb_a2o_integration__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*6:0*/ __VdlyVal__tb_a2o_integration__DOT__loader__DOT__ct_key__v0;
    __VdlyVal__tb_a2o_integration__DOT__loader__DOT__ct_key__v0 = 0;
    CData/*6:0*/ __VdlyDim0__tb_a2o_integration__DOT__loader__DOT__ct_key__v0;
    __VdlyDim0__tb_a2o_integration__DOT__loader__DOT__ct_key__v0 = 0;
    CData/*6:0*/ __VdlyVal__tb_a2o_integration__DOT__loader__DOT__ct_key2__v0;
    __VdlyVal__tb_a2o_integration__DOT__loader__DOT__ct_key2__v0 = 0;
    CData/*6:0*/ __VdlyDim0__tb_a2o_integration__DOT__loader__DOT__ct_key2__v0;
    __VdlyDim0__tb_a2o_integration__DOT__loader__DOT__ct_key2__v0 = 0;
    SData/*9:0*/ __VdlyVal__tb_a2o_integration__DOT__loader__DOT__ct_off__v0;
    __VdlyVal__tb_a2o_integration__DOT__loader__DOT__ct_off__v0 = 0;
    CData/*6:0*/ __VdlyDim0__tb_a2o_integration__DOT__loader__DOT__ct_off__v0;
    __VdlyDim0__tb_a2o_integration__DOT__loader__DOT__ct_off__v0 = 0;
    CData/*4:0*/ __VdlyVal__tb_a2o_integration__DOT__loader__DOT__ct_len__v0;
    __VdlyVal__tb_a2o_integration__DOT__loader__DOT__ct_len__v0 = 0;
    CData/*6:0*/ __VdlyDim0__tb_a2o_integration__DOT__loader__DOT__ct_len__v0;
    __VdlyDim0__tb_a2o_integration__DOT__loader__DOT__ct_len__v0 = 0;
    // Body
    if (vlSelfRef.tb_a2o_integration__DOT__reset_m) {
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__state = 0U;
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache_valid = 0U;
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__cached_page = 0U;
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_count = 0U;
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__byte_addr = 0U;
    } else if (vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pub_valid) {
        if ((1U & VL_REDXOR_32((3U & ((IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__pt_sync) 
                                      >> 1U))))) {
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache_valid = 0U;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__state = 0U;
        } else if ((0x00000010U & (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__state))) {
            if ((1U & (~ ((IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__state) 
                          >> 3U)))) {
                if ((1U & (~ ((IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__state) 
                              >> 2U)))) {
                    if ((1U & (~ ((IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__state) 
                                  >> 1U)))) {
                        if ((1U & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__state)))) {
                            vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache_valid = 1U;
                        }
                    }
                }
            }
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__state = 0U;
        } else if ((8U & (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__state))) {
            if ((4U & (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__state))) {
                if ((2U & (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__state))) {
                    if ((1U & (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__state))) {
                        if (((IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__lj) 
                             < (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__llen))) {
                            if ((0x047fU >= (0x000007ffU 
                                             & (((IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__ci) 
                                                 << 7U) 
                                                + ((IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__lj) 
                                                   << 3U))))) {
                                VL_ASSIGNSEL_WI(1152, 8, 
                                                (0x000007ffU 
                                                 & (((IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__ci) 
                                                     << 7U) 
                                                    + 
                                                    ((IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__lj) 
                                                     << 3U))), vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b, vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pub_byte);
                            }
                        }
                        if (((0x0000001fU & ((IData)(1U) 
                                             + (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__lj))) 
                             >= (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__llen))) {
                            vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__coff 
                                = (0x000001ffU & ((IData)(2U) 
                                                  + 
                                                  (((IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__coff) 
                                                    + (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__klen)) 
                                                   + (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__llen))));
                            if (((0x0000000fU & ((IData)(1U) 
                                                 + (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__ci))) 
                                 >= (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__cc))) {
                                vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__state = 0x10U;
                            } else {
                                vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__ci 
                                    = (0x0000000fU 
                                       & ((IData)(1U) 
                                          + (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__ci)));
                                vlSelfRef.__Vdly__tb_a2o_integration__DOT__byte_addr 
                                    = (0x000001ffU 
                                       & ((IData)(2U) 
                                          + (((IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__coff) 
                                              + (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__klen)) 
                                             + (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__llen))));
                                vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__state = 8U;
                            }
                        } else {
                            vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__lj 
                                = (0x0000001fU & ((IData)(1U) 
                                                  + (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__lj)));
                            vlSelfRef.__Vdly__tb_a2o_integration__DOT__byte_addr 
                                = (0x000001ffU & ((IData)(3U) 
                                                  + 
                                                  (((IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__coff) 
                                                    + (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__klen)) 
                                                   + (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__lj))));
                            vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__state = 0x0eU;
                        }
                    } else {
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__state = 0x0fU;
                    }
                } else if ((1U & (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__state))) {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__llen 
                        = ((0x10U < (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pub_byte))
                            ? 0x00000010U : (0x0000001fU 
                                             & (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pub_byte)));
                    if ((0x2cU >= (0x0000003fU & ((IData)(5U) 
                                                  * (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__ci))))) {
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_len_b 
                            = (((~ (0x000000000000001fULL 
                                    << (0x0000003fU 
                                        & ((IData)(5U) 
                                           * (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__ci))))) 
                                & vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_len_b) 
                               | (0x00001fffffffffffULL 
                                  & ((QData)((IData)(
                                                     ((0x10U 
                                                       < (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pub_byte))
                                                       ? 0x00000010U
                                                       : 
                                                      (0x0000001fU 
                                                       & (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pub_byte))))) 
                                     << (0x0000003fU 
                                         & ((IData)(5U) 
                                            * (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__ci))))));
                    }
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__lj = 0U;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__byte_addr 
                        = (0x000001ffU & ((IData)(2U) 
                                          + ((IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__coff) 
                                             + (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__klen))));
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__state = 0x0eU;
                } else {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__state = 0x0dU;
                }
            } else if ((2U & (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__state))) {
                if ((1U & (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__state))) {
                    if ((0U == (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__ki))) {
                        if ((0x47U >= (0x0000007fU 
                                       & ((IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__ci) 
                                          << 3U)))) {
                            VL_ASSIGNSEL_WI(72, 8, 
                                            (0x0000007fU 
                                             & ((IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__ci) 
                                                << 3U)), vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_key_b, 
                                            (0x0000007fU 
                                             & (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pub_byte)));
                        }
                    } else if ((1U == (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__ki))) {
                        if ((0x47U >= (0x0000007fU 
                                       & ((IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__ci) 
                                          << 3U)))) {
                            VL_ASSIGNSEL_WI(72, 8, 
                                            (0x0000007fU 
                                             & ((IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__ci) 
                                                << 3U)), vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_key2_b, 
                                            (0x0000007fU 
                                             & (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pub_byte)));
                        }
                    }
                    if (((0x0000000fU & ((IData)(1U) 
                                         + (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__ki))) 
                         >= (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__klen))) {
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__byte_addr 
                            = (0x000001ffU & ((IData)(1U) 
                                              + ((IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__coff) 
                                                 + (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__klen))));
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__state = 0x0cU;
                    } else {
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__ki 
                            = (0x0000000fU & ((IData)(1U) 
                                              + (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__ki)));
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__byte_addr 
                            = (0x000001ffU & ((IData)(2U) 
                                              + ((IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__coff) 
                                                 + (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__ki))));
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__state = 0x0aU;
                    }
                } else {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__state = 0x0bU;
                }
            } else if ((1U & (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__state))) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__ki = 0U;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__klen 
                    = ((8U < (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pub_byte))
                        ? 8U : (0x0000000fU & (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pub_byte)));
                if ((0x47U >= (0x0000007fU & ((IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__ci) 
                                              << 3U)))) {
                    VL_ASSIGNSEL_WI(72, 8, (0x0000007fU 
                                            & ((IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__ci) 
                                               << 3U)), vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_key2_b, 0U);
                }
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__byte_addr 
                    = (0x000001ffU & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__coff)));
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__state = 0x0aU;
            } else {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__state = 9U;
            }
        } else if ((4U & (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__state))) {
            if ((2U & (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__state))) {
                if ((1U & (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__state))) {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__ci = 0U;
                    if ((9U < (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pub_byte))) {
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__cc = 9U;
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_count = 9U;
                    } else {
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__cc 
                            = (0x0000000fU & (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pub_byte));
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_count 
                            = (0x0000000fU & (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pub_byte));
                    }
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__coff 
                        = (0x000001ffU & ((IData)(2U) 
                                          + ((IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__base) 
                                             + (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__nlen))));
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__byte_addr 
                        = (0x000001ffU & ((IData)(2U) 
                                          + ((IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__base) 
                                             + (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__nlen))));
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__state 
                        = ((0U == (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pub_byte))
                            ? 0x10U : 8U);
                } else {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__state = 7U;
                }
            } else if ((1U & (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__state))) {
                if (((IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__ni) 
                     < (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__nlen))) {
                    VL_ASSIGNSEL_WI(128, 8, (0x0000007fU 
                                             & ((IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__ni) 
                                                << 3U)), vlSelfRef.__Vdly__tb_a2o_integration__DOT__name_b, vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pub_byte);
                }
                if (((0x0000001fU & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__ni))) 
                     >= (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__nlen))) {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__byte_addr 
                        = (0x000001ffU & ((IData)(1U) 
                                          + ((IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__base) 
                                             + (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__nlen))));
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__state = 6U;
                } else {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__ni 
                        = (0x0000001fU & ((IData)(1U) 
                                          + (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__ni)));
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__byte_addr 
                        = (0x000001ffU & ((IData)(2U) 
                                          + ((IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__base) 
                                             + (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__ni))));
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__state = 4U;
                }
            } else {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__state = 5U;
            }
        } else if ((2U & (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__state))) {
            if ((1U & (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__state))) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__ni = 0U;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__nlen 
                    = ((0x10U < (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pub_byte))
                        ? 0x00000010U : (0x0000001fU 
                                         & (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pub_byte)));
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__byte_addr 
                    = (0x000001ffU & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__base)));
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__state = 4U;
            } else {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__state = 3U;
            }
        } else if ((1U & (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__state))) {
            if (((0U == (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__vstate)) 
                 & ((IData)(vlSelfRef.tb_a2o_integration__DOT__pg_idx_r) 
                    == (IData)(vlSelfRef.tb_a2o_integration__DOT__page_idx)))) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__base 
                    = (0x000001ffU & (IData)(vlSelfRef.tb_a2o_integration__DOT__pg_start));
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__byte_addr 
                    = (0x000001ffU & (IData)(vlSelfRef.tb_a2o_integration__DOT__pg_start));
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__state = 2U;
            }
        } else if (((0U == (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__vstate)) 
                    & (((IData)(vlSelfRef.tb_a2o_integration__DOT__page_idx) 
                        != (IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__cached_page)) 
                       | (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__cache_valid))))) {
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__ni = 0U;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__ci = 0U;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__base 
                = (0x000001ffU & (IData)(vlSelfRef.tb_a2o_integration__DOT__pg_start));
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__cached_page 
                = vlSelfRef.tb_a2o_integration__DOT__page_idx;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache_valid = 0U;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__lj = 0U;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__state = 1U;
        }
    } else {
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache_valid = 0U;
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__state = 0U;
    }
    if (vlSelfRef.tb_a2o_integration__DOT__reset_m) {
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__vstate = 0U;
        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_wait = 0U;
    } else {
        if ((8U & (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__vstate))) {
            if ((4U & (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__vstate))) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__vstate = 0U;
            } else if ((2U & (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__vstate))) {
                if ((1U & (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__vstate))) {
                    if (vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pub_valid) {
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__prot_bank_m 
                            = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pub_bank;
                    }
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__ack_tgl 
                        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_req;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__vstate = 0U;
                } else if (((IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__cursor) 
                            != (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_len))) {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_reason = 5U;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__vstate = 0x0bU;
                } else {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__pub_toggle 
                        = (1U & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__pub_toggle)));
                    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__ci_i = 0U;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__pub_bank 
                        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_bank;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__pub_pages 
                        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_pages;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__pub_valid = 1U;
                    vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_start__v0 
                        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sh_start[0U];
                    vlSelfRef.__VdlySet__tb_a2o_integration__DOT__loader__DOT__pt_start__v0 = 1U;
                    vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_len__v0 
                        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sh_len[0U];
                    vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_count__v0 
                        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sh_count[0U];
                    while (VL_GTS_III(32, 0x00000048U, vlSelfRef.tb_a2o_integration__DOT__loader__DOT__ci_i)) {
                        if (VL_LIKELY(((0x47U >= (0x0000007fU 
                                                  & vlSelfRef.tb_a2o_integration__DOT__loader__DOT__ci_i))))) {
                            __VdlyVal__tb_a2o_integration__DOT__loader__DOT__ct_key__v0 
                                = ((0x47U >= (0x0000007fU 
                                              & vlSelfRef.tb_a2o_integration__DOT__loader__DOT__ci_i))
                                    ? vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sh_key
                                   [(0x0000007fU & vlSelfRef.tb_a2o_integration__DOT__loader__DOT__ci_i)]
                                    : 0U);
                            __VdlyDim0__tb_a2o_integration__DOT__loader__DOT__ct_key__v0 
                                = (0x0000007fU & vlSelfRef.tb_a2o_integration__DOT__loader__DOT__ci_i);
                            vlSelfRef.__VdlyCommitQueuetb_a2o_integration__DOT__loader__DOT__ct_key.enqueue(__VdlyVal__tb_a2o_integration__DOT__loader__DOT__ct_key__v0, (IData)(__VdlyDim0__tb_a2o_integration__DOT__loader__DOT__ct_key__v0));
                        }
                        if (VL_LIKELY(((0x47U >= (0x0000007fU 
                                                  & vlSelfRef.tb_a2o_integration__DOT__loader__DOT__ci_i))))) {
                            __VdlyVal__tb_a2o_integration__DOT__loader__DOT__ct_key2__v0 
                                = ((0x47U >= (0x0000007fU 
                                              & vlSelfRef.tb_a2o_integration__DOT__loader__DOT__ci_i))
                                    ? vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sh_key2
                                   [(0x0000007fU & vlSelfRef.tb_a2o_integration__DOT__loader__DOT__ci_i)]
                                    : 0U);
                            __VdlyDim0__tb_a2o_integration__DOT__loader__DOT__ct_key2__v0 
                                = (0x0000007fU & vlSelfRef.tb_a2o_integration__DOT__loader__DOT__ci_i);
                            vlSelfRef.__VdlyCommitQueuetb_a2o_integration__DOT__loader__DOT__ct_key2.enqueue(__VdlyVal__tb_a2o_integration__DOT__loader__DOT__ct_key2__v0, (IData)(__VdlyDim0__tb_a2o_integration__DOT__loader__DOT__ct_key2__v0));
                        }
                        if (VL_LIKELY(((0x47U >= (0x0000007fU 
                                                  & vlSelfRef.tb_a2o_integration__DOT__loader__DOT__ci_i))))) {
                            __VdlyVal__tb_a2o_integration__DOT__loader__DOT__ct_off__v0 
                                = ((0x47U >= (0x0000007fU 
                                              & vlSelfRef.tb_a2o_integration__DOT__loader__DOT__ci_i))
                                    ? vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sh_off
                                   [(0x0000007fU & vlSelfRef.tb_a2o_integration__DOT__loader__DOT__ci_i)]
                                    : 0U);
                            __VdlyDim0__tb_a2o_integration__DOT__loader__DOT__ct_off__v0 
                                = (0x0000007fU & vlSelfRef.tb_a2o_integration__DOT__loader__DOT__ci_i);
                            vlSelfRef.__VdlyCommitQueuetb_a2o_integration__DOT__loader__DOT__ct_off.enqueue(__VdlyVal__tb_a2o_integration__DOT__loader__DOT__ct_off__v0, (IData)(__VdlyDim0__tb_a2o_integration__DOT__loader__DOT__ct_off__v0));
                        }
                        if (VL_LIKELY(((0x47U >= (0x0000007fU 
                                                  & vlSelfRef.tb_a2o_integration__DOT__loader__DOT__ci_i))))) {
                            __VdlyVal__tb_a2o_integration__DOT__loader__DOT__ct_len__v0 
                                = ((0x47U >= (0x0000007fU 
                                              & vlSelfRef.tb_a2o_integration__DOT__loader__DOT__ci_i))
                                    ? vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sh_llen
                                   [(0x0000007fU & vlSelfRef.tb_a2o_integration__DOT__loader__DOT__ci_i)]
                                    : 0U);
                            __VdlyDim0__tb_a2o_integration__DOT__loader__DOT__ct_len__v0 
                                = (0x0000007fU & vlSelfRef.tb_a2o_integration__DOT__loader__DOT__ci_i);
                            vlSelfRef.__VdlyCommitQueuetb_a2o_integration__DOT__loader__DOT__ct_len.enqueue(__VdlyVal__tb_a2o_integration__DOT__loader__DOT__ct_len__v0, (IData)(__VdlyDim0__tb_a2o_integration__DOT__loader__DOT__ct_len__v0));
                        }
                        vlSelfRef.tb_a2o_integration__DOT__loader__DOT__ci_i 
                            = ((IData)(1U) + vlSelfRef.tb_a2o_integration__DOT__loader__DOT__ci_i);
                    }
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__ack_tgl 
                        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_req;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__vstate = 0U;
                    vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_start__v1 
                        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sh_start[1U];
                    vlSelfRef.__VdlySet__tb_a2o_integration__DOT__loader__DOT__pt_start__v1 = 1U;
                    vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_len__v1 
                        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sh_len[1U];
                    vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_count__v1 
                        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sh_count[1U];
                    vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_start__v2 
                        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sh_start[2U];
                    vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_len__v2 
                        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sh_len[2U];
                    vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_count__v2 
                        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sh_count[2U];
                    vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_start__v3 
                        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sh_start[3U];
                    vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_len__v3 
                        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sh_len[3U];
                    vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_count__v3 
                        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sh_count[3U];
                    vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_start__v4 
                        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sh_start[4U];
                    vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_len__v4 
                        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sh_len[4U];
                    vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_count__v4 
                        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sh_count[4U];
                    vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_start__v5 
                        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sh_start[5U];
                    vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_len__v5 
                        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sh_len[5U];
                    vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_count__v5 
                        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sh_count[5U];
                    vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_start__v6 
                        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sh_start[6U];
                    vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_len__v6 
                        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sh_len[6U];
                    vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_count__v6 
                        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sh_count[6U];
                    vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_start__v7 
                        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sh_start[7U];
                    vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_len__v7 
                        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sh_len[7U];
                    vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_count__v7 
                        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sh_count[7U];
                }
            } else if ((1U & (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__vstate))) {
                if (((0x0000000fU & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_ci))) 
                     < vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sh_count
                     [vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_pi])) {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_ci 
                        = (0x0000000fU & ((IData)(1U) 
                                          + (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_ci)));
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_wait = 1U;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__vstate = 5U;
                } else {
                    vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__sh_len__v0 
                        = (0x000003ffU & ((IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__cursor) 
                                          - (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_rec_start)));
                    vlSelfRef.__VdlyDim0__tb_a2o_integration__DOT__loader__DOT__sh_len__v0 
                        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_pi;
                    vlSelfRef.__VdlySet__tb_a2o_integration__DOT__loader__DOT__sh_len__v0 = 1U;
                    if (((0x0000000fU & ((IData)(1U) 
                                         + (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_pi))) 
                         < (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_pages))) {
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_pi 
                            = (7U & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_pi)));
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_wait = 1U;
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__vstate = 2U;
                    } else {
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__vstate = 0x0aU;
                    }
                }
            } else if (vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_wait) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_wait = 0U;
            } else if (vlSelfRef.tb_a2o_integration__DOT__loader__DOT__have_byte) {
                if (vlSelfRef.tb_a2o_integration__DOT__loader__DOT__byte_ok) {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__val_lane 
                        = (3U & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_lane)));
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_rem 
                        = (0x0000001fU & ((IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_rem) 
                                          - (IData)(1U)));
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__cursor 
                        = (0x000003ffU & ((IData)(1U) 
                                          + (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__cursor)));
                    if ((3U == (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_lane))) {
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__val_word 
                            = (0x0000007fU & ((IData)(1U) 
                                              + (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_word)));
                    }
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_wait = 1U;
                    if ((1U == (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_rem))) {
                        if ((0x47U >= (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_cmd_total))) {
                            vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__sh_off__v0 
                                = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_cmd_off;
                            vlSelfRef.__VdlyDim0__tb_a2o_integration__DOT__loader__DOT__sh_off__v0 
                                = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_cmd_total;
                            vlSelfRef.__VdlySet__tb_a2o_integration__DOT__loader__DOT__sh_off__v0 = 1U;
                        }
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__vstate = 9U;
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_cmd_total 
                            = (0x0000007fU & ((IData)(1U) 
                                              + (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_cmd_total)));
                    }
                } else {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_reason = 3U;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__vstate = 0x0bU;
                }
            } else {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_reason = 4U;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__vstate = 0x0bU;
            }
        } else if ((4U & (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__vstate))) {
            if ((2U & (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__vstate))) {
                if ((1U & (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__vstate))) {
                    if (vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_wait) {
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_wait = 0U;
                    } else if (vlSelfRef.tb_a2o_integration__DOT__loader__DOT__have_byte) {
                        if (((1U > (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_byte)) 
                             | (0x10U < (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_byte)))) {
                            vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_reason = 2U;
                            vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__vstate = 0x0bU;
                        } else {
                            vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__val_lane 
                                = (3U & ((IData)(1U) 
                                         + (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_lane)));
                            if ((3U == (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_lane))) {
                                vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__val_word 
                                    = (0x0000007fU 
                                       & ((IData)(1U) 
                                          + (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_word)));
                            }
                            vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_cmd_off 
                                = (0x000003ffU & ((IData)(1U) 
                                                  + (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__cursor)));
                            vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_rem 
                                = (0x0000001fU & (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_byte));
                            if ((0x47U >= (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_cmd_total))) {
                                vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__sh_key__v0 
                                    = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_key;
                                vlSelfRef.__VdlyDim0__tb_a2o_integration__DOT__loader__DOT__sh_key__v0 
                                    = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_cmd_total;
                                vlSelfRef.__VdlySet__tb_a2o_integration__DOT__loader__DOT__sh_key__v0 = 1U;
                                vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__sh_key2__v0 
                                    = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_key2;
                                vlSelfRef.__VdlyDim0__tb_a2o_integration__DOT__loader__DOT__sh_key2__v0 
                                    = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_cmd_total;
                                vlSelfRef.__VdlySet__tb_a2o_integration__DOT__loader__DOT__sh_key2__v0 = 1U;
                                vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__sh_llen__v0 
                                    = (0x0000001fU 
                                       & (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_byte));
                                vlSelfRef.__VdlyDim0__tb_a2o_integration__DOT__loader__DOT__sh_llen__v0 
                                    = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_cmd_total;
                                vlSelfRef.__VdlySet__tb_a2o_integration__DOT__loader__DOT__sh_llen__v0 = 1U;
                            }
                            vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_wait = 1U;
                            vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__vstate = 8U;
                            vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__cursor 
                                = (0x000003ffU & ((IData)(1U) 
                                                  + (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__cursor)));
                        }
                    } else {
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_reason = 4U;
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__vstate = 0x0bU;
                    }
                } else if (vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_wait) {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_wait = 0U;
                } else if (vlSelfRef.tb_a2o_integration__DOT__loader__DOT__have_byte) {
                    if (((IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__byte_ok) 
                         | ((0x0dU == (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_byte)) 
                            | (0x1bU == (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_byte))))) {
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__val_lane 
                            = (3U & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_lane)));
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__cursor 
                            = (0x000003ffU & ((IData)(1U) 
                                              + (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__cursor)));
                        if ((3U == (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_lane))) {
                            vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__val_word 
                                = (0x0000007fU & ((IData)(1U) 
                                                  + (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_word)));
                        }
                        if (vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_ki) {
                            vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_key2 
                                = (0x0000007fU & (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_byte));
                        } else {
                            vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_key 
                                = (0x0000007fU & (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_byte));
                        }
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_wait = 1U;
                        if (((2U == (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_klen)) 
                             & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_ki)))) {
                            vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_ki = 1U;
                        } else {
                            vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__vstate = 7U;
                        }
                    } else {
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_reason = 3U;
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__vstate = 0x0bU;
                    }
                } else {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_reason = 4U;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__vstate = 0x0bU;
                }
            } else if ((1U & (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__vstate))) {
                if (vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_wait) {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_wait = 0U;
                } else if (vlSelfRef.tb_a2o_integration__DOT__loader__DOT__have_byte) {
                    if (((0U == (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_byte)) 
                         | (8U < (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_byte)))) {
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_reason = 2U;
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__vstate = 0x0bU;
                    } else if ((2U < (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_byte))) {
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_reason = 7U;
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__vstate = 0x0bU;
                    } else {
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__val_lane 
                            = (3U & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_lane)));
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_ki = 0U;
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__cursor 
                            = (0x000003ffU & ((IData)(1U) 
                                              + (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__cursor)));
                        if ((3U == (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_lane))) {
                            vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__val_word 
                                = (0x0000007fU & ((IData)(1U) 
                                                  + (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_word)));
                        }
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_klen 
                            = (3U & (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_byte));
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_key2 = 0U;
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_wait = 1U;
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__vstate = 6U;
                    }
                } else {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_reason = 4U;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__vstate = 0x0bU;
                }
            } else if (vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_wait) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_wait = 0U;
            } else if (vlSelfRef.tb_a2o_integration__DOT__loader__DOT__have_byte) {
                if (((1U > (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_byte)) 
                     | (9U < (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_byte)))) {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_reason = 2U;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__vstate = 0x0bU;
                } else {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__val_lane 
                        = (3U & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_lane)));
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_ci = 0U;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__cursor 
                        = (0x000003ffU & ((IData)(1U) 
                                          + (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__cursor)));
                    if ((3U == (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_lane))) {
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__val_word 
                            = (0x0000007fU & ((IData)(1U) 
                                              + (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_word)));
                    }
                    vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__sh_start__v0 
                        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_rec_start;
                    vlSelfRef.__VdlyDim0__tb_a2o_integration__DOT__loader__DOT__sh_start__v0 
                        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_pi;
                    vlSelfRef.__VdlySet__tb_a2o_integration__DOT__loader__DOT__sh_start__v0 = 1U;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_wait = 1U;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__vstate = 5U;
                    vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__sh_count__v0 
                        = (0x0000000fU & (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_byte));
                    vlSelfRef.__VdlyDim0__tb_a2o_integration__DOT__loader__DOT__sh_count__v0 
                        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_pi;
                    vlSelfRef.__VdlySet__tb_a2o_integration__DOT__loader__DOT__sh_count__v0 = 1U;
                }
            } else {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_reason = 4U;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__vstate = 0x0bU;
            }
        } else if ((2U & (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__vstate))) {
            if ((1U & (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__vstate))) {
                if (vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_wait) {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_wait = 0U;
                } else if (vlSelfRef.tb_a2o_integration__DOT__loader__DOT__have_byte) {
                    if (vlSelfRef.tb_a2o_integration__DOT__loader__DOT__byte_ok) {
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__val_lane 
                            = (3U & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_lane)));
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_rem 
                            = (0x0000001fU & ((IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_rem) 
                                              - (IData)(1U)));
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__cursor 
                            = (0x000003ffU & ((IData)(1U) 
                                              + (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__cursor)));
                        if ((3U == (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_lane))) {
                            vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__val_word 
                                = (0x0000007fU & ((IData)(1U) 
                                                  + (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_word)));
                        }
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_wait = 1U;
                        if ((1U == (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_rem))) {
                            vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__vstate = 4U;
                        }
                    } else {
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_reason = 3U;
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__vstate = 0x0bU;
                    }
                } else {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_reason = 4U;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__vstate = 0x0bU;
                }
            } else if (vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_wait) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_wait = 0U;
            } else if (vlSelfRef.tb_a2o_integration__DOT__loader__DOT__have_byte) {
                if (((1U > (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_byte)) 
                     | (0x10U < (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_byte)))) {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_reason = 2U;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__vstate = 0x0bU;
                } else {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__val_lane 
                        = (3U & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_lane)));
                    if ((3U == (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_lane))) {
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__val_word 
                            = (0x0000007fU & ((IData)(1U) 
                                              + (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_word)));
                    }
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_rec_start 
                        = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__cursor;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_rem 
                        = (0x0000001fU & (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_byte));
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_wait = 1U;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__vstate = 3U;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__cursor 
                        = (0x000003ffU & ((IData)(1U) 
                                          + (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__cursor)));
                }
            } else {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_reason = 4U;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__vstate = 0x0bU;
            }
        } else if ((1U & (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__vstate))) {
            if (vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_wait) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_wait = 0U;
            } else if (vlSelfRef.tb_a2o_integration__DOT__loader__DOT__have_byte) {
                if ((0U == (3U & (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__cursor)))) {
                    if ((0x41U != (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_byte))) {
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_reason = 1U;
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__vstate = 0x0bU;
                    } else {
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__val_lane 
                            = (3U & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_lane)));
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__cursor 
                            = (0x000003ffU & ((IData)(1U) 
                                              + (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__cursor)));
                        if ((3U == (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_lane))) {
                            vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__val_word 
                                = (0x0000007fU & ((IData)(1U) 
                                                  + (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_word)));
                        }
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_wait = 1U;
                    }
                } else if ((1U == (3U & (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__cursor)))) {
                    if ((0x32U != (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_byte))) {
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_reason = 1U;
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__vstate = 0x0bU;
                    } else {
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__val_lane 
                            = (3U & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_lane)));
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__cursor 
                            = (0x000003ffU & ((IData)(1U) 
                                              + (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__cursor)));
                        if ((3U == (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_lane))) {
                            vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__val_word 
                                = (0x0000007fU & ((IData)(1U) 
                                                  + (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_word)));
                        }
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_wait = 1U;
                    }
                } else if ((2U == (3U & (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__cursor)))) {
                    if ((2U != (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_byte))) {
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_reason = 1U;
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__vstate = 0x0bU;
                    } else {
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__val_lane 
                            = (3U & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_lane)));
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__cursor 
                            = (0x000003ffU & ((IData)(1U) 
                                              + (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__cursor)));
                        if ((3U == (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_lane))) {
                            vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__val_word 
                                = (0x0000007fU & ((IData)(1U) 
                                                  + (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_word)));
                        }
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_wait = 1U;
                    }
                } else if (((1U > (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_byte)) 
                            | (8U < (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_byte)))) {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_reason = 1U;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__vstate = 0x0bU;
                } else {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__val_lane 
                        = (3U & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_lane)));
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_pi = 0U;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__cursor 
                        = (0x000003ffU & ((IData)(1U) 
                                          + (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__cursor)));
                    if ((3U == (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_lane))) {
                        vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__val_word 
                            = (0x0000007fU & ((IData)(1U) 
                                              + (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_word)));
                    }
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_pages 
                        = (0x0000000fU & (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_byte));
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_wait = 1U;
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__vstate = 2U;
                }
            } else {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_reason = 4U;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__vstate = 0x0bU;
            }
        } else if ((((IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__req_s2) 
                     != (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__ack_tgl)) 
                    & ((IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__req_s2) 
                       == (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__req_s1)))) {
            if ((0U == (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__req_len))) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__pub_valid = 0U;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__pub_pages = 0U;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__ack_tgl 
                    = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__req_s2;
            } else {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_cmd_total = 0U;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__cursor = 0U;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_len 
                    = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__req_len;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_bank 
                    = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__req_bank;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__prot_bank_m 
                    = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__req_bank;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_req 
                    = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__req_s2;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__val_word = 0U;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__val_lane = 0U;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_wait = 1U;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_reason = 0U;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__vstate = 1U;
            }
        }
        if ((0U == vlSelfRef.tb_a2o_integration__DOT__loader__DOT__size_m)) {
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__pub_valid = 0U;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__pub_pages = 0U;
        }
    }
}

void Vtb_a2o_integration___024root___eval_act(Vtb_a2o_integration___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_integration___024root___eval_act\n"); );
    Vtb_a2o_integration__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1ULL & vlSelfRef.__VactTriggered[2U])) {
        Vtb_a2o_integration___024root___act_sequent__TOP__0(vlSelf);
    }
    if ((2ULL & vlSelfRef.__VactTriggered[2U])) {
        {
            // Inlined CFunc: _act_sequent__TOP__1
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__req_tgl 
                = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__req_tgl;
            vlSelfRef.__VdlySet__tb_a2o_integration__DOT__loader__DOT__u_bank1__DOT__mem__v0 = 0U;
            vlSelfRef.__VdlySet__tb_a2o_integration__DOT__loader__DOT__u_bank0__DOT__mem__v0 = 0U;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__wr_cnt 
                = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__wr_cnt;
        }
    }
    if ((1ULL & vlSelfRef.__VactTriggered[1U])) {
        {
            // Inlined CFunc: _act_sequent__TOP__2
            vlSelfRef.tb_a2o_integration__DOT__ev_count 
                = ((IData)(1U) + vlSelfRef.tb_a2o_integration__DOT__ev_count);
        }
    }
    if (((0x000000000000000eULL & vlSelfRef.__VactTriggered[1U]) 
         | (1ULL & vlSelfRef.__VactTriggered[0U]))) {
        {
            // Inlined CFunc: _act_comb__TOP__0
            vlSelfRef.__VdfgRegularize_h6e95ff9d_0_3 
                = ((0x37edU == (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__ms_divider)) 
                   & ((IData)(vlSelfRef.tb_a2o_integration__DOT__joystick) 
                      >> 5U));
            vlSelfRef.tb_a2o_integration__DOT__kb__DOT__directions 
                = ((0U != (0x0000000fU & (IData)(vlSelfRef.tb_a2o_integration__DOT__joystick)))
                    ? (0x0000000fU & (IData)(vlSelfRef.tb_a2o_integration__DOT__joystick))
                    : 0U);
        }
    }
    if ((1ULL & vlSelfRef.__VactTriggered[0U])) {
        {
            // Inlined CFunc: _act_sequent__TOP__3
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__pt_sync 
                = ((6U & ((IData)(vlSelfRef.tb_a2o_integration__DOT__cache__DOT__pt_sync) 
                          << 1U)) | (IData)(vlSelfRef.tb_a2o_integration__DOT__pub_toggle));
            if (vlSelfRef.tb_a2o_integration__DOT__reset_m) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__ms_divider = 0U;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__en_r = 0U;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__physical_left_shift = 0U;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__physical_control = 0U;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__physical_right_shift = 0U;
            } else {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__ms_divider 
                    = ((0x37edU == (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__ms_divider))
                        ? 0U : (0x00003fffU & ((IData)(1U) 
                                               + (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__ms_divider))));
                if (vlSelfRef.tb_a2o_integration__DOT__en_set) {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__en_r = 1U;
                } else if (vlSelfRef.tb_a2o_integration__DOT__enabled_toggle) {
                    vlSelfRef.__Vdly__tb_a2o_integration__DOT__en_r 
                        = (1U & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__en_r)));
                }
            }
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__b1_q 
                = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__u_bank1__DOT__mem
                [vlSelfRef.tb_a2o_integration__DOT__loader__DOT__rd_word];
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__b0_q 
                = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__u_bank0__DOT__mem
                [vlSelfRef.tb_a2o_integration__DOT__loader__DOT__rd_word];
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__byte_lane_q 
                = (3U & (IData)(vlSelfRef.tb_a2o_integration__DOT__byte_addr));
        }
    }
    if ((2ULL & vlSelfRef.__VactTriggered[0U])) {
        {
            // Inlined CFunc: _act_sequent__TOP__4
            if (vlSelfRef.tb_a2o_integration__DOT__loader__DOT__cap_done) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__req_tgl 
                    = (1U & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__req_tgl)));
            }
            if (((IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__cap_target) 
                 & (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__win_wr))) {
                vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__u_bank1__DOT__mem__v0 
                    = vlSelfRef.tb_a2o_integration__DOT__bridge_wr_data;
                vlSelfRef.__VdlyDim0__tb_a2o_integration__DOT__loader__DOT__u_bank1__DOT__mem__v0 
                    = (0x0000007fU & (vlSelfRef.tb_a2o_integration__DOT__bridge_addr 
                                      >> 2U));
                vlSelfRef.__VdlySet__tb_a2o_integration__DOT__loader__DOT__u_bank1__DOT__mem__v0 = 1U;
            }
            if (((~ (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__cap_target)) 
                 & (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__win_wr))) {
                vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__u_bank0__DOT__mem__v0 
                    = vlSelfRef.tb_a2o_integration__DOT__bridge_wr_data;
                vlSelfRef.__VdlyDim0__tb_a2o_integration__DOT__loader__DOT__u_bank0__DOT__mem__v0 
                    = (0x0000007fU & (vlSelfRef.tb_a2o_integration__DOT__bridge_addr 
                                      >> 2U));
                vlSelfRef.__VdlySet__tb_a2o_integration__DOT__loader__DOT__u_bank0__DOT__mem__v0 = 1U;
            }
            if (vlSelfRef.tb_a2o_integration__DOT__loader__DOT__wr_first) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__wr_cnt = 1U;
            } else if (((IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__win_wr) 
                        & (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__cap_run))) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__wr_cnt 
                    = (0x000000ffU & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__wr_cnt)));
            }
        }
    }
    if ((1ULL & vlSelfRef.__VactTriggered[2U])) {
        {
            // Inlined CFunc: _act_sequent__TOP__5
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__enabled_toggle 
                = vlSelfRef.tb_a2o_integration__DOT__enabled_toggle;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__byte_addr 
                = vlSelfRef.tb_a2o_integration__DOT__byte_addr;
        }
    }
    if (((0x000000000000000eULL & vlSelfRef.__VactTriggered[1U]) 
         | (1ULL & vlSelfRef.__VactTriggered[0U]))) {
        {
            // Inlined CFunc: _act_comb__TOP__1
            vlSelfRef.tb_a2o_integration__DOT__loader__DOT__win_wr 
                = ((IData)(vlSelfRef.tb_a2o_integration__DOT__bridge_wr) 
                   & (0x0000f900U == (vlSelfRef.tb_a2o_integration__DOT__bridge_addr 
                                      >> 9U)));
        }
    }
    if ((2ULL & vlSelfRef.__VactTriggered[2U])) {
        {
            // Inlined CFunc: _act_sequent__TOP__6
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__cap_run 
                = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__cap_run;
        }
    }
    if ((1ULL & vlSelfRef.__VactTriggered[0U])) {
        Vtb_a2o_integration___024root___act_sequent__TOP__7(vlSelf);
    }
    if ((2ULL & vlSelfRef.__VactTriggered[0U])) {
        {
            // Inlined CFunc: _act_sequent__TOP__8
            if (vlSelfRef.tb_a2o_integration__DOT__loader__DOT__wr_first) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__cap_run = 1U;
            }
            if (vlSelfRef.tb_a2o_integration__DOT__loader__DOT__cap_done) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__cap_run = 0U;
            }
        }
    }
    if (((0x000000000000000eULL & vlSelfRef.__VactTriggered[1U]) 
         | (1ULL & vlSelfRef.__VactTriggered[0U]))) {
        Vtb_a2o_integration___024root___act_comb__TOP__2(vlSelf);
    }
    if ((1ULL & vlSelfRef.__VactTriggered[2U])) {
        {
            // Inlined CFunc: _act_sequent__TOP__9
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__joystick_buttons_d 
                = vlSelfRef.tb_a2o_integration__DOT__kb__DOT__joystick_buttons_d;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__raw_toggle 
                = vlSelfRef.tb_a2o_integration__DOT__kb__DOT__raw_toggle;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__enabled_d 
                = vlSelfRef.tb_a2o_integration__DOT__kb__DOT__enabled_d;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__a2o_press 
                = vlSelfRef.tb_a2o_integration__DOT__a2o_press;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__a2o_key 
                = vlSelfRef.tb_a2o_integration__DOT__a2o_key;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__a2o_release 
                = vlSelfRef.tb_a2o_integration__DOT__a2o_release;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__on_cmd 
                = vlSelfRef.tb_a2o_integration__DOT__on_cmd;
        }
    }
    if ((1ULL & vlSelfRef.__VactTriggered[0U])) {
        Vtb_a2o_integration___024root___act_sequent__TOP__10(vlSelf);
    }
    if (((0x000000000000000eULL & vlSelfRef.__VactTriggered[1U]) 
         | (1ULL & vlSelfRef.__VactTriggered[0U]))) {
        Vtb_a2o_integration___024root___act_comb__TOP__3(vlSelf);
    }
    if ((1ULL & vlSelfRef.__VactTriggered[2U])) {
        {
            // Inlined CFunc: _act_sequent__TOP__11
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_key_b[0U] 
                = vlSelfRef.tb_a2o_integration__DOT__cmd_key_b[0U];
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_key_b[1U] 
                = vlSelfRef.tb_a2o_integration__DOT__cmd_key_b[1U];
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_key_b[2U] 
                = vlSelfRef.tb_a2o_integration__DOT__cmd_key_b[2U];
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__np 
                = vlSelfRef.tb_a2o_integration__DOT__game__DOT__np;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__multipage 
                = vlSelfRef.tb_a2o_integration__DOT__game__DOT__multipage;
        }
    }
    if ((1ULL & vlSelfRef.__VactTriggered[0U])) {
        {
            // Inlined CFunc: _act_sequent__TOP__12
            if (vlSelfRef.tb_a2o_integration__DOT__reset_m) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__np = 0U;
            } else if (vlSelfRef.tb_a2o_integration__DOT__cache_valid) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__np 
                    = vlSelfRef.tb_a2o_integration__DOT__cmd_count;
            }
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__multipage 
                = ((1U & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__reset_m))) 
                   && (1U < (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pub_pages)));
        }
    }
    if ((1ULL & vlSelfRef.__VactTriggered[2U])) {
        {
            // Inlined CFunc: _act_sequent__TOP__13
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_count 
                = vlSelfRef.tb_a2o_integration__DOT__cmd_count;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__pub_pages 
                = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pub_pages;
        }
    }
    if ((1ULL & vlSelfRef.__VactTriggered[0U])) {
        Vtb_a2o_integration___024root___act_sequent__TOP__14(vlSelf);
    }
    if ((1ULL & vlSelfRef.__VactTriggered[2U])) {
        {
            // Inlined CFunc: _act_sequent__TOP__15
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__pg_idx_r 
                = vlSelfRef.tb_a2o_integration__DOT__pg_idx_r;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__pg_start 
                = vlSelfRef.tb_a2o_integration__DOT__pg_start;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__req_s2 
                = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__req_s2;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__size_m 
                = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__size_m;
        }
    }
    if ((2ULL & vlSelfRef.__VactTriggered[2U])) {
        {
            // Inlined CFunc: _act_sequent__TOP__16
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__req_len 
                = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__req_len;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__req_bank 
                = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__req_bank;
        }
    }
    if ((1ULL & vlSelfRef.__VactTriggered[0U])) {
        {
            // Inlined CFunc: _act_sequent__TOP__17
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__pg_idx_r 
                = vlSelfRef.tb_a2o_integration__DOT__page_idx;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__pg_start 
                = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pt_start
                [vlSelfRef.tb_a2o_integration__DOT__page_idx];
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__req_s2 
                = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__req_s1;
            if ((vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sz_s2 
                 == vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sz_s3)) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__size_m 
                    = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sz_s2;
            }
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__sz_s3 
                = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sz_s2;
        }
    }
    if ((2ULL & vlSelfRef.__VactTriggered[0U])) {
        {
            // Inlined CFunc: _act_sequent__TOP__18
            if (vlSelfRef.tb_a2o_integration__DOT__loader__DOT__cap_done) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__req_len 
                    = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__size_clamped;
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__req_bank 
                    = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__cap_bank;
            }
        }
    }
    if ((1ULL & vlSelfRef.__VactTriggered[2U])) {
        {
            // Inlined CFunc: _act_sequent__TOP__19
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__req_s1 
                = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__req_s1;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__sz_s2 
                = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sz_s2;
        }
    }
    if (((0x000000000000000eULL & vlSelfRef.__VactTriggered[1U]) 
         | (1ULL & vlSelfRef.__VactTriggered[0U]))) {
        {
            // Inlined CFunc: _act_comb__TOP__4
            vlSelfRef.tb_a2o_integration__DOT__loader__DOT__size_clamped 
                = ((0x00000200U < vlSelfRef.tb_a2o_integration__DOT__slot_size)
                    ? 0x00000200U : (0x000003ffU & vlSelfRef.tb_a2o_integration__DOT__slot_size));
            vlSelfRef.tb_a2o_integration__DOT__loader__DOT__cap_done 
                = ((IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__cap_run) 
                   & ((0U != vlSelfRef.tb_a2o_integration__DOT__slot_size) 
                      & ((0x00000200U >= vlSelfRef.tb_a2o_integration__DOT__slot_size) 
                         & ((IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__wr_cnt) 
                            >= (0x000000ffU & (((IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__size_clamped) 
                                                >> 2U) 
                                               + (0U 
                                                  != 
                                                  (3U 
                                                   & (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__size_clamped)))))))));
        }
    }
    if ((2ULL & vlSelfRef.__VactTriggered[2U])) {
        {
            // Inlined CFunc: _act_sequent__TOP__20
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__cap_bank 
                = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__cap_bank;
        }
    }
    if ((1ULL & vlSelfRef.__VactTriggered[0U])) {
        {
            // Inlined CFunc: _act_sequent__TOP__21
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__req_s1 
                = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__req_tgl;
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__sz_s2 
                = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sz_s1;
        }
    }
    if ((2ULL & vlSelfRef.__VactTriggered[0U])) {
        {
            // Inlined CFunc: _act_sequent__TOP__22
            if (vlSelfRef.tb_a2o_integration__DOT__loader__DOT__wr_first) {
                vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__cap_bank 
                    = (1U & (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__prot_s2)));
            }
        }
    }
    if ((1ULL & vlSelfRef.__VactTriggered[2U])) {
        {
            // Inlined CFunc: _act_sequent__TOP__23
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__sz_s1 
                = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sz_s1;
        }
    }
    if (((0x000000000000000eULL & vlSelfRef.__VactTriggered[1U]) 
         | (1ULL & vlSelfRef.__VactTriggered[0U]))) {
        {
            // Inlined CFunc: _act_comb__TOP__5
            vlSelfRef.tb_a2o_integration__DOT__loader__DOT__wr_first 
                = (IData)(((0U == (0x000001fcU & vlSelfRef.tb_a2o_integration__DOT__bridge_addr)) 
                           & (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__win_wr)));
            vlSelfRef.tb_a2o_integration__DOT__loader__DOT__cap_target 
                = (1U & ((IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__wr_first)
                          ? (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__prot_s2))
                          : (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__cap_bank)));
        }
    }
    if ((2ULL & vlSelfRef.__VactTriggered[2U])) {
        {
            // Inlined CFunc: _act_sequent__TOP__24
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__prot_s2 
                = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__prot_s2;
        }
    }
    if ((1ULL & vlSelfRef.__VactTriggered[0U])) {
        {
            // Inlined CFunc: _act_sequent__TOP__25
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__sz_s1 
                = vlSelfRef.tb_a2o_integration__DOT__slot_size;
        }
    }
    if ((2ULL & vlSelfRef.__VactTriggered[0U])) {
        {
            // Inlined CFunc: _act_sequent__TOP__26
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__prot_s2 
                = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__prot_s1;
        }
    }
    if ((2ULL & vlSelfRef.__VactTriggered[2U])) {
        {
            // Inlined CFunc: _act_sequent__TOP__27
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__prot_s1 
                = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__prot_s1;
        }
    }
    if ((2ULL & vlSelfRef.__VactTriggered[0U])) {
        {
            // Inlined CFunc: _act_sequent__TOP__28
            vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__prot_s1 
                = vlSelfRef.tb_a2o_integration__DOT__loader__DOT__prot_bank_m;
        }
    }
}

void Vtb_a2o_integration___024root___nba_sequent__TOP__0(Vtb_a2o_integration___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_integration___024root___nba_sequent__TOP__0\n"); );
    Vtb_a2o_integration__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*1:0*/ tb_a2o_integration__DOT__loader__DOT__pub_lane;
    tb_a2o_integration__DOT__loader__DOT__pub_lane = 0;
    IData/*31:0*/ tb_a2o_integration__DOT__loader__DOT__pub_q;
    tb_a2o_integration__DOT__loader__DOT__pub_q = 0;
    IData/*31:0*/ tb_a2o_integration__DOT__loader__DOT__val_q;
    tb_a2o_integration__DOT__loader__DOT__val_q = 0;
    VlUnpacked<SData/*9:0*/, 8> tb_a2o_integration__DOT__loader__DOT__pt_len;
    for (int __Vi0 = 0; __Vi0 < 8; ++__Vi0) {
        tb_a2o_integration__DOT__loader__DOT__pt_len[__Vi0] = 0;
    }
    VlUnpacked<CData/*3:0*/, 8> tb_a2o_integration__DOT__loader__DOT__pt_count;
    for (int __Vi0 = 0; __Vi0 < 8; ++__Vi0) {
        tb_a2o_integration__DOT__loader__DOT__pt_count[__Vi0] = 0;
    }
    VlUnpacked<CData/*6:0*/, 72> tb_a2o_integration__DOT__loader__DOT__ct_key;
    for (int __Vi0 = 0; __Vi0 < 72; ++__Vi0) {
        tb_a2o_integration__DOT__loader__DOT__ct_key[__Vi0] = 0;
    }
    VlUnpacked<CData/*6:0*/, 72> tb_a2o_integration__DOT__loader__DOT__ct_key2;
    for (int __Vi0 = 0; __Vi0 < 72; ++__Vi0) {
        tb_a2o_integration__DOT__loader__DOT__ct_key2[__Vi0] = 0;
    }
    VlUnpacked<SData/*9:0*/, 72> tb_a2o_integration__DOT__loader__DOT__ct_off;
    for (int __Vi0 = 0; __Vi0 < 72; ++__Vi0) {
        tb_a2o_integration__DOT__loader__DOT__ct_off[__Vi0] = 0;
    }
    VlUnpacked<CData/*4:0*/, 72> tb_a2o_integration__DOT__loader__DOT__ct_len;
    for (int __Vi0 = 0; __Vi0 < 72; ++__Vi0) {
        tb_a2o_integration__DOT__loader__DOT__ct_len[__Vi0] = 0;
    }
    CData/*0:0*/ tb_a2o_integration__DOT__kb__DOT__navigation_step;
    tb_a2o_integration__DOT__kb__DOT__navigation_step = 0;
    CData/*2:0*/ tb_a2o_integration__DOT__kb__DOT__navigation_direction;
    tb_a2o_integration__DOT__kb__DOT__navigation_direction = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_0;
    __VdfgRegularize_h6e95ff9d_0_0 = 0;
    // Body
    vlSelfRef.tb_a2o_integration__DOT__en_r = vlSelfRef.__Vdly__tb_a2o_integration__DOT__en_r;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__req_s1 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__req_s1;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__req_s2 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__req_s2;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sz_s1 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__sz_s1;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sz_s2 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__sz_s2;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__size_m 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__size_m;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sz_s3 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__sz_s3;
    vlSelfRef.tb_a2o_integration__DOT__pg_idx_r = vlSelfRef.__Vdly__tb_a2o_integration__DOT__pg_idx_r;
    vlSelfRef.tb_a2o_integration__DOT__pg_start = vlSelfRef.__Vdly__tb_a2o_integration__DOT__pg_start;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_wait 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_wait;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__prot_bank_m 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__prot_bank_m;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__ack_tgl 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__ack_tgl;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_reason 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_reason;
    vlSelfRef.tb_a2o_integration__DOT__pub_toggle = vlSelfRef.__Vdly__tb_a2o_integration__DOT__pub_toggle;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pub_valid 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__pub_valid;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_ci 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_ci;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_pi 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_pi;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_rem 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_rem;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_cmd_total 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_cmd_total;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_cmd_off 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_cmd_off;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_key2 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_key2;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_key 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_key;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_ki 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_ki;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_klen 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_klen;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_rec_start 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_rec_start;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_pages 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_pages;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_req 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_req;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__enabled_d 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__enabled_d;
    vlSelfRef.tb_a2o_integration__DOT__enabled_toggle 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__enabled_toggle;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__filtered_ps2_key 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__filtered_ps2_key;
    vlSelfRef.tb_a2o_integration__DOT__commands_page 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__commands_page;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__saved_game 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__saved_game;
    vlSelfRef.tb_a2o_integration__DOT__selected_row 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_row;
    vlSelfRef.tb_a2o_integration__DOT__selected_col 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__selected_col;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__saved_row 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__saved_row;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__saved_col 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__saved_col;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__caps_latched 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__caps_latched;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__open_apple 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__open_apple;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__closed_apple 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__closed_apple;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__overlay_top 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__overlay_top;
    vlSelfRef.tb_a2o_integration__DOT__virtual_event 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__virtual_event;
    vlSelfRef.tb_a2o_integration__DOT__virtual_pressed 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__virtual_pressed;
    vlSelfRef.tb_a2o_integration__DOT__virtual_code 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__virtual_code;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__virtual_key_down 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__virtual_key_down;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__virtual_key_source 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__virtual_key_source;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__reset_counter 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__reset_counter;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__hold_counter 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__hold_counter;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__command 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__command;
    vlSelfRef.tb_a2o_integration__DOT__a2o_press = vlSelfRef.__Vdly__tb_a2o_integration__DOT__a2o_press;
    vlSelfRef.tb_a2o_integration__DOT__a2o_release 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__a2o_release;
    vlSelfRef.tb_a2o_integration__DOT__page_idx = vlSelfRef.__Vdly__tb_a2o_integration__DOT__page_idx;
    vlSelfRef.tb_a2o_integration__DOT__on_cmd = vlSelfRef.__Vdly__tb_a2o_integration__DOT__on_cmd;
    vlSelfRef.tb_a2o_integration__DOT__game__DOT__pending 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__pending;
    vlSelfRef.tb_a2o_integration__DOT__game__DOT__seq 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__seq;
    vlSelfRef.tb_a2o_integration__DOT__game__DOT__have_profile 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__have_profile;
    vlSelfRef.tb_a2o_integration__DOT__a2o_key = vlSelfRef.__Vdly__tb_a2o_integration__DOT__a2o_key;
    vlSelfRef.tb_a2o_integration__DOT__game__DOT__k2_q 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__k2_q;
    vlSelfRef.tb_a2o_integration__DOT__game__DOT__gap_cnt 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__gap_cnt;
    vlSelfRef.tb_a2o_integration__DOT__game__DOT__rel_cnt 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__rel_cnt;
    vlSelfRef.tb_a2o_integration__DOT__cache__DOT__pt_sync 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__pt_sync;
    vlSelfRef.tb_a2o_integration__DOT__cache__DOT__state 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__state;
    vlSelfRef.tb_a2o_integration__DOT__cache__DOT__cached_page 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__cached_page;
    vlSelfRef.tb_a2o_integration__DOT__cmd_count = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_count;
    vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[0U] 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[0U];
    vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[1U] 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[1U];
    vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[2U] 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[2U];
    vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[3U] 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[3U];
    vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[4U] 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[4U];
    vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[5U] 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[5U];
    vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[6U] 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[6U];
    vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[7U] 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[7U];
    vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[8U] 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[8U];
    vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[9U] 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[9U];
    vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[10U] 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[10U];
    vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[11U] 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[11U];
    vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[12U] 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[12U];
    vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[13U] 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[13U];
    vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[14U] 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[14U];
    vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[15U] 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[15U];
    vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[16U] 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[16U];
    vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[17U] 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[17U];
    vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[18U] 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[18U];
    vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[19U] 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[19U];
    vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[20U] 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[20U];
    vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[21U] 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[21U];
    vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[22U] 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[22U];
    vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[23U] 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[23U];
    vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[24U] 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[24U];
    vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[25U] 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[25U];
    vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[26U] 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[26U];
    vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[27U] 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[27U];
    vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[28U] 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[28U];
    vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[29U] 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[29U];
    vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[30U] 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[30U];
    vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[31U] 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[31U];
    vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[32U] 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[32U];
    vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[33U] 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[33U];
    vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[34U] 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[34U];
    vlSelfRef.tb_a2o_integration__DOT__cmd_lbl_b[35U] 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_lbl_b[35U];
    vlSelfRef.tb_a2o_integration__DOT__cache__DOT__coff 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__coff;
    vlSelfRef.tb_a2o_integration__DOT__cache__DOT__ci 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__ci;
    vlSelfRef.tb_a2o_integration__DOT__cache__DOT__lj 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__lj;
    vlSelfRef.tb_a2o_integration__DOT__cache__DOT__llen 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__llen;
    vlSelfRef.tb_a2o_integration__DOT__cmd_len_b = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_len_b;
    vlSelfRef.tb_a2o_integration__DOT__cmd_key_b[0U] 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_key_b[0U];
    vlSelfRef.tb_a2o_integration__DOT__cmd_key_b[1U] 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_key_b[1U];
    vlSelfRef.tb_a2o_integration__DOT__cmd_key_b[2U] 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_key_b[2U];
    vlSelfRef.tb_a2o_integration__DOT__cache__DOT__ki 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__ki;
    vlSelfRef.tb_a2o_integration__DOT__cache__DOT__klen 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__klen;
    vlSelfRef.tb_a2o_integration__DOT__cache__DOT__cc 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__cc;
    vlSelfRef.tb_a2o_integration__DOT__name_b[0U] = vlSelfRef.__Vdly__tb_a2o_integration__DOT__name_b[0U];
    vlSelfRef.tb_a2o_integration__DOT__name_b[1U] = vlSelfRef.__Vdly__tb_a2o_integration__DOT__name_b[1U];
    vlSelfRef.tb_a2o_integration__DOT__name_b[2U] = vlSelfRef.__Vdly__tb_a2o_integration__DOT__name_b[2U];
    vlSelfRef.tb_a2o_integration__DOT__name_b[3U] = vlSelfRef.__Vdly__tb_a2o_integration__DOT__name_b[3U];
    vlSelfRef.tb_a2o_integration__DOT__cache__DOT__ni 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__ni;
    vlSelfRef.tb_a2o_integration__DOT__cache__DOT__nlen 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__nlen;
    vlSelfRef.tb_a2o_integration__DOT__cache__DOT__base 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache__DOT__base;
    vlSelfRef.__VdlyCommitQueuetb_a2o_integration__DOT__loader__DOT__ct_key.commit(tb_a2o_integration__DOT__loader__DOT__ct_key);
    vlSelfRef.__VdlyCommitQueuetb_a2o_integration__DOT__loader__DOT__ct_key2.commit(tb_a2o_integration__DOT__loader__DOT__ct_key2);
    vlSelfRef.__VdlyCommitQueuetb_a2o_integration__DOT__loader__DOT__ct_off.commit(tb_a2o_integration__DOT__loader__DOT__ct_off);
    vlSelfRef.__VdlyCommitQueuetb_a2o_integration__DOT__loader__DOT__ct_len.commit(tb_a2o_integration__DOT__loader__DOT__ct_len);
    if (vlSelfRef.__VdlySet__tb_a2o_integration__DOT__loader__DOT__sh_len__v0) {
        vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sh_len[vlSelfRef.__VdlyDim0__tb_a2o_integration__DOT__loader__DOT__sh_len__v0] 
            = vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__sh_len__v0;
    }
    if (vlSelfRef.__VdlySet__tb_a2o_integration__DOT__loader__DOT__sh_off__v0) {
        vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sh_off[vlSelfRef.__VdlyDim0__tb_a2o_integration__DOT__loader__DOT__sh_off__v0] 
            = vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__sh_off__v0;
    }
    if (vlSelfRef.__VdlySet__tb_a2o_integration__DOT__loader__DOT__sh_key__v0) {
        vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sh_key[vlSelfRef.__VdlyDim0__tb_a2o_integration__DOT__loader__DOT__sh_key__v0] 
            = vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__sh_key__v0;
    }
    if (vlSelfRef.__VdlySet__tb_a2o_integration__DOT__loader__DOT__sh_key2__v0) {
        vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sh_key2[vlSelfRef.__VdlyDim0__tb_a2o_integration__DOT__loader__DOT__sh_key2__v0] 
            = vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__sh_key2__v0;
    }
    if (vlSelfRef.__VdlySet__tb_a2o_integration__DOT__loader__DOT__sh_llen__v0) {
        vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sh_llen[vlSelfRef.__VdlyDim0__tb_a2o_integration__DOT__loader__DOT__sh_llen__v0] 
            = vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__sh_llen__v0;
    }
    if (vlSelfRef.__VdlySet__tb_a2o_integration__DOT__loader__DOT__sh_start__v0) {
        vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sh_start[vlSelfRef.__VdlyDim0__tb_a2o_integration__DOT__loader__DOT__sh_start__v0] 
            = vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__sh_start__v0;
    }
    if (vlSelfRef.__VdlySet__tb_a2o_integration__DOT__loader__DOT__sh_count__v0) {
        vlSelfRef.tb_a2o_integration__DOT__loader__DOT__sh_count[vlSelfRef.__VdlyDim0__tb_a2o_integration__DOT__loader__DOT__sh_count__v0] 
            = vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__sh_count__v0;
    }
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__raw_toggle 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__raw_toggle;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__cursor 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__cursor;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_len 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_len;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__control_latched 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__control_latched;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__physical_control 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__physical_control;
    vlSelfRef.tb_a2o_integration__DOT__cmd_key2_b[0U] 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_key2_b[0U];
    vlSelfRef.tb_a2o_integration__DOT__cmd_key2_b[1U] 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_key2_b[1U];
    vlSelfRef.tb_a2o_integration__DOT__cmd_key2_b[2U] 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cmd_key2_b[2U];
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_word 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__val_word;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__shift_latched 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__shift_latched;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__physical_left_shift 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__physical_left_shift;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__physical_right_shift 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__physical_right_shift;
    vlSelfRef.tb_a2o_integration__DOT__byte_addr = vlSelfRef.__Vdly__tb_a2o_integration__DOT__byte_addr;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__byte_lane_q 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__byte_lane_q;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pub_bank 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__pub_bank;
    if (vlSelfRef.__VdlySet__tb_a2o_integration__DOT__loader__DOT__pt_start__v0) {
        vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pt_start[0U] 
            = vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_start__v0;
        tb_a2o_integration__DOT__loader__DOT__pt_len[0U] 
            = vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_len__v0;
        tb_a2o_integration__DOT__loader__DOT__pt_count[0U] 
            = vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_count__v0;
    }
    if (vlSelfRef.__VdlySet__tb_a2o_integration__DOT__loader__DOT__pt_start__v1) {
        vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pt_start[1U] 
            = vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_start__v1;
        vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pt_start[2U] 
            = vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_start__v2;
        vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pt_start[3U] 
            = vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_start__v3;
        vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pt_start[4U] 
            = vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_start__v4;
        vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pt_start[5U] 
            = vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_start__v5;
        vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pt_start[6U] 
            = vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_start__v6;
        vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pt_start[7U] 
            = vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_start__v7;
        tb_a2o_integration__DOT__loader__DOT__pt_len[1U] 
            = vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_len__v1;
        tb_a2o_integration__DOT__loader__DOT__pt_len[2U] 
            = vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_len__v2;
        tb_a2o_integration__DOT__loader__DOT__pt_len[3U] 
            = vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_len__v3;
        tb_a2o_integration__DOT__loader__DOT__pt_len[4U] 
            = vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_len__v4;
        tb_a2o_integration__DOT__loader__DOT__pt_len[5U] 
            = vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_len__v5;
        tb_a2o_integration__DOT__loader__DOT__pt_len[6U] 
            = vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_len__v6;
        tb_a2o_integration__DOT__loader__DOT__pt_len[7U] 
            = vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_len__v7;
        tb_a2o_integration__DOT__loader__DOT__pt_count[1U] 
            = vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_count__v1;
        tb_a2o_integration__DOT__loader__DOT__pt_count[2U] 
            = vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_count__v2;
        tb_a2o_integration__DOT__loader__DOT__pt_count[3U] 
            = vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_count__v3;
        tb_a2o_integration__DOT__loader__DOT__pt_count[4U] 
            = vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_count__v4;
        tb_a2o_integration__DOT__loader__DOT__pt_count[5U] 
            = vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_count__v5;
        tb_a2o_integration__DOT__loader__DOT__pt_count[6U] 
            = vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_count__v6;
        tb_a2o_integration__DOT__loader__DOT__pt_count[7U] 
            = vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__pt_count__v7;
    }
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__back_step_elapsed_ms 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__back_step_elapsed_ms;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__back_repeat_stage 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__back_repeat_stage;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__back_repeat_active 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__back_repeat_active;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_bank 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__v_bank;
    vlSelfRef.tb_a2o_integration__DOT__game__DOT__np 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__np;
    vlSelfRef.tb_a2o_integration__DOT__game__DOT__multipage 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__multipage;
    vlSelfRef.tb_a2o_integration__DOT__cache_valid 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__cache_valid;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__vstate 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__vstate;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_lane 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__val_lane;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pub_pages 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__pub_pages;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__joystick_buttons_d 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__joystick_buttons_d;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__back_hold_elapsed_ms 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__back_hold_elapsed_ms;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__b1_q 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__b1_q;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__b0_q 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__b0_q;
    vlSelfRef.tb_a2o_integration__DOT__gcell = vlSelfRef.__Vdly__tb_a2o_integration__DOT__gcell;
    vlSelfRef.tb_a2o_integration__DOT__game__DOT__saved_page 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__game__DOT__saved_page;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__game_page 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__game_page;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__step_elapsed_ms 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__step_elapsed_ms;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__repeat_stage 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__repeat_stage;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__snapped 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__snapped;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__first_step_done 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__first_step_done;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__repeat_active 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__repeat_active;
    vlSelfRef.tb_a2o_integration__DOT__active = vlSelfRef.__Vdly__tb_a2o_integration__DOT__active;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__hold_elapsed_ms 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__hold_elapsed_ms;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__ms_divider 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__ms_divider;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__direction 
        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__kb__DOT__direction;
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__new_event 
        = vlSelfRef.tb_a2o_integration__DOT__kb__DOT__raw_toggle;
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__have_byte 
        = ((IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__cursor) 
           < (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_len));
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__control_active 
        = ((IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__control_latched) 
           | (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__physical_control));
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__shift_active 
        = ((IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__shift_latched) 
           | ((IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__physical_left_shift) 
              | (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__physical_right_shift)));
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__next_back_step_elapsed_ms 
        = ((IData)(1U) + vlSelfRef.tb_a2o_integration__DOT__kb__DOT__back_step_elapsed_ms);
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
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__next_back_hold_elapsed_ms 
        = ((IData)(1U) + vlSelfRef.tb_a2o_integration__DOT__kb__DOT__back_hold_elapsed_ms);
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__effective_back_repeat_stage 
        = (3U & (((0x00000384U <= ((IData)(1U) + vlSelfRef.tb_a2o_integration__DOT__kb__DOT__back_hold_elapsed_ms))
                   ? 2U : (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__back_repeat_stage)) 
                 | (- (IData)((0x00000640U <= ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_integration__DOT__kb__DOT__back_hold_elapsed_ms))))));
    tb_a2o_integration__DOT__loader__DOT__pub_q = ((IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pub_bank)
                                                    ? vlSelfRef.tb_a2o_integration__DOT__loader__DOT__b1_q
                                                    : vlSelfRef.tb_a2o_integration__DOT__loader__DOT__b0_q);
    tb_a2o_integration__DOT__loader__DOT__val_q = ((IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__v_bank)
                                                    ? vlSelfRef.tb_a2o_integration__DOT__loader__DOT__b1_q
                                                    : vlSelfRef.tb_a2o_integration__DOT__loader__DOT__b0_q);
    vlSelfRef.tb_a2o_integration__DOT__game__DOT__gcell_col 
        = (0x0000000fU & VL_MODDIV_III(4, (IData)(vlSelfRef.tb_a2o_integration__DOT__gcell), (IData)(3U)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_1 = (((IData)(vlSelfRef.tb_a2o_integration__DOT__gcell) 
                                                 & (- (IData)(
                                                              (9U 
                                                               > (IData)(vlSelfRef.tb_a2o_integration__DOT__gcell))))) 
                                                << 3U);
    vlSelfRef.tb_a2o_integration__DOT__game__DOT__can_page_fwd 
        = ((1U < (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pub_pages)) 
           & ((0x0000000fU & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_integration__DOT__game__DOT__saved_page))) 
              < (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__pub_pages)));
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__next_step_elapsed_ms 
        = ((IData)(1U) + vlSelfRef.tb_a2o_integration__DOT__kb__DOT__step_elapsed_ms);
    vlSelfRef.tb_a2o_integration__DOT__game_active 
        = ((IData)(vlSelfRef.tb_a2o_integration__DOT__active) 
           & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__game_page));
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__next_hold_elapsed_ms 
        = ((IData)(1U) + vlSelfRef.tb_a2o_integration__DOT__kb__DOT__hold_elapsed_ms);
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__effective_repeat_stage 
        = (3U & (((0x00000384U <= ((IData)(1U) + vlSelfRef.tb_a2o_integration__DOT__kb__DOT__hold_elapsed_ms))
                   ? 2U : (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__repeat_stage)) 
                 | (- (IData)((0x00000640U <= ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_integration__DOT__kb__DOT__hold_elapsed_ms))))));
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
    vlSelfRef.tb_a2o_integration__DOT__game__DOT__cmd_key2_sel 
        = (0x000000ffU & ((((0U == (0x0000001fU & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_1)))
                             ? 0U : (vlSelfRef.tb_a2o_integration__DOT__cmd_key2_b
                                     [(((IData)(7U) 
                                        + (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_1)) 
                                       >> 5U)] << ((IData)(0x00000020U) 
                                                   - 
                                                   (0x0000001fU 
                                                    & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_1))))) 
                           | (vlSelfRef.tb_a2o_integration__DOT__cmd_key2_b
                              [((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_1) 
                                >> 5U)] >> (0x0000001fU 
                                            & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_1)))) 
                          & (- (IData)((0x47U >= (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_1))))));
    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__direction_press 
        = ((IData)(vlSelfRef.tb_a2o_integration__DOT__active) 
           & ((0U != (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__next_direction)) 
              & ((~ (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__locked_direction_held)) 
                 | (0U == (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__direction)))));
    __VdfgRegularize_h6e95ff9d_0_0 = ((0x37edU == (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__ms_divider)) 
                                      & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__locked_direction_held));
    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__byte_ok 
        = ((0x20U <= (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_byte)) 
           & (0x7eU >= (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__val_byte)));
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

void Vtb_a2o_integration___024root___timing_ready(Vtb_a2o_integration___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_integration___024root___timing_ready\n"); );
    Vtb_a2o_integration__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1ULL & vlSelfRef.__VactTriggered[0U])) {
        vlSelfRef.__VtrigSched_h11c1d375__0.ready("@(posedge tb_a2o_integration.clk_m)");
    }
    if ((4ULL & vlSelfRef.__VactTriggered[1U])) {
        vlSelfRef.__VtrigSched_h1831e350__0.ready("@(negedge tb_a2o_integration.clk_74a)");
    }
    if ((8ULL & vlSelfRef.__VactTriggered[1U])) {
        vlSelfRef.__VtrigSched_h11c1d434__0.ready("@(negedge tb_a2o_integration.clk_m)");
    }
}

void Vtb_a2o_integration___024root___timing_resume(Vtb_a2o_integration___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_integration___024root___timing_resume\n"); );
    Vtb_a2o_integration__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VtrigSched_h11c1d375__0.moveToResumeQueue(
                                                          "@(posedge tb_a2o_integration.clk_m)");
    vlSelfRef.__VtrigSched_h1831e350__0.moveToResumeQueue(
                                                          "@(negedge tb_a2o_integration.clk_74a)");
    vlSelfRef.__VtrigSched_h11c1d434__0.moveToResumeQueue(
                                                          "@(negedge tb_a2o_integration.clk_m)");
    vlSelfRef.__VtrigSched_h11c1d375__0.resume("@(posedge tb_a2o_integration.clk_m)");
    vlSelfRef.__VtrigSched_h1831e350__0.resume("@(negedge tb_a2o_integration.clk_74a)");
    vlSelfRef.__VtrigSched_h11c1d434__0.resume("@(negedge tb_a2o_integration.clk_m)");
    if ((2ULL & vlSelfRef.__VactTriggered[1U])) {
        vlSelfRef.__VdlySched.resume();
    }
}

void Vtb_a2o_integration___024root___trigger_orInto__act_vec_ext(VlUnpacked<QData/*63:0*/, 3> &out, const VlUnpacked<QData/*63:0*/, 2> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_integration___024root___trigger_orInto__act_vec_ext\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = (out[n] | in[n]);
        n = ((IData)(1U) + n);
    } while ((1U >= n));
}

void Vtb_a2o_integration___024root___trigger_orInto__act_ext_vec(VlUnpacked<QData/*63:0*/, 2> &out, const VlUnpacked<QData/*63:0*/, 3> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_integration___024root___trigger_orInto__act_ext_vec\n"); );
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
VL_ATTR_COLD void Vtb_a2o_integration___024root___dump_triggers__act_ext(const VlUnpacked<QData/*63:0*/, 3> &ext, const std::string &tag);
#endif  // VL_DEBUG
bool Vtb_a2o_integration___024root___trigger_anySet__act_ext(const VlUnpacked<QData/*63:0*/, 3> &in);

bool Vtb_a2o_integration___024root___eval_phase__act(Vtb_a2o_integration___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_integration___024root___eval_phase__act\n"); );
    Vtb_a2o_integration__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VactExecute;
    // Body
    {
        // Inlined CFunc: _eval_triggers_vec__act
        vlSelfRef.__VactTriggered[0U] = (QData)((IData)(
                                                        ((((IData)(vlSelfRef.tb_a2o_integration__DOT__clk_74a) 
                                                           & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_integration__DOT__clk_74a__0))) 
                                                          << 1U) 
                                                         | ((IData)(vlSelfRef.tb_a2o_integration__DOT__clk_m) 
                                                            & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_integration__DOT__clk_m__0))))));
        vlSelfRef.__VactTriggered[1U] = (QData)((IData)(
                                                        (((((~ (IData)(vlSelfRef.tb_a2o_integration__DOT__clk_m)) 
                                                            & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_integration__DOT__clk_m__0)) 
                                                           << 3U) 
                                                          | (((~ (IData)(vlSelfRef.tb_a2o_integration__DOT__clk_74a)) 
                                                              & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_integration__DOT__clk_74a__0)) 
                                                             << 2U)) 
                                                         | ((vlSelfRef.__VdlySched.awaitingCurrentTime() 
                                                             << 1U) 
                                                            | ((IData)(vlSelfRef.tb_a2o_integration__DOT__virtual_event) 
                                                               != (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_integration__DOT__virtual_event__0))))));
        vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_integration__DOT__clk_m__0 
            = vlSelfRef.tb_a2o_integration__DOT__clk_m;
        vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_integration__DOT__clk_74a__0 
            = vlSelfRef.tb_a2o_integration__DOT__clk_74a;
        vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_integration__DOT__virtual_event__0 
            = vlSelfRef.tb_a2o_integration__DOT__virtual_event;
    }
    Vtb_a2o_integration___024root___timing_ready(vlSelf);
    Vtb_a2o_integration___024root___trigger_orInto__act_vec_ext(vlSelfRef.__VactTriggered, vlSelfRef.__VactTriggeredAcc);
    Vtb_a2o_integration___024root___eval_triggers_ext__act(vlSelf, vlSelfRef.__VnbaTriggered);
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_a2o_integration___024root___dump_triggers__act_ext(vlSelfRef.__VactTriggered, "act"s);
    }
#endif
    Vtb_a2o_integration___024root___trigger_orInto__act_ext_vec(vlSelfRef.__VnbaTriggered, vlSelfRef.__VactTriggered);
    __VactExecute = Vtb_a2o_integration___024root___trigger_anySet__act_ext(vlSelfRef.__VactTriggered);
    if (__VactExecute) {
        vlSelfRef.__VactTriggeredAcc.fill(0ULL);
        Vtb_a2o_integration___024root___timing_resume(vlSelf);
        Vtb_a2o_integration___024root___eval_act(vlSelf);
    }
    return (__VactExecute);
}

bool Vtb_a2o_integration___024root___trigger_anySet__act_ext(const VlUnpacked<QData/*63:0*/, 3> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_integration___024root___trigger_anySet__act_ext\n"); );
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

bool Vtb_a2o_integration___024root___eval_phase__inact(Vtb_a2o_integration___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_integration___024root___eval_phase__inact\n"); );
    Vtb_a2o_integration__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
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

void Vtb_a2o_integration___024root___trigger_clear__act(VlUnpacked<QData/*63:0*/, 2> &out) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_integration___024root___trigger_clear__act\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = 0ULL;
        n = ((IData)(1U) + n);
    } while ((2U > n));
}

bool Vtb_a2o_integration___024root___eval_phase__nba(Vtb_a2o_integration___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_integration___024root___eval_phase__nba\n"); );
    Vtb_a2o_integration__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = Vtb_a2o_integration___024root___trigger_anySet__act(vlSelfRef.__VnbaTriggered);
    if (__VnbaExecute) {
        {
            // Inlined CFunc: _eval_nba
            if ((1ULL & vlSelfRef.__VnbaTriggered[0U])) {
                Vtb_a2o_integration___024root___nba_sequent__TOP__0(vlSelf);
            }
            if ((2ULL & vlSelfRef.__VnbaTriggered[0U])) {
                {
                    // Inlined CFunc: _nba_sequent__TOP__1
                    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__prot_s1 
                        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__prot_s1;
                    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__req_len 
                        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__req_len;
                    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__req_bank 
                        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__req_bank;
                    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__req_tgl 
                        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__req_tgl;
                    if (vlSelfRef.__VdlySet__tb_a2o_integration__DOT__loader__DOT__u_bank1__DOT__mem__v0) {
                        vlSelfRef.tb_a2o_integration__DOT__loader__DOT__u_bank1__DOT__mem[vlSelfRef.__VdlyDim0__tb_a2o_integration__DOT__loader__DOT__u_bank1__DOT__mem__v0] 
                            = vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__u_bank1__DOT__mem__v0;
                    }
                    if (vlSelfRef.__VdlySet__tb_a2o_integration__DOT__loader__DOT__u_bank0__DOT__mem__v0) {
                        vlSelfRef.tb_a2o_integration__DOT__loader__DOT__u_bank0__DOT__mem[vlSelfRef.__VdlyDim0__tb_a2o_integration__DOT__loader__DOT__u_bank0__DOT__mem__v0] 
                            = vlSelfRef.__VdlyVal__tb_a2o_integration__DOT__loader__DOT__u_bank0__DOT__mem__v0;
                    }
                    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__prot_s2 
                        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__prot_s2;
                    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__cap_bank 
                        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__cap_bank;
                    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__wr_cnt 
                        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__wr_cnt;
                    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__cap_run 
                        = vlSelfRef.__Vdly__tb_a2o_integration__DOT__loader__DOT__cap_run;
                    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__cap_target 
                        = (1U & ((IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__wr_first)
                                  ? (~ (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__prot_s2))
                                  : (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__cap_bank)));
                }
            }
            if (((0x000000000000000eULL & vlSelfRef.__VnbaTriggered[1U]) 
                 | (1ULL & vlSelfRef.__VnbaTriggered[0U]))) {
                {
                    // Inlined CFunc: _nba_comb__TOP__0
                    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__joystick_fire_released 
                        = (1U & ((~ ((IData)(vlSelfRef.tb_a2o_integration__DOT__joystick) 
                                     >> 4U)) & (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__joystick_buttons_d)));
                    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__joystick_fire_pressed 
                        = (1U & ((~ (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__joystick_buttons_d)) 
                                 & ((IData)(vlSelfRef.tb_a2o_integration__DOT__joystick) 
                                    >> 4U)));
                    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__back_pressed 
                        = ((IData)(vlSelfRef.tb_a2o_integration__DOT__active) 
                           & ((~ ((IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__joystick_buttons_d) 
                                  >> 1U)) & ((IData)(vlSelfRef.tb_a2o_integration__DOT__joystick) 
                                             >> 5U)));
                    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_3 
                        = ((0x37edU == (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__ms_divider)) 
                           & ((IData)(vlSelfRef.tb_a2o_integration__DOT__joystick) 
                              >> 5U));
                    vlSelfRef.tb_a2o_integration__DOT__game_confirm_pressed 
                        = ((IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__joystick_fire_pressed) 
                           & (IData)(vlSelfRef.tb_a2o_integration__DOT__game_active));
                    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__back_first_repeat_due 
                        = ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_3) 
                           & ((~ (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__back_repeat_active)) 
                              & (0x000001f4U <= ((IData)(1U) 
                                                 + vlSelfRef.tb_a2o_integration__DOT__kb__DOT__back_hold_elapsed_ms))));
                    vlSelfRef.tb_a2o_integration__DOT__kb__DOT__back_repeat_due 
                        = ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_3) 
                           & ((IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__back_repeat_active) 
                              & (((IData)(1U) + vlSelfRef.tb_a2o_integration__DOT__kb__DOT__back_step_elapsed_ms) 
                                 >= ((3U == (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__effective_back_repeat_stage))
                                      ? 0x00000032U
                                      : ((2U == (IData)(vlSelfRef.tb_a2o_integration__DOT__kb__DOT__effective_back_repeat_stage))
                                          ? 0x0000005aU
                                          : 0x000000a0U)))));
                }
            }
            if (((0x000000000000000eULL & vlSelfRef.__VnbaTriggered[1U]) 
                 | (3ULL & vlSelfRef.__VnbaTriggered[0U]))) {
                {
                    // Inlined CFunc: _nba_comb__TOP__1
                    vlSelfRef.tb_a2o_integration__DOT__loader__DOT__cap_done 
                        = ((IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__cap_run) 
                           & ((0U != vlSelfRef.tb_a2o_integration__DOT__slot_size) 
                              & ((0x00000200U >= vlSelfRef.tb_a2o_integration__DOT__slot_size) 
                                 & ((IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__wr_cnt) 
                                    >= (0x000000ffU 
                                        & (((IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__size_clamped) 
                                            >> 2U) 
                                           + (0U != 
                                              (3U & (IData)(vlSelfRef.tb_a2o_integration__DOT__loader__DOT__size_clamped)))))))));
                }
            }
        }
        Vtb_a2o_integration___024root___trigger_clear__act(vlSelfRef.__VnbaTriggered);
    }
    return (__VnbaExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_a2o_integration___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 2> &triggers, const std::string &tag);
#endif  // VL_DEBUG

void Vtb_a2o_integration___024root___eval(Vtb_a2o_integration___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_integration___024root___eval\n"); );
    Vtb_a2o_integration__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ __VnbaIterCount;
    // Body
    __VnbaIterCount = 0U;
    do {
        if (VL_UNLIKELY(((0x00002710U < __VnbaIterCount)))) {
#ifdef VL_DEBUG
            Vtb_a2o_integration___024root___dump_triggers__act(vlSelfRef.__VnbaTriggered, "nba"s);
#endif
            VL_FATAL_MT("verilog/tb\\tb_a2o_integration.sv", 33, "", "DIDNOTCONVERGE: NBA region did not converge after '--converge-limit' of 10000 tries");
        }
        __VnbaIterCount = ((IData)(1U) + __VnbaIterCount);
        vlSelfRef.__VinactIterCount = 0U;
        do {
            if (VL_UNLIKELY(((0x00002710U < vlSelfRef.__VinactIterCount)))) {
                VL_FATAL_MT("verilog/tb\\tb_a2o_integration.sv", 33, "", "DIDNOTCONVERGE: Inactive region did not converge after '--converge-limit' of 10000 tries");
            }
            vlSelfRef.__VinactIterCount = ((IData)(1U) 
                                           + vlSelfRef.__VinactIterCount);
            vlSelfRef.__VactIterCount = 0U;
            do {
                if (VL_UNLIKELY(((0x00002710U < vlSelfRef.__VactIterCount)))) {
#ifdef VL_DEBUG
                    Vtb_a2o_integration___024root___dump_triggers__act_ext(vlSelfRef.__VactTriggered, "act"s);
#endif
                    VL_FATAL_MT("verilog/tb\\tb_a2o_integration.sv", 33, "", "DIDNOTCONVERGE: Active region did not converge after '--converge-limit' of 10000 tries");
                }
                vlSelfRef.__VactIterCount = ((IData)(1U) 
                                             + vlSelfRef.__VactIterCount);
                vlSelfRef.__VactPhaseResult = Vtb_a2o_integration___024root___eval_phase__act(vlSelf);
            } while (vlSelfRef.__VactPhaseResult);
            vlSelfRef.__VinactPhaseResult = Vtb_a2o_integration___024root___eval_phase__inact(vlSelf);
        } while (vlSelfRef.__VinactPhaseResult);
        vlSelfRef.__VnbaPhaseResult = Vtb_a2o_integration___024root___eval_phase__nba(vlSelf);
    } while (vlSelfRef.__VnbaPhaseResult);
}

void Vtb_a2o_integration___024root____VbeforeTrig_h11c1d375__0(Vtb_a2o_integration___024root* vlSelf, const char* __VeventDescription) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_integration___024root____VbeforeTrig_h11c1d375__0\n"); );
    Vtb_a2o_integration__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    VlUnpacked<QData/*63:0*/, 2> __VTmp;
    // Body
    __VTmp[0U] = (QData)((IData)(((IData)(vlSelfRef.tb_a2o_integration__DOT__clk_m) 
                                  & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_integration__DOT__clk_m__0)))));
    __VTmp[1U] = (QData)((IData)((((~ (IData)(vlSelfRef.tb_a2o_integration__DOT__clk_m)) 
                                   & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_integration__DOT__clk_m__0)) 
                                  << 3U)));
    vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_integration__DOT__clk_m__0 
        = vlSelfRef.tb_a2o_integration__DOT__clk_m;
    if ((1ULL & __VTmp[0U])) {
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
    }
    if ((8ULL & __VTmp[1U])) {
        vlSelfRef.__VtrigSched_h11c1d434__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d434__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d434__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d434__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d434__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d434__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d434__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d434__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d434__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d434__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d434__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d434__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d434__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d434__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d434__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d434__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d434__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d434__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d434__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d434__0.ready(__VeventDescription);
    }
    vlSelfRef.__VactTriggeredAcc[0U] = (vlSelfRef.__VactTriggeredAcc[0U] 
                                        | __VTmp[0U]);
    vlSelfRef.__VactTriggeredAcc[1U] = (vlSelfRef.__VactTriggeredAcc[1U] 
                                        | __VTmp[1U]);
}

void Vtb_a2o_integration___024root____VbeforeTrig_h1831e350__0(Vtb_a2o_integration___024root* vlSelf, const char* __VeventDescription) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_integration___024root____VbeforeTrig_h1831e350__0\n"); );
    Vtb_a2o_integration__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    VlUnpacked<QData/*63:0*/, 2> __VTmp;
    // Body
    __VTmp[0U] = 0ULL;
    __VTmp[1U] = (QData)((IData)((((~ (IData)(vlSelfRef.tb_a2o_integration__DOT__clk_74a)) 
                                   & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_integration__DOT__clk_74a__0)) 
                                  << 2U)));
    vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_integration__DOT__clk_74a__0 
        = vlSelfRef.tb_a2o_integration__DOT__clk_74a;
    if ((4ULL & __VTmp[1U])) {
        vlSelfRef.__VtrigSched_h1831e350__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h1831e350__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h1831e350__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h1831e350__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h1831e350__0.ready(__VeventDescription);
    }
    vlSelfRef.__VactTriggeredAcc[1U] = (vlSelfRef.__VactTriggeredAcc[1U] 
                                        | __VTmp[1U]);
}

void Vtb_a2o_integration___024root____VbeforeTrig_h11c1d434__0(Vtb_a2o_integration___024root* vlSelf, const char* __VeventDescription) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_integration___024root____VbeforeTrig_h11c1d434__0\n"); );
    Vtb_a2o_integration__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    VlUnpacked<QData/*63:0*/, 2> __VTmp;
    // Body
    __VTmp[0U] = (QData)((IData)(((IData)(vlSelfRef.tb_a2o_integration__DOT__clk_m) 
                                  & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_integration__DOT__clk_m__0)))));
    __VTmp[1U] = (QData)((IData)((((~ (IData)(vlSelfRef.tb_a2o_integration__DOT__clk_m)) 
                                   & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_integration__DOT__clk_m__0)) 
                                  << 3U)));
    vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_integration__DOT__clk_m__0 
        = vlSelfRef.tb_a2o_integration__DOT__clk_m;
    if ((1ULL & __VTmp[0U])) {
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d375__0.ready(__VeventDescription);
    }
    if ((8ULL & __VTmp[1U])) {
        vlSelfRef.__VtrigSched_h11c1d434__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d434__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d434__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d434__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d434__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d434__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d434__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d434__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d434__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d434__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d434__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d434__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d434__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d434__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d434__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d434__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d434__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d434__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d434__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h11c1d434__0.ready(__VeventDescription);
    }
    vlSelfRef.__VactTriggeredAcc[0U] = (vlSelfRef.__VactTriggeredAcc[0U] 
                                        | __VTmp[0U]);
    vlSelfRef.__VactTriggeredAcc[1U] = (vlSelfRef.__VactTriggeredAcc[1U] 
                                        | __VTmp[1U]);
}

#ifdef VL_DEBUG
void Vtb_a2o_integration___024root___eval_debug_assertions(Vtb_a2o_integration___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_integration___024root___eval_debug_assertions\n"); );
    Vtb_a2o_integration__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}
#endif  // VL_DEBUG
