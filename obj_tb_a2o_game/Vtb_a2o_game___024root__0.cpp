// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_a2o_game.h for the primary calling header

#include "Vtb_a2o_game__pch.h"

VlCoroutine Vtb_a2o_game___024root___eval_initial__TOP__Vtiming__0(Vtb_a2o_game___024root* vlSelf);
VlCoroutine Vtb_a2o_game___024root___eval_initial__TOP__Vtiming__1(Vtb_a2o_game___024root* vlSelf);
VlCoroutine Vtb_a2o_game___024root___eval_initial__TOP__Vtiming__2(Vtb_a2o_game___024root* vlSelf);

void Vtb_a2o_game___024root___eval_initial(Vtb_a2o_game___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_game___024root___eval_initial\n"); );
    Vtb_a2o_game__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_a2o_game___024root___eval_initial__TOP__Vtiming__0(vlSelf);
    Vtb_a2o_game___024root___eval_initial__TOP__Vtiming__1(vlSelf);
    Vtb_a2o_game___024root___eval_initial__TOP__Vtiming__2(vlSelf);
}

void Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(Vtb_a2o_game___024root* vlSelf, const char* __VeventDescription);
void Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(Vtb_a2o_game___024root* vlSelf, const char* __VeventDescription);

VlCoroutine Vtb_a2o_game___024root___eval_initial__TOP__Vtiming__0(Vtb_a2o_game___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_game___024root___eval_initial__TOP__Vtiming__0\n"); );
    Vtb_a2o_game__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ tb_a2o_game__DOT__settle__Vstatic__n;
    tb_a2o_game__DOT__settle__Vstatic__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__0__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__0__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__1__n;
    __Vtask_tb_a2o_game__DOT__settle__1__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__1__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__1__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__2__n;
    __Vtask_tb_a2o_game__DOT__settle__2__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__2__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__2__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__3__n;
    __Vtask_tb_a2o_game__DOT__settle__3__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__3__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__3__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__4__cond;
    __Vtask_tb_a2o_game__DOT__chk__4__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__dpad__6__b;
    __Vtask_tb_a2o_game__DOT__dpad__6__b = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__7__n;
    __Vtask_tb_a2o_game__DOT__settle__7__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__7__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__7__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__8__n;
    __Vtask_tb_a2o_game__DOT__settle__8__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__8__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__8__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__dpad__9__b;
    __Vtask_tb_a2o_game__DOT__dpad__9__b = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__10__n;
    __Vtask_tb_a2o_game__DOT__settle__10__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__10__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__10__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__11__n;
    __Vtask_tb_a2o_game__DOT__settle__11__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__11__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__11__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__dpad__12__b;
    __Vtask_tb_a2o_game__DOT__dpad__12__b = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__13__n;
    __Vtask_tb_a2o_game__DOT__settle__13__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__13__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__13__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__14__n;
    __Vtask_tb_a2o_game__DOT__settle__14__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__14__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__14__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__15__cond;
    __Vtask_tb_a2o_game__DOT__chk__15__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__18__n;
    __Vtask_tb_a2o_game__DOT__settle__18__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__18__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__18__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__20__n;
    __Vtask_tb_a2o_game__DOT__settle__20__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__20__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__20__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__21__n;
    __Vtask_tb_a2o_game__DOT__settle__21__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__21__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__21__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__22__cond;
    __Vtask_tb_a2o_game__DOT__chk__22__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__25__n;
    __Vtask_tb_a2o_game__DOT__settle__25__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__25__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__25__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__27__n;
    __Vtask_tb_a2o_game__DOT__settle__27__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__27__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__27__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__28__n;
    __Vtask_tb_a2o_game__DOT__settle__28__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__28__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__28__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__29__cond;
    __Vtask_tb_a2o_game__DOT__chk__29__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__30__cond;
    __Vtask_tb_a2o_game__DOT__chk__30__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__31__n;
    __Vtask_tb_a2o_game__DOT__settle__31__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__31__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__31__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__34__n;
    __Vtask_tb_a2o_game__DOT__settle__34__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__34__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__34__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__36__n;
    __Vtask_tb_a2o_game__DOT__settle__36__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__36__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__36__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__37__n;
    __Vtask_tb_a2o_game__DOT__settle__37__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__37__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__37__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__38__cond;
    __Vtask_tb_a2o_game__DOT__chk__38__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__41__n;
    __Vtask_tb_a2o_game__DOT__settle__41__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__41__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__41__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__43__n;
    __Vtask_tb_a2o_game__DOT__settle__43__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__43__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__43__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__44__n;
    __Vtask_tb_a2o_game__DOT__settle__44__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__44__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__44__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__45__cond;
    __Vtask_tb_a2o_game__DOT__chk__45__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__46__cond;
    __Vtask_tb_a2o_game__DOT__chk__46__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__dpad__47__b;
    __Vtask_tb_a2o_game__DOT__dpad__47__b = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__48__n;
    __Vtask_tb_a2o_game__DOT__settle__48__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__48__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__48__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__49__n;
    __Vtask_tb_a2o_game__DOT__settle__49__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__49__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__49__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__50__n;
    __Vtask_tb_a2o_game__DOT__settle__50__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__50__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__50__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__51__cond;
    __Vtask_tb_a2o_game__DOT__chk__51__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__54__n;
    __Vtask_tb_a2o_game__DOT__settle__54__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__54__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__54__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__56__n;
    __Vtask_tb_a2o_game__DOT__settle__56__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__56__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__56__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__57__n;
    __Vtask_tb_a2o_game__DOT__settle__57__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__57__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__57__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__58__cond;
    __Vtask_tb_a2o_game__DOT__chk__58__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__59__cond;
    __Vtask_tb_a2o_game__DOT__chk__59__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__60__cond;
    __Vtask_tb_a2o_game__DOT__chk__60__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__dpad__62__b;
    __Vtask_tb_a2o_game__DOT__dpad__62__b = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__63__n;
    __Vtask_tb_a2o_game__DOT__settle__63__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__63__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__63__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__64__n;
    __Vtask_tb_a2o_game__DOT__settle__64__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__64__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__64__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__65__cond;
    __Vtask_tb_a2o_game__DOT__chk__65__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__68__n;
    __Vtask_tb_a2o_game__DOT__settle__68__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__68__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__68__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__70__n;
    __Vtask_tb_a2o_game__DOT__settle__70__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__70__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__70__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__71__n;
    __Vtask_tb_a2o_game__DOT__settle__71__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__71__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__71__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__72__cond;
    __Vtask_tb_a2o_game__DOT__chk__72__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__73__cond;
    __Vtask_tb_a2o_game__DOT__chk__73__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__74__n;
    __Vtask_tb_a2o_game__DOT__settle__74__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__74__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__74__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__77__n;
    __Vtask_tb_a2o_game__DOT__settle__77__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__77__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__77__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__79__n;
    __Vtask_tb_a2o_game__DOT__settle__79__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__79__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__79__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__80__n;
    __Vtask_tb_a2o_game__DOT__settle__80__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__80__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__80__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__83__n;
    __Vtask_tb_a2o_game__DOT__settle__83__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__83__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__83__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__85__n;
    __Vtask_tb_a2o_game__DOT__settle__85__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__85__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__85__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__86__n;
    __Vtask_tb_a2o_game__DOT__settle__86__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__86__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__86__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__87__cond;
    __Vtask_tb_a2o_game__DOT__chk__87__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__88__cond;
    __Vtask_tb_a2o_game__DOT__chk__88__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__dpad__89__b;
    __Vtask_tb_a2o_game__DOT__dpad__89__b = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__90__n;
    __Vtask_tb_a2o_game__DOT__settle__90__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__90__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__90__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__91__n;
    __Vtask_tb_a2o_game__DOT__settle__91__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__91__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__91__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__92__n;
    __Vtask_tb_a2o_game__DOT__settle__92__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__92__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__92__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__93__cond;
    __Vtask_tb_a2o_game__DOT__chk__93__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__dpad__94__b;
    __Vtask_tb_a2o_game__DOT__dpad__94__b = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__95__n;
    __Vtask_tb_a2o_game__DOT__settle__95__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__95__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__95__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__96__n;
    __Vtask_tb_a2o_game__DOT__settle__96__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__96__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__96__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__97__n;
    __Vtask_tb_a2o_game__DOT__settle__97__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__97__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__97__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__98__cond;
    __Vtask_tb_a2o_game__DOT__chk__98__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__dpad__99__b;
    __Vtask_tb_a2o_game__DOT__dpad__99__b = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__100__n;
    __Vtask_tb_a2o_game__DOT__settle__100__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__100__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__100__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__101__n;
    __Vtask_tb_a2o_game__DOT__settle__101__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__101__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__101__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__102__n;
    __Vtask_tb_a2o_game__DOT__settle__102__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__102__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__102__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__103__cond;
    __Vtask_tb_a2o_game__DOT__chk__103__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__dpad__104__b;
    __Vtask_tb_a2o_game__DOT__dpad__104__b = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__105__n;
    __Vtask_tb_a2o_game__DOT__settle__105__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__105__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__105__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__106__n;
    __Vtask_tb_a2o_game__DOT__settle__106__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__106__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__106__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__107__n;
    __Vtask_tb_a2o_game__DOT__settle__107__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__107__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__107__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__108__cond;
    __Vtask_tb_a2o_game__DOT__chk__108__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__dpad__110__b;
    __Vtask_tb_a2o_game__DOT__dpad__110__b = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__111__n;
    __Vtask_tb_a2o_game__DOT__settle__111__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__111__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__111__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__112__n;
    __Vtask_tb_a2o_game__DOT__settle__112__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__112__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__112__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__115__n;
    __Vtask_tb_a2o_game__DOT__settle__115__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__115__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__115__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__117__n;
    __Vtask_tb_a2o_game__DOT__settle__117__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__117__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__117__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__118__n;
    __Vtask_tb_a2o_game__DOT__settle__118__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__118__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__118__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__119__cond;
    __Vtask_tb_a2o_game__DOT__chk__119__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__122__n;
    __Vtask_tb_a2o_game__DOT__settle__122__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__122__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__122__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__124__n;
    __Vtask_tb_a2o_game__DOT__settle__124__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__124__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__124__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__125__n;
    __Vtask_tb_a2o_game__DOT__settle__125__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__125__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__125__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__128__n;
    __Vtask_tb_a2o_game__DOT__settle__128__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__128__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__128__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__130__n;
    __Vtask_tb_a2o_game__DOT__settle__130__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__130__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__130__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__131__n;
    __Vtask_tb_a2o_game__DOT__settle__131__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__131__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__131__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__132__cond;
    __Vtask_tb_a2o_game__DOT__chk__132__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__133__cond;
    __Vtask_tb_a2o_game__DOT__chk__133__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__135__n;
    __Vtask_tb_a2o_game__DOT__settle__135__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__135__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__135__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__136__n;
    __Vtask_tb_a2o_game__DOT__settle__136__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__136__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__136__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__137__n;
    __Vtask_tb_a2o_game__DOT__settle__137__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__137__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__137__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__138__cond;
    __Vtask_tb_a2o_game__DOT__chk__138__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__140__n;
    __Vtask_tb_a2o_game__DOT__settle__140__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__140__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__140__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__141__n;
    __Vtask_tb_a2o_game__DOT__settle__141__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__141__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__141__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__142__n;
    __Vtask_tb_a2o_game__DOT__settle__142__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__142__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__142__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__143__cond;
    __Vtask_tb_a2o_game__DOT__chk__143__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__144__cond;
    __Vtask_tb_a2o_game__DOT__chk__144__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__dpad__146__b;
    __Vtask_tb_a2o_game__DOT__dpad__146__b = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__147__n;
    __Vtask_tb_a2o_game__DOT__settle__147__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__147__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__147__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__148__n;
    __Vtask_tb_a2o_game__DOT__settle__148__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__148__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__148__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__151__n;
    __Vtask_tb_a2o_game__DOT__settle__151__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__151__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__151__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__153__n;
    __Vtask_tb_a2o_game__DOT__settle__153__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__153__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__153__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__154__n;
    __Vtask_tb_a2o_game__DOT__settle__154__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__154__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__154__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__155__cond;
    __Vtask_tb_a2o_game__DOT__chk__155__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__158__n;
    __Vtask_tb_a2o_game__DOT__settle__158__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__158__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__158__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__160__n;
    __Vtask_tb_a2o_game__DOT__settle__160__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__160__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__160__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__161__n;
    __Vtask_tb_a2o_game__DOT__settle__161__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__161__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__161__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__164__n;
    __Vtask_tb_a2o_game__DOT__settle__164__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__164__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__164__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__166__n;
    __Vtask_tb_a2o_game__DOT__settle__166__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__166__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__166__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__167__n;
    __Vtask_tb_a2o_game__DOT__settle__167__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__167__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__167__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__168__cond;
    __Vtask_tb_a2o_game__DOT__chk__168__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__dpad__169__b;
    __Vtask_tb_a2o_game__DOT__dpad__169__b = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__170__n;
    __Vtask_tb_a2o_game__DOT__settle__170__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__170__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__170__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__171__n;
    __Vtask_tb_a2o_game__DOT__settle__171__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__171__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__171__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__172__n;
    __Vtask_tb_a2o_game__DOT__settle__172__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__172__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__172__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__173__cond;
    __Vtask_tb_a2o_game__DOT__chk__173__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__dpad__174__b;
    __Vtask_tb_a2o_game__DOT__dpad__174__b = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__175__n;
    __Vtask_tb_a2o_game__DOT__settle__175__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__175__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__175__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__176__n;
    __Vtask_tb_a2o_game__DOT__settle__176__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__176__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__176__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__177__n;
    __Vtask_tb_a2o_game__DOT__settle__177__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__177__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__177__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__178__cond;
    __Vtask_tb_a2o_game__DOT__chk__178__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__dpad__179__b;
    __Vtask_tb_a2o_game__DOT__dpad__179__b = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__180__n;
    __Vtask_tb_a2o_game__DOT__settle__180__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__180__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__180__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__181__n;
    __Vtask_tb_a2o_game__DOT__settle__181__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__181__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__181__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__182__n;
    __Vtask_tb_a2o_game__DOT__settle__182__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__182__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__182__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__183__cond;
    __Vtask_tb_a2o_game__DOT__chk__183__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__dpad__184__b;
    __Vtask_tb_a2o_game__DOT__dpad__184__b = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__185__n;
    __Vtask_tb_a2o_game__DOT__settle__185__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__185__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__185__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__186__n;
    __Vtask_tb_a2o_game__DOT__settle__186__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__186__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__186__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__187__n;
    __Vtask_tb_a2o_game__DOT__settle__187__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__187__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__187__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__dpad__188__b;
    __Vtask_tb_a2o_game__DOT__dpad__188__b = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__189__n;
    __Vtask_tb_a2o_game__DOT__settle__189__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__189__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__189__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__190__n;
    __Vtask_tb_a2o_game__DOT__settle__190__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__190__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__190__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__191__n;
    __Vtask_tb_a2o_game__DOT__settle__191__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__191__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__191__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__192__cond;
    __Vtask_tb_a2o_game__DOT__chk__192__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__dpad__193__b;
    __Vtask_tb_a2o_game__DOT__dpad__193__b = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__194__n;
    __Vtask_tb_a2o_game__DOT__settle__194__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__194__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__194__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__195__n;
    __Vtask_tb_a2o_game__DOT__settle__195__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__195__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__195__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__196__n;
    __Vtask_tb_a2o_game__DOT__settle__196__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__196__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__196__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__197__cond;
    __Vtask_tb_a2o_game__DOT__chk__197__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__dpad__198__b;
    __Vtask_tb_a2o_game__DOT__dpad__198__b = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__199__n;
    __Vtask_tb_a2o_game__DOT__settle__199__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__199__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__199__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__200__n;
    __Vtask_tb_a2o_game__DOT__settle__200__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__200__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__200__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__201__n;
    __Vtask_tb_a2o_game__DOT__settle__201__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__201__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__201__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__202__cond;
    __Vtask_tb_a2o_game__DOT__chk__202__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__dpad__203__b;
    __Vtask_tb_a2o_game__DOT__dpad__203__b = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__204__n;
    __Vtask_tb_a2o_game__DOT__settle__204__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__204__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__204__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__205__n;
    __Vtask_tb_a2o_game__DOT__settle__205__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__205__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__205__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__206__n;
    __Vtask_tb_a2o_game__DOT__settle__206__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__206__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__206__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__207__cond;
    __Vtask_tb_a2o_game__DOT__chk__207__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__208__n;
    __Vtask_tb_a2o_game__DOT__settle__208__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__208__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__208__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__209__cond;
    __Vtask_tb_a2o_game__DOT__chk__209__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__dpad__210__b;
    __Vtask_tb_a2o_game__DOT__dpad__210__b = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__211__n;
    __Vtask_tb_a2o_game__DOT__settle__211__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__211__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__211__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__212__n;
    __Vtask_tb_a2o_game__DOT__settle__212__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__212__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__212__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__213__n;
    __Vtask_tb_a2o_game__DOT__settle__213__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__213__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__213__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__214__cond;
    __Vtask_tb_a2o_game__DOT__chk__214__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__dpad__215__b;
    __Vtask_tb_a2o_game__DOT__dpad__215__b = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__216__n;
    __Vtask_tb_a2o_game__DOT__settle__216__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__216__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__216__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__217__n;
    __Vtask_tb_a2o_game__DOT__settle__217__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__217__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__217__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__218__n;
    __Vtask_tb_a2o_game__DOT__settle__218__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__218__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__218__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__dpad__219__b;
    __Vtask_tb_a2o_game__DOT__dpad__219__b = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__220__n;
    __Vtask_tb_a2o_game__DOT__settle__220__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__220__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__220__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__221__n;
    __Vtask_tb_a2o_game__DOT__settle__221__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__221__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__221__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__222__n;
    __Vtask_tb_a2o_game__DOT__settle__222__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__222__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__222__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__223__cond;
    __Vtask_tb_a2o_game__DOT__chk__223__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__dpad__224__b;
    __Vtask_tb_a2o_game__DOT__dpad__224__b = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__225__n;
    __Vtask_tb_a2o_game__DOT__settle__225__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__225__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__225__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__226__n;
    __Vtask_tb_a2o_game__DOT__settle__226__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__226__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__226__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__227__n;
    __Vtask_tb_a2o_game__DOT__settle__227__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__227__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__227__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__228__cond;
    __Vtask_tb_a2o_game__DOT__chk__228__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__229__n;
    __Vtask_tb_a2o_game__DOT__settle__229__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__229__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__229__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__dpad__230__b;
    __Vtask_tb_a2o_game__DOT__dpad__230__b = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__231__n;
    __Vtask_tb_a2o_game__DOT__settle__231__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__231__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__231__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__232__n;
    __Vtask_tb_a2o_game__DOT__settle__232__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__232__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__232__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__233__n;
    __Vtask_tb_a2o_game__DOT__settle__233__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__233__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__233__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__dpad__234__b;
    __Vtask_tb_a2o_game__DOT__dpad__234__b = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__235__n;
    __Vtask_tb_a2o_game__DOT__settle__235__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__235__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__235__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__236__n;
    __Vtask_tb_a2o_game__DOT__settle__236__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__236__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__236__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__237__n;
    __Vtask_tb_a2o_game__DOT__settle__237__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__237__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__237__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__dpad__238__b;
    __Vtask_tb_a2o_game__DOT__dpad__238__b = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__239__n;
    __Vtask_tb_a2o_game__DOT__settle__239__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__239__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__239__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__240__n;
    __Vtask_tb_a2o_game__DOT__settle__240__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__240__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__240__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__241__n;
    __Vtask_tb_a2o_game__DOT__settle__241__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__241__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__241__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__242__cond;
    __Vtask_tb_a2o_game__DOT__chk__242__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__243__n;
    __Vtask_tb_a2o_game__DOT__settle__243__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__243__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__243__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__244__n;
    __Vtask_tb_a2o_game__DOT__settle__244__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__244__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__244__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__245__cond;
    __Vtask_tb_a2o_game__DOT__chk__245__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__dpad__246__b;
    __Vtask_tb_a2o_game__DOT__dpad__246__b = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__247__n;
    __Vtask_tb_a2o_game__DOT__settle__247__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__247__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__247__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__248__n;
    __Vtask_tb_a2o_game__DOT__settle__248__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__248__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__248__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__249__n;
    __Vtask_tb_a2o_game__DOT__settle__249__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__249__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__249__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__250__cond;
    __Vtask_tb_a2o_game__DOT__chk__250__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__251__cond;
    __Vtask_tb_a2o_game__DOT__chk__251__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__252__n;
    __Vtask_tb_a2o_game__DOT__settle__252__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__252__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__252__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__253__cond;
    __Vtask_tb_a2o_game__DOT__chk__253__cond = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__254__cond;
    __Vtask_tb_a2o_game__DOT__chk__254__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__256__n;
    __Vtask_tb_a2o_game__DOT__settle__256__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__256__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__256__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__257__n;
    __Vtask_tb_a2o_game__DOT__settle__257__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__257__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__257__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__258__n;
    __Vtask_tb_a2o_game__DOT__settle__258__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__258__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__258__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__260__n;
    __Vtask_tb_a2o_game__DOT__settle__260__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__260__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__260__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__261__n;
    __Vtask_tb_a2o_game__DOT__settle__261__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__261__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__261__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__262__n;
    __Vtask_tb_a2o_game__DOT__settle__262__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__262__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__262__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__263__cond;
    __Vtask_tb_a2o_game__DOT__chk__263__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__264__n;
    __Vtask_tb_a2o_game__DOT__settle__264__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__264__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__264__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__267__n;
    __Vtask_tb_a2o_game__DOT__settle__267__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__267__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__267__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__269__n;
    __Vtask_tb_a2o_game__DOT__settle__269__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__269__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__269__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__270__n;
    __Vtask_tb_a2o_game__DOT__settle__270__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__270__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__270__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__271__cond;
    __Vtask_tb_a2o_game__DOT__chk__271__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__272__n;
    __Vtask_tb_a2o_game__DOT__settle__272__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__272__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__272__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__dpad__273__b;
    __Vtask_tb_a2o_game__DOT__dpad__273__b = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__274__n;
    __Vtask_tb_a2o_game__DOT__settle__274__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__274__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__274__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__275__n;
    __Vtask_tb_a2o_game__DOT__settle__275__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__275__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__275__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__276__n;
    __Vtask_tb_a2o_game__DOT__settle__276__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__276__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__276__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__277__cond;
    __Vtask_tb_a2o_game__DOT__chk__277__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__dpad__278__b;
    __Vtask_tb_a2o_game__DOT__dpad__278__b = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__279__n;
    __Vtask_tb_a2o_game__DOT__settle__279__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__279__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__279__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__280__n;
    __Vtask_tb_a2o_game__DOT__settle__280__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__280__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__280__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__281__n;
    __Vtask_tb_a2o_game__DOT__settle__281__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__281__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__281__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__282__cond;
    __Vtask_tb_a2o_game__DOT__chk__282__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__283__n;
    __Vtask_tb_a2o_game__DOT__settle__283__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__283__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__283__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__dpad__284__b;
    __Vtask_tb_a2o_game__DOT__dpad__284__b = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__285__n;
    __Vtask_tb_a2o_game__DOT__settle__285__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__285__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__285__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__286__n;
    __Vtask_tb_a2o_game__DOT__settle__286__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__286__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__286__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__287__n;
    __Vtask_tb_a2o_game__DOT__settle__287__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__287__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__287__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__288__cond;
    __Vtask_tb_a2o_game__DOT__chk__288__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__dpad__289__b;
    __Vtask_tb_a2o_game__DOT__dpad__289__b = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__290__n;
    __Vtask_tb_a2o_game__DOT__settle__290__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__290__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__290__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__291__n;
    __Vtask_tb_a2o_game__DOT__settle__291__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__291__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__291__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__292__n;
    __Vtask_tb_a2o_game__DOT__settle__292__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__292__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__292__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__293__cond;
    __Vtask_tb_a2o_game__DOT__chk__293__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__dpad__294__b;
    __Vtask_tb_a2o_game__DOT__dpad__294__b = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__295__n;
    __Vtask_tb_a2o_game__DOT__settle__295__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__295__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__295__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__296__n;
    __Vtask_tb_a2o_game__DOT__settle__296__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__296__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__296__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__297__n;
    __Vtask_tb_a2o_game__DOT__settle__297__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__297__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__297__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__298__cond;
    __Vtask_tb_a2o_game__DOT__chk__298__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__301__n;
    __Vtask_tb_a2o_game__DOT__settle__301__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__301__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__301__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__303__n;
    __Vtask_tb_a2o_game__DOT__settle__303__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__303__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__303__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__304__n;
    __Vtask_tb_a2o_game__DOT__settle__304__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__304__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__304__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__chk__305__cond;
    __Vtask_tb_a2o_game__DOT__chk__305__cond = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__306__n;
    __Vtask_tb_a2o_game__DOT__settle__306__n = 0;
    IData/*31:0*/ __Vtask_tb_a2o_game__DOT__settle__306__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0;
    __Vtask_tb_a2o_game__DOT__settle__306__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    // Body
    tb_a2o_game__DOT__settle__Vstatic__n = 0x00000014U;
    __Vtask_tb_a2o_game__DOT__settle__0__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x00000014U;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__0__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__0__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__0__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    vlSelfRef.tb_a2o_game__DOT__reset = 0U;
    __Vtask_tb_a2o_game__DOT__settle__1__n = 0x00000014U;
    __Vtask_tb_a2o_game__DOT__settle__1__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__1__n;
    __Vtask_tb_a2o_game__DOT__settle__1__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__1__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__1__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__1__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    vlSelfRef.tb_a2o_game__DOT__en_set = 1U;
    __Vtask_tb_a2o_game__DOT__settle__2__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__2__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__2__n;
    __Vtask_tb_a2o_game__DOT__settle__2__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__2__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__2__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__2__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    vlSelfRef.tb_a2o_game__DOT__en_set = 0U;
    __Vtask_tb_a2o_game__DOT__settle__3__n = 0x0000000aU;
    __Vtask_tb_a2o_game__DOT__settle__3__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__3__n;
    __Vtask_tb_a2o_game__DOT__settle__3__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__3__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__3__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__3__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__4__what = "overlay opens"s;
    __Vtask_tb_a2o_game__DOT__chk__4__cond = vlSelfRef.tb_a2o_game__DOT__active;
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__4__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__4__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.tb_a2o_game__DOT__goto_cmd__Vstatic__g = 0U;
    while (((~ ((0U == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_row)) 
                & (0x0eU == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_col)))) 
            & VL_GTS_III(32, 0x00000028U, vlSelfRef.tb_a2o_game__DOT__goto_cmd__Vstatic__g))) {
        if ((0U != (IData)(vlSelfRef.tb_a2o_game__DOT__selected_row))) {
            __Vtask_tb_a2o_game__DOT__dpad__6__b = 3U;
            vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b 
                = __Vtask_tb_a2o_game__DOT__dpad__6__b;
            Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                               "@(negedge tb_a2o_game.clk)");
            co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(negedge tb_a2o_game.clk)", 
                                                                 "verilog/tb\\tb_a2o_game.sv", 
                                                                 79);
            vlSelfRef.tb_a2o_game__DOT__joystick = 
                ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                 | (0x0000ffffU & ((IData)(1U) << (0x0000000fU 
                                                   & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))));
            __Vtask_tb_a2o_game__DOT__settle__7__n = 4U;
            __Vtask_tb_a2o_game__DOT__settle__7__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
            tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__7__n;
            __Vtask_tb_a2o_game__DOT__settle__7__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
                = tb_a2o_game__DOT__settle__Vstatic__n;
            while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__7__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
                Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                                   "@(posedge tb_a2o_game.clk)");
                co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                                     nullptr, 
                                                                     "@(posedge tb_a2o_game.clk)", 
                                                                     "verilog/tb\\tb_a2o_game.sv", 
                                                                     74);
                __Vtask_tb_a2o_game__DOT__settle__7__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
                    = (__Vtask_tb_a2o_game__DOT__settle__7__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
                       - (IData)(1U));
            }
            co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                                 nullptr, 
                                                 "verilog/tb\\tb_a2o_game.sv", 
                                                 74);
            Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                               "@(negedge tb_a2o_game.clk)");
            co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(negedge tb_a2o_game.clk)", 
                                                                 "verilog/tb\\tb_a2o_game.sv", 
                                                                 80);
            vlSelfRef.tb_a2o_game__DOT__joystick = 
                ((~ ((IData)(1U) << (0x0000000fU & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))) 
                 & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
            __Vtask_tb_a2o_game__DOT__settle__8__n = 4U;
            __Vtask_tb_a2o_game__DOT__settle__8__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
            tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__8__n;
            __Vtask_tb_a2o_game__DOT__settle__8__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
                = tb_a2o_game__DOT__settle__Vstatic__n;
            while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__8__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
                Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                                   "@(posedge tb_a2o_game.clk)");
                co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                                     nullptr, 
                                                                     "@(posedge tb_a2o_game.clk)", 
                                                                     "verilog/tb\\tb_a2o_game.sv", 
                                                                     74);
                __Vtask_tb_a2o_game__DOT__settle__8__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
                    = (__Vtask_tb_a2o_game__DOT__settle__8__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
                       - (IData)(1U));
            }
        } else if ((0x0eU > (IData)(vlSelfRef.tb_a2o_game__DOT__selected_col))) {
            __Vtask_tb_a2o_game__DOT__dpad__9__b = 0U;
            vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b 
                = __Vtask_tb_a2o_game__DOT__dpad__9__b;
            Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                               "@(negedge tb_a2o_game.clk)");
            co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(negedge tb_a2o_game.clk)", 
                                                                 "verilog/tb\\tb_a2o_game.sv", 
                                                                 79);
            vlSelfRef.tb_a2o_game__DOT__joystick = 
                ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                 | (0x0000ffffU & ((IData)(1U) << (0x0000000fU 
                                                   & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))));
            __Vtask_tb_a2o_game__DOT__settle__10__n = 4U;
            __Vtask_tb_a2o_game__DOT__settle__10__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
            tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__10__n;
            __Vtask_tb_a2o_game__DOT__settle__10__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
                = tb_a2o_game__DOT__settle__Vstatic__n;
            while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__10__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
                Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                                   "@(posedge tb_a2o_game.clk)");
                co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                                     nullptr, 
                                                                     "@(posedge tb_a2o_game.clk)", 
                                                                     "verilog/tb\\tb_a2o_game.sv", 
                                                                     74);
                __Vtask_tb_a2o_game__DOT__settle__10__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
                    = (__Vtask_tb_a2o_game__DOT__settle__10__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
                       - (IData)(1U));
            }
            co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                                 nullptr, 
                                                 "verilog/tb\\tb_a2o_game.sv", 
                                                 74);
            Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                               "@(negedge tb_a2o_game.clk)");
            co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(negedge tb_a2o_game.clk)", 
                                                                 "verilog/tb\\tb_a2o_game.sv", 
                                                                 80);
            vlSelfRef.tb_a2o_game__DOT__joystick = 
                ((~ ((IData)(1U) << (0x0000000fU & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))) 
                 & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
            __Vtask_tb_a2o_game__DOT__settle__11__n = 4U;
            __Vtask_tb_a2o_game__DOT__settle__11__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
            tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__11__n;
            __Vtask_tb_a2o_game__DOT__settle__11__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
                = tb_a2o_game__DOT__settle__Vstatic__n;
            while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__11__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
                Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                                   "@(posedge tb_a2o_game.clk)");
                co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                                     nullptr, 
                                                                     "@(posedge tb_a2o_game.clk)", 
                                                                     "verilog/tb\\tb_a2o_game.sv", 
                                                                     74);
                __Vtask_tb_a2o_game__DOT__settle__11__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
                    = (__Vtask_tb_a2o_game__DOT__settle__11__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
                       - (IData)(1U));
            }
        } else {
            __Vtask_tb_a2o_game__DOT__dpad__12__b = 1U;
            vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b 
                = __Vtask_tb_a2o_game__DOT__dpad__12__b;
            Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                               "@(negedge tb_a2o_game.clk)");
            co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(negedge tb_a2o_game.clk)", 
                                                                 "verilog/tb\\tb_a2o_game.sv", 
                                                                 79);
            vlSelfRef.tb_a2o_game__DOT__joystick = 
                ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                 | (0x0000ffffU & ((IData)(1U) << (0x0000000fU 
                                                   & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))));
            __Vtask_tb_a2o_game__DOT__settle__13__n = 4U;
            __Vtask_tb_a2o_game__DOT__settle__13__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
            tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__13__n;
            __Vtask_tb_a2o_game__DOT__settle__13__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
                = tb_a2o_game__DOT__settle__Vstatic__n;
            while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__13__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
                Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                                   "@(posedge tb_a2o_game.clk)");
                co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                                     nullptr, 
                                                                     "@(posedge tb_a2o_game.clk)", 
                                                                     "verilog/tb\\tb_a2o_game.sv", 
                                                                     74);
                __Vtask_tb_a2o_game__DOT__settle__13__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
                    = (__Vtask_tb_a2o_game__DOT__settle__13__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
                       - (IData)(1U));
            }
            co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                                 nullptr, 
                                                 "verilog/tb\\tb_a2o_game.sv", 
                                                 74);
            Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                               "@(negedge tb_a2o_game.clk)");
            co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(negedge tb_a2o_game.clk)", 
                                                                 "verilog/tb\\tb_a2o_game.sv", 
                                                                 80);
            vlSelfRef.tb_a2o_game__DOT__joystick = 
                ((~ ((IData)(1U) << (0x0000000fU & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))) 
                 & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
            __Vtask_tb_a2o_game__DOT__settle__14__n = 4U;
            __Vtask_tb_a2o_game__DOT__settle__14__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
            tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__14__n;
            __Vtask_tb_a2o_game__DOT__settle__14__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
                = tb_a2o_game__DOT__settle__Vstatic__n;
            while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__14__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
                Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                                   "@(posedge tb_a2o_game.clk)");
                co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                                     nullptr, 
                                                                     "@(posedge tb_a2o_game.clk)", 
                                                                     "verilog/tb\\tb_a2o_game.sv", 
                                                                     74);
                __Vtask_tb_a2o_game__DOT__settle__14__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
                    = (__Vtask_tb_a2o_game__DOT__settle__14__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
                       - (IData)(1U));
            }
        }
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_game.sv", 
                                             74);
        vlSelfRef.tb_a2o_game__DOT__goto_cmd__Vstatic__g 
            = ((IData)(1U) + vlSelfRef.tb_a2o_game__DOT__goto_cmd__Vstatic__g);
    }
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__15__what = "T1 cursor at CMD"s;
    __Vtask_tb_a2o_game__DOT__chk__15__cond = ((0U 
                                                == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_row)) 
                                               & (0x0eU 
                                                  == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_col)));
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__15__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__15__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         75);
    vlSelfRef.tb_a2o_game__DOT__joystick = (0x00000010U 
                                            | (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__18__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__18__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__18__n;
    __Vtask_tb_a2o_game__DOT__settle__18__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__18__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__18__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__18__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         76);
    vlSelfRef.tb_a2o_game__DOT__joystick = (0xffefU 
                                            & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__20__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__20__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__20__n;
    __Vtask_tb_a2o_game__DOT__settle__20__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__20__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__20__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__20__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__settle__21__n = 5U;
    __Vtask_tb_a2o_game__DOT__settle__21__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__21__n;
    __Vtask_tb_a2o_game__DOT__settle__21__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__21__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__21__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__21__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__22__what = "T1 CMD->System (no game)"s;
    __Vtask_tb_a2o_game__DOT__chk__22__cond = ((IData)(vlSelfRef.tb_a2o_game__DOT__commands_page) 
                                               & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__game_active)));
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__22__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__22__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         75);
    vlSelfRef.tb_a2o_game__DOT__joystick = (0x00000010U 
                                            | (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__25__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__25__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__25__n;
    __Vtask_tb_a2o_game__DOT__settle__25__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__25__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__25__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__25__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         76);
    vlSelfRef.tb_a2o_game__DOT__joystick = (0xffefU 
                                            & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__27__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__27__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__27__n;
    __Vtask_tb_a2o_game__DOT__settle__27__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__27__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__27__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__27__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__settle__28__n = 5U;
    __Vtask_tb_a2o_game__DOT__settle__28__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__28__n;
    __Vtask_tb_a2o_game__DOT__settle__28__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__28__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__28__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__28__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__29__what = "T1 System->Keyboard baseline"s;
    __Vtask_tb_a2o_game__DOT__chk__29__cond = (1U & 
                                               ((~ (IData)(vlSelfRef.tb_a2o_game__DOT__commands_page)) 
                                                & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__game_active))));
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__29__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__29__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__30__what = "T1 back at CMD"s;
    __Vtask_tb_a2o_game__DOT__chk__30__cond = ((0U 
                                                == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_row)) 
                                               & (0x0eU 
                                                  == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_col)));
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__30__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__30__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.tb_a2o_game__DOT__profile_valid = 1U;
    vlSelfRef.tb_a2o_game__DOT__page_count = 1U;
    vlSelfRef.tb_a2o_game__DOT__cache_valid = 1U;
    vlSelfRef.tb_a2o_game__DOT__cmd_count_r = 1U;
    vlSelfRef.tb_a2o_game__DOT__cmd_key_b[0U] = 0x0000004bU;
    vlSelfRef.tb_a2o_game__DOT__cmd_key_b[1U] = 0U;
    vlSelfRef.tb_a2o_game__DOT__cmd_key_b[2U] = 0U;
    __Vtask_tb_a2o_game__DOT__settle__31__n = 0x0000000aU;
    __Vtask_tb_a2o_game__DOT__settle__31__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__31__n;
    __Vtask_tb_a2o_game__DOT__settle__31__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__31__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__31__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__31__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         75);
    vlSelfRef.tb_a2o_game__DOT__joystick = (0x00000010U 
                                            | (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__34__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__34__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__34__n;
    __Vtask_tb_a2o_game__DOT__settle__34__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__34__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__34__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__34__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         76);
    vlSelfRef.tb_a2o_game__DOT__joystick = (0xffefU 
                                            & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__36__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__36__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__36__n;
    __Vtask_tb_a2o_game__DOT__settle__36__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__36__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__36__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__36__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__settle__37__n = 5U;
    __Vtask_tb_a2o_game__DOT__settle__37__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__37__n;
    __Vtask_tb_a2o_game__DOT__settle__37__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__37__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__37__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__37__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__38__what = "T2 CMD->System"s;
    __Vtask_tb_a2o_game__DOT__chk__38__cond = vlSelfRef.tb_a2o_game__DOT__commands_page;
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__38__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__38__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         75);
    vlSelfRef.tb_a2o_game__DOT__joystick = (0x00000010U 
                                            | (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__41__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__41__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__41__n;
    __Vtask_tb_a2o_game__DOT__settle__41__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__41__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__41__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__41__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         76);
    vlSelfRef.tb_a2o_game__DOT__joystick = (0xffefU 
                                            & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__43__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__43__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__43__n;
    __Vtask_tb_a2o_game__DOT__settle__43__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__43__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__43__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__43__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__settle__44__n = 5U;
    __Vtask_tb_a2o_game__DOT__settle__44__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__44__n;
    __Vtask_tb_a2o_game__DOT__settle__44__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__44__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__44__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__44__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__45__what = "T2 System->Game"s;
    __Vtask_tb_a2o_game__DOT__chk__45__cond = ((IData)(vlSelfRef.tb_a2o_game__DOT__game_active) 
                                               & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__commands_page)));
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__45__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__45__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__46__what = "T2 enter game at CMD"s;
    __Vtask_tb_a2o_game__DOT__chk__46__cond = ((0x0bU 
                                                == (IData)(vlSelfRef.tb_a2o_game__DOT__gcell)) 
                                               & (IData)(vlSelfRef.tb_a2o_game__DOT__on_cmd));
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__46__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__46__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_game__DOT__dpad__47__b = 3U;
    vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b = __Vtask_tb_a2o_game__DOT__dpad__47__b;
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         79);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                                            | (0x0000ffffU 
                                               & ((IData)(1U) 
                                                  << 
                                                  (0x0000000fU 
                                                   & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))));
    __Vtask_tb_a2o_game__DOT__settle__48__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__48__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__48__n;
    __Vtask_tb_a2o_game__DOT__settle__48__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__48__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__48__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__48__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         80);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((~ ((IData)(1U) 
                                                << 
                                                (0x0000000fU 
                                                 & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))) 
                                            & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__49__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__49__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__49__n;
    __Vtask_tb_a2o_game__DOT__settle__49__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__49__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__49__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__49__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__settle__50__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__50__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__50__n;
    __Vtask_tb_a2o_game__DOT__settle__50__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__50__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__50__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__50__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__51__what = "T3 up from CMD -> cell0"s;
    __Vtask_tb_a2o_game__DOT__chk__51__cond = (0U == (IData)(vlSelfRef.tb_a2o_game__DOT__gcell));
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__51__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__51__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.tb_a2o_game__DOT__unnamedblk1__DOT__e0 
        = vlSelfRef.tb_a2o_game__DOT__ev_count;
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         75);
    vlSelfRef.tb_a2o_game__DOT__joystick = (0x00000010U 
                                            | (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__54__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__54__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__54__n;
    __Vtask_tb_a2o_game__DOT__settle__54__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__54__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__54__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__54__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         76);
    vlSelfRef.tb_a2o_game__DOT__joystick = (0xffefU 
                                            & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__56__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__56__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__56__n;
    __Vtask_tb_a2o_game__DOT__settle__56__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__56__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__56__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__56__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__settle__57__n = 5U;
    __Vtask_tb_a2o_game__DOT__settle__57__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__57__n;
    __Vtask_tb_a2o_game__DOT__settle__57__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__57__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__57__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__57__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__58__what = "T3 exactly one press+release (2 edges)"s;
    __Vtask_tb_a2o_game__DOT__chk__58__cond = (2U == 
                                               (vlSelfRef.tb_a2o_game__DOT__ev_count 
                                                - vlSelfRef.tb_a2o_game__DOT__unnamedblk1__DOT__e0));
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__58__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__58__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__59__what = "T3 dispatched key K"s;
    __Vtask_tb_a2o_game__DOT__chk__59__cond = (0x4bU 
                                               == (IData)(vlSelfRef.tb_a2o_game__DOT__virtual_code));
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__59__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__59__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__60__what = "T3 key released"s;
    __Vtask_tb_a2o_game__DOT__chk__60__cond = (1U & 
                                               (~ (IData)(vlSelfRef.tb_a2o_game__DOT__virtual_pressed)));
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__60__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__60__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.tb_a2o_game__DOT__game_goto_cmd__Vstatic__g = 0U;
    while (((0x0bU != (IData)(vlSelfRef.tb_a2o_game__DOT__gcell)) 
            & VL_GTS_III(32, 0x0000001eU, vlSelfRef.tb_a2o_game__DOT__game_goto_cmd__Vstatic__g))) {
        __Vtask_tb_a2o_game__DOT__dpad__62__b = 3U;
        vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b 
            = __Vtask_tb_a2o_game__DOT__dpad__62__b;
        Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                           "@(negedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             79);
        vlSelfRef.tb_a2o_game__DOT__joystick = ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                                                | (0x0000ffffU 
                                                   & ((IData)(1U) 
                                                      << 
                                                      (0x0000000fU 
                                                       & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))));
        __Vtask_tb_a2o_game__DOT__settle__63__n = 4U;
        __Vtask_tb_a2o_game__DOT__settle__63__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
        tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__63__n;
        __Vtask_tb_a2o_game__DOT__settle__63__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = tb_a2o_game__DOT__settle__Vstatic__n;
        while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__63__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
            Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                               "@(posedge tb_a2o_game.clk)");
            co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(posedge tb_a2o_game.clk)", 
                                                                 "verilog/tb\\tb_a2o_game.sv", 
                                                                 74);
            __Vtask_tb_a2o_game__DOT__settle__63__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
                = (__Vtask_tb_a2o_game__DOT__settle__63__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
                   - (IData)(1U));
        }
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_game.sv", 
                                             74);
        Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                           "@(negedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             80);
        vlSelfRef.tb_a2o_game__DOT__joystick = ((~ 
                                                 ((IData)(1U) 
                                                  << 
                                                  (0x0000000fU 
                                                   & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))) 
                                                & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
        __Vtask_tb_a2o_game__DOT__settle__64__n = 4U;
        __Vtask_tb_a2o_game__DOT__settle__64__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
        tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__64__n;
        __Vtask_tb_a2o_game__DOT__settle__64__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = tb_a2o_game__DOT__settle__Vstatic__n;
        while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__64__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
            Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                               "@(posedge tb_a2o_game.clk)");
            co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(posedge tb_a2o_game.clk)", 
                                                                 "verilog/tb\\tb_a2o_game.sv", 
                                                                 74);
            __Vtask_tb_a2o_game__DOT__settle__64__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
                = (__Vtask_tb_a2o_game__DOT__settle__64__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
                   - (IData)(1U));
        }
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_game.sv", 
                                             74);
        vlSelfRef.tb_a2o_game__DOT__game_goto_cmd__Vstatic__g 
            = ((IData)(1U) + vlSelfRef.tb_a2o_game__DOT__game_goto_cmd__Vstatic__g);
    }
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__65__what = "T4 back to CMD cell"s;
    __Vtask_tb_a2o_game__DOT__chk__65__cond = (0x0bU 
                                               == (IData)(vlSelfRef.tb_a2o_game__DOT__gcell));
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__65__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__65__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         75);
    vlSelfRef.tb_a2o_game__DOT__joystick = (0x00000010U 
                                            | (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__68__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__68__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__68__n;
    __Vtask_tb_a2o_game__DOT__settle__68__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__68__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__68__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__68__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         76);
    vlSelfRef.tb_a2o_game__DOT__joystick = (0xffefU 
                                            & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__70__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__70__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__70__n;
    __Vtask_tb_a2o_game__DOT__settle__70__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__70__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__70__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__70__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__settle__71__n = 5U;
    __Vtask_tb_a2o_game__DOT__settle__71__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__71__n;
    __Vtask_tb_a2o_game__DOT__settle__71__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__71__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__71__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__71__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__72__what = "T4 Game->Keyboard"s;
    __Vtask_tb_a2o_game__DOT__chk__72__cond = (1U & 
                                               ((~ (IData)(vlSelfRef.tb_a2o_game__DOT__game_active)) 
                                                & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__commands_page))));
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__72__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__72__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__73__what = "T4 land on CMD"s;
    __Vtask_tb_a2o_game__DOT__chk__73__cond = ((0U 
                                                == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_row)) 
                                               & (0x0eU 
                                                  == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_col)));
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__73__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__73__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.tb_a2o_game__DOT__page_count = 3U;
    vlSelfRef.tb_a2o_game__DOT__cmd_count_r = 6U;
    vlSelfRef.tb_a2o_game__DOT__cmd_key_b[0U] = 0x00000041U;
    vlSelfRef.tb_a2o_game__DOT__cmd_key_b[1U] = 0U;
    vlSelfRef.tb_a2o_game__DOT__cmd_key_b[2U] = 0U;
    vlSelfRef.tb_a2o_game__DOT__cache_valid = 1U;
    __Vtask_tb_a2o_game__DOT__settle__74__n = 0x0000000aU;
    __Vtask_tb_a2o_game__DOT__settle__74__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__74__n;
    __Vtask_tb_a2o_game__DOT__settle__74__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__74__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__74__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__74__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         75);
    vlSelfRef.tb_a2o_game__DOT__joystick = (0x00000010U 
                                            | (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__77__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__77__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__77__n;
    __Vtask_tb_a2o_game__DOT__settle__77__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__77__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__77__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__77__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         76);
    vlSelfRef.tb_a2o_game__DOT__joystick = (0xffefU 
                                            & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__79__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__79__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__79__n;
    __Vtask_tb_a2o_game__DOT__settle__79__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__79__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__79__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__79__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__settle__80__n = 5U;
    __Vtask_tb_a2o_game__DOT__settle__80__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__80__n;
    __Vtask_tb_a2o_game__DOT__settle__80__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__80__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__80__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__80__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         75);
    vlSelfRef.tb_a2o_game__DOT__joystick = (0x00000010U 
                                            | (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__83__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__83__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__83__n;
    __Vtask_tb_a2o_game__DOT__settle__83__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__83__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__83__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__83__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         76);
    vlSelfRef.tb_a2o_game__DOT__joystick = (0xffefU 
                                            & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__85__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__85__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__85__n;
    __Vtask_tb_a2o_game__DOT__settle__85__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__85__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__85__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__85__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__settle__86__n = 5U;
    __Vtask_tb_a2o_game__DOT__settle__86__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__86__n;
    __Vtask_tb_a2o_game__DOT__settle__86__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__86__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__86__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__86__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__87__what = "T5 in game"s;
    __Vtask_tb_a2o_game__DOT__chk__87__cond = vlSelfRef.tb_a2o_game__DOT__game_active;
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__87__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__87__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__88__what = "T5 replacement reset to page0"s;
    __Vtask_tb_a2o_game__DOT__chk__88__cond = (0U == (IData)(vlSelfRef.tb_a2o_game__DOT__page_idx));
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__88__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__88__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_game__DOT__dpad__89__b = 1U;
    vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b = __Vtask_tb_a2o_game__DOT__dpad__89__b;
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         79);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                                            | (0x0000ffffU 
                                               & ((IData)(1U) 
                                                  << 
                                                  (0x0000000fU 
                                                   & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))));
    __Vtask_tb_a2o_game__DOT__settle__90__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__90__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__90__n;
    __Vtask_tb_a2o_game__DOT__settle__90__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__90__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__90__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__90__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         80);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((~ ((IData)(1U) 
                                                << 
                                                (0x0000000fU 
                                                 & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))) 
                                            & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__91__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__91__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__91__n;
    __Vtask_tb_a2o_game__DOT__settle__91__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__91__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__91__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__91__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__settle__92__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__92__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__92__n;
    __Vtask_tb_a2o_game__DOT__settle__92__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__92__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__92__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__92__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__93__what = "T5 reached Next cell"s;
    __Vtask_tb_a2o_game__DOT__chk__93__cond = (0x0aU 
                                               == (IData)(vlSelfRef.tb_a2o_game__DOT__gcell));
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__93__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__93__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_game__DOT__dpad__94__b = 0U;
    vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b = __Vtask_tb_a2o_game__DOT__dpad__94__b;
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         79);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                                            | (0x0000ffffU 
                                               & ((IData)(1U) 
                                                  << 
                                                  (0x0000000fU 
                                                   & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))));
    __Vtask_tb_a2o_game__DOT__settle__95__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__95__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__95__n;
    __Vtask_tb_a2o_game__DOT__settle__95__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__95__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__95__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__95__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         80);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((~ ((IData)(1U) 
                                                << 
                                                (0x0000000fU 
                                                 & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))) 
                                            & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__96__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__96__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__96__n;
    __Vtask_tb_a2o_game__DOT__settle__96__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__96__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__96__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__96__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__settle__97__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__97__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__97__n;
    __Vtask_tb_a2o_game__DOT__settle__97__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__97__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__97__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__97__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__98__what = "T5 Next -> page1"s;
    __Vtask_tb_a2o_game__DOT__chk__98__cond = (1U == (IData)(vlSelfRef.tb_a2o_game__DOT__page_idx));
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__98__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__98__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_game__DOT__dpad__99__b = 0U;
    vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b = __Vtask_tb_a2o_game__DOT__dpad__99__b;
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         79);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                                            | (0x0000ffffU 
                                               & ((IData)(1U) 
                                                  << 
                                                  (0x0000000fU 
                                                   & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))));
    __Vtask_tb_a2o_game__DOT__settle__100__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__100__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__100__n;
    __Vtask_tb_a2o_game__DOT__settle__100__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__100__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__100__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__100__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         80);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((~ ((IData)(1U) 
                                                << 
                                                (0x0000000fU 
                                                 & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))) 
                                            & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__101__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__101__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__101__n;
    __Vtask_tb_a2o_game__DOT__settle__101__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__101__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__101__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__101__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__settle__102__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__102__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__102__n;
    __Vtask_tb_a2o_game__DOT__settle__102__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__102__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__102__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__102__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__103__what = "T5 Next -> page2"s;
    __Vtask_tb_a2o_game__DOT__chk__103__cond = (2U 
                                                == (IData)(vlSelfRef.tb_a2o_game__DOT__page_idx));
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__103__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__103__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_game__DOT__dpad__104__b = 0U;
    vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b = __Vtask_tb_a2o_game__DOT__dpad__104__b;
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         79);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                                            | (0x0000ffffU 
                                               & ((IData)(1U) 
                                                  << 
                                                  (0x0000000fU 
                                                   & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))));
    __Vtask_tb_a2o_game__DOT__settle__105__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__105__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__105__n;
    __Vtask_tb_a2o_game__DOT__settle__105__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__105__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__105__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__105__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         80);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((~ ((IData)(1U) 
                                                << 
                                                (0x0000000fU 
                                                 & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))) 
                                            & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__106__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__106__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__106__n;
    __Vtask_tb_a2o_game__DOT__settle__106__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__106__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__106__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__106__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__settle__107__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__107__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__107__n;
    __Vtask_tb_a2o_game__DOT__settle__107__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__107__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__107__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__107__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__108__what = "T5 Next clamps at last page"s;
    __Vtask_tb_a2o_game__DOT__chk__108__cond = (2U 
                                                == (IData)(vlSelfRef.tb_a2o_game__DOT__page_idx));
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__108__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__108__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.tb_a2o_game__DOT__game_goto_cmd__Vstatic__g = 0U;
    while (((0x0bU != (IData)(vlSelfRef.tb_a2o_game__DOT__gcell)) 
            & VL_GTS_III(32, 0x0000001eU, vlSelfRef.tb_a2o_game__DOT__game_goto_cmd__Vstatic__g))) {
        __Vtask_tb_a2o_game__DOT__dpad__110__b = 3U;
        vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b 
            = __Vtask_tb_a2o_game__DOT__dpad__110__b;
        Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                           "@(negedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             79);
        vlSelfRef.tb_a2o_game__DOT__joystick = ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                                                | (0x0000ffffU 
                                                   & ((IData)(1U) 
                                                      << 
                                                      (0x0000000fU 
                                                       & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))));
        __Vtask_tb_a2o_game__DOT__settle__111__n = 4U;
        __Vtask_tb_a2o_game__DOT__settle__111__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
        tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__111__n;
        __Vtask_tb_a2o_game__DOT__settle__111__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = tb_a2o_game__DOT__settle__Vstatic__n;
        while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__111__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
            Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                               "@(posedge tb_a2o_game.clk)");
            co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(posedge tb_a2o_game.clk)", 
                                                                 "verilog/tb\\tb_a2o_game.sv", 
                                                                 74);
            __Vtask_tb_a2o_game__DOT__settle__111__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
                = (__Vtask_tb_a2o_game__DOT__settle__111__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
                   - (IData)(1U));
        }
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_game.sv", 
                                             74);
        Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                           "@(negedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             80);
        vlSelfRef.tb_a2o_game__DOT__joystick = ((~ 
                                                 ((IData)(1U) 
                                                  << 
                                                  (0x0000000fU 
                                                   & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))) 
                                                & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
        __Vtask_tb_a2o_game__DOT__settle__112__n = 4U;
        __Vtask_tb_a2o_game__DOT__settle__112__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
        tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__112__n;
        __Vtask_tb_a2o_game__DOT__settle__112__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = tb_a2o_game__DOT__settle__Vstatic__n;
        while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__112__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
            Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                               "@(posedge tb_a2o_game.clk)");
            co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(posedge tb_a2o_game.clk)", 
                                                                 "verilog/tb\\tb_a2o_game.sv", 
                                                                 74);
            __Vtask_tb_a2o_game__DOT__settle__112__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
                = (__Vtask_tb_a2o_game__DOT__settle__112__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
                   - (IData)(1U));
        }
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_game.sv", 
                                             74);
        vlSelfRef.tb_a2o_game__DOT__game_goto_cmd__Vstatic__g 
            = ((IData)(1U) + vlSelfRef.tb_a2o_game__DOT__game_goto_cmd__Vstatic__g);
    }
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         75);
    vlSelfRef.tb_a2o_game__DOT__joystick = (0x00000010U 
                                            | (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__115__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__115__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__115__n;
    __Vtask_tb_a2o_game__DOT__settle__115__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__115__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__115__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__115__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         76);
    vlSelfRef.tb_a2o_game__DOT__joystick = (0xffefU 
                                            & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__117__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__117__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__117__n;
    __Vtask_tb_a2o_game__DOT__settle__117__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__117__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__117__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__117__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__settle__118__n = 5U;
    __Vtask_tb_a2o_game__DOT__settle__118__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__118__n;
    __Vtask_tb_a2o_game__DOT__settle__118__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__118__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__118__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__118__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__119__what = "T5 exited to keyboard"s;
    __Vtask_tb_a2o_game__DOT__chk__119__cond = (1U 
                                                & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__game_active)));
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__119__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__119__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         75);
    vlSelfRef.tb_a2o_game__DOT__joystick = (0x00000010U 
                                            | (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__122__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__122__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__122__n;
    __Vtask_tb_a2o_game__DOT__settle__122__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__122__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__122__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__122__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         76);
    vlSelfRef.tb_a2o_game__DOT__joystick = (0xffefU 
                                            & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__124__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__124__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__124__n;
    __Vtask_tb_a2o_game__DOT__settle__124__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__124__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__124__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__124__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__settle__125__n = 5U;
    __Vtask_tb_a2o_game__DOT__settle__125__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__125__n;
    __Vtask_tb_a2o_game__DOT__settle__125__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__125__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__125__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__125__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         75);
    vlSelfRef.tb_a2o_game__DOT__joystick = (0x00000010U 
                                            | (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__128__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__128__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__128__n;
    __Vtask_tb_a2o_game__DOT__settle__128__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__128__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__128__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__128__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         76);
    vlSelfRef.tb_a2o_game__DOT__joystick = (0xffefU 
                                            & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__130__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__130__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__130__n;
    __Vtask_tb_a2o_game__DOT__settle__130__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__130__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__130__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__130__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__settle__131__n = 5U;
    __Vtask_tb_a2o_game__DOT__settle__131__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__131__n;
    __Vtask_tb_a2o_game__DOT__settle__131__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__131__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__131__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__131__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__132__what = "T5 last page remembered"s;
    __Vtask_tb_a2o_game__DOT__chk__132__cond = (2U 
                                                == (IData)(vlSelfRef.tb_a2o_game__DOT__page_idx));
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__132__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__132__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__133__what = "T7 in game before Start"s;
    __Vtask_tb_a2o_game__DOT__chk__133__cond = vlSelfRef.tb_a2o_game__DOT__game_active;
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__133__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__133__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         83);
    vlSelfRef.tb_a2o_game__DOT__joystick = (0x00000040U 
                                            | (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__135__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__135__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__135__n;
    __Vtask_tb_a2o_game__DOT__settle__135__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__135__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__135__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__135__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         84);
    vlSelfRef.tb_a2o_game__DOT__joystick = (0xffbfU 
                                            & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__136__n = 6U;
    __Vtask_tb_a2o_game__DOT__settle__136__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__136__n;
    __Vtask_tb_a2o_game__DOT__settle__136__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__136__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__136__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__136__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__settle__137__n = 5U;
    __Vtask_tb_a2o_game__DOT__settle__137__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__137__n;
    __Vtask_tb_a2o_game__DOT__settle__137__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__137__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__137__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__137__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__138__what = "T7 Start closes overlay"s;
    __Vtask_tb_a2o_game__DOT__chk__138__cond = (1U 
                                                & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__active)));
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__138__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__138__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         83);
    vlSelfRef.tb_a2o_game__DOT__joystick = (0x00000040U 
                                            | (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__140__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__140__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__140__n;
    __Vtask_tb_a2o_game__DOT__settle__140__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__140__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__140__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__140__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         84);
    vlSelfRef.tb_a2o_game__DOT__joystick = (0xffbfU 
                                            & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__141__n = 6U;
    __Vtask_tb_a2o_game__DOT__settle__141__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__141__n;
    __Vtask_tb_a2o_game__DOT__settle__141__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__141__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__141__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__141__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__settle__142__n = 5U;
    __Vtask_tb_a2o_game__DOT__settle__142__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__142__n;
    __Vtask_tb_a2o_game__DOT__settle__142__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__142__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__142__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__142__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__143__what = "T7 reopen stays in Game panel"s;
    __Vtask_tb_a2o_game__DOT__chk__143__cond = ((IData)(vlSelfRef.tb_a2o_game__DOT__active) 
                                                & (IData)(vlSelfRef.tb_a2o_game__DOT__game_active));
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__143__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__143__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__144__what = "T7 reopen keeps last page"s;
    __Vtask_tb_a2o_game__DOT__chk__144__cond = (2U 
                                                == (IData)(vlSelfRef.tb_a2o_game__DOT__page_idx));
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__144__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__144__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.tb_a2o_game__DOT__game_goto_cmd__Vstatic__g = 0U;
    while (((0x0bU != (IData)(vlSelfRef.tb_a2o_game__DOT__gcell)) 
            & VL_GTS_III(32, 0x0000001eU, vlSelfRef.tb_a2o_game__DOT__game_goto_cmd__Vstatic__g))) {
        __Vtask_tb_a2o_game__DOT__dpad__146__b = 3U;
        vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b 
            = __Vtask_tb_a2o_game__DOT__dpad__146__b;
        Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                           "@(negedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             79);
        vlSelfRef.tb_a2o_game__DOT__joystick = ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                                                | (0x0000ffffU 
                                                   & ((IData)(1U) 
                                                      << 
                                                      (0x0000000fU 
                                                       & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))));
        __Vtask_tb_a2o_game__DOT__settle__147__n = 4U;
        __Vtask_tb_a2o_game__DOT__settle__147__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
        tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__147__n;
        __Vtask_tb_a2o_game__DOT__settle__147__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = tb_a2o_game__DOT__settle__Vstatic__n;
        while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__147__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
            Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                               "@(posedge tb_a2o_game.clk)");
            co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(posedge tb_a2o_game.clk)", 
                                                                 "verilog/tb\\tb_a2o_game.sv", 
                                                                 74);
            __Vtask_tb_a2o_game__DOT__settle__147__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
                = (__Vtask_tb_a2o_game__DOT__settle__147__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
                   - (IData)(1U));
        }
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_game.sv", 
                                             74);
        Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                           "@(negedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             80);
        vlSelfRef.tb_a2o_game__DOT__joystick = ((~ 
                                                 ((IData)(1U) 
                                                  << 
                                                  (0x0000000fU 
                                                   & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))) 
                                                & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
        __Vtask_tb_a2o_game__DOT__settle__148__n = 4U;
        __Vtask_tb_a2o_game__DOT__settle__148__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
        tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__148__n;
        __Vtask_tb_a2o_game__DOT__settle__148__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = tb_a2o_game__DOT__settle__Vstatic__n;
        while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__148__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
            Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                               "@(posedge tb_a2o_game.clk)");
            co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(posedge tb_a2o_game.clk)", 
                                                                 "verilog/tb\\tb_a2o_game.sv", 
                                                                 74);
            __Vtask_tb_a2o_game__DOT__settle__148__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
                = (__Vtask_tb_a2o_game__DOT__settle__148__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
                   - (IData)(1U));
        }
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "verilog/tb\\tb_a2o_game.sv", 
                                             74);
        vlSelfRef.tb_a2o_game__DOT__game_goto_cmd__Vstatic__g 
            = ((IData)(1U) + vlSelfRef.tb_a2o_game__DOT__game_goto_cmd__Vstatic__g);
    }
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         75);
    vlSelfRef.tb_a2o_game__DOT__joystick = (0x00000010U 
                                            | (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__151__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__151__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__151__n;
    __Vtask_tb_a2o_game__DOT__settle__151__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__151__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__151__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__151__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         76);
    vlSelfRef.tb_a2o_game__DOT__joystick = (0xffefU 
                                            & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__153__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__153__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__153__n;
    __Vtask_tb_a2o_game__DOT__settle__153__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__153__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__153__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__153__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__settle__154__n = 5U;
    __Vtask_tb_a2o_game__DOT__settle__154__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__154__n;
    __Vtask_tb_a2o_game__DOT__settle__154__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__154__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__154__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__154__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__155__what = "T7 CMD -> keyboard"s;
    __Vtask_tb_a2o_game__DOT__chk__155__cond = (1U 
                                                & ((~ (IData)(vlSelfRef.tb_a2o_game__DOT__game_active)) 
                                                   & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__commands_page))));
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__155__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__155__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         75);
    vlSelfRef.tb_a2o_game__DOT__joystick = (0x00000010U 
                                            | (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__158__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__158__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__158__n;
    __Vtask_tb_a2o_game__DOT__settle__158__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__158__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__158__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__158__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         76);
    vlSelfRef.tb_a2o_game__DOT__joystick = (0xffefU 
                                            & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__160__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__160__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__160__n;
    __Vtask_tb_a2o_game__DOT__settle__160__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__160__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__160__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__160__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__settle__161__n = 5U;
    __Vtask_tb_a2o_game__DOT__settle__161__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__161__n;
    __Vtask_tb_a2o_game__DOT__settle__161__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__161__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__161__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__161__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         75);
    vlSelfRef.tb_a2o_game__DOT__joystick = (0x00000010U 
                                            | (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__164__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__164__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__164__n;
    __Vtask_tb_a2o_game__DOT__settle__164__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__164__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__164__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__164__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         76);
    vlSelfRef.tb_a2o_game__DOT__joystick = (0xffefU 
                                            & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__166__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__166__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__166__n;
    __Vtask_tb_a2o_game__DOT__settle__166__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__166__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__166__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__166__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__settle__167__n = 5U;
    __Vtask_tb_a2o_game__DOT__settle__167__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__167__n;
    __Vtask_tb_a2o_game__DOT__settle__167__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__167__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__167__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__167__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__168__what = "T8 re-enter at saved page"s;
    __Vtask_tb_a2o_game__DOT__chk__168__cond = ((IData)(vlSelfRef.tb_a2o_game__DOT__game_active) 
                                                & (2U 
                                                   == (IData)(vlSelfRef.tb_a2o_game__DOT__page_idx)));
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__168__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__168__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_game__DOT__dpad__169__b = 3U;
    vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b = __Vtask_tb_a2o_game__DOT__dpad__169__b;
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         79);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                                            | (0x0000ffffU 
                                               & ((IData)(1U) 
                                                  << 
                                                  (0x0000000fU 
                                                   & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))));
    __Vtask_tb_a2o_game__DOT__settle__170__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__170__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__170__n;
    __Vtask_tb_a2o_game__DOT__settle__170__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__170__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__170__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__170__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         80);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((~ ((IData)(1U) 
                                                << 
                                                (0x0000000fU 
                                                 & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))) 
                                            & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__171__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__171__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__171__n;
    __Vtask_tb_a2o_game__DOT__settle__171__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__171__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__171__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__171__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__settle__172__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__172__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__172__n;
    __Vtask_tb_a2o_game__DOT__settle__172__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__172__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__172__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__172__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__173__what = "T8 at cell0 (col 0)"s;
    __Vtask_tb_a2o_game__DOT__chk__173__cond = (0U 
                                                == (IData)(vlSelfRef.tb_a2o_game__DOT__gcell));
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__173__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__173__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_game__DOT__dpad__174__b = 1U;
    vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b = __Vtask_tb_a2o_game__DOT__dpad__174__b;
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         79);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                                            | (0x0000ffffU 
                                               & ((IData)(1U) 
                                                  << 
                                                  (0x0000000fU 
                                                   & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))));
    __Vtask_tb_a2o_game__DOT__settle__175__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__175__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__175__n;
    __Vtask_tb_a2o_game__DOT__settle__175__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__175__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__175__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__175__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         80);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((~ ((IData)(1U) 
                                                << 
                                                (0x0000000fU 
                                                 & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))) 
                                            & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__176__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__176__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__176__n;
    __Vtask_tb_a2o_game__DOT__settle__176__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__176__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__176__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__176__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__settle__177__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__177__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__177__n;
    __Vtask_tb_a2o_game__DOT__settle__177__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__177__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__177__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__177__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__178__what = "T8 WEST at left edge -> previous page"s;
    __Vtask_tb_a2o_game__DOT__chk__178__cond = (1U 
                                                == (IData)(vlSelfRef.tb_a2o_game__DOT__page_idx));
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__178__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__178__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_game__DOT__dpad__179__b = 1U;
    vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b = __Vtask_tb_a2o_game__DOT__dpad__179__b;
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         79);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                                            | (0x0000ffffU 
                                               & ((IData)(1U) 
                                                  << 
                                                  (0x0000000fU 
                                                   & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))));
    __Vtask_tb_a2o_game__DOT__settle__180__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__180__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__180__n;
    __Vtask_tb_a2o_game__DOT__settle__180__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__180__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__180__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__180__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         80);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((~ ((IData)(1U) 
                                                << 
                                                (0x0000000fU 
                                                 & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))) 
                                            & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__181__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__181__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__181__n;
    __Vtask_tb_a2o_game__DOT__settle__181__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__181__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__181__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__181__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__settle__182__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__182__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__182__n;
    __Vtask_tb_a2o_game__DOT__settle__182__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__182__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__182__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__182__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__183__what = "T8 WEST clamps at first page"s;
    __Vtask_tb_a2o_game__DOT__chk__183__cond = (0U 
                                                == (IData)(vlSelfRef.tb_a2o_game__DOT__page_idx));
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__183__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__183__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_game__DOT__dpad__184__b = 0U;
    vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b = __Vtask_tb_a2o_game__DOT__dpad__184__b;
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         79);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                                            | (0x0000ffffU 
                                               & ((IData)(1U) 
                                                  << 
                                                  (0x0000000fU 
                                                   & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))));
    __Vtask_tb_a2o_game__DOT__settle__185__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__185__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__185__n;
    __Vtask_tb_a2o_game__DOT__settle__185__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__185__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__185__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__185__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         80);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((~ ((IData)(1U) 
                                                << 
                                                (0x0000000fU 
                                                 & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))) 
                                            & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__186__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__186__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__186__n;
    __Vtask_tb_a2o_game__DOT__settle__186__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__186__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__186__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__186__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__settle__187__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__187__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__187__n;
    __Vtask_tb_a2o_game__DOT__settle__187__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__187__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__187__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__187__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__dpad__188__b = 0U;
    vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b = __Vtask_tb_a2o_game__DOT__dpad__188__b;
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         79);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                                            | (0x0000ffffU 
                                               & ((IData)(1U) 
                                                  << 
                                                  (0x0000000fU 
                                                   & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))));
    __Vtask_tb_a2o_game__DOT__settle__189__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__189__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__189__n;
    __Vtask_tb_a2o_game__DOT__settle__189__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__189__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__189__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__189__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         80);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((~ ((IData)(1U) 
                                                << 
                                                (0x0000000fU 
                                                 & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))) 
                                            & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__190__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__190__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__190__n;
    __Vtask_tb_a2o_game__DOT__settle__190__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__190__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__190__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__190__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__settle__191__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__191__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__191__n;
    __Vtask_tb_a2o_game__DOT__settle__191__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__191__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__191__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__191__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__192__what = "T8 at cell2 (col 2)"s;
    __Vtask_tb_a2o_game__DOT__chk__192__cond = (2U 
                                                == (IData)(vlSelfRef.tb_a2o_game__DOT__gcell));
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__192__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__192__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_game__DOT__dpad__193__b = 0U;
    vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b = __Vtask_tb_a2o_game__DOT__dpad__193__b;
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         79);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                                            | (0x0000ffffU 
                                               & ((IData)(1U) 
                                                  << 
                                                  (0x0000000fU 
                                                   & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))));
    __Vtask_tb_a2o_game__DOT__settle__194__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__194__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__194__n;
    __Vtask_tb_a2o_game__DOT__settle__194__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__194__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__194__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__194__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         80);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((~ ((IData)(1U) 
                                                << 
                                                (0x0000000fU 
                                                 & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))) 
                                            & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__195__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__195__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__195__n;
    __Vtask_tb_a2o_game__DOT__settle__195__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__195__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__195__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__195__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__settle__196__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__196__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__196__n;
    __Vtask_tb_a2o_game__DOT__settle__196__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__196__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__196__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__196__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__197__what = "T8 EAST at right edge -> next page, focus held"s;
    __Vtask_tb_a2o_game__DOT__chk__197__cond = ((1U 
                                                 == (IData)(vlSelfRef.tb_a2o_game__DOT__page_idx)) 
                                                & (2U 
                                                   == (IData)(vlSelfRef.tb_a2o_game__DOT__gcell)));
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__197__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__197__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_game__DOT__dpad__198__b = 0U;
    vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b = __Vtask_tb_a2o_game__DOT__dpad__198__b;
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         79);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                                            | (0x0000ffffU 
                                               & ((IData)(1U) 
                                                  << 
                                                  (0x0000000fU 
                                                   & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))));
    __Vtask_tb_a2o_game__DOT__settle__199__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__199__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__199__n;
    __Vtask_tb_a2o_game__DOT__settle__199__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__199__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__199__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__199__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         80);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((~ ((IData)(1U) 
                                                << 
                                                (0x0000000fU 
                                                 & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))) 
                                            & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__200__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__200__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__200__n;
    __Vtask_tb_a2o_game__DOT__settle__200__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__200__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__200__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__200__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__settle__201__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__201__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__201__n;
    __Vtask_tb_a2o_game__DOT__settle__201__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__201__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__201__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__201__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__202__what = "T8 EAST -> page2"s;
    __Vtask_tb_a2o_game__DOT__chk__202__cond = (2U 
                                                == (IData)(vlSelfRef.tb_a2o_game__DOT__page_idx));
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__202__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__202__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_game__DOT__dpad__203__b = 0U;
    vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b = __Vtask_tb_a2o_game__DOT__dpad__203__b;
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         79);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                                            | (0x0000ffffU 
                                               & ((IData)(1U) 
                                                  << 
                                                  (0x0000000fU 
                                                   & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))));
    __Vtask_tb_a2o_game__DOT__settle__204__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__204__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__204__n;
    __Vtask_tb_a2o_game__DOT__settle__204__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__204__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__204__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__204__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         80);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((~ ((IData)(1U) 
                                                << 
                                                (0x0000000fU 
                                                 & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))) 
                                            & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__205__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__205__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__205__n;
    __Vtask_tb_a2o_game__DOT__settle__205__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__205__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__205__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__205__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__settle__206__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__206__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__206__n;
    __Vtask_tb_a2o_game__DOT__settle__206__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__206__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__206__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__206__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__207__what = "T8 EAST clamps at last page"s;
    __Vtask_tb_a2o_game__DOT__chk__207__cond = (2U 
                                                == (IData)(vlSelfRef.tb_a2o_game__DOT__page_idx));
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__207__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__207__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.tb_a2o_game__DOT__page_count = 1U;
    __Vtask_tb_a2o_game__DOT__settle__208__n = 0x0000000aU;
    __Vtask_tb_a2o_game__DOT__settle__208__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__208__n;
    __Vtask_tb_a2o_game__DOT__settle__208__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__208__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__208__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__208__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__209__what = "T9 single page clamped to page0"s;
    __Vtask_tb_a2o_game__DOT__chk__209__cond = (0U 
                                                == (IData)(vlSelfRef.tb_a2o_game__DOT__page_idx));
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__209__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__209__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_game__DOT__dpad__210__b = 0U;
    vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b = __Vtask_tb_a2o_game__DOT__dpad__210__b;
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         79);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                                            | (0x0000ffffU 
                                               & ((IData)(1U) 
                                                  << 
                                                  (0x0000000fU 
                                                   & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))));
    __Vtask_tb_a2o_game__DOT__settle__211__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__211__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__211__n;
    __Vtask_tb_a2o_game__DOT__settle__211__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__211__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__211__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__211__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         80);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((~ ((IData)(1U) 
                                                << 
                                                (0x0000000fU 
                                                 & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))) 
                                            & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__212__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__212__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__212__n;
    __Vtask_tb_a2o_game__DOT__settle__212__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__212__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__212__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__212__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__settle__213__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__213__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__213__n;
    __Vtask_tb_a2o_game__DOT__settle__213__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__213__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__213__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__213__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__214__what = "T9 EAST at edge wraps to row1, no page change"s;
    __Vtask_tb_a2o_game__DOT__chk__214__cond = (5U 
                                                == (IData)(vlSelfRef.tb_a2o_game__DOT__gcell));
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__214__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__214__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_game__DOT__dpad__215__b = 1U;
    vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b = __Vtask_tb_a2o_game__DOT__dpad__215__b;
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         79);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                                            | (0x0000ffffU 
                                               & ((IData)(1U) 
                                                  << 
                                                  (0x0000000fU 
                                                   & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))));
    __Vtask_tb_a2o_game__DOT__settle__216__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__216__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__216__n;
    __Vtask_tb_a2o_game__DOT__settle__216__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__216__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__216__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__216__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         80);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((~ ((IData)(1U) 
                                                << 
                                                (0x0000000fU 
                                                 & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))) 
                                            & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__217__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__217__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__217__n;
    __Vtask_tb_a2o_game__DOT__settle__217__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__217__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__217__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__217__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__settle__218__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__218__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__218__n;
    __Vtask_tb_a2o_game__DOT__settle__218__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__218__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__218__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__218__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__dpad__219__b = 1U;
    vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b = __Vtask_tb_a2o_game__DOT__dpad__219__b;
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         79);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                                            | (0x0000ffffU 
                                               & ((IData)(1U) 
                                                  << 
                                                  (0x0000000fU 
                                                   & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))));
    __Vtask_tb_a2o_game__DOT__settle__220__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__220__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__220__n;
    __Vtask_tb_a2o_game__DOT__settle__220__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__220__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__220__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__220__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         80);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((~ ((IData)(1U) 
                                                << 
                                                (0x0000000fU 
                                                 & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))) 
                                            & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__221__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__221__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__221__n;
    __Vtask_tb_a2o_game__DOT__settle__221__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__221__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__221__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__221__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__settle__222__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__222__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__222__n;
    __Vtask_tb_a2o_game__DOT__settle__222__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__222__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__222__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__222__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__223__what = "T9 WEST walks left within the grid"s;
    __Vtask_tb_a2o_game__DOT__chk__223__cond = (3U 
                                                == (IData)(vlSelfRef.tb_a2o_game__DOT__gcell));
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__223__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__223__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_game__DOT__dpad__224__b = 1U;
    vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b = __Vtask_tb_a2o_game__DOT__dpad__224__b;
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         79);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                                            | (0x0000ffffU 
                                               & ((IData)(1U) 
                                                  << 
                                                  (0x0000000fU 
                                                   & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))));
    __Vtask_tb_a2o_game__DOT__settle__225__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__225__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__225__n;
    __Vtask_tb_a2o_game__DOT__settle__225__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__225__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__225__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__225__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         80);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((~ ((IData)(1U) 
                                                << 
                                                (0x0000000fU 
                                                 & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))) 
                                            & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__226__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__226__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__226__n;
    __Vtask_tb_a2o_game__DOT__settle__226__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__226__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__226__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__226__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__settle__227__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__227__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__227__n;
    __Vtask_tb_a2o_game__DOT__settle__227__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__227__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__227__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__227__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__228__what = "T9 WEST at left edge wraps up, no page"s;
    __Vtask_tb_a2o_game__DOT__chk__228__cond = ((0U 
                                                 == (IData)(vlSelfRef.tb_a2o_game__DOT__gcell)) 
                                                & (0U 
                                                   == (IData)(vlSelfRef.tb_a2o_game__DOT__page_idx)));
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__228__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__228__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.tb_a2o_game__DOT__page_count = 2U;
    __Vtask_tb_a2o_game__DOT__settle__229__n = 0x0000000aU;
    __Vtask_tb_a2o_game__DOT__settle__229__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__229__n;
    __Vtask_tb_a2o_game__DOT__settle__229__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__229__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__229__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__229__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__dpad__230__b = 0U;
    vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b = __Vtask_tb_a2o_game__DOT__dpad__230__b;
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         79);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                                            | (0x0000ffffU 
                                               & ((IData)(1U) 
                                                  << 
                                                  (0x0000000fU 
                                                   & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))));
    __Vtask_tb_a2o_game__DOT__settle__231__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__231__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__231__n;
    __Vtask_tb_a2o_game__DOT__settle__231__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__231__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__231__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__231__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         80);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((~ ((IData)(1U) 
                                                << 
                                                (0x0000000fU 
                                                 & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))) 
                                            & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__232__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__232__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__232__n;
    __Vtask_tb_a2o_game__DOT__settle__232__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__232__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__232__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__232__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__settle__233__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__233__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__233__n;
    __Vtask_tb_a2o_game__DOT__settle__233__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__233__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__233__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__233__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__dpad__234__b = 0U;
    vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b = __Vtask_tb_a2o_game__DOT__dpad__234__b;
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         79);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                                            | (0x0000ffffU 
                                               & ((IData)(1U) 
                                                  << 
                                                  (0x0000000fU 
                                                   & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))));
    __Vtask_tb_a2o_game__DOT__settle__235__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__235__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__235__n;
    __Vtask_tb_a2o_game__DOT__settle__235__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__235__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__235__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__235__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         80);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((~ ((IData)(1U) 
                                                << 
                                                (0x0000000fU 
                                                 & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))) 
                                            & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__236__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__236__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__236__n;
    __Vtask_tb_a2o_game__DOT__settle__236__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__236__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__236__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__236__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__settle__237__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__237__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__237__n;
    __Vtask_tb_a2o_game__DOT__settle__237__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__237__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__237__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__237__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__dpad__238__b = 2U;
    vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b = __Vtask_tb_a2o_game__DOT__dpad__238__b;
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         79);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                                            | (0x0000ffffU 
                                               & ((IData)(1U) 
                                                  << 
                                                  (0x0000000fU 
                                                   & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))));
    __Vtask_tb_a2o_game__DOT__settle__239__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__239__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__239__n;
    __Vtask_tb_a2o_game__DOT__settle__239__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__239__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__239__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__239__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         80);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((~ ((IData)(1U) 
                                                << 
                                                (0x0000000fU 
                                                 & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))) 
                                            & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__240__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__240__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__240__n;
    __Vtask_tb_a2o_game__DOT__settle__240__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__240__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__240__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__240__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__settle__241__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__241__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__241__n;
    __Vtask_tb_a2o_game__DOT__settle__241__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__241__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__241__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__241__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__242__what = "T10 at cell5"s;
    __Vtask_tb_a2o_game__DOT__chk__242__cond = (5U 
                                                == (IData)(vlSelfRef.tb_a2o_game__DOT__gcell));
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__242__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__242__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.tb_a2o_game__DOT__cache_valid = 0U;
    __Vtask_tb_a2o_game__DOT__settle__243__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__243__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__243__n;
    __Vtask_tb_a2o_game__DOT__settle__243__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__243__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__243__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__243__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    vlSelfRef.tb_a2o_game__DOT__cmd_count_r = 3U;
    vlSelfRef.tb_a2o_game__DOT__cache_valid = 1U;
    __Vtask_tb_a2o_game__DOT__settle__244__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__244__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__244__n;
    __Vtask_tb_a2o_game__DOT__settle__244__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__244__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__244__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__244__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__245__what = "T10 focus clamped to last present cell (2)"s;
    __Vtask_tb_a2o_game__DOT__chk__245__cond = (2U 
                                                == (IData)(vlSelfRef.tb_a2o_game__DOT__gcell));
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__245__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__245__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_game__DOT__dpad__246__b = 0U;
    vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b = __Vtask_tb_a2o_game__DOT__dpad__246__b;
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         79);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                                            | (0x0000ffffU 
                                               & ((IData)(1U) 
                                                  << 
                                                  (0x0000000fU 
                                                   & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))));
    __Vtask_tb_a2o_game__DOT__settle__247__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__247__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__247__n;
    __Vtask_tb_a2o_game__DOT__settle__247__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__247__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__247__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__247__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         80);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((~ ((IData)(1U) 
                                                << 
                                                (0x0000000fU 
                                                 & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))) 
                                            & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__248__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__248__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__248__n;
    __Vtask_tb_a2o_game__DOT__settle__248__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__248__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__248__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__248__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__settle__249__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__249__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__249__n;
    __Vtask_tb_a2o_game__DOT__settle__249__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__249__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__249__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__249__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__250__what = "T10 EAST at edge -> short page"s;
    __Vtask_tb_a2o_game__DOT__chk__250__cond = (1U 
                                                == (IData)(vlSelfRef.tb_a2o_game__DOT__page_idx));
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__250__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__250__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__251__what = "T6 in game mode before eject"s;
    __Vtask_tb_a2o_game__DOT__chk__251__cond = vlSelfRef.tb_a2o_game__DOT__game_active;
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__251__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__251__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.tb_a2o_game__DOT__profile_valid = 0U;
    __Vtask_tb_a2o_game__DOT__settle__252__n = 0x0000000aU;
    __Vtask_tb_a2o_game__DOT__settle__252__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__252__n;
    __Vtask_tb_a2o_game__DOT__settle__252__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__252__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__252__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__252__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__253__what = "T6 eject force-exits the Game page"s;
    __Vtask_tb_a2o_game__DOT__chk__253__cond = (1U 
                                                & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__game_active)));
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__253__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__253__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__254__what = "T6 cursor lands on CMD"s;
    __Vtask_tb_a2o_game__DOT__chk__254__cond = ((0U 
                                                 == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_row)) 
                                                & (0x0eU 
                                                   == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_col)));
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__254__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__254__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         83);
    vlSelfRef.tb_a2o_game__DOT__joystick = (0x00000040U 
                                            | (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__256__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__256__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__256__n;
    __Vtask_tb_a2o_game__DOT__settle__256__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__256__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__256__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__256__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         84);
    vlSelfRef.tb_a2o_game__DOT__joystick = (0xffbfU 
                                            & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__257__n = 6U;
    __Vtask_tb_a2o_game__DOT__settle__257__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__257__n;
    __Vtask_tb_a2o_game__DOT__settle__257__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__257__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__257__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__257__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__settle__258__n = 5U;
    __Vtask_tb_a2o_game__DOT__settle__258__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__258__n;
    __Vtask_tb_a2o_game__DOT__settle__258__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__258__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__258__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__258__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         83);
    vlSelfRef.tb_a2o_game__DOT__joystick = (0x00000040U 
                                            | (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__260__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__260__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__260__n;
    __Vtask_tb_a2o_game__DOT__settle__260__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__260__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__260__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__260__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         84);
    vlSelfRef.tb_a2o_game__DOT__joystick = (0xffbfU 
                                            & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__261__n = 6U;
    __Vtask_tb_a2o_game__DOT__settle__261__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__261__n;
    __Vtask_tb_a2o_game__DOT__settle__261__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__261__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__261__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__261__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__settle__262__n = 5U;
    __Vtask_tb_a2o_game__DOT__settle__262__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__262__n;
    __Vtask_tb_a2o_game__DOT__settle__262__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__262__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__262__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__262__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__263__what = "T6 reopen with no profile lands on keyboard"s;
    __Vtask_tb_a2o_game__DOT__chk__263__cond = ((IData)(vlSelfRef.tb_a2o_game__DOT__active) 
                                                & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__game_active)));
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__263__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__263__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.tb_a2o_game__DOT__profile_valid = 1U;
    __Vtask_tb_a2o_game__DOT__settle__264__n = 5U;
    __Vtask_tb_a2o_game__DOT__settle__264__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__264__n;
    __Vtask_tb_a2o_game__DOT__settle__264__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__264__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__264__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__264__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         75);
    vlSelfRef.tb_a2o_game__DOT__joystick = (0x00000010U 
                                            | (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__267__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__267__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__267__n;
    __Vtask_tb_a2o_game__DOT__settle__267__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__267__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__267__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__267__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         76);
    vlSelfRef.tb_a2o_game__DOT__joystick = (0xffefU 
                                            & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__269__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__269__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__269__n;
    __Vtask_tb_a2o_game__DOT__settle__269__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__269__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__269__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__269__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__settle__270__n = 5U;
    __Vtask_tb_a2o_game__DOT__settle__270__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__270__n;
    __Vtask_tb_a2o_game__DOT__settle__270__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__270__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__270__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__270__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__271__what = "T11 on System page"s;
    __Vtask_tb_a2o_game__DOT__chk__271__cond = vlSelfRef.tb_a2o_game__DOT__commands_page;
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__271__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__271__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.tb_a2o_game__DOT__profile_valid = 0U;
    __Vtask_tb_a2o_game__DOT__settle__272__n = 5U;
    __Vtask_tb_a2o_game__DOT__settle__272__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__272__n;
    __Vtask_tb_a2o_game__DOT__settle__272__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__272__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__272__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__272__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__dpad__273__b = 2U;
    vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b = __Vtask_tb_a2o_game__DOT__dpad__273__b;
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         79);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                                            | (0x0000ffffU 
                                               & ((IData)(1U) 
                                                  << 
                                                  (0x0000000fU 
                                                   & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))));
    __Vtask_tb_a2o_game__DOT__settle__274__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__274__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__274__n;
    __Vtask_tb_a2o_game__DOT__settle__274__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__274__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__274__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__274__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         80);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((~ ((IData)(1U) 
                                                << 
                                                (0x0000000fU 
                                                 & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))) 
                                            & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__275__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__275__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__275__n;
    __Vtask_tb_a2o_game__DOT__settle__275__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__275__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__275__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__275__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__settle__276__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__276__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__276__n;
    __Vtask_tb_a2o_game__DOT__settle__276__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__276__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__276__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__276__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__277__what = "T12 no profile: System down is a no-op"s;
    __Vtask_tb_a2o_game__DOT__chk__277__cond = ((0U 
                                                 == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_row)) 
                                                & (0U 
                                                   == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_col)));
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__277__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__277__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_game__DOT__dpad__278__b = 0U;
    vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b = __Vtask_tb_a2o_game__DOT__dpad__278__b;
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         79);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                                            | (0x0000ffffU 
                                               & ((IData)(1U) 
                                                  << 
                                                  (0x0000000fU 
                                                   & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))));
    __Vtask_tb_a2o_game__DOT__settle__279__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__279__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__279__n;
    __Vtask_tb_a2o_game__DOT__settle__279__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__279__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__279__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__279__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         80);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((~ ((IData)(1U) 
                                                << 
                                                (0x0000000fU 
                                                 & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))) 
                                            & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__280__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__280__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__280__n;
    __Vtask_tb_a2o_game__DOT__settle__280__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__280__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__280__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__280__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__settle__281__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__281__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__281__n;
    __Vtask_tb_a2o_game__DOT__settle__281__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__281__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__281__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__281__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__282__what = "T12 no profile: System right works (row 0)"s;
    __Vtask_tb_a2o_game__DOT__chk__282__cond = (1U 
                                                == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_col));
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__282__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__282__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    vlSelfRef.tb_a2o_game__DOT__profile_valid = 1U;
    __Vtask_tb_a2o_game__DOT__settle__283__n = 5U;
    __Vtask_tb_a2o_game__DOT__settle__283__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__283__n;
    __Vtask_tb_a2o_game__DOT__settle__283__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__283__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__283__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__283__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__dpad__284__b = 2U;
    vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b = __Vtask_tb_a2o_game__DOT__dpad__284__b;
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         79);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                                            | (0x0000ffffU 
                                               & ((IData)(1U) 
                                                  << 
                                                  (0x0000000fU 
                                                   & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))));
    __Vtask_tb_a2o_game__DOT__settle__285__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__285__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__285__n;
    __Vtask_tb_a2o_game__DOT__settle__285__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__285__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__285__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__285__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         80);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((~ ((IData)(1U) 
                                                << 
                                                (0x0000000fU 
                                                 & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))) 
                                            & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__286__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__286__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__286__n;
    __Vtask_tb_a2o_game__DOT__settle__286__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__286__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__286__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__286__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__settle__287__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__287__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__287__n;
    __Vtask_tb_a2o_game__DOT__settle__287__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__287__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__287__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__287__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__288__what = "T12 profile: System down -> OVERLAY key (1,0)"s;
    __Vtask_tb_a2o_game__DOT__chk__288__cond = ((1U 
                                                 == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_row)) 
                                                & (0U 
                                                   == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_col)));
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__288__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__288__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_game__DOT__dpad__289__b = 3U;
    vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b = __Vtask_tb_a2o_game__DOT__dpad__289__b;
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         79);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                                            | (0x0000ffffU 
                                               & ((IData)(1U) 
                                                  << 
                                                  (0x0000000fU 
                                                   & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))));
    __Vtask_tb_a2o_game__DOT__settle__290__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__290__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__290__n;
    __Vtask_tb_a2o_game__DOT__settle__290__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__290__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__290__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__290__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         80);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((~ ((IData)(1U) 
                                                << 
                                                (0x0000000fU 
                                                 & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))) 
                                            & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__291__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__291__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__291__n;
    __Vtask_tb_a2o_game__DOT__settle__291__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__291__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__291__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__291__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__settle__292__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__292__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__292__n;
    __Vtask_tb_a2o_game__DOT__settle__292__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__292__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__292__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__292__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__293__what = "T12 System up -> back to row 0 (col 0)"s;
    __Vtask_tb_a2o_game__DOT__chk__293__cond = ((0U 
                                                 == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_row)) 
                                                & (0U 
                                                   == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_col)));
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__293__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__293__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_game__DOT__dpad__294__b = 2U;
    vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b = __Vtask_tb_a2o_game__DOT__dpad__294__b;
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         79);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                                            | (0x0000ffffU 
                                               & ((IData)(1U) 
                                                  << 
                                                  (0x0000000fU 
                                                   & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))));
    __Vtask_tb_a2o_game__DOT__settle__295__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__295__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__295__n;
    __Vtask_tb_a2o_game__DOT__settle__295__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__295__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__295__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__295__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         80);
    vlSelfRef.tb_a2o_game__DOT__joystick = ((~ ((IData)(1U) 
                                                << 
                                                (0x0000000fU 
                                                 & vlSelfRef.tb_a2o_game__DOT__dpad__Vstatic__b))) 
                                            & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__296__n = 4U;
    __Vtask_tb_a2o_game__DOT__settle__296__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__296__n;
    __Vtask_tb_a2o_game__DOT__settle__296__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__296__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__296__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__296__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__settle__297__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__297__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__297__n;
    __Vtask_tb_a2o_game__DOT__settle__297__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__297__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__297__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__297__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__298__what = "T12 back on OVERLAY key"s;
    __Vtask_tb_a2o_game__DOT__chk__298__cond = ((1U 
                                                 == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_row)) 
                                                & (0U 
                                                   == (IData)(vlSelfRef.tb_a2o_game__DOT__selected_col)));
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__298__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__298__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         75);
    vlSelfRef.tb_a2o_game__DOT__joystick = (0x00000010U 
                                            | (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__301__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__301__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__301__n;
    __Vtask_tb_a2o_game__DOT__settle__301__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__301__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__301__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__301__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    Vtb_a2o_game___024root____VbeforeTrig_h4359e6c6__0(vlSelf, 
                                                       "@(negedge tb_a2o_game.clk)");
    co_await vlSelfRef.__VtrigSched_h4359e6c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_a2o_game.clk)", 
                                                         "verilog/tb\\tb_a2o_game.sv", 
                                                         76);
    vlSelfRef.tb_a2o_game__DOT__joystick = (0xffefU 
                                            & (IData)(vlSelfRef.tb_a2o_game__DOT__joystick));
    __Vtask_tb_a2o_game__DOT__settle__303__n = 3U;
    __Vtask_tb_a2o_game__DOT__settle__303__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__303__n;
    __Vtask_tb_a2o_game__DOT__settle__303__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__303__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__303__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__303__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    __Vtask_tb_a2o_game__DOT__settle__304__n = 5U;
    __Vtask_tb_a2o_game__DOT__settle__304__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__304__n;
    __Vtask_tb_a2o_game__DOT__settle__304__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__304__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__304__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__304__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__305__what = "T11 OVERLAY fire -> Game page"s;
    __Vtask_tb_a2o_game__DOT__chk__305__cond = ((~ (IData)(vlSelfRef.tb_a2o_game__DOT__commands_page)) 
                                                & (IData)(vlSelfRef.tb_a2o_game__DOT__game_active));
    vlSelfRef.tb_a2o_game__DOT__ncheck = ((IData)(1U) 
                                          + vlSelfRef.tb_a2o_game__DOT__ncheck);
    if (VL_UNLIKELY(((1U & (~ (IData)(__Vtask_tb_a2o_game__DOT__chk__305__cond)))))) {
        vlSelfRef.tb_a2o_game__DOT__nfail = ((IData)(1U) 
                                             + vlSelfRef.tb_a2o_game__DOT__nfail);
        VL_WRITEF_NX("TB: FAIL %s (t=%0t)\n",3, 'T',-9
                     , 'S',&(vlSelfRef.__Vtask_tb_a2o_game__DOT__chk__305__what)
                     , '#',64,VL_TIME_UNITED_Q(1000));
    }
    __Vtask_tb_a2o_game__DOT__settle__306__n = 0x00000014U;
    __Vtask_tb_a2o_game__DOT__settle__306__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0U;
    tb_a2o_game__DOT__settle__Vstatic__n = __Vtask_tb_a2o_game__DOT__settle__306__n;
    __Vtask_tb_a2o_game__DOT__settle__306__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
        = tb_a2o_game__DOT__settle__Vstatic__n;
    while (VL_LTS_III(32, 0U, __Vtask_tb_a2o_game__DOT__settle__306__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_a2o_game___024root____VbeforeTrig_h4359e607__0(vlSelf, 
                                                           "@(posedge tb_a2o_game.clk)");
        co_await vlSelfRef.__VtrigSched_h4359e607__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_a2o_game.clk)", 
                                                             "verilog/tb\\tb_a2o_game.sv", 
                                                             74);
        __Vtask_tb_a2o_game__DOT__settle__306__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (__Vtask_tb_a2o_game__DOT__settle__306__tb_a2o_game__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         74);
    if ((0U == vlSelfRef.tb_a2o_game__DOT__nfail)) {
        VL_WRITEF_NX("TB: A2O-GAME PASS (nfail=%0d checks=%0d)\n",2
                     , '~',32,vlSelfRef.tb_a2o_game__DOT__nfail
                     , '~',32,vlSelfRef.tb_a2o_game__DOT__ncheck);
    } else {
        VL_WRITEF_NX("TB: A2O-GAME FAIL (nfail=%0d checks=%0d)\n",2
                     , '~',32,vlSelfRef.tb_a2o_game__DOT__nfail
                     , '~',32,vlSelfRef.tb_a2o_game__DOT__ncheck);
    }
    VL_FINISH_MT("verilog/tb\\tb_a2o_game.sv", 263, "");
    co_return;
}

