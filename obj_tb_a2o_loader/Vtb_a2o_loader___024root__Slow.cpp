// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_a2o_loader.h for the primary calling header

#include "Vtb_a2o_loader__pch.h"

// Parameter definitions for Vtb_a2o_loader___024root
constexpr VlUnpacked<SData/*9:0*/, 1> Vtb_a2o_loader___024root::tb_a2o_loader__DOT__DUNGEON_PGS;
constexpr VlUnpacked<SData/*9:0*/, 1> Vtb_a2o_loader___024root::tb_a2o_loader__DOT__DUNGEON_PGL;
constexpr VlUnpacked<CData/*3:0*/, 1> Vtb_a2o_loader___024root::tb_a2o_loader__DOT__DUNGEON_PGC;
constexpr VlUnpacked<CData/*6:0*/, 6> Vtb_a2o_loader___024root::tb_a2o_loader__DOT__DUNGEON_KEY;
constexpr VlUnpacked<SData/*9:0*/, 6> Vtb_a2o_loader___024root::tb_a2o_loader__DOT__DUNGEON_OFF;
constexpr VlUnpacked<CData/*4:0*/, 6> Vtb_a2o_loader___024root::tb_a2o_loader__DOT__DUNGEON_LEN;
constexpr VlUnpacked<SData/*9:0*/, 4> Vtb_a2o_loader___024root::tb_a2o_loader__DOT__ULTIMA1_PGS;
constexpr VlUnpacked<SData/*9:0*/, 4> Vtb_a2o_loader___024root::tb_a2o_loader__DOT__ULTIMA1_PGL;
constexpr VlUnpacked<CData/*3:0*/, 4> Vtb_a2o_loader___024root::tb_a2o_loader__DOT__ULTIMA1_PGC;
constexpr VlUnpacked<CData/*6:0*/, 21> Vtb_a2o_loader___024root::tb_a2o_loader__DOT__ULTIMA1_KEY;
constexpr VlUnpacked<SData/*9:0*/, 21> Vtb_a2o_loader___024root::tb_a2o_loader__DOT__ULTIMA1_OFF;
constexpr VlUnpacked<CData/*4:0*/, 21> Vtb_a2o_loader___024root::tb_a2o_loader__DOT__ULTIMA1_LEN;
constexpr VlUnpacked<SData/*9:0*/, 8> Vtb_a2o_loader___024root::tb_a2o_loader__DOT__MAXCNT_PGS;
constexpr VlUnpacked<SData/*9:0*/, 8> Vtb_a2o_loader___024root::tb_a2o_loader__DOT__MAXCNT_PGL;
constexpr VlUnpacked<CData/*3:0*/, 8> Vtb_a2o_loader___024root::tb_a2o_loader__DOT__MAXCNT_PGC;
constexpr VlUnpacked<CData/*6:0*/, 72> Vtb_a2o_loader___024root::tb_a2o_loader__DOT__MAXCNT_KEY;
constexpr VlUnpacked<SData/*9:0*/, 72> Vtb_a2o_loader___024root::tb_a2o_loader__DOT__MAXCNT_OFF;
constexpr VlUnpacked<CData/*4:0*/, 72> Vtb_a2o_loader___024root::tb_a2o_loader__DOT__MAXCNT_LEN;
constexpr VlUnpacked<SData/*9:0*/, 4> Vtb_a2o_loader___024root::tb_a2o_loader__DOT__MAXSTR_PGS;
constexpr VlUnpacked<SData/*9:0*/, 4> Vtb_a2o_loader___024root::tb_a2o_loader__DOT__MAXSTR_PGL;
constexpr VlUnpacked<CData/*3:0*/, 4> Vtb_a2o_loader___024root::tb_a2o_loader__DOT__MAXSTR_PGC;
constexpr VlUnpacked<CData/*6:0*/, 20> Vtb_a2o_loader___024root::tb_a2o_loader__DOT__MAXSTR_KEY;
constexpr VlUnpacked<SData/*9:0*/, 20> Vtb_a2o_loader___024root::tb_a2o_loader__DOT__MAXSTR_OFF;
constexpr VlUnpacked<CData/*4:0*/, 20> Vtb_a2o_loader___024root::tb_a2o_loader__DOT__MAXSTR_LEN;
constexpr VlUnpacked<SData/*9:0*/, 3> Vtb_a2o_loader___024root::tb_a2o_loader__DOT__EXACT512_PGS;
constexpr VlUnpacked<SData/*9:0*/, 3> Vtb_a2o_loader___024root::tb_a2o_loader__DOT__EXACT512_PGL;
constexpr VlUnpacked<CData/*3:0*/, 3> Vtb_a2o_loader___024root::tb_a2o_loader__DOT__EXACT512_PGC;
constexpr VlUnpacked<CData/*6:0*/, 24> Vtb_a2o_loader___024root::tb_a2o_loader__DOT__EXACT512_KEY;
constexpr VlUnpacked<SData/*9:0*/, 24> Vtb_a2o_loader___024root::tb_a2o_loader__DOT__EXACT512_OFF;
constexpr VlUnpacked<CData/*4:0*/, 24> Vtb_a2o_loader___024root::tb_a2o_loader__DOT__EXACT512_LEN;
constexpr VlUnpacked<SData/*9:0*/, 2> Vtb_a2o_loader___024root::tb_a2o_loader__DOT__REGR_PGS;
constexpr VlUnpacked<SData/*9:0*/, 2> Vtb_a2o_loader___024root::tb_a2o_loader__DOT__REGR_PGL;
constexpr VlUnpacked<CData/*3:0*/, 2> Vtb_a2o_loader___024root::tb_a2o_loader__DOT__REGR_PGC;
constexpr VlUnpacked<CData/*6:0*/, 11> Vtb_a2o_loader___024root::tb_a2o_loader__DOT__REGR_KEY;
constexpr VlUnpacked<SData/*9:0*/, 11> Vtb_a2o_loader___024root::tb_a2o_loader__DOT__REGR_OFF;
constexpr VlUnpacked<CData/*4:0*/, 11> Vtb_a2o_loader___024root::tb_a2o_loader__DOT__REGR_LEN;


void Vtb_a2o_loader___024root___ctor_var_reset(Vtb_a2o_loader___024root* vlSelf);

Vtb_a2o_loader___024root::Vtb_a2o_loader___024root(Vtb_a2o_loader__Syms* symsp, const char* namep)
    : __VdlySched{*symsp->_vm_contextp__}
 {
    vlSymsp = symsp;
    vlNamep = strdup(namep);
    // Reset structure values
    Vtb_a2o_loader___024root___ctor_var_reset(this);
}

void Vtb_a2o_loader___024root::__Vconfigure(bool first) {
    (void)first;  // Prevent unused variable warning
}

Vtb_a2o_loader___024root::~Vtb_a2o_loader___024root() {
    VL_DO_DANGLING(std::free(const_cast<char*>(vlNamep)), vlNamep);
}