VlCoroutine Vtb_a2o_game___024root___eval_initial__TOP__Vtiming__1(Vtb_a2o_game___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_game___024root___eval_initial__TOP__Vtiming__1\n"); );
    Vtb_a2o_game__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    co_await vlSelfRef.__VdlySched.delay(0x00000004a817c800ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_game.sv", 
                                         267);
    VL_WRITEF_NX("TB: A2O-GAME FAIL (watchdog)\n",0);
    VL_FINISH_MT("verilog/tb\\tb_a2o_game.sv", 269, "");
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
    CData/*6:0*/ __Vtask_tb_a2o_game__DOT__dut__DOT__press_virtual_key__309__code;
    __Vtask_tb_a2o_game__DOT__dut__DOT__press_virtual_key__309__code = 0;
    CData/*3:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__322__Vfuncout;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__322__Vfuncout = 0;
    CData/*2:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__322__row;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__322__row = 0;
    CData/*3:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_up_col__323__Vfuncout;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_up_col__323__Vfuncout = 0;
    CData/*2:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_up_col__323__row;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_up_col__323__row = 0;
    CData/*3:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_up_col__323__col;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_up_col__323__col = 0;
    CData/*3:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_down_col__324__Vfuncout;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_down_col__324__Vfuncout = 0;
    CData/*2:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_down_col__324__row;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_down_col__324__row = 0;
    CData/*3:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_down_col__324__col;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_down_col__324__col = 0;
    CData/*2:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__325__row;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__325__row = 0;
    CData/*2:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__326__row;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__326__row = 0;
    CData/*3:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__327__Vfuncout;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__327__Vfuncout = 0;
    CData/*2:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__327__row;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__327__row = 0;
    CData/*2:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__328__row;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__328__row = 0;
    CData/*3:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__329__Vfuncout;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__329__Vfuncout = 0;
    CData/*2:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__329__row;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__329__row = 0;
    CData/*0:0*/ __Vtask_tb_a2o_game__DOT__dut__DOT__activate_selected_key__331____VlefCall_0__is_letter;
    __Vtask_tb_a2o_game__DOT__dut__DOT__activate_selected_key__331____VlefCall_0__is_letter = 0;
    CData/*7:0*/ __Vtask_tb_a2o_game__DOT__dut__DOT__activate_selected_key__331__code;
    __Vtask_tb_a2o_game__DOT__dut__DOT__activate_selected_key__331__code = 0;
    CData/*7:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__Vfuncout;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__Vfuncout = 0;
    CData/*2:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__row;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__row = 0;
    CData/*3:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__col;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__col = 0;
    CData/*0:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__is_letter__333__Vfuncout;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__is_letter__333__Vfuncout = 0;
    CData/*7:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__is_letter__333__code;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__is_letter__333__code = 0;
    CData/*7:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__Vfuncout;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__Vfuncout = 0;
    CData/*2:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__row;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__row = 0;
    CData/*3:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__col;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__col = 0;
    CData/*7:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__Vfuncout;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__Vfuncout = 0;
    CData/*2:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__row;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__row = 0;
    CData/*3:0*/ __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__col;
    __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__col = 0;
    CData/*6:0*/ __Vtask_tb_a2o_game__DOT__dut__DOT__press_virtual_key__336__code;
    __Vtask_tb_a2o_game__DOT__dut__DOT__press_virtual_key__336__code = 0;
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
            __Vtask_tb_a2o_game__DOT__dut__DOT__press_virtual_key__309__code 
                = vlSelfRef.tb_a2o_game__DOT__a2o_key;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__virtual_event 
                = (1U & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__virtual_event)));
            vlSelfRef.__Vdly__tb_a2o_game__DOT__virtual_code 
                = __Vtask_tb_a2o_game__DOT__dut__DOT__press_virtual_key__309__code;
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
                __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__322__row 
                    = vlSelfRef.tb_a2o_game__DOT__selected_row;
                __Vtemp_1 = VL_MATCHMASKED_I(32, (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__322__row), Vtb_a2o_game__ConstPool__CONST_hb4617e49_0);
                __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__322__Vfuncout 
                    = Vtb_a2o_game__ConstPool__TABLE_hc4d32ac8_0
                    [__Vtemp_1];
                vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_col 
                    = __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__322__Vfuncout;
            } else if (((((IData)(vlSelfRef.tb_a2o_game__DOT__active) 
                          & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__commands_page))) 
                         & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_snap_due)) 
                        & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_up))) {
                __Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_up_col__323__col 
                    = vlSelfRef.tb_a2o_game__DOT__selected_col;
                __Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_up_col__323__row 
                    = vlSelfRef.tb_a2o_game__DOT__selected_row;
                __Vtemp_2 = VL_MATCHMASKED_I(32, (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_up_col__323__col), Vtb_a2o_game__ConstPool__CONST_h16553e74_0);
                __Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_up_col__323__Vfuncout 
                    = (((2U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_up_col__323__row)) 
                        & (0x0dU == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_up_col__323__col)))
                        ? 0x0eU : ((4U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_up_col__323__row))
                                    ? Vtb_a2o_game__ConstPool__TABLE_hc879ab93_0
                                   [__Vtemp_2] : (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_up_col__323__col)));
                vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_col 
                    = __Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_up_col__323__Vfuncout;
                vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_row = 0U;
            } else if (((((IData)(vlSelfRef.tb_a2o_game__DOT__active) 
                          & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__commands_page))) 
                         & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_snap_due)) 
                        & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_down))) {
                __Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_down_col__324__col 
                    = vlSelfRef.tb_a2o_game__DOT__selected_col;
                __Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_down_col__324__row 
                    = vlSelfRef.tb_a2o_game__DOT__selected_row;
                __Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_down_col__324__Vfuncout 
                    = ((4U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_down_col__324__row))
                        ? (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_down_col__324__col)
                        : ((((0U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_down_col__324__row)) 
                             & (0x0eU == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_down_col__324__col))) 
                            | ((2U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_down_col__324__row)) 
                               & (0x0dU == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_down_col__324__col))))
                            ? 8U : ((2U >= (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_down_col__324__col))
                                     ? (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_down_col__324__col)
                                     : ((7U >= (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_down_col__324__col))
                                         ? 2U : ((0x0bU 
                                                  >= (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_down_col__324__col))
                                                  ? 8U
                                                  : 7U)))));
                vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_col 
                    = __Vfunc_tb_a2o_game__DOT__dut__DOT__row_snap_down_col__324__Vfuncout;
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
                __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__325__row 
                    = vlSelfRef.tb_a2o_game__DOT__selected_row;
                __Vtemp_3 = VL_MATCHMASKED_I(32, (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__325__row), Vtb_a2o_game__ConstPool__CONST_hb4617e49_0);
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
                    __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__326__row 
                        = (7U & ((IData)(vlSelfRef.tb_a2o_game__DOT__selected_row) 
                                 - (IData)(1U)));
                    __Vtemp_4 = VL_MATCHMASKED_I(32, (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__326__row), Vtb_a2o_game__ConstPool__CONST_hb4617e49_0);
                    vlSelfRef.tb_a2o_game__DOT__dut__DOT____VlemCall_1__row_last_col 
                        = Vtb_a2o_game__ConstPool__TABLE_hc4d32ac8_0
                        [__Vtemp_4];
                    if (((IData)(vlSelfRef.tb_a2o_game__DOT__selected_col) 
                         > (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT____VlemCall_1__row_last_col))) {
                        __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__327__row 
                            = (7U & ((IData)(vlSelfRef.tb_a2o_game__DOT__selected_row) 
                                     - (IData)(1U)));
                        __Vtemp_5 = VL_MATCHMASKED_I(32, (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__327__row), Vtb_a2o_game__ConstPool__CONST_hb4617e49_0);
                        __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__327__Vfuncout 
                            = Vtb_a2o_game__ConstPool__TABLE_hc4d32ac8_0
                            [__Vtemp_5];
                        vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_col 
                            = __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__327__Vfuncout;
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
                    __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__328__row 
                        = (7U & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_game__DOT__selected_row)));
                    __Vtemp_6 = VL_MATCHMASKED_I(32, (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__328__row), Vtb_a2o_game__ConstPool__CONST_hb4617e49_0);
                    vlSelfRef.tb_a2o_game__DOT__dut__DOT____VlemCall_2__row_last_col 
                        = Vtb_a2o_game__ConstPool__TABLE_hc4d32ac8_0
                        [__Vtemp_6];
                    if (((IData)(vlSelfRef.tb_a2o_game__DOT__selected_col) 
                         > (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT____VlemCall_2__row_last_col))) {
                        __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__329__row 
                            = (7U & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_game__DOT__selected_row)));
                        __Vtemp_7 = VL_MATCHMASKED_I(32, (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__329__row), Vtb_a2o_game__ConstPool__CONST_hb4617e49_0);
                        __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__329__Vfuncout 
                            = Vtb_a2o_game__ConstPool__TABLE_hc4d32ac8_0
                            [__Vtemp_7];
                        vlSelfRef.__Vdly__tb_a2o_game__DOT__selected_col 
                            = __Vfunc_tb_a2o_game__DOT__dut__DOT__row_last_col__329__Vfuncout;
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
                        __Vtask_tb_a2o_game__DOT__dut__DOT__activate_selected_key__331__code = 0U;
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
                            __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__col 
                                = vlSelfRef.tb_a2o_game__DOT__selected_col;
                            __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__row 
                                = vlSelfRef.tb_a2o_game__DOT__selected_row;
                            __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__Vfuncout = 0U;
                            if ((0U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__row))) {
                                __Vtemp_8 = VL_MATCHMASKED_I(32, (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__col), Vtb_a2o_game__ConstPool__CONST_h868761d5_0);
                                __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__Vfuncout 
                                    = Vtb_a2o_game__ConstPool__TABLE_h2900d083_0
                                    [__Vtemp_8];
                            } else if ((1U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__row))) {
                                if (((((((((0U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__col)) 
                                           | (1U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__col))) 
                                          | (2U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__col))) 
                                         | (3U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__col))) 
                                        | (4U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__col))) 
                                       | (5U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__col))) 
                                      | (6U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__col))) 
                                     | (7U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__col)))) {
                                    __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__Vfuncout 
                                        = ((0U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__col))
                                            ? 9U : 
                                           ((1U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__col))
                                             ? 0x51U
                                             : ((2U 
                                                 == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__col))
                                                 ? 0x57U
                                                 : 
                                                ((3U 
                                                  == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__col))
                                                  ? 0x45U
                                                  : 
                                                 ((4U 
                                                   == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__col))
                                                   ? 0x52U
                                                   : 
                                                  ((5U 
                                                    == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__col))
                                                    ? 0x54U
                                                    : 
                                                   ((6U 
                                                     == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__col))
                                                     ? 0x59U
                                                     : 0x55U)))))));
                                } else if ((8U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__col))) {
                                    __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__Vfuncout = 0x49U;
                                } else if ((9U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__col))) {
                                    __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__Vfuncout = 0x4fU;
                                } else if ((0x0aU == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__col))) {
                                    __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__Vfuncout = 0x50U;
                                } else if ((0x0bU == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__col))) {
                                    __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__Vfuncout = 0x5bU;
                                } else if ((0x0cU == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__col))) {
                                    __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__Vfuncout = 0x5dU;
                                } else if ((0x0dU == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__col))) {
                                    __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__Vfuncout = 0x0dU;
                                }
                            } else if ((2U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__row))) {
                                __Vtemp_9 = VL_MATCHMASKED_I(32, (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__col), Vtb_a2o_game__ConstPool__CONST_ha43f0273_0);
                                __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__Vfuncout 
                                    = Vtb_a2o_game__ConstPool__TABLE_h94812359_0
                                    [__Vtemp_9];
                            } else if ((3U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__row))) {
                                __Vtemp_10 = VL_MATCHMASKED_I(32, (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__col), Vtb_a2o_game__ConstPool__CONST_h28073b5a_0);
                                __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__Vfuncout 
                                    = Vtb_a2o_game__ConstPool__TABLE_hec430cdd_0
                                    [__Vtemp_10];
                            } else if ((4U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__row))) {
                                __Vtemp_11 = VL_MATCHMASKED_I(32, (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__col), Vtb_a2o_game__ConstPool__CONST_h937b6e48_0);
                                __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__Vfuncout 
                                    = Vtb_a2o_game__ConstPool__TABLE_hc34f9b85_0
                                    [__Vtemp_11];
                            }
                            __Vtask_tb_a2o_game__DOT__dut__DOT__activate_selected_key__331__code 
                                = __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__332__Vfuncout;
                            __Vfunc_tb_a2o_game__DOT__dut__DOT__is_letter__333__code 
                                = __Vtask_tb_a2o_game__DOT__dut__DOT__activate_selected_key__331__code;
                            __Vfunc_tb_a2o_game__DOT__dut__DOT__is_letter__333__Vfuncout 
                                = ((0x41U <= (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__is_letter__333__code)) 
                                   & (0x5aU >= (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__is_letter__333__code)));
                            __Vtask_tb_a2o_game__DOT__dut__DOT__activate_selected_key__331____VlefCall_0__is_letter 
                                = __Vfunc_tb_a2o_game__DOT__dut__DOT__is_letter__333__Vfuncout;
                            if (__Vtask_tb_a2o_game__DOT__dut__DOT__activate_selected_key__331____VlefCall_0__is_letter) {
                                if ((1U & (~ ((IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__shift_active) 
                                              ^ (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__caps_latched))))) {
                                    __Vtask_tb_a2o_game__DOT__dut__DOT__activate_selected_key__331__code 
                                        = (0x000000ffU 
                                           & ((IData)(0x20U) 
                                              + (IData)(__Vtask_tb_a2o_game__DOT__dut__DOT__activate_selected_key__331__code)));
                                }
                            } else if (vlSelfRef.tb_a2o_game__DOT__dut__DOT__shift_active) {
                                __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__col 
                                    = vlSelfRef.tb_a2o_game__DOT__selected_col;
                                __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__row 
                                    = vlSelfRef.tb_a2o_game__DOT__selected_row;
                                __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__col 
                                    = __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__col;
                                __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__row 
                                    = __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__row;
                                __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__Vfuncout = 0U;
                                if ((0U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__row))) {
                                    __Vtemp_12 = VL_MATCHMASKED_I(32, (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__col), Vtb_a2o_game__ConstPool__CONST_h868761d5_0);
                                    __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__Vfuncout 
                                        = Vtb_a2o_game__ConstPool__TABLE_h2900d083_0
                                        [__Vtemp_12];
                                } else if ((1U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__row))) {
                                    if (((((((((0U 
                                                == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__col)) 
                                               | (1U 
                                                  == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__col))) 
                                              | (2U 
                                                 == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__col))) 
                                             | (3U 
                                                == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__col))) 
                                            | (4U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__col))) 
                                           | (5U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__col))) 
                                          | (6U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__col))) 
                                         | (7U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__col)))) {
                                        __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__Vfuncout 
                                            = ((0U 
                                                == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__col))
                                                ? 9U
                                                : (
                                                   (1U 
                                                    == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__col))
                                                    ? 0x51U
                                                    : 
                                                   ((2U 
                                                     == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__col))
                                                     ? 0x57U
                                                     : 
                                                    ((3U 
                                                      == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__col))
                                                      ? 0x45U
                                                      : 
                                                     ((4U 
                                                       == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__col))
                                                       ? 0x52U
                                                       : 
                                                      ((5U 
                                                        == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__col))
                                                        ? 0x54U
                                                        : 
                                                       ((6U 
                                                         == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__col))
                                                         ? 0x59U
                                                         : 0x55U)))))));
                                    } else if ((8U 
                                                == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__col))) {
                                        __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__Vfuncout = 0x49U;
                                    } else if ((9U 
                                                == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__col))) {
                                        __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__Vfuncout = 0x4fU;
                                    } else if ((0x0aU 
                                                == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__col))) {
                                        __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__Vfuncout = 0x50U;
                                    } else if ((0x0bU 
                                                == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__col))) {
                                        __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__Vfuncout = 0x5bU;
                                    } else if ((0x0cU 
                                                == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__col))) {
                                        __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__Vfuncout = 0x5dU;
                                    } else if ((0x0dU 
                                                == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__col))) {
                                        __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__Vfuncout = 0x0dU;
                                    }
                                } else if ((2U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__row))) {
                                    __Vtemp_13 = VL_MATCHMASKED_I(32, (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__col), Vtb_a2o_game__ConstPool__CONST_ha43f0273_0);
                                    __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__Vfuncout 
                                        = Vtb_a2o_game__ConstPool__TABLE_h94812359_0
                                        [__Vtemp_13];
                                } else if ((3U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__row))) {
                                    __Vtemp_14 = VL_MATCHMASKED_I(32, (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__col), Vtb_a2o_game__ConstPool__CONST_h28073b5a_0);
                                    __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__Vfuncout 
                                        = Vtb_a2o_game__ConstPool__TABLE_hec430cdd_0
                                        [__Vtemp_14];
                                } else if ((4U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__row))) {
                                    __Vtemp_15 = VL_MATCHMASKED_I(32, (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__col), Vtb_a2o_game__ConstPool__CONST_h937b6e48_0);
                                    __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__Vfuncout 
                                        = Vtb_a2o_game__ConstPool__TABLE_hc34f9b85_0
                                        [__Vtemp_15];
                                }
                                __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__Vfuncout 
                                    = __Vfunc_tb_a2o_game__DOT__dut__DOT__normal_code__335__Vfuncout;
                                if ((0U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__row))) {
                                    if (((((((((1U 
                                                == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__col)) 
                                               | (2U 
                                                  == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__col))) 
                                              | (3U 
                                                 == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__col))) 
                                             | (4U 
                                                == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__col))) 
                                            | (5U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__col))) 
                                           | (6U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__col))) 
                                          | (7U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__col))) 
                                         | (8U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__col)))) {
                                        __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__Vfuncout 
                                            = ((1U 
                                                == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__col))
                                                ? 0x21U
                                                : (
                                                   (2U 
                                                    == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__col))
                                                    ? 0x40U
                                                    : 
                                                   ((3U 
                                                     == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__col))
                                                     ? 0x23U
                                                     : 
                                                    ((4U 
                                                      == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__col))
                                                      ? 0x24U
                                                      : 
                                                     ((5U 
                                                       == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__col))
                                                       ? 0x25U
                                                       : 
                                                      ((6U 
                                                        == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__col))
                                                        ? 0x5eU
                                                        : 
                                                       ((7U 
                                                         == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__col))
                                                         ? 0x26U
                                                         : 0x2aU)))))));
                                    } else if ((9U 
                                                == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__col))) {
                                        __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__Vfuncout = 0x28U;
                                    } else if ((0x0aU 
                                                == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__col))) {
                                        __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__Vfuncout = 0x29U;
                                    } else if ((0x0bU 
                                                == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__col))) {
                                        __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__Vfuncout = 0x5fU;
                                    } else if ((0x0cU 
                                                == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__col))) {
                                        __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__Vfuncout = 0x2bU;
                                    }
                                } else if ((1U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__row))) {
                                    if ((0x0bU == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__col))) {
                                        __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__Vfuncout = 0x7bU;
                                    } else if ((0x0cU 
                                                == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__col))) {
                                        __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__Vfuncout = 0x7dU;
                                    }
                                } else if ((2U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__row))) {
                                    if ((0x0aU == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__col))) {
                                        __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__Vfuncout = 0x3aU;
                                    } else if ((0x0bU 
                                                == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__col))) {
                                        __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__Vfuncout = 0x22U;
                                    } else if ((0x0cU 
                                                == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__col))) {
                                        __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__Vfuncout = 0x7eU;
                                    }
                                } else if ((3U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__row))) {
                                    if ((1U == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__col))) {
                                        __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__Vfuncout = 0x7cU;
                                    } else if ((9U 
                                                == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__col))) {
                                        __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__Vfuncout = 0x3cU;
                                    } else if ((0x0aU 
                                                == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__col))) {
                                        __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__Vfuncout = 0x3eU;
                                    } else if ((0x0bU 
                                                == (IData)(__Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__col))) {
                                        __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__Vfuncout = 0x3fU;
                                    }
                                }
                                __Vtask_tb_a2o_game__DOT__dut__DOT__activate_selected_key__331__code 
                                    = __Vfunc_tb_a2o_game__DOT__dut__DOT__shifted_code__334__Vfuncout;
                            }
                            if (((IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__control_active) 
                                 & (0x40U <= (IData)(__Vtask_tb_a2o_game__DOT__dut__DOT__activate_selected_key__331__code)))) {
                                __Vtask_tb_a2o_game__DOT__dut__DOT__activate_selected_key__331__code 
                                    = (0x1fU & (IData)(__Vtask_tb_a2o_game__DOT__dut__DOT__activate_selected_key__331__code));
                            }
                            if ((0U != (IData)(__Vtask_tb_a2o_game__DOT__dut__DOT__activate_selected_key__331__code))) {
                                __Vtask_tb_a2o_game__DOT__dut__DOT__press_virtual_key__336__code 
                                    = (0x0000007fU 
                                       & (IData)(__Vtask_tb_a2o_game__DOT__dut__DOT__activate_selected_key__331__code));
                                vlSelfRef.__Vdly__tb_a2o_game__DOT__virtual_event 
                                    = (1U & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__virtual_event)));
                                vlSelfRef.__Vdly__tb_a2o_game__DOT__virtual_code 
                                    = __Vtask_tb_a2o_game__DOT__dut__DOT__press_virtual_key__336__code;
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
            if (vlSelfRef.tb_a2o_game__DOT__game__DOT__pending) {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__a2o_release = 1U;
                vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__pending = 0U;
            }
        }
        if ((((IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__saved_page) 
              >= (IData)(vlSelfRef.tb_a2o_game__DOT__page_count)) 
             & (0U != (IData)(vlSelfRef.tb_a2o_game__DOT__page_count)))) {
            vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__saved_page = 0U;
        }
        if (((~ (IData)(vlSelfRef.tb_a2o_game__DOT__cache_valid)) 
             & (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__pending))) {
            vlSelfRef.__Vdly__tb_a2o_game__DOT__a2o_release = 1U;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__pending = 0U;
        }
        vlSelfRef.__Vdly__tb_a2o_game__DOT__page_idx 
            = vlSelfRef.tb_a2o_game__DOT__game__DOT__saved_page;
        vlSelfRef.__Vdly__tb_a2o_game__DOT__on_cmd 
            = (0x0bU == (IData)(vlSelfRef.tb_a2o_game__DOT__gcell));
        if (vlSelfRef.tb_a2o_game__DOT__game_active) {
            vlSelfRef.__Vdly__tb_a2o_game__DOT__gcell 
                = (0x0000000fU & ((((IData)(vlSelfRef.tb_a2o_game__DOT__cache_valid) 
                                    & (9U > (IData)(vlSelfRef.tb_a2o_game__DOT__gcell))) 
                                   & ((IData)(vlSelfRef.tb_a2o_game__DOT__gcell) 
                                      >= (IData)(vlSelfRef.tb_a2o_game__DOT__cmd_count_r)))
                                   ? ((IData)(vlSelfRef.tb_a2o_game__DOT__cmd_count_r) 
                                      - (IData)(1U))
                                   : (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__ncell)));
            if (((((IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__multipage) 
                   & (IData)(vlSelfRef.tb_a2o_game__DOT__game_nav_left)) 
                  & (9U == (IData)(vlSelfRef.tb_a2o_game__DOT__gcell))) 
                 & (0U != (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__saved_page)))) {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__saved_page 
                    = (7U & ((IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__saved_page) 
                             - (IData)(1U)));
            }
            if (((((IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__multipage) 
                   & (IData)(vlSelfRef.tb_a2o_game__DOT__game_nav_right)) 
                  & (0x0aU == (IData)(vlSelfRef.tb_a2o_game__DOT__gcell))) 
                 & ((7U & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__saved_page))) 
                    < (7U & (IData)(vlSelfRef.tb_a2o_game__DOT__page_count))))) {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__saved_page 
                    = (7U & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__saved_page)));
            }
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
            if ((((((((IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__multipage) 
                      & (IData)(vlSelfRef.tb_a2o_game__DOT__cache_valid)) 
                     & (9U > (IData)(vlSelfRef.tb_a2o_game__DOT__gcell))) 
                    & ((IData)(vlSelfRef.tb_a2o_game__DOT__gcell) 
                       < (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__np))) 
                   & (IData)(vlSelfRef.tb_a2o_game__DOT__game_nav_right)) 
                  & (2U == (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__gcell_col))) 
                 & ((7U & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__saved_page))) 
                    < (7U & (IData)(vlSelfRef.tb_a2o_game__DOT__page_count))))) {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__saved_page 
                    = (7U & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__saved_page)));
            }
            if ((((IData)(vlSelfRef.tb_a2o_game__DOT__game_confirm_pressed) 
                  & (~ (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__pending))) 
                 & (IData)(vlSelfRef.tb_a2o_game__DOT__cache_valid))) {
                if ((0x0bU == (IData)(vlSelfRef.tb_a2o_game__DOT__gcell))) {
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__on_cmd = 1U;
                } else if (((9U > (IData)(vlSelfRef.tb_a2o_game__DOT__gcell)) 
                            & ((IData)(vlSelfRef.tb_a2o_game__DOT__gcell) 
                               < (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__np)))) {
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__a2o_key 
                        = (0x0000007fU & ((((0U == 
                                             (0x0000001fU 
                                              & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_4)))
                                             ? 0U : 
                                            (vlSelfRef.tb_a2o_game__DOT__cmd_key_b
                                             [(((IData)(6U) 
                                                + (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_4)) 
                                               >> 5U)] 
                                             << ((IData)(0x00000020U) 
                                                 - 
                                                 (0x0000001fU 
                                                  & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_4))))) 
                                           | (vlSelfRef.tb_a2o_game__DOT__cmd_key_b
                                              [((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_4) 
                                                >> 5U)] 
                                              >> (0x0000001fU 
                                                  & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_4)))) 
                                          & (- (IData)(
                                                       (0x47U 
                                                        >= (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_4))))));
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__a2o_press = 1U;
                    vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__pending = 1U;
                }
            }
            if ((((IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__joystick_fire_released) 
                  & (IData)(vlSelfRef.tb_a2o_game__DOT__game_active)) 
                 & (IData)(vlSelfRef.tb_a2o_game__DOT__game__DOT__pending))) {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__a2o_release = 1U;
                vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__pending = 0U;
            }
        } else {
            if (vlSelfRef.tb_a2o_game__DOT__game__DOT__pending) {
                vlSelfRef.__Vdly__tb_a2o_game__DOT__a2o_release = 1U;
                vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__pending = 0U;
            }
            vlSelfRef.__Vdly__tb_a2o_game__DOT__gcell = 0x0bU;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__on_cmd = 1U;
        }
    }
}

void Vtb_a2o_game___024root___act_comb__TOP__2(Vtb_a2o_game___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_game___024root___act_comb__TOP__2\n"); );
    Vtb_a2o_game__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_a2o_game__DOT__game_confirm_pressed 
        = ((IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__joystick_fire_pressed) 
           & (IData)(vlSelfRef.tb_a2o_game__DOT__game_active));
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__joystick_fire_released 
        = (1U & ((~ ((IData)(vlSelfRef.tb_a2o_game__DOT__joystick) 
                     >> 4U)) & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__joystick_buttons_d)));
    vlSelfRef.tb_a2o_game__DOT__game_nav_left = ((IData)(vlSelfRef.tb_a2o_game__DOT__game_active) 
                                                 & (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__navigation_left));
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
            vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__saved_page 
                = vlSelfRef.tb_a2o_game__DOT__game__DOT__saved_page;
            vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__have_profile 
                = vlSelfRef.tb_a2o_game__DOT__game__DOT__have_profile;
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
            vlSelfRef.__VdfgRegularize_h6e95ff9d_0_2 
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
    vlSelfRef.tb_a2o_game__DOT__game__DOT__saved_page 
        = vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__saved_page;
    vlSelfRef.tb_a2o_game__DOT__game__DOT__have_profile 
        = vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__have_profile;
    vlSelfRef.tb_a2o_game__DOT__a2o_key = vlSelfRef.__Vdly__tb_a2o_game__DOT__a2o_key;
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
    vlSelfRef.tb_a2o_game__DOT__game__DOT__np = vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__np;
    vlSelfRef.tb_a2o_game__DOT__game__DOT__multipage 
        = vlSelfRef.__Vdly__tb_a2o_game__DOT__game__DOT__multipage;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_repeat_active 
        = vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__back_repeat_active;
    vlSelfRef.tb_a2o_game__DOT__gcell = vlSelfRef.__Vdly__tb_a2o_game__DOT__gcell;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__joystick_buttons_d 
        = vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__joystick_buttons_d;
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_hold_elapsed_ms 
        = vlSelfRef.__Vdly__tb_a2o_game__DOT__dut__DOT__back_hold_elapsed_ms;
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
    vlSelfRef.tb_a2o_game__DOT__game__DOT__gcell_col 
        = (0x0000000fU & VL_MODDIV_III(4, (IData)(vlSelfRef.tb_a2o_game__DOT__gcell), (IData)(3U)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_4 = (((IData)(vlSelfRef.tb_a2o_game__DOT__gcell) 
                                                 & (- (IData)(
                                                              (9U 
                                                               > (IData)(vlSelfRef.tb_a2o_game__DOT__gcell))))) 
                                                << 3U);
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__next_back_hold_elapsed_ms 
        = ((IData)(1U) + vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_hold_elapsed_ms);
    vlSelfRef.tb_a2o_game__DOT__dut__DOT__effective_back_repeat_stage 
        = (3U & (((0x00000384U <= ((IData)(1U) + vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_hold_elapsed_ms))
                   ? 2U : (IData)(vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_repeat_stage)) 
                 | (- (IData)((0x00000640U <= ((IData)(1U) 
                                               + vlSelfRef.tb_a2o_game__DOT__dut__DOT__back_hold_elapsed_ms))))));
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
