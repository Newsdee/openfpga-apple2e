// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_a2o_visual.h for the primary calling header

#include "Vtb_a2o_visual__pch.h"

void Vtb_a2o_visual___024root___timing_ready(Vtb_a2o_visual___024root* vlSelf);

VL_ATTR_COLD void Vtb_a2o_visual___024root___eval_static(Vtb_a2o_visual___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_visual___024root___eval_static\n"); );
    Vtb_a2o_visual__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    {
        // Inlined CFunc: _eval_static__TOP
        vlSelfRef.tb_a2o_visual__DOT__clk = 0U;
        vlSelfRef.tb_a2o_visual__DOT__reset = 1U;
        vlSelfRef.tb_a2o_visual__DOT__commands_page = 0U;
        vlSelfRef.tb_a2o_visual__DOT__selected_row = 0U;
        vlSelfRef.tb_a2o_visual__DOT__selected_col = 0U;
        vlSelfRef.tb_a2o_visual__DOT__transparency = 0U;
        vlSelfRef.tb_a2o_visual__DOT__hblank = 1U;
        vlSelfRef.tb_a2o_visual__DOT__vblank = 1U;
        vlSelfRef.tb_a2o_visual__DOT__game_page = 1U;
        vlSelfRef.tb_a2o_visual__DOT__game_cell = 0U;
        vlSelfRef.tb_a2o_visual__DOT__game_cmd_count = 6U;
        vlSelfRef.tb_a2o_visual__DOT__nfail = 0U;
        vlSelfRef.tb_a2o_visual__DOT__ncheck = 0U;
        vlSelfRef.tb_a2o_visual__DOT__unnamedblk1__DOT__nink = 0U;
        vlSelfRef.tb_a2o_visual__DOT__unnamedblk1__DOT__nbadge = 0U;
        vlSelfRef.tb_a2o_visual__DOT__unnamedblk2__DOT__nbad = 0U;
        vlSelfRef.tb_a2o_visual__DOT__unnamedblk3__DOT__nink = 0U;
        vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x = 0U;
        vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y = 0U;
        vlSelfRef.tb_a2o_visual__DOT__dut__DOT__hblank_d = 1U;
    }
    vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_visual__DOT__clk__0 = 0U;
    Vtb_a2o_visual___024root___timing_ready(vlSelf);
    do {
        vlSelfRef.__VactTriggeredAcc[vlSelfRef.__Vi] 
            = vlSelfRef.__VactTriggered[vlSelfRef.__Vi];
        vlSelfRef.__Vi = ((IData)(1U) + vlSelfRef.__Vi);
    } while ((1U >= vlSelfRef.__Vi));
}

extern const VlWide<36>/*1151:0*/ Vtb_a2o_visual__ConstPool__CONST_hb029ca01_0;

VL_ATTR_COLD void Vtb_a2o_visual___024root___eval_initial__TOP(Vtb_a2o_visual___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_visual___024root___eval_initial__TOP\n"); );
    Vtb_a2o_visual__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_a2o_visual__DOT__game_name_b[0U] = 0U;
    vlSelfRef.tb_a2o_visual__DOT__game_name_b[1U] = 0U;
    vlSelfRef.tb_a2o_visual__DOT__game_name_b[2U] = 0U;
    vlSelfRef.tb_a2o_visual__DOT__game_name_b[3U] = 0U;
    vlSelfRef.tb_a2o_visual__DOT__game_name_b[0U] = 0x676e7544U;
    vlSelfRef.tb_a2o_visual__DOT__game_name_b[1U] = 
        (0x006e6f65U | (0xff000000U & vlSelfRef.tb_a2o_visual__DOT__game_name_b[1U]));
    vlSelfRef.tb_a2o_visual__DOT__game_cmd_key_b[0U] = 0U;
    vlSelfRef.tb_a2o_visual__DOT__game_cmd_key_b[1U] = 0U;
    vlSelfRef.tb_a2o_visual__DOT__game_cmd_key_b[2U] = 0U;
    vlSelfRef.tb_a2o_visual__DOT__game_cmd_key2_b[0U] = 0U;
    vlSelfRef.tb_a2o_visual__DOT__game_cmd_key2_b[1U] = 0U;
    vlSelfRef.tb_a2o_visual__DOT__game_cmd_key2_b[2U] = 0U;
    vlSelfRef.tb_a2o_visual__DOT__game_cmd_key_b[0U] = 0x41494f4bU;
    vlSelfRef.tb_a2o_visual__DOT__game_cmd_key_b[1U] 
        = (0x00004355U | (0xffff0000U & vlSelfRef.tb_a2o_visual__DOT__game_cmd_key_b[1U]));
    vlSelfRef.tb_a2o_visual__DOT__game_cmd_len_b = 0ULL;
    vlSelfRef.tb_a2o_visual__DOT__game_cmd_len_b = 
        (0x0000000014c3196cULL | (0x00001fffc0000000ULL 
                                  & vlSelfRef.tb_a2o_visual__DOT__game_cmd_len_b));
    VL_ASSIGN_W(1152, vlSelfRef.tb_a2o_visual__DOT__game_cmd_lbl_b, Vtb_a2o_visual__ConstPool__CONST_hb029ca01_0);
    vlSelfRef.tb_a2o_visual__DOT__game_cmd_lbl_b[0U] = 0x6d696c43U;
    vlSelfRef.tb_a2o_visual__DOT__game_cmd_lbl_b[1U] = 0x616c2062U;
    vlSelfRef.tb_a2o_visual__DOT__game_cmd_lbl_b[2U] = 0x72656464U;
    vlSelfRef.tb_a2o_visual__DOT__game_cmd_lbl_b[4U] = 0x6e65704fU;
    vlSelfRef.tb_a2o_visual__DOT__game_cmd_lbl_b[5U] = 0x666f6320U;
    vlSelfRef.tb_a2o_visual__DOT__game_cmd_lbl_b[6U] 
        = (0x006e6966U | (0xff000000U & vlSelfRef.tb_a2o_visual__DOT__game_cmd_lbl_b[6U]));
    vlSelfRef.tb_a2o_visual__DOT__game_cmd_lbl_b[8U] = 0x72616553U;
    vlSelfRef.tb_a2o_visual__DOT__game_cmd_lbl_b[9U] 
        = (0x00006863U | (0xffff0000U & vlSelfRef.tb_a2o_visual__DOT__game_cmd_lbl_b[9U]));
    vlSelfRef.tb_a2o_visual__DOT__game_cmd_lbl_b[12U] = 0x61747441U;
    vlSelfRef.tb_a2o_visual__DOT__game_cmd_lbl_b[13U] 
        = (0x00006b63U | (0xffff0000U & vlSelfRef.tb_a2o_visual__DOT__game_cmd_lbl_b[13U]));
    vlSelfRef.tb_a2o_visual__DOT__game_cmd_lbl_b[16U] = 0x6f6c6e55U;
    vlSelfRef.tb_a2o_visual__DOT__game_cmd_lbl_b[17U] = 0x63206b63U;
    vlSelfRef.tb_a2o_visual__DOT__game_cmd_lbl_b[18U] = 0x74736568U;
    vlSelfRef.tb_a2o_visual__DOT__game_cmd_lbl_b[20U] = 0x74736143U;
    vlSelfRef.tb_a2o_visual__DOT__game_cmd_lbl_b[21U] = 0x65707320U;
    vlSelfRef.tb_a2o_visual__DOT__game_cmd_lbl_b[22U] 
        = (0x00006c6cU | (0xffff0000U & vlSelfRef.tb_a2o_visual__DOT__game_cmd_lbl_b[22U]));
    VL_READMEM_N(true, 8, 8192, 0, "rtl/roms/video2.hex"s
                 ,  &(vlSelfRef.tb_a2o_visual__DOT__u_font__DOT__font_rom)
                 , 0, ~0ULL);
}

VL_ATTR_COLD void Vtb_a2o_visual___024root___eval_final(Vtb_a2o_visual___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_visual___024root___eval_final\n"); );
    Vtb_a2o_visual__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_a2o_visual___024root___dump_triggers__stl(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Vtb_a2o_visual___024root___eval_phase__stl(Vtb_a2o_visual___024root* vlSelf);

VL_ATTR_COLD void Vtb_a2o_visual___024root___eval_settle(Vtb_a2o_visual___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_visual___024root___eval_settle\n"); );
    Vtb_a2o_visual__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ __VstlIterCount;
    // Body
    __VstlIterCount = 0U;
    vlSelfRef.__VstlFirstIteration = 1U;
    do {
        if (VL_UNLIKELY(((0x00002710U < __VstlIterCount)))) {
#ifdef VL_DEBUG
            Vtb_a2o_visual___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
#endif
            VL_FATAL_MT("verilog/tb\\tb_a2o_visual.sv", 47, "", "DIDNOTCONVERGE: Settle region did not converge after '--converge-limit' of 10000 tries");
        }
        __VstlIterCount = ((IData)(1U) + __VstlIterCount);
        vlSelfRef.__VstlPhaseResult = Vtb_a2o_visual___024root___eval_phase__stl(vlSelf);
        vlSelfRef.__VstlFirstIteration = 0U;
    } while (vlSelfRef.__VstlPhaseResult);
}

VL_ATTR_COLD bool Vtb_a2o_visual___024root___trigger_anySet__stl(const VlUnpacked<QData/*63:0*/, 1> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_a2o_visual___024root___dump_triggers__stl(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_visual___024root___dump_triggers__stl\n"); );
    // Body
    if ((1U & (~ (IData)(Vtb_a2o_visual___024root___trigger_anySet__stl(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: Internal 'stl' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD bool Vtb_a2o_visual___024root___trigger_anySet__stl(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_visual___024root___trigger_anySet__stl\n"); );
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

extern const VlWide<26>/*831:0*/ Vtb_a2o_visual__ConstPool__CONST_ha43f0273_0;
extern const VlWide<24>/*767:0*/ Vtb_a2o_visual__ConstPool__CONST_h28073b5a_0;
extern const VlUnpacked<CData/*7:0*/, 13> Vtb_a2o_visual__ConstPool__TABLE_hd9278b68_0;
extern const VlUnpacked<CData/*7:0*/, 13> Vtb_a2o_visual__ConstPool__TABLE_h56d09cf6_0;
extern const VlUnpacked<CData/*7:0*/, 13> Vtb_a2o_visual__ConstPool__TABLE_h94812359_0;
extern const VlUnpacked<CData/*7:0*/, 12> Vtb_a2o_visual__ConstPool__TABLE_hec430cdd_0;
extern const VlWide<8>/*255:0*/ Vtb_a2o_visual__ConstPool__CONST_hcad9ca82_0;
extern const VlWide<16>/*511:0*/ Vtb_a2o_visual__ConstPool__CONST_hae712211_0;
extern const VlWide<10>/*319:0*/ Vtb_a2o_visual__ConstPool__CONST_hb4617e49_0;
extern const VlWide<10>/*319:0*/ Vtb_a2o_visual__ConstPool__CONST_h4e0cf568_0;
extern const VlUnpacked<CData/*7:0*/, 8> Vtb_a2o_visual__ConstPool__TABLE_hcc0e056a_0;
extern const VlUnpacked<CData/*7:0*/, 4> Vtb_a2o_visual__ConstPool__TABLE_h377dfdb7_0;
extern const VlUnpacked<CData/*7:0*/, 4> Vtb_a2o_visual__ConstPool__TABLE_h3c2d2cfc_0;
extern const VlUnpacked<CData/*7:0*/, 4> Vtb_a2o_visual__ConstPool__TABLE_h4ab47f75_0;
extern const VlUnpacked<CData/*7:0*/, 4> Vtb_a2o_visual__ConstPool__TABLE_he7a41c67_0;
extern const VlUnpacked<CData/*7:0*/, 4> Vtb_a2o_visual__ConstPool__TABLE_h017e8601_0;
extern const VlUnpacked<CData/*7:0*/, 5> Vtb_a2o_visual__ConstPool__TABLE_h65facfda_0;
extern const VlUnpacked<CData/*7:0*/, 4> Vtb_a2o_visual__ConstPool__TABLE_hd44c1dd2_0;
extern const VlUnpacked<CData/*7:0*/, 5> Vtb_a2o_visual__ConstPool__TABLE_h0f510cdb_0;
extern const VlWide<20>/*639:0*/ Vtb_a2o_visual__ConstPool__CONST_h0c7e2d64_0;
extern const VlWide<16>/*511:0*/ Vtb_a2o_visual__ConstPool__CONST_h56f7134d_0;
extern const VlUnpacked<SData/*9:0*/, 10> Vtb_a2o_visual__ConstPool__TABLE_h5a464ada_0;
extern const VlUnpacked<IData/*23:0*/, 8> Vtb_a2o_visual__ConstPool__TABLE_hcae29695_0;

VL_ATTR_COLD void Vtb_a2o_visual___024root___stl_sequent__TOP__0(Vtb_a2o_visual___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_visual___024root___stl_sequent__TOP__0\n"); );
    Vtb_a2o_visual__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*2:0*/ tb_a2o_visual__DOT__dut__DOT__pixel_row;
    tb_a2o_visual__DOT__dut__DOT__pixel_row = 0;
    CData/*3:0*/ tb_a2o_visual__DOT__dut__DOT__pixel_col;
    tb_a2o_visual__DOT__dut__DOT__pixel_col = 0;
    CData/*3:0*/ __VdfgRegularize_h6e95ff9d_0_0;
    __VdfgRegularize_h6e95ff9d_0_0 = 0;
    CData/*7:0*/ __VdfgRegularize_h6e95ff9d_0_4;
    __VdfgRegularize_h6e95ff9d_0_4 = 0;
    SData/*9:0*/ __VdfgRegularize_h6e95ff9d_0_7;
    __VdfgRegularize_h6e95ff9d_0_7 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_22;
    __VdfgRegularize_h6e95ff9d_0_22 = 0;
    CData/*2:0*/ __VdfgRegularize_h6e95ff9d_0_24;
    __VdfgRegularize_h6e95ff9d_0_24 = 0;
    IData/*23:0*/ __VdfgRegularize_h6e95ff9d_0_25;
    __VdfgRegularize_h6e95ff9d_0_25 = 0;
    IData/*31:0*/ __VdfgRegularize_h6e95ff9d_0_34;
    __VdfgRegularize_h6e95ff9d_0_34 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_37;
    __VdfgRegularize_h6e95ff9d_0_37 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_68;
    __VdfgRegularize_h6e95ff9d_0_68 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_69;
    __VdfgRegularize_h6e95ff9d_0_69 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_70;
    __VdfgRegularize_h6e95ff9d_0_70 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_71;
    __VdfgRegularize_h6e95ff9d_0_71 = 0;
    SData/*9:0*/ __VdfgRegularize_h6e95ff9d_0_72;
    __VdfgRegularize_h6e95ff9d_0_72 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_73;
    __VdfgRegularize_h6e95ff9d_0_73 = 0;
    CData/*2:0*/ __VdfgRegularize_h6e95ff9d_0_74;
    __VdfgRegularize_h6e95ff9d_0_74 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_79;
    __VdfgRegularize_h6e95ff9d_0_79 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_92;
    __VdfgRegularize_h6e95ff9d_0_92 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_93;
    __VdfgRegularize_h6e95ff9d_0_93 = 0;
    SData/*8:0*/ __VdfgRegularize_h6e95ff9d_0_95;
    __VdfgRegularize_h6e95ff9d_0_95 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_96;
    __VdfgRegularize_h6e95ff9d_0_96 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_97;
    __VdfgRegularize_h6e95ff9d_0_97 = 0;
    IData/*31:0*/ __VdfgRegularize_h6e95ff9d_0_98;
    __VdfgRegularize_h6e95ff9d_0_98 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_99;
    __VdfgRegularize_h6e95ff9d_0_99 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_100;
    __VdfgRegularize_h6e95ff9d_0_100 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_101;
    __VdfgRegularize_h6e95ff9d_0_101 = 0;
    CData/*3:0*/ __VdfgRegularize_h6e95ff9d_0_107;
    __VdfgRegularize_h6e95ff9d_0_107 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_114;
    __VdfgRegularize_h6e95ff9d_0_114 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_116;
    __VdfgRegularize_h6e95ff9d_0_116 = 0;
    CData/*3:0*/ __VdfgRegularize_h6e95ff9d_0_118;
    __VdfgRegularize_h6e95ff9d_0_118 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_119;
    __VdfgRegularize_h6e95ff9d_0_119 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_120;
    __VdfgRegularize_h6e95ff9d_0_120 = 0;
    CData/*2:0*/ __VdfgRegularize_h6e95ff9d_0_121;
    __VdfgRegularize_h6e95ff9d_0_121 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_122;
    __VdfgRegularize_h6e95ff9d_0_122 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_123;
    __VdfgRegularize_h6e95ff9d_0_123 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_126;
    __VdfgRegularize_h6e95ff9d_0_126 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_143;
    __VdfgRegularize_h6e95ff9d_0_143 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_163;
    __VdfgRegularize_h6e95ff9d_0_163 = 0;
    SData/*9:0*/ __VdfgRegularize_h6e95ff9d_0_164;
    __VdfgRegularize_h6e95ff9d_0_164 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_165;
    __VdfgRegularize_h6e95ff9d_0_165 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_166;
    __VdfgRegularize_h6e95ff9d_0_166 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_167;
    __VdfgRegularize_h6e95ff9d_0_167 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_168;
    __VdfgRegularize_h6e95ff9d_0_168 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_169;
    __VdfgRegularize_h6e95ff9d_0_169 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_170;
    __VdfgRegularize_h6e95ff9d_0_170 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_171;
    __VdfgRegularize_h6e95ff9d_0_171 = 0;
    CData/*3:0*/ __VdfgRegularize_h6e95ff9d_0_174;
    __VdfgRegularize_h6e95ff9d_0_174 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_175;
    __VdfgRegularize_h6e95ff9d_0_175 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_177;
    __VdfgRegularize_h6e95ff9d_0_177 = 0;
    CData/*7:0*/ __VdfgRegularize_h6e95ff9d_0_178;
    __VdfgRegularize_h6e95ff9d_0_178 = 0;
    CData/*7:0*/ __VdfgRegularize_h6e95ff9d_0_179;
    __VdfgRegularize_h6e95ff9d_0_179 = 0;
    CData/*7:0*/ __VdfgRegularize_h6e95ff9d_0_180;
    __VdfgRegularize_h6e95ff9d_0_180 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_183;
    __VdfgRegularize_h6e95ff9d_0_183 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_187;
    __VdfgRegularize_h6e95ff9d_0_187 = 0;
    CData/*2:0*/ __VdfgRegularize_h6e95ff9d_0_190;
    __VdfgRegularize_h6e95ff9d_0_190 = 0;
    CData/*2:0*/ __VdfgRegularize_h6e95ff9d_0_192;
    __VdfgRegularize_h6e95ff9d_0_192 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_194;
    __VdfgRegularize_h6e95ff9d_0_194 = 0;
    CData/*3:0*/ __VdfgRegularize_h6e95ff9d_0_200;
    __VdfgRegularize_h6e95ff9d_0_200 = 0;
    CData/*2:0*/ __VdfgRegularize_h6e95ff9d_0_202;
    __VdfgRegularize_h6e95ff9d_0_202 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_214;
    __VdfgRegularize_h6e95ff9d_0_214 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_215;
    __VdfgRegularize_h6e95ff9d_0_215 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_220;
    __VdfgRegularize_h6e95ff9d_0_220 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_221;
    __VdfgRegularize_h6e95ff9d_0_221 = 0;
    CData/*7:0*/ __VdfgRegularize_h6e95ff9d_0_223;
    __VdfgRegularize_h6e95ff9d_0_223 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_224;
    __VdfgRegularize_h6e95ff9d_0_224 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_226;
    __VdfgRegularize_h6e95ff9d_0_226 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_227;
    __VdfgRegularize_h6e95ff9d_0_227 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_228;
    __VdfgRegularize_h6e95ff9d_0_228 = 0;
    IData/*31:0*/ __VdfgRegularize_h6e95ff9d_0_229;
    __VdfgRegularize_h6e95ff9d_0_229 = 0;
    IData/*31:0*/ __VdfgRegularize_h6e95ff9d_0_230;
    __VdfgRegularize_h6e95ff9d_0_230 = 0;
    SData/*9:0*/ __VdfgRegularize_h6e95ff9d_0_231;
    __VdfgRegularize_h6e95ff9d_0_231 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_233;
    __VdfgRegularize_h6e95ff9d_0_233 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_234;
    __VdfgRegularize_h6e95ff9d_0_234 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_245;
    __VdfgRegularize_h6e95ff9d_0_245 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_246;
    __VdfgRegularize_h6e95ff9d_0_246 = 0;
    SData/*10:0*/ __VdfgRegularize_h6e95ff9d_0_248;
    __VdfgRegularize_h6e95ff9d_0_248 = 0;
    IData/*31:0*/ __Vtemp_1;
    IData/*31:0*/ __Vtemp_2;
    IData/*31:0*/ __Vtemp_3;
    IData/*31:0*/ __Vtemp_4;
    IData/*31:0*/ __Vtemp_5;
    IData/*31:0*/ __Vtemp_6;
    IData/*31:0*/ __Vtemp_7;
    // Body
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_146 = ((0x0044U 
                                                   == (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)) 
                                                  | (0x0061U 
                                                     == (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_147 = ((0x00a9U 
                                                   == (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)) 
                                                  | (0x00b6U 
                                                     == (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_247 = ((0x00beU 
                                                   == (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)) 
                                                  | (0x005fU 
                                                     == (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_80 = ((0x0012U 
                                                  <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)) 
                                                 & (0x0092U 
                                                    > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_110 = ((0x01bcU 
                                                   <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)) 
                                                  & (0x01d4U 
                                                     > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_5 = ((~ (IData)(vlSelfRef.tb_a2o_visual__DOT__hblank)) 
                                                & ((~ (IData)(vlSelfRef.tb_a2o_visual__DOT__vblank)) 
                                                   & ((4U 
                                                       <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)) 
                                                      & ((0x022cU 
                                                          > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)) 
                                                         & ((0x005eU 
                                                             <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)) 
                                                            & (0x00c0U 
                                                               > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)))))));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_91 = ((0x0086U 
                                                  > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y))
                                                  ? 0x0075U
                                                  : 
                                                 ((0x0098U 
                                                   > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y))
                                                   ? 0x0087U
                                                   : 0x0099U));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_155 = ((0x0088U 
                                                   > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x))
                                                   ? 0x0012U
                                                   : 
                                                  ((0x00feU 
                                                    > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x))
                                                    ? 0x0088U
                                                    : 
                                                   ((0x0174U 
                                                     > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x))
                                                     ? 0x00feU
                                                     : 0x0174U)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_235 = ((
                                                   (0x0098U 
                                                    > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y))
                                                    ? 1U
                                                    : 2U) 
                                                  & (- (IData)(
                                                               (0x0086U 
                                                                <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)))));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_127 = ((
                                                   (0x00feU 
                                                    > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x))
                                                    ? 1U
                                                    : 
                                                   ((0x0174U 
                                                     > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x))
                                                     ? 2U
                                                     : 3U)) 
                                                  & (- (IData)(
                                                               (0x0088U 
                                                                <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)))));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_57 = ((0x0012U 
                                                  <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)) 
                                                 & (0x0042U 
                                                    > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_58 = ((0x0064U 
                                                  <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)) 
                                                 & (0x0082U 
                                                    > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_59 = ((0x0084U 
                                                  <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)) 
                                                 & (0x0142U 
                                                    > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_60 = ((0x0144U 
                                                  <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)) 
                                                 & (0x0162U 
                                                    > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_61 = ((0x0164U 
                                                  <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)) 
                                                 & (0x0183U 
                                                    > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_62 = ((0x0185U 
                                                  <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)) 
                                                 & (0x01a4U 
                                                    > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_63 = ((0x01a6U 
                                                  <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)) 
                                                 & (0x01c5U 
                                                    > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_64 = ((0x0012U 
                                                  <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)) 
                                                 & (0x003dU 
                                                    > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_65 = ((0x003fU 
                                                  <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)) 
                                                 & (0x019dU 
                                                    > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_66 = ((0x0012U 
                                                  <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)) 
                                                 & (0x0038U 
                                                    > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_67 = ((0x003aU 
                                                  <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)) 
                                                 & (0x01b8U 
                                                    > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_84 = ((0x01e8U 
                                                  > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)) 
                                                 & (0x01baU 
                                                    <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_85 = ((0x01e8U 
                                                  > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)) 
                                                 & (0x019fU 
                                                    <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_86 = ((0x01e8U 
                                                  > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)) 
                                                 & (0x01c7U 
                                                    <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)));
    __VdfgRegularize_h6e95ff9d_0_92 = ((0x0027U <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)) 
                                       & (0x00b1U > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)));
    __VdfgRegularize_h6e95ff9d_0_93 = ((0x0149U <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)) 
                                       & (0x01d3U > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)));
    __VdfgRegularize_h6e95ff9d_0_126 = ((0x0142U > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)) 
                                        & (0x00b8U 
                                           <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_41 = ((0x0012U 
                                                  <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)) 
                                                 & (0x004eU 
                                                    > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_42 = ((0x0050U 
                                                  <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)) 
                                                 & (0x01ceU 
                                                    > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_43 = ((0x0012U 
                                                  <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)) 
                                                 & (0x0040U 
                                                    > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_44 = ((0x0042U 
                                                  <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)) 
                                                 & (0x01c0U 
                                                    > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_16 = ((0x00b7U 
                                                  > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)) 
                                                 & (0x00a9U 
                                                    <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_11 = ((0x0074U 
                                                  <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)) 
                                                 & (0x00aaU 
                                                    > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_6 = ((0x0065U 
                                                 <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)) 
                                                & (0x00b7U 
                                                   > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)));
    __VdfgRegularize_h6e95ff9d_0_68 = ((0x00a8U <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)) 
                                       & (0x00deU > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)));
    __VdfgRegularize_h6e95ff9d_0_69 = ((0x00e2U <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)) 
                                       & (0x011aU > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)));
    __VdfgRegularize_h6e95ff9d_0_70 = ((0x011eU <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)) 
                                       & (0x0154U > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_47 = ((0x0065U 
                                                  <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)) 
                                                 & (0x0071U 
                                                    > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_48 = ((0x00aaU 
                                                  <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)) 
                                                 & (0x00b6U 
                                                    > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_9 = ((0x0076U 
                                                 <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)) 
                                                & (0x0084U 
                                                   > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_17 = ((0x0095U 
                                                  > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)) 
                                                 & (0x0087U 
                                                    <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_10 = ((0x0098U 
                                                  <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)) 
                                                 & (0x00a6U 
                                                    > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)));
    __VdfgRegularize_h6e95ff9d_0_143 = ((0x0076U <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)) 
                                        & (0x0095U 
                                           > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_3 = ((0x01f7U 
                                                 <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)) 
                                                & (0x021fU 
                                                   > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)));
    if (vlSelfRef.__VdfgRegularize_h6e95ff9d_0_80) {
        vlSelfRef.__VdfgRegularize_h6e95ff9d_0_208 
            = (7U & ((((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                       - (IData)(4U)) - (IData)(6U)) 
                     & (- (IData)((7U > (0x0000000fU 
                                         & ((((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                              - (IData)(4U)) 
                                             - (IData)(0x0000000eU)) 
                                            >> 3U)))))));
        vlSelfRef.__VdfgRegularize_h6e95ff9d_0_112 
            = (0x000000ffU & ((((0U == (0x00000018U 
                                        & (((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                            - (IData)(4U)) 
                                           - (IData)(0x0000000eU))))
                                 ? 0U : (vlSelfRef.tb_a2o_visual__DOT__game_name_b
                                         [(((IData)(7U) 
                                            + (0x00000078U 
                                               & (((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                                   - (IData)(4U)) 
                                                  - (IData)(0x0000000eU)))) 
                                           >> 5U)] 
                                         << ((IData)(0x00000020U) 
                                             - (0x00000018U 
                                                & (((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                                    - (IData)(4U)) 
                                                   - (IData)(0x0000000eU)))))) 
                               | (vlSelfRef.tb_a2o_visual__DOT__game_name_b
                                  [(3U & ((((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                            - (IData)(4U)) 
                                           - (IData)(0x0000000eU)) 
                                          >> 5U))] 
                                  >> (0x00000018U & 
                                      (((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                        - (IData)(4U)) 
                                       - (IData)(0x0000000eU))))) 
                              & (- (IData)((7U > (0x0000000fU 
                                                  & ((((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                                       - (IData)(4U)) 
                                                      - (IData)(0x0000000eU)) 
                                                     >> 3U)))))));
    } else {
        vlSelfRef.__VdfgRegularize_h6e95ff9d_0_208 
            = (7U & (((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                      - (IData)(4U)) & (- (IData)((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_110)))));
        vlSelfRef.__VdfgRegularize_h6e95ff9d_0_112 
            = (0x000000ffU & ((- (IData)((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_110))) 
                              & ((0U == (0x0000000fU 
                                         & ((((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                              - (IData)(4U)) 
                                             - (IData)(0x000001b8U)) 
                                            >> 3U)))
                                  ? 0x31U : ((1U == 
                                              (0x0000000fU 
                                               & ((((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                                    - (IData)(4U)) 
                                                   - (IData)(0x000001b8U)) 
                                                  >> 3U)))
                                              ? 0x2fU
                                              : 0x31U))));
    }
    __VdfgRegularize_h6e95ff9d_0_79 = ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_5) 
                                       & ((5U <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)) 
                                          & ((0x022bU 
                                              > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)) 
                                             & ((0x005fU 
                                                 <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)) 
                                                & ((~ 
                                                    ((((5U 
                                                        == (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)) 
                                                       | (0x022aU 
                                                          == (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x))) 
                                                      & ((0x00bdU 
                                                          == (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)) 
                                                         | (0x0060U 
                                                            == (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)))) 
                                                     | (((0x000aU 
                                                          > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)) 
                                                         | (0x0227U 
                                                            <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x))) 
                                                        & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_247)))) 
                                                   & (0x00bfU 
                                                      > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)))))));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_156 = ((4U 
                                                   > (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_127)) 
                                                  & ((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                                     < 
                                                     (0x000003ffU 
                                                      & ((IData)(0x0072U) 
                                                         + (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_155)))));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_238 = ((IData)(__VdfgRegularize_h6e95ff9d_0_68) 
                                                  | ((IData)(__VdfgRegularize_h6e95ff9d_0_69) 
                                                     | (IData)(__VdfgRegularize_h6e95ff9d_0_70)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_83 = (((IData)(__VdfgRegularize_h6e95ff9d_0_69)
                                                   ? 1U
                                                   : 
                                                  (2U 
                                                   & (- (IData)((IData)(__VdfgRegularize_h6e95ff9d_0_70))))) 
                                                 & (- (IData)(
                                                              (1U 
                                                               & (~ (IData)(__VdfgRegularize_h6e95ff9d_0_68))))));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_82 = ((~ (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_47)) 
                                                 & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_48));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_14 = ((0x0012U 
                                                  <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)) 
                                                 & ((0x0084U 
                                                     > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)) 
                                                    & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_10)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_15 = ((IData)(__VdfgRegularize_h6e95ff9d_0_143) 
                                                 & ((0x0012U 
                                                     <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)) 
                                                    & (0x01e6U 
                                                       > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x))));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_18 = ((0x01e8U 
                                                  > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)) 
                                                 & ((((0x0084U 
                                                       > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)) 
                                                      & (0x01c2U 
                                                         <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x))) 
                                                     | ((0x0084U 
                                                         <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)) 
                                                        & (0x01d0U 
                                                           <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)))) 
                                                    & (IData)(__VdfgRegularize_h6e95ff9d_0_143)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_244 = ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_3) 
                                                  & ((0x00a5U 
                                                      <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)) 
                                                     & (0x00b9U 
                                                        > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y))));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_28 = ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_3) 
                                                 & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_17));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_29 = ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_3) 
                                                 & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_9));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_30 = ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_3) 
                                                 & ((0x0065U 
                                                     <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)) 
                                                    & (0x0073U 
                                                       > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y))));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_12 = ((0x0087U 
                                                  <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)) 
                                                 & ((0x0095U 
                                                     > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)) 
                                                    & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_3)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_13 = ((0x0076U 
                                                  <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)) 
                                                 & ((0x0084U 
                                                     > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)) 
                                                    & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_3)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_27 = ((0x0065U 
                                                  <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)) 
                                                 & ((0x0073U 
                                                     > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)) 
                                                    & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_3)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_78 = (((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_80)
                                                   ? 
                                                  ((8U 
                                                    > 
                                                    (0x0000000fU 
                                                     & (((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y) 
                                                         - (IData)(0x0eU)) 
                                                        - (IData)(9U)))) 
                                                   & (7U 
                                                      > 
                                                      (0x0000000fU 
                                                       & ((((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                                            - (IData)(4U)) 
                                                           - (IData)(0x0000000eU)) 
                                                          >> 3U))))
                                                   : 
                                                  ((8U 
                                                    > 
                                                    (0x0000000fU 
                                                     & (((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y) 
                                                         - (IData)(0x0eU)) 
                                                        - (IData)(9U)))) 
                                                   & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_110))) 
                                                 & (0U 
                                                    != (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_112)));
    __VdfgRegularize_h6e95ff9d_0_245 = ((IData)(__VdfgRegularize_h6e95ff9d_0_79) 
                                        & ((0x000fU 
                                            <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)) 
                                           & ((0x01ebU 
                                               > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)) 
                                              & ((0x0064U 
                                                  <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)) 
                                                 & (0x00b8U 
                                                    > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y))))));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_158 = ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_47)
                                                   ? 3U
                                                   : 
                                                  ((- (IData)((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_48))) 
                                                   & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_83)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_236 = (((IData)(__VdfgRegularize_h6e95ff9d_0_68)
                                                    ? 0x36U
                                                    : 
                                                   ((IData)(__VdfgRegularize_h6e95ff9d_0_69)
                                                     ? 0x38U
                                                     : 
                                                    (0x36U 
                                                     & (- (IData)((IData)(__VdfgRegularize_h6e95ff9d_0_70)))))) 
                                                  & (- (IData)((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_82))));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_237 = (((IData)(__VdfgRegularize_h6e95ff9d_0_68)
                                                    ? 0x00a8U
                                                    : 
                                                   ((IData)(__VdfgRegularize_h6e95ff9d_0_69)
                                                     ? 0x00e2U
                                                     : 
                                                    (0x011eU 
                                                     & (- (IData)((IData)(__VdfgRegularize_h6e95ff9d_0_70)))))) 
                                                  & (- (IData)((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_82))));
    __VdfgRegularize_h6e95ff9d_0_233 = ((~ (IData)(vlSelfRef.tb_a2o_visual__DOT__game_page)) 
                                        & ((~ (IData)(vlSelfRef.tb_a2o_visual__DOT__commands_page)) 
                                           & ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_6) 
                                              & ((~ (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_18)) 
                                                 & ((0x0073U 
                                                     <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)) 
                                                    & ((~ (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_9)) 
                                                       & ((~ (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_17)) 
                                                          & ((~ (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_10)) 
                                                             & ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_16) 
                                                                & ((0x0044U 
                                                                    <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)) 
                                                                   & ((0x0062U 
                                                                       > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)) 
                                                                      & ((0x00a9U 
                                                                          <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)) 
                                                                         & ((0x00b7U 
                                                                             > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)) 
                                                                            & ((~ 
                                                                                ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_146) 
                                                                                & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_147))) 
                                                                               & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_5)))))))))))))));
    if (vlSelfRef.__VdfgRegularize_h6e95ff9d_0_18) {
        vlSelfRef.__VdfgRegularize_h6e95ff9d_0_46 = 1U;
        vlSelfRef.__VdfgRegularize_h6e95ff9d_0_21 = 0x0000000dU;
    } else {
        vlSelfRef.__VdfgRegularize_h6e95ff9d_0_46 = 
            (((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_9)
               ? ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_43)
                   ? 1U : ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_44)
                            ? 1U : ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_3)
                                     ? 2U : 1U))) : 
              ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_17)
                ? ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_41)
                    ? 2U : ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_42)
                             ? 2U : ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_3)
                                      ? 4U : 2U))) : 
               ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_10)
                 ? 3U : (4U & (- (IData)((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_16))))))) 
             & (- (IData)((0x0073U <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)))));
        vlSelfRef.__VdfgRegularize_h6e95ff9d_0_21 = 
            (0x0000000fU & ((0x0073U > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y))
                             ? (((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_67)
                                  ? ((IData)(1U) + 
                                     ((((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                        - (IData)(4U)) 
                                       - (IData)(0x00000036U)) 
                                      >> 5U)) : ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_84)
                                                  ? 0x0dU
                                                  : 
                                                 (0x0eU 
                                                  & (- (IData)((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_3)))))) 
                                & (- (IData)((1U & 
                                              (~ (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_66))))))
                             : ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_9)
                                 ? (((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_44)
                                      ? ((IData)(1U) 
                                         + ((((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                              - (IData)(4U)) 
                                             - (IData)(0x0000003eU)) 
                                            >> 5U))
                                      : (0x0dU & (- (IData)((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_3))))) 
                                    & (- (IData)((1U 
                                                  & (~ (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_43))))))
                                 : ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_17)
                                     ? (((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_42)
                                          ? ((IData)(1U) 
                                             + ((((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                                  - (IData)(4U)) 
                                                 - (IData)(0x0000004cU)) 
                                                >> 5U))
                                          : (8U & (- (IData)((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_3))))) 
                                        & (- (IData)(
                                                     (1U 
                                                      & (~ (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_41))))))
                                     : ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_10)
                                         ? (((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_65)
                                              ? ((IData)(1U) 
                                                 + 
                                                 ((((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                                    - (IData)(4U)) 
                                                   - (IData)(0x0000003bU)) 
                                                  >> 5U))
                                              : (0x0cU 
                                                 & (- (IData)((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_85))))) 
                                            & (- (IData)(
                                                         (1U 
                                                          & (~ (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_64))))))
                                         : ((- (IData)(
                                                       (1U 
                                                        & (~ (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_57))))) 
                                            & (((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_58)
                                                 ? 1U
                                                 : 
                                                ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_59)
                                                  ? 2U
                                                  : 
                                                 ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_60)
                                                   ? 3U
                                                   : 
                                                  ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_61)
                                                    ? 4U
                                                    : 
                                                   ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_62)
                                                     ? 5U
                                                     : 
                                                    ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_63)
                                                      ? 6U
                                                      : 
                                                     (7U 
                                                      & (- (IData)((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_86)))))))))) 
                                               & (- (IData)((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_16))))))))));
    }
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_125 = (((IData)(__VdfgRegularize_h6e95ff9d_0_126)
                                                    ? 1U
                                                    : 
                                                   ((IData)(__VdfgRegularize_h6e95ff9d_0_93)
                                                     ? 2U
                                                     : (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_158))) 
                                                  & (- (IData)(
                                                               (1U 
                                                                & (~ (IData)(__VdfgRegularize_h6e95ff9d_0_92))))));
    if (__VdfgRegularize_h6e95ff9d_0_92) {
        vlSelfRef.__VdfgRegularize_h6e95ff9d_0_161 = 0x8aU;
        vlSelfRef.__VdfgRegularize_h6e95ff9d_0_94 = 0x0027U;
    } else if (__VdfgRegularize_h6e95ff9d_0_126) {
        vlSelfRef.__VdfgRegularize_h6e95ff9d_0_161 = 0x8aU;
        vlSelfRef.__VdfgRegularize_h6e95ff9d_0_94 = 0x00b8U;
    } else if (__VdfgRegularize_h6e95ff9d_0_93) {
        vlSelfRef.__VdfgRegularize_h6e95ff9d_0_161 = 0x8aU;
        vlSelfRef.__VdfgRegularize_h6e95ff9d_0_94 = 0x0149U;
    } else {
        vlSelfRef.__VdfgRegularize_h6e95ff9d_0_161 
            = vlSelfRef.__VdfgRegularize_h6e95ff9d_0_236;
        vlSelfRef.__VdfgRegularize_h6e95ff9d_0_94 = vlSelfRef.__VdfgRegularize_h6e95ff9d_0_237;
    }
    __VdfgRegularize_h6e95ff9d_0_215 = (((IData)(vlSelfRef.tb_a2o_visual__DOT__game_page)
                                          ? ((~ (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_27)) 
                                             & ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_12) 
                                                & ((~ (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_13)) 
                                                   & (1U 
                                                      < (IData)(vlSelfRef.tb_a2o_visual__DOT__transparency)))))
                                          : ((~ (IData)(vlSelfRef.tb_a2o_visual__DOT__commands_page)) 
                                             & (((4U 
                                                  == (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_46)) 
                                                 & ((8U 
                                                     == (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_21)) 
                                                    & (1U 
                                                       < (IData)(vlSelfRef.tb_a2o_visual__DOT__transparency)))) 
                                                & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_6)))) 
                                        & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_5));
    if (vlSelfRef.tb_a2o_visual__DOT__game_page) {
        if (vlSelfRef.__VdfgRegularize_h6e95ff9d_0_27) {
            __VdfgRegularize_h6e95ff9d_0_229 = 0x0eU;
            __VdfgRegularize_h6e95ff9d_0_95 = 0x0065U;
        } else if (vlSelfRef.__VdfgRegularize_h6e95ff9d_0_13) {
            __VdfgRegularize_h6e95ff9d_0_229 = 0x0eU;
            __VdfgRegularize_h6e95ff9d_0_95 = 0x0076U;
        } else if (vlSelfRef.__VdfgRegularize_h6e95ff9d_0_12) {
            __VdfgRegularize_h6e95ff9d_0_229 = 0x0eU;
            __VdfgRegularize_h6e95ff9d_0_95 = 0x0087U;
        } else if (vlSelfRef.__VdfgRegularize_h6e95ff9d_0_11) {
            __VdfgRegularize_h6e95ff9d_0_229 = 0x0fU;
            __VdfgRegularize_h6e95ff9d_0_95 = vlSelfRef.__VdfgRegularize_h6e95ff9d_0_91;
        } else if (vlSelfRef.__VdfgRegularize_h6e95ff9d_0_47) {
            __VdfgRegularize_h6e95ff9d_0_229 = 0x10U;
            __VdfgRegularize_h6e95ff9d_0_95 = 0x0065U;
        } else {
            __VdfgRegularize_h6e95ff9d_0_229 = ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_48)
                                                 ? 0x0cU
                                                 : 0x10U);
            __VdfgRegularize_h6e95ff9d_0_95 = (0x00aaU 
                                               & (- (IData)((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_48))));
        }
    } else if (vlSelfRef.tb_a2o_visual__DOT__commands_page) {
        if (vlSelfRef.__VdfgRegularize_h6e95ff9d_0_15) {
            __VdfgRegularize_h6e95ff9d_0_229 = 0x1fU;
            __VdfgRegularize_h6e95ff9d_0_95 = 0x0076U;
        } else if (vlSelfRef.__VdfgRegularize_h6e95ff9d_0_14) {
            __VdfgRegularize_h6e95ff9d_0_229 = 0x0eU;
            __VdfgRegularize_h6e95ff9d_0_95 = 0x0098U;
        } else if (vlSelfRef.__VdfgRegularize_h6e95ff9d_0_30) {
            __VdfgRegularize_h6e95ff9d_0_229 = 0x0eU;
            __VdfgRegularize_h6e95ff9d_0_95 = 0x0065U;
        } else if (vlSelfRef.__VdfgRegularize_h6e95ff9d_0_29) {
            __VdfgRegularize_h6e95ff9d_0_229 = 0x0eU;
            __VdfgRegularize_h6e95ff9d_0_95 = 0x0076U;
        } else {
            __VdfgRegularize_h6e95ff9d_0_229 = (0x0eU 
                                                & (- (IData)((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_28))));
            __VdfgRegularize_h6e95ff9d_0_95 = (0x0087U 
                                               & (- (IData)((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_28))));
        }
    } else {
        __VdfgRegularize_h6e95ff9d_0_229 = (((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_18)
                                              ? 0x1fU
                                              : 0x0eU) 
                                            & (- (IData)((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_6))));
        __VdfgRegularize_h6e95ff9d_0_95 = (((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_18)
                                             ? 0x0076U
                                             : ((0x0073U 
                                                 > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y))
                                                 ? 0x0065U
                                                 : 
                                                ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_9)
                                                  ? 0x0076U
                                                  : 
                                                 ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_17)
                                                   ? 0x0087U
                                                   : 
                                                  ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_10)
                                                    ? 0x0098U
                                                    : 
                                                   (0x00a9U 
                                                    & (- (IData)((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_16))))))))) 
                                           & (- (IData)((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_6))));
    }
    __VdfgRegularize_h6e95ff9d_0_246 = (((__VdfgRegularize_h6e95ff9d_0_229 
                                          + (IData)(__VdfgRegularize_h6e95ff9d_0_95)) 
                                         - (IData)(1U)) 
                                        == (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y));
    __VdfgRegularize_h6e95ff9d_0_100 = (((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y) 
                                         >= ((IData)(3U) 
                                             + (IData)(__VdfgRegularize_h6e95ff9d_0_95))) 
                                        & ((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y) 
                                           < ((IData)(0x0000000bU) 
                                              + (IData)(__VdfgRegularize_h6e95ff9d_0_95))));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_23 = (0x0000000fU 
                                                 & ((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y) 
                                                    - (IData)(__VdfgRegularize_h6e95ff9d_0_95)));
    __VdfgRegularize_h6e95ff9d_0_230 = (((__VdfgRegularize_h6e95ff9d_0_229 
                                          - (IData)(8U)) 
                                         >> 1U) + (IData)(__VdfgRegularize_h6e95ff9d_0_95));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_162 = (((IData)(3U) 
                                                   * 
                                                   (3U 
                                                    & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_235))) 
                                                  + 
                                                  (3U 
                                                   & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_125)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_8 = ((IData)(vlSelfRef.tb_a2o_visual__DOT__game_page)
                                                 ? 
                                                (((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_13)
                                                   ? 2U
                                                   : 
                                                  ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_12)
                                                    ? 4U
                                                    : 
                                                   ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_11)
                                                     ? (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_235)
                                                     : 
                                                    ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_47)
                                                      ? 3U
                                                      : 
                                                     (3U 
                                                      & (- (IData)((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_48)))))))) 
                                                 & (- (IData)(
                                                              (1U 
                                                               & (~ (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_27))))))
                                                 : 
                                                ((IData)(vlSelfRef.tb_a2o_visual__DOT__commands_page)
                                                  ? 
                                                 (((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_14)
                                                    ? 1U
                                                    : 
                                                   (((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_29)
                                                      ? 2U
                                                      : 
                                                     (4U 
                                                      & (- (IData)((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_28))))) 
                                                    & (- (IData)(
                                                                 (1U 
                                                                  & (~ (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_30))))))) 
                                                  & (- (IData)(
                                                               (1U 
                                                                & (~ (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_15))))))
                                                  : 
                                                 ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_46) 
                                                  & (- (IData)((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_6))))));
    tb_a2o_visual__DOT__dut__DOT__pixel_row = ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_8) 
                                               & (- (IData)((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_5))));
    __VdfgRegularize_h6e95ff9d_0_73 = (((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y) 
                                        >= __VdfgRegularize_h6e95ff9d_0_230) 
                                       & ((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y) 
                                          < ((IData)(8U) 
                                             + __VdfgRegularize_h6e95ff9d_0_230)));
    __VdfgRegularize_h6e95ff9d_0_234 = ((3U > (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_125)) 
                                        & (((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                            >= (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_94)) 
                                           & (((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                               < (0x000003ffU 
                                                  & ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_94) 
                                                     + (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_161)))) 
                                              & (((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y) 
                                                  >= (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_91)) 
                                                 & (((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y) 
                                                     < 
                                                     (0x000001ffU 
                                                      & ((IData)(0x000fU) 
                                                         + (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_91)))) 
                                                    & (vlSelfRef.__VdfgRegularize_h6e95ff9d_0_162 
                                                       < (IData)(vlSelfRef.tb_a2o_visual__DOT__game_cmd_count)))))));
    if (vlSelfRef.tb_a2o_visual__DOT__game_page) {
        if (vlSelfRef.__VdfgRegularize_h6e95ff9d_0_27) {
            __VdfgRegularize_h6e95ff9d_0_0 = 0x0eU;
            __VdfgRegularize_h6e95ff9d_0_231 = 0x28U;
            __VdfgRegularize_h6e95ff9d_0_7 = (0x000003ffU 
                                              & 0x01f7U);
        } else if (vlSelfRef.__VdfgRegularize_h6e95ff9d_0_13) {
            __VdfgRegularize_h6e95ff9d_0_0 = 0x0dU;
            __VdfgRegularize_h6e95ff9d_0_231 = 0x28U;
            __VdfgRegularize_h6e95ff9d_0_7 = (0x000003ffU 
                                              & 0x01f7U);
        } else if (vlSelfRef.__VdfgRegularize_h6e95ff9d_0_12) {
            __VdfgRegularize_h6e95ff9d_0_0 = 8U;
            __VdfgRegularize_h6e95ff9d_0_231 = 0x28U;
            __VdfgRegularize_h6e95ff9d_0_7 = (0x000003ffU 
                                              & 0x01f7U);
        } else if (vlSelfRef.__VdfgRegularize_h6e95ff9d_0_11) {
            __VdfgRegularize_h6e95ff9d_0_0 = vlSelfRef.__VdfgRegularize_h6e95ff9d_0_125;
            __VdfgRegularize_h6e95ff9d_0_231 = vlSelfRef.__VdfgRegularize_h6e95ff9d_0_161;
            __VdfgRegularize_h6e95ff9d_0_7 = (0x000003ffU 
                                              & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_94));
        } else {
            __VdfgRegularize_h6e95ff9d_0_0 = vlSelfRef.__VdfgRegularize_h6e95ff9d_0_158;
            __VdfgRegularize_h6e95ff9d_0_231 = vlSelfRef.__VdfgRegularize_h6e95ff9d_0_236;
            __VdfgRegularize_h6e95ff9d_0_7 = (0x000003ffU 
                                              & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_237));
        }
        __VdfgRegularize_h6e95ff9d_0_163 = ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_27) 
                                            | ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_13) 
                                               | (((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_11)
                                                    ? (IData)(__VdfgRegularize_h6e95ff9d_0_234)
                                                    : 
                                                   ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_238) 
                                                    & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_82))) 
                                                  | (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_12))));
    } else if (vlSelfRef.tb_a2o_visual__DOT__commands_page) {
        if (vlSelfRef.__VdfgRegularize_h6e95ff9d_0_15) {
            __VdfgRegularize_h6e95ff9d_0_0 = vlSelfRef.__VdfgRegularize_h6e95ff9d_0_127;
            __VdfgRegularize_h6e95ff9d_0_231 = 0x72U;
            __VdfgRegularize_h6e95ff9d_0_7 = (0x000003ffU 
                                              & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_155));
            __VdfgRegularize_h6e95ff9d_0_163 = vlSelfRef.__VdfgRegularize_h6e95ff9d_0_156;
        } else {
            __VdfgRegularize_h6e95ff9d_0_0 = (((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_30)
                                                ? 0x0eU
                                                : ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_29)
                                                    ? 0x0dU
                                                    : 
                                                   (8U 
                                                    & (- (IData)((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_28)))))) 
                                              & (- (IData)(
                                                           (1U 
                                                            & (~ (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_14))))));
            if (vlSelfRef.__VdfgRegularize_h6e95ff9d_0_14) {
                __VdfgRegularize_h6e95ff9d_0_231 = 0x72U;
                __VdfgRegularize_h6e95ff9d_0_7 = (0x000003ffU 
                                                  & 0x0012U);
            } else if (vlSelfRef.__VdfgRegularize_h6e95ff9d_0_30) {
                __VdfgRegularize_h6e95ff9d_0_231 = 0x28U;
                __VdfgRegularize_h6e95ff9d_0_7 = (0x000003ffU 
                                                  & 0x01f7U);
            } else if (vlSelfRef.__VdfgRegularize_h6e95ff9d_0_29) {
                __VdfgRegularize_h6e95ff9d_0_231 = 0x28U;
                __VdfgRegularize_h6e95ff9d_0_7 = (0x000003ffU 
                                                  & 0x01f7U);
            } else {
                __VdfgRegularize_h6e95ff9d_0_231 = 
                    (0x28U & (- (IData)((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_28))));
                __VdfgRegularize_h6e95ff9d_0_7 = (0x000003ffU 
                                                  & (0x01f7U 
                                                     & (- (IData)((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_28)))));
            }
            __VdfgRegularize_h6e95ff9d_0_163 = ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_14) 
                                                | ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_30) 
                                                   | ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_28) 
                                                      | (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_29))));
        }
    } else {
        __VdfgRegularize_h6e95ff9d_0_0 = ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_21) 
                                          & (- (IData)((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_6))));
        __VdfgRegularize_h6e95ff9d_0_231 = (((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_18)
                                              ? 0x26U
                                              : ((0x0073U 
                                                  > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y))
                                                  ? 
                                                 ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_66)
                                                   ? 0x26U
                                                   : 
                                                  ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_67)
                                                    ? 0x1eU
                                                    : 
                                                   ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_84)
                                                     ? 0x2eU
                                                     : 
                                                    (0x28U 
                                                     & (- (IData)((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_3)))))))
                                                  : 
                                                 ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_9)
                                                   ? 
                                                  ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_43)
                                                    ? 0x2eU
                                                    : 
                                                   ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_44)
                                                     ? 0x1eU
                                                     : 
                                                    (0x28U 
                                                     & (- (IData)((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_3))))))
                                                   : 
                                                  ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_17)
                                                    ? 
                                                   ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_41)
                                                     ? 0x3cU
                                                     : 
                                                    ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_42)
                                                      ? 0x1eU
                                                      : 
                                                     (0x28U 
                                                      & (- (IData)((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_3))))))
                                                    : 
                                                   ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_10)
                                                     ? 
                                                    ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_64)
                                                      ? 0x2bU
                                                      : 
                                                     ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_65)
                                                       ? 0x1eU
                                                       : 
                                                      (0x49U 
                                                       & (- (IData)((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_85))))))
                                                     : 
                                                    (((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_57)
                                                       ? 0x30U
                                                       : 
                                                      ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_58)
                                                        ? 0x1eU
                                                        : 
                                                       ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_59)
                                                         ? 0xbeU
                                                         : 
                                                        ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_60)
                                                          ? 0x1eU
                                                          : 
                                                         ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_61)
                                                           ? 0x1fU
                                                           : 
                                                          ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_62)
                                                            ? 0x1fU
                                                            : 
                                                           ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_63)
                                                             ? 0x1fU
                                                             : 
                                                            (0x21U 
                                                             & (- (IData)((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_86))))))))))) 
                                                     & (- (IData)((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_16))))))))) 
                                            & (- (IData)((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_6))));
        __VdfgRegularize_h6e95ff9d_0_7 = (0x000003ffU 
                                          & (((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_18)
                                               ? 0x01c2U
                                               : ((0x0073U 
                                                   > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y))
                                                   ? 
                                                  ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_66)
                                                    ? 0x0012U
                                                    : 
                                                   ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_67)
                                                     ? 
                                                    ((IData)(0x003aU) 
                                                     + 
                                                     (0x000003e0U 
                                                      & (((0x0000000fU 
                                                           & ((IData)(1U) 
                                                              + 
                                                              ((((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                                                 - (IData)(4U)) 
                                                                - (IData)(0x00000036U)) 
                                                               >> 5U))) 
                                                          - (IData)(1U)) 
                                                         << 5U)))
                                                     : 
                                                    ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_84)
                                                      ? 0x01baU
                                                      : 
                                                     (0x01f7U 
                                                      & (- (IData)((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_3)))))))
                                                   : 
                                                  ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_9)
                                                    ? 
                                                   ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_43)
                                                     ? 0x0012U
                                                     : 
                                                    ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_44)
                                                      ? 
                                                     ((IData)(0x0042U) 
                                                      + 
                                                      (0x000003e0U 
                                                       & (((0x0000000fU 
                                                            & ((IData)(1U) 
                                                               + 
                                                               ((((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                                                  - (IData)(4U)) 
                                                                 - (IData)(0x0000003eU)) 
                                                                >> 5U))) 
                                                           - (IData)(1U)) 
                                                          << 5U)))
                                                      : 
                                                     (0x01f7U 
                                                      & (- (IData)((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_3))))))
                                                    : 
                                                   ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_17)
                                                     ? 
                                                    ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_41)
                                                      ? 0x0012U
                                                      : 
                                                     ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_42)
                                                       ? 
                                                      ((IData)(0x0050U) 
                                                       + 
                                                       (0x000003e0U 
                                                        & (((0x0000000fU 
                                                             & ((IData)(1U) 
                                                                + 
                                                                ((((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                                                   - (IData)(4U)) 
                                                                  - (IData)(0x0000004cU)) 
                                                                 >> 5U))) 
                                                            - (IData)(1U)) 
                                                           << 5U)))
                                                       : 
                                                      (0x01f7U 
                                                       & (- (IData)((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_3))))))
                                                     : 
                                                    ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_10)
                                                      ? 
                                                     ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_64)
                                                       ? 0x0012U
                                                       : 
                                                      ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_65)
                                                        ? 
                                                       ((IData)(0x003fU) 
                                                        + 
                                                        (0x000003e0U 
                                                         & (((0x0000000fU 
                                                              & ((IData)(1U) 
                                                                 + 
                                                                 ((((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                                                    - (IData)(4U)) 
                                                                   - (IData)(0x0000003bU)) 
                                                                  >> 5U))) 
                                                             - (IData)(1U)) 
                                                            << 5U)))
                                                        : 
                                                       (0x019fU 
                                                        & (- (IData)((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_85))))))
                                                      : 
                                                     (((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_57)
                                                        ? 0x0012U
                                                        : 
                                                       ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_58)
                                                         ? 0x0064U
                                                         : 
                                                        ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_59)
                                                          ? 0x0084U
                                                          : 
                                                         ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_60)
                                                           ? 0x0144U
                                                           : 
                                                          ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_61)
                                                            ? 0x0164U
                                                            : 
                                                           ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_62)
                                                             ? 0x0185U
                                                             : 
                                                            ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_63)
                                                              ? 0x01a6U
                                                              : 
                                                             (0x01c7U 
                                                              & (- (IData)((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_86))))))))))) 
                                                      & (- (IData)((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_16))))))))) 
                                             & (- (IData)((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_6)))));
        __VdfgRegularize_h6e95ff9d_0_163 = ((((0x0073U 
                                               > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y))
                                               ? ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_66) 
                                                  | ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_67)
                                                      ? 
                                                     ((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                                      < 
                                                      (0x000003ffU 
                                                       & ((IData)(0x0058U) 
                                                          + 
                                                          (0x000003e0U 
                                                           & (((0x0000000fU 
                                                                & ((IData)(1U) 
                                                                   + 
                                                                   ((((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                                                      - (IData)(4U)) 
                                                                     - (IData)(0x00000036U)) 
                                                                    >> 5U))) 
                                                               - (IData)(1U)) 
                                                              << 5U)))))
                                                      : 
                                                     ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_3) 
                                                      | (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_84))))
                                               : ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_9)
                                                   ? 
                                                  ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_43) 
                                                   | ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_44)
                                                       ? 
                                                      ((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                                       < 
                                                       ((IData)(0x0000001eU) 
                                                        + 
                                                        (0x000003ffU 
                                                         & ((IData)(0x0042U) 
                                                            + 
                                                            (0x000003e0U 
                                                             & (((0x0000000fU 
                                                                  & ((IData)(1U) 
                                                                     + 
                                                                     ((((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                                                        - (IData)(4U)) 
                                                                       - (IData)(0x0000003eU)) 
                                                                      >> 5U))) 
                                                                 - (IData)(1U)) 
                                                                << 5U))))))
                                                       : (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_3)))
                                                   : 
                                                  ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_17)
                                                    ? 
                                                   ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_41) 
                                                    | ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_42)
                                                        ? 
                                                       ((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                                        < 
                                                        ((IData)(0x0000001eU) 
                                                         + 
                                                         (0x000003ffU 
                                                          & ((IData)(0x0050U) 
                                                             + 
                                                             (0x000003e0U 
                                                              & (((0x0000000fU 
                                                                   & ((IData)(1U) 
                                                                      + 
                                                                      ((((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                                                         - (IData)(4U)) 
                                                                        - (IData)(0x0000004cU)) 
                                                                       >> 5U))) 
                                                                  - (IData)(1U)) 
                                                                 << 5U))))))
                                                        : (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_3)))
                                                    : 
                                                   ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_10)
                                                     ? 
                                                    ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_64) 
                                                     | ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_65)
                                                         ? 
                                                        ((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                                         < 
                                                         ((IData)(0x0000001eU) 
                                                          + 
                                                          (0x000003ffU 
                                                           & ((IData)(0x003fU) 
                                                              + 
                                                              (0x000003e0U 
                                                               & (((0x0000000fU 
                                                                    & ((IData)(1U) 
                                                                       + 
                                                                       ((((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                                                          - (IData)(4U)) 
                                                                         - (IData)(0x0000003bU)) 
                                                                        >> 5U))) 
                                                                   - (IData)(1U)) 
                                                                  << 5U))))))
                                                         : (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_85)))
                                                     : 
                                                    (((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_57) 
                                                      | ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_58) 
                                                         | ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_59) 
                                                            | ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_60) 
                                                               | ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_61) 
                                                                  | ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_62) 
                                                                     | ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_63) 
                                                                        | (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_86)))))))) 
                                                     & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_16)))))) 
                                             | (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_18)) 
                                            & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_6));
    }
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_33 = ((~ (IData)(vlSelfRef.tb_a2o_visual__DOT__commands_page)) 
                                                 & (((0U 
                                                      == (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_8)) 
                                                     & ((1U 
                                                         <= (IData)(__VdfgRegularize_h6e95ff9d_0_0)) 
                                                        & (0x0cU 
                                                           >= (IData)(__VdfgRegularize_h6e95ff9d_0_0)))) 
                                                    | (((1U 
                                                         == (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_8)) 
                                                        & ((0x0bU 
                                                            == (IData)(__VdfgRegularize_h6e95ff9d_0_0)) 
                                                           | (0x0cU 
                                                              == (IData)(__VdfgRegularize_h6e95ff9d_0_0)))) 
                                                       | (((2U 
                                                            == (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_8)) 
                                                           & ((0x0cU 
                                                               >= (IData)(__VdfgRegularize_h6e95ff9d_0_0)) 
                                                              & (0x0aU 
                                                                 <= (IData)(__VdfgRegularize_h6e95ff9d_0_0)))) 
                                                          | ((3U 
                                                              == (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_8)) 
                                                             & ((1U 
                                                                 == (IData)(__VdfgRegularize_h6e95ff9d_0_0)) 
                                                                | ((9U 
                                                                    <= (IData)(__VdfgRegularize_h6e95ff9d_0_0)) 
                                                                   & (0x0bU 
                                                                      >= (IData)(__VdfgRegularize_h6e95ff9d_0_0)))))))));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_55 = ((IData)(vlSelfRef.tb_a2o_visual__DOT__game_page) 
                                                 & ((3U 
                                                     == (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_8)) 
                                                    & (3U 
                                                       == (IData)(__VdfgRegularize_h6e95ff9d_0_0))));
    tb_a2o_visual__DOT__dut__DOT__pixel_col = ((IData)(__VdfgRegularize_h6e95ff9d_0_0) 
                                               & (- (IData)((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_5))));
    __VdfgRegularize_h6e95ff9d_0_107 = (0x0000000fU 
                                        & (((IData)(3U) 
                                            * (3U & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_8))) 
                                           + (3U & (IData)(__VdfgRegularize_h6e95ff9d_0_0))));
    __VdfgRegularize_h6e95ff9d_0_168 = ((2U == (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_8)) 
                                        & (0U == (IData)(__VdfgRegularize_h6e95ff9d_0_0)));
    __VdfgRegularize_h6e95ff9d_0_169 = ((3U == (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_8)) 
                                        & (0x0cU == (IData)(__VdfgRegularize_h6e95ff9d_0_0)));
    __VdfgRegularize_h6e95ff9d_0_226 = ((0U == (IData)(__VdfgRegularize_h6e95ff9d_0_0)) 
                                        & (4U == (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_8)));
    __VdfgRegularize_h6e95ff9d_0_171 = ((4U == (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_8)) 
                                        & (8U == (IData)(__VdfgRegularize_h6e95ff9d_0_0)));
    __VdfgRegularize_h6e95ff9d_0_227 = ((0x0dU == (IData)(__VdfgRegularize_h6e95ff9d_0_0)) 
                                        | (0U == (IData)(__VdfgRegularize_h6e95ff9d_0_0)));
    __VdfgRegularize_h6e95ff9d_0_170 = ((4U == (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_8)) 
                                        & ((1U <= (IData)(__VdfgRegularize_h6e95ff9d_0_0)) 
                                           & ((7U >= (IData)(__VdfgRegularize_h6e95ff9d_0_0)) 
                                              & (2U 
                                                 != (IData)(__VdfgRegularize_h6e95ff9d_0_0)))));
    __VdfgRegularize_h6e95ff9d_0_97 = ((3U == (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_8)) 
                                       & (0U == (IData)(__VdfgRegularize_h6e95ff9d_0_0)));
    __VdfgRegularize_h6e95ff9d_0_167 = ((0U == (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_8)) 
                                        & (3U >= (IData)(__VdfgRegularize_h6e95ff9d_0_0)));
    __VdfgRegularize_h6e95ff9d_0_98 = VL_MATCHMASKED_I(32, (IData)(__VdfgRegularize_h6e95ff9d_0_0), Vtb_a2o_visual__ConstPool__CONST_ha43f0273_0);
    __VdfgRegularize_h6e95ff9d_0_22 = ((1U == (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_8)) 
                                       & (0x0dU == (IData)(__VdfgRegularize_h6e95ff9d_0_0)));
    __VdfgRegularize_h6e95ff9d_0_37 = ((0x0dU == (IData)(__VdfgRegularize_h6e95ff9d_0_0)) 
                                       & (2U == (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_8)));
    __VdfgRegularize_h6e95ff9d_0_71 = ((1U == (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_8)) 
                                       & (0U == (IData)(__VdfgRegularize_h6e95ff9d_0_0)));
    __VdfgRegularize_h6e95ff9d_0_220 = (((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                         >= ((IData)(4U) 
                                             + (IData)(__VdfgRegularize_h6e95ff9d_0_7))) 
                                        & (((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                            < ((IData)(0x0000000cU) 
                                               + (IData)(__VdfgRegularize_h6e95ff9d_0_7))) 
                                           & (8U > (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_23))));
    __VdfgRegularize_h6e95ff9d_0_221 = (((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                         >= ((IData)(0x00000012U) 
                                             + (IData)(__VdfgRegularize_h6e95ff9d_0_7))) 
                                        & (((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                            < ((IData)(0x0000001aU) 
                                               + (IData)(__VdfgRegularize_h6e95ff9d_0_7))) 
                                           & (8U > 
                                              (0x0000000fU 
                                               & ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_23) 
                                                  - (IData)(6U))))));
    __VdfgRegularize_h6e95ff9d_0_190 = (7U & ((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                              - (IData)(__VdfgRegularize_h6e95ff9d_0_7)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_52 = (((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y) 
                                                  < 
                                                  ((IData)(6U) 
                                                   + (IData)(__VdfgRegularize_h6e95ff9d_0_95))) 
                                                 | (((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                                     < 
                                                     ((IData)(0x00000010U) 
                                                      + (IData)(__VdfgRegularize_h6e95ff9d_0_7))) 
                                                    & ((((IData)(7U) 
                                                         + (IData)(__VdfgRegularize_h6e95ff9d_0_95)) 
                                                        == (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)) 
                                                       | (((IData)(6U) 
                                                           + (IData)(__VdfgRegularize_h6e95ff9d_0_95)) 
                                                          == (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)))));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_219 = (((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                                   >= 
                                                   (0x000007ffU 
                                                    & ((IData)(0x0078U) 
                                                       + (IData)(__VdfgRegularize_h6e95ff9d_0_7)))) 
                                                  & ((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                                     < 
                                                     (0x000007ffU 
                                                      & ((IData)(0x0080U) 
                                                         + (IData)(__VdfgRegularize_h6e95ff9d_0_7)))));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_76 = (0x0000000fU 
                                                 & (((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                                     - 
                                                     ((IData)(4U) 
                                                      + (IData)(__VdfgRegularize_h6e95ff9d_0_7))) 
                                                    >> 3U));
    __VdfgRegularize_h6e95ff9d_0_200 = (0x0000000fU 
                                        & ((((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                             - (IData)(__VdfgRegularize_h6e95ff9d_0_7)) 
                                            - (IData)(4U)) 
                                           >> 3U));
    __VdfgRegularize_h6e95ff9d_0_164 = (0x000003ffU 
                                        & (((IData)(__VdfgRegularize_h6e95ff9d_0_7) 
                                            + (IData)(__VdfgRegularize_h6e95ff9d_0_231)) 
                                           - (IData)(1U)));
    __VdfgRegularize_h6e95ff9d_0_194 = ((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                        >= (0x000003ffU 
                                            & ((IData)(4U) 
                                               + (IData)(__VdfgRegularize_h6e95ff9d_0_7))));
    __VdfgRegularize_h6e95ff9d_0_96 = ((IData)(__VdfgRegularize_h6e95ff9d_0_7) 
                                       == (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x));
    __VdfgRegularize_h6e95ff9d_0_214 = (((IData)(vlSelfRef.tb_a2o_visual__DOT__game_page)
                                          ? ((~ (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_27)) 
                                             & ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_11)
                                                 ? 
                                                ((IData)(__VdfgRegularize_h6e95ff9d_0_234) 
                                                 & ((9U 
                                                     > (IData)(vlSelfRef.tb_a2o_visual__DOT__game_cell)) 
                                                    & (vlSelfRef.__VdfgRegularize_h6e95ff9d_0_162 
                                                       == (IData)(vlSelfRef.tb_a2o_visual__DOT__game_cell))))
                                                 : 
                                                ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_82) 
                                                 & ((((9U 
                                                       == (IData)(vlSelfRef.tb_a2o_visual__DOT__game_cell)) 
                                                      & (0U 
                                                         == (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_83))) 
                                                     | (((0x0aU 
                                                          == (IData)(vlSelfRef.tb_a2o_visual__DOT__game_cell)) 
                                                         & (1U 
                                                            == (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_83))) 
                                                        | ((0x0bU 
                                                            == (IData)(vlSelfRef.tb_a2o_visual__DOT__game_cell)) 
                                                           & (2U 
                                                              == (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_83))))) 
                                                    & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_238)))))
                                          : ((IData)(vlSelfRef.tb_a2o_visual__DOT__commands_page)
                                              ? ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_15)
                                                  ? 
                                                 ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_156) 
                                                  & ((0U 
                                                      == (IData)(vlSelfRef.tb_a2o_visual__DOT__selected_row)) 
                                                     & ((IData)(vlSelfRef.tb_a2o_visual__DOT__selected_col) 
                                                        == (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_127))))
                                                  : 
                                                 ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_14) 
                                                  & ((1U 
                                                      == (IData)(vlSelfRef.tb_a2o_visual__DOT__selected_row)) 
                                                     & (0U 
                                                        == (IData)(vlSelfRef.tb_a2o_visual__DOT__selected_col)))))
                                              : ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_6) 
                                                 & (((IData)(vlSelfRef.tb_a2o_visual__DOT__selected_col) 
                                                     == (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_21)) 
                                                    & ((IData)(vlSelfRef.tb_a2o_visual__DOT__selected_row) 
                                                       == (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_46)))))) 
                                        & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_5));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_54 = ((~ 
                                                  (((0U 
                                                     == (IData)(tb_a2o_visual__DOT__dut__DOT__pixel_row)) 
                                                    & (0x0eU 
                                                       == (IData)(tb_a2o_visual__DOT__dut__DOT__pixel_col))) 
                                                   | (((2U 
                                                        == (IData)(tb_a2o_visual__DOT__dut__DOT__pixel_row)) 
                                                       & (0x0dU 
                                                          == (IData)(tb_a2o_visual__DOT__dut__DOT__pixel_col))) 
                                                      | ((4U 
                                                          == (IData)(tb_a2o_visual__DOT__dut__DOT__pixel_row)) 
                                                         & (8U 
                                                            == (IData)(tb_a2o_visual__DOT__dut__DOT__pixel_col)))))) 
                                                 & (IData)(vlSelfRef.tb_a2o_visual__DOT__game_page));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_218 = ((0x47U 
                                                   < 
                                                   ((IData)(__VdfgRegularize_h6e95ff9d_0_107) 
                                                    << 3U)) 
                                                  | (0U 
                                                     == 
                                                     (0x000000ffU 
                                                      & (((0U 
                                                           == 
                                                           (0x0000001fU 
                                                            & ((IData)(__VdfgRegularize_h6e95ff9d_0_107) 
                                                               << 3U)))
                                                           ? 0U
                                                           : 
                                                          (vlSelfRef.tb_a2o_visual__DOT__game_cmd_key2_b
                                                           [
                                                           (((IData)(7U) 
                                                             + 
                                                             ((IData)(__VdfgRegularize_h6e95ff9d_0_107) 
                                                              << 3U)) 
                                                            >> 5U)] 
                                                           << 
                                                           ((IData)(0x00000020U) 
                                                            - 
                                                            (0x0000001fU 
                                                             & ((IData)(__VdfgRegularize_h6e95ff9d_0_107) 
                                                                << 3U))))) 
                                                         | (vlSelfRef.tb_a2o_visual__DOT__game_cmd_key2_b
                                                            [
                                                            (0x07ffffffU 
                                                             & ((IData)(__VdfgRegularize_h6e95ff9d_0_107) 
                                                                >> 2U))] 
                                                            >> 
                                                            (0x0000001fU 
                                                             & ((IData)(__VdfgRegularize_h6e95ff9d_0_107) 
                                                                << 3U)))))));
    __VdfgRegularize_h6e95ff9d_0_122 = ((IData)(vlSelfRef.tb_a2o_visual__DOT__commands_page) 
                                        & (IData)(__VdfgRegularize_h6e95ff9d_0_167));
    __Vtemp_1 = VL_MATCHMASKED_I(32, (IData)(__VdfgRegularize_h6e95ff9d_0_0), Vtb_a2o_visual__ConstPool__CONST_h28073b5a_0);
    __VdfgRegularize_h6e95ff9d_0_4 = ((0U == (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_8))
                                       ? Vtb_a2o_visual__ConstPool__TABLE_hd9278b68_0
                                      [__VdfgRegularize_h6e95ff9d_0_98]
                                       : ((1U == (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_8))
                                           ? Vtb_a2o_visual__ConstPool__TABLE_h56d09cf6_0
                                          [__VdfgRegularize_h6e95ff9d_0_98]
                                           : ((2U == (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_8))
                                               ? Vtb_a2o_visual__ConstPool__TABLE_h94812359_0
                                              [__VdfgRegularize_h6e95ff9d_0_98]
                                               : (Vtb_a2o_visual__ConstPool__TABLE_hec430cdd_0
                                                  [__Vtemp_1] 
                                                  & (- (IData)(
                                                               (3U 
                                                                == (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_8))))))));
    __VdfgRegularize_h6e95ff9d_0_123 = ((IData)(vlSelfRef.tb_a2o_visual__DOT__commands_page) 
                                        & (IData)(__VdfgRegularize_h6e95ff9d_0_71));
    __VdfgRegularize_h6e95ff9d_0_248 = (0x000007ffU 
                                        & (((IData)(__VdfgRegularize_h6e95ff9d_0_107) 
                                            << 7U) 
                                           + ((IData)(__VdfgRegularize_h6e95ff9d_0_200) 
                                              << 3U)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_108 = ((IData)(__VdfgRegularize_h6e95ff9d_0_200) 
                                                  < 
                                                  (0x0000001fU 
                                                   & ((IData)(
                                                              (vlSelfRef.tb_a2o_visual__DOT__game_cmd_len_b 
                                                               >> 
                                                               (0x0000003fU 
                                                                & ((IData)(5U) 
                                                                   * (IData)(__VdfgRegularize_h6e95ff9d_0_107))))) 
                                                      & (- (IData)(
                                                                   (0x2cU 
                                                                    >= 
                                                                    (0x0000003fU 
                                                                     & ((IData)(5U) 
                                                                        * (IData)(__VdfgRegularize_h6e95ff9d_0_107)))))))));
    __VdfgRegularize_h6e95ff9d_0_165 = ((IData)(__VdfgRegularize_h6e95ff9d_0_164) 
                                        == (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_81 = ((IData)(__VdfgRegularize_h6e95ff9d_0_194) 
                                                 & ((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                                    < 
                                                    (0x000007ffU 
                                                     & ((IData)(0x0074U) 
                                                        + (IData)(__VdfgRegularize_h6e95ff9d_0_7)))));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_195 = ((IData)(__VdfgRegularize_h6e95ff9d_0_194) 
                                                  & ((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                                     < 
                                                     (0x000003ffU 
                                                      & ((IData)(0x0024U) 
                                                         + (IData)(__VdfgRegularize_h6e95ff9d_0_7)))));
    __VdfgRegularize_h6e95ff9d_0_114 = ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_218) 
                                        & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_219));
    if ((1U == (IData)(__VdfgRegularize_h6e95ff9d_0_0))) {
        __VdfgRegularize_h6e95ff9d_0_178 = 0x7cU;
        __VdfgRegularize_h6e95ff9d_0_223 = 0x21U;
    } else {
        __VdfgRegularize_h6e95ff9d_0_178 = ((9U == (IData)(__VdfgRegularize_h6e95ff9d_0_0))
                                             ? 0x3cU
                                             : ((0x0aU 
                                                 == (IData)(__VdfgRegularize_h6e95ff9d_0_0))
                                                 ? 0x3eU
                                                 : 
                                                ((0x0bU 
                                                  == (IData)(__VdfgRegularize_h6e95ff9d_0_0))
                                                  ? 0x3fU
                                                  : (IData)(__VdfgRegularize_h6e95ff9d_0_4))));
        __VdfgRegularize_h6e95ff9d_0_223 = ((2U == (IData)(__VdfgRegularize_h6e95ff9d_0_0))
                                             ? 0x40U
                                             : ((3U 
                                                 == (IData)(__VdfgRegularize_h6e95ff9d_0_0))
                                                 ? 0x23U
                                                 : 
                                                ((4U 
                                                  == (IData)(__VdfgRegularize_h6e95ff9d_0_0))
                                                  ? 0x24U
                                                  : 
                                                 ((5U 
                                                   == (IData)(__VdfgRegularize_h6e95ff9d_0_0))
                                                   ? 0x25U
                                                   : 
                                                  ((6U 
                                                    == (IData)(__VdfgRegularize_h6e95ff9d_0_0))
                                                    ? 0x5eU
                                                    : 
                                                   ((7U 
                                                     == (IData)(__VdfgRegularize_h6e95ff9d_0_0))
                                                     ? 0x26U
                                                     : 
                                                    ((8U 
                                                      == (IData)(__VdfgRegularize_h6e95ff9d_0_0))
                                                      ? 0x2aU
                                                      : 
                                                     ((9U 
                                                       == (IData)(__VdfgRegularize_h6e95ff9d_0_0))
                                                       ? 0x28U
                                                       : 
                                                      ((0x0aU 
                                                        == (IData)(__VdfgRegularize_h6e95ff9d_0_0))
                                                        ? 0x29U
                                                        : 
                                                       ((0x0bU 
                                                         == (IData)(__VdfgRegularize_h6e95ff9d_0_0))
                                                         ? 0x5fU
                                                         : 
                                                        ((0x0cU 
                                                          == (IData)(__VdfgRegularize_h6e95ff9d_0_0))
                                                          ? 0x2bU
                                                          : (IData)(__VdfgRegularize_h6e95ff9d_0_4))))))))))));
    }
    __VdfgRegularize_h6e95ff9d_0_179 = ((0x0aU == (IData)(__VdfgRegularize_h6e95ff9d_0_0))
                                         ? 0x3aU : 
                                        ((0x0bU == (IData)(__VdfgRegularize_h6e95ff9d_0_0))
                                          ? 0x22U : 
                                         ((0x0cU == (IData)(__VdfgRegularize_h6e95ff9d_0_0))
                                           ? 0x7eU : (IData)(__VdfgRegularize_h6e95ff9d_0_4))));
    __VdfgRegularize_h6e95ff9d_0_180 = ((0x0bU == (IData)(__VdfgRegularize_h6e95ff9d_0_0))
                                         ? 0x7bU : 
                                        ((0x0cU == (IData)(__VdfgRegularize_h6e95ff9d_0_0))
                                          ? 0x7dU : (IData)(__VdfgRegularize_h6e95ff9d_0_4)));
    __VdfgRegularize_h6e95ff9d_0_101 = ((0x41U <= (IData)(__VdfgRegularize_h6e95ff9d_0_4)) 
                                        & (0x5aU >= (IData)(__VdfgRegularize_h6e95ff9d_0_4)));
    if (vlSelfRef.__VdfgRegularize_h6e95ff9d_0_52) {
        __VdfgRegularize_h6e95ff9d_0_192 = (7U & (((IData)(__VdfgRegularize_h6e95ff9d_0_190) 
                                                   - (IData)(4U)) 
                                                  & (- (IData)((IData)(__VdfgRegularize_h6e95ff9d_0_220)))));
        vlSelfRef.__VdfgRegularize_h6e95ff9d_0_105 
            = (0x000000ffU & ((IData)(__VdfgRegularize_h6e95ff9d_0_101)
                               ? (IData)(__VdfgRegularize_h6e95ff9d_0_4)
                               : ((0U == (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_8))
                                   ? (IData)(__VdfgRegularize_h6e95ff9d_0_223)
                                   : ((1U == (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_8))
                                       ? (IData)(__VdfgRegularize_h6e95ff9d_0_180)
                                       : ((2U == (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_8))
                                           ? (IData)(__VdfgRegularize_h6e95ff9d_0_179)
                                           : ((3U == (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_8))
                                               ? (IData)(__VdfgRegularize_h6e95ff9d_0_178)
                                               : (IData)(__VdfgRegularize_h6e95ff9d_0_4)))))));
    } else {
        __VdfgRegularize_h6e95ff9d_0_192 = (7U & (((IData)(__VdfgRegularize_h6e95ff9d_0_190) 
                                                   - (IData)(2U)) 
                                                  & (- (IData)((IData)(__VdfgRegularize_h6e95ff9d_0_221)))));
        vlSelfRef.__VdfgRegularize_h6e95ff9d_0_105 
            = (0x000000ffU & ((IData)(__VdfgRegularize_h6e95ff9d_0_101)
                               ? ((IData)(0x20U) + (IData)(__VdfgRegularize_h6e95ff9d_0_4))
                               : (IData)(__VdfgRegularize_h6e95ff9d_0_4)));
    }
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_104 = ((~ 
                                                   ((IData)(__VdfgRegularize_h6e95ff9d_0_122) 
                                                    | (IData)(__VdfgRegularize_h6e95ff9d_0_123))) 
                                                  & ((IData)(__VdfgRegularize_h6e95ff9d_0_37) 
                                                     | ((IData)(__VdfgRegularize_h6e95ff9d_0_97) 
                                                        | ((IData)(__VdfgRegularize_h6e95ff9d_0_170) 
                                                           | ((1U 
                                                               == (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_8)) 
                                                              & (IData)(__VdfgRegularize_h6e95ff9d_0_227))))));
    __VdfgRegularize_h6e95ff9d_0_121 = (7U & (((IData)(__VdfgRegularize_h6e95ff9d_0_122)
                                                ? 4U
                                                : (
                                                   ((0U 
                                                     == (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_8)) 
                                                    & ((0x0eU 
                                                        == (IData)(__VdfgRegularize_h6e95ff9d_0_0)) 
                                                       | (IData)(__VdfgRegularize_h6e95ff9d_0_227)))
                                                    ? 3U
                                                    : 
                                                   ((IData)(__VdfgRegularize_h6e95ff9d_0_71)
                                                     ? 2U
                                                     : 
                                                    ((IData)(__VdfgRegularize_h6e95ff9d_0_22)
                                                      ? 1U
                                                      : 
                                                     ((IData)(__VdfgRegularize_h6e95ff9d_0_168)
                                                       ? 4U
                                                       : 
                                                      ((IData)(__VdfgRegularize_h6e95ff9d_0_37)
                                                        ? 2U
                                                        : 
                                                       ((IData)(__VdfgRegularize_h6e95ff9d_0_97)
                                                         ? 1U
                                                         : 
                                                        ((IData)(__VdfgRegularize_h6e95ff9d_0_169)
                                                          ? 5U
                                                          : 
                                                         ((IData)(__VdfgRegularize_h6e95ff9d_0_226)
                                                           ? 4U
                                                           : 
                                                          ((IData)(__VdfgRegularize_h6e95ff9d_0_170)
                                                            ? 1U
                                                            : 
                                                           ((IData)(__VdfgRegularize_h6e95ff9d_0_171)
                                                             ? 1U
                                                             : 
                                                            (1U 
                                                             & (- (IData)(
                                                                          (0U 
                                                                           != (IData)(__VdfgRegularize_h6e95ff9d_0_4)))))))))))))))) 
                                              | (- (IData)((IData)(__VdfgRegularize_h6e95ff9d_0_123)))));
    __VdfgRegularize_h6e95ff9d_0_166 = (((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y) 
                                         == (IData)(__VdfgRegularize_h6e95ff9d_0_95)) 
                                        & ((IData)(__VdfgRegularize_h6e95ff9d_0_96) 
                                           | (IData)(__VdfgRegularize_h6e95ff9d_0_165)));
    __VdfgRegularize_h6e95ff9d_0_116 = ((4U > (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_76)) 
                                        & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_195));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_176 = (0x0000000fU 
                                                  & ((IData)(__VdfgRegularize_h6e95ff9d_0_22)
                                                      ? 
                                                     (((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_23) 
                                                       - (IData)(3U)) 
                                                      & (- (IData)((IData)(__VdfgRegularize_h6e95ff9d_0_100))))
                                                      : 
                                                     (((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_23) 
                                                       - 
                                                       ((__VdfgRegularize_h6e95ff9d_0_229 
                                                         - (IData)(8U)) 
                                                        >> 1U)) 
                                                      & (- (IData)((IData)(__VdfgRegularize_h6e95ff9d_0_73))))));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_50 = ((0U 
                                                  != (IData)(__VdfgRegularize_h6e95ff9d_0_121)) 
                                                 & (8U 
                                                    > (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_176)));
    __VdfgRegularize_h6e95ff9d_0_72 = (0x000003ffU 
                                       & ((IData)(__VdfgRegularize_h6e95ff9d_0_7) 
                                          + (0x000001ffU 
                                             & (((IData)(__VdfgRegularize_h6e95ff9d_0_231) 
                                                 - 
                                                 ((IData)(__VdfgRegularize_h6e95ff9d_0_121) 
                                                  << 3U)) 
                                                >> 1U))));
    __VdfgRegularize_h6e95ff9d_0_228 = ((~ ((IData)(__VdfgRegularize_h6e95ff9d_0_163) 
                                            & (((IData)(__VdfgRegularize_h6e95ff9d_0_166) 
                                                | ((IData)(__VdfgRegularize_h6e95ff9d_0_96) 
                                                   & (IData)(__VdfgRegularize_h6e95ff9d_0_246))) 
                                               & ((IData)(vlSelfRef.tb_a2o_visual__DOT__game_page) 
                                                  | ((IData)(vlSelfRef.tb_a2o_visual__DOT__commands_page) 
                                                     | ((1U 
                                                         != (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_8)) 
                                                        | (0x0dU 
                                                           != (IData)(__VdfgRegularize_h6e95ff9d_0_0)))))))) 
                                        & (IData)(__VdfgRegularize_h6e95ff9d_0_163));
    if ((3U > (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_8))) {
        if (vlSelfRef.__VdfgRegularize_h6e95ff9d_0_81) {
            __VdfgRegularize_h6e95ff9d_0_202 = (7U 
                                                & (((IData)(__VdfgRegularize_h6e95ff9d_0_190) 
                                                    - (IData)(4U)) 
                                                   & (- (IData)((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_108)))));
            vlSelfRef.__VdfgRegularize_h6e95ff9d_0_109 
                = (0x000000ffU & ((((0U == (0x0000001fU 
                                            & (IData)(__VdfgRegularize_h6e95ff9d_0_248)))
                                     ? 0U : (vlSelfRef.tb_a2o_visual__DOT__game_cmd_lbl_b
                                             [(((IData)(7U) 
                                                + (IData)(__VdfgRegularize_h6e95ff9d_0_248)) 
                                               >> 5U)] 
                                             << ((IData)(0x00000020U) 
                                                 - 
                                                 (0x0000001fU 
                                                  & (IData)(__VdfgRegularize_h6e95ff9d_0_248))))) 
                                   | (vlSelfRef.tb_a2o_visual__DOT__game_cmd_lbl_b
                                      [((IData)(__VdfgRegularize_h6e95ff9d_0_248) 
                                        >> 5U)] >> 
                                      (0x0000001fU 
                                       & (IData)(__VdfgRegularize_h6e95ff9d_0_248)))) 
                                  & (- (IData)(((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_108) 
                                                & (0x047fU 
                                                   >= (IData)(__VdfgRegularize_h6e95ff9d_0_248)))))));
        } else {
            __VdfgRegularize_h6e95ff9d_0_202 = (7U 
                                                & (((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                                    - (IData)(__VdfgRegularize_h6e95ff9d_0_7)) 
                                                   & (- (IData)((IData)(__VdfgRegularize_h6e95ff9d_0_114)))));
            vlSelfRef.__VdfgRegularize_h6e95ff9d_0_109 
                = (0x000000ffU & (0x0000007fU & ((- (IData)((IData)(__VdfgRegularize_h6e95ff9d_0_114))) 
                                                 & ((((0U 
                                                       == 
                                                       (0x0000001fU 
                                                        & ((IData)(__VdfgRegularize_h6e95ff9d_0_107) 
                                                           << 3U)))
                                                       ? 0U
                                                       : 
                                                      (vlSelfRef.tb_a2o_visual__DOT__game_cmd_key_b
                                                       [
                                                       (((IData)(6U) 
                                                         + 
                                                         ((IData)(__VdfgRegularize_h6e95ff9d_0_107) 
                                                          << 3U)) 
                                                        >> 5U)] 
                                                       << 
                                                       ((IData)(0x00000020U) 
                                                        - 
                                                        (0x0000001fU 
                                                         & ((IData)(__VdfgRegularize_h6e95ff9d_0_107) 
                                                            << 3U))))) 
                                                     | (vlSelfRef.tb_a2o_visual__DOT__game_cmd_key_b
                                                        [
                                                        (0x07ffffffU 
                                                         & ((IData)(__VdfgRegularize_h6e95ff9d_0_107) 
                                                            >> 2U))] 
                                                        >> 
                                                        (0x0000001fU 
                                                         & ((IData)(__VdfgRegularize_h6e95ff9d_0_107) 
                                                            << 3U)))) 
                                                    & (- (IData)(
                                                                 (0x47U 
                                                                  >= 
                                                                  ((IData)(__VdfgRegularize_h6e95ff9d_0_107) 
                                                                   << 3U))))))));
        }
    } else {
        __VdfgRegularize_h6e95ff9d_0_202 = (7U & (((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                                   - 
                                                   ((IData)(4U) 
                                                    + (IData)(__VdfgRegularize_h6e95ff9d_0_7))) 
                                                  & (- (IData)((IData)(__VdfgRegularize_h6e95ff9d_0_116)))));
        vlSelfRef.__VdfgRegularize_h6e95ff9d_0_109 
            = (0x000000ffU & (((0U == (IData)(__VdfgRegularize_h6e95ff9d_0_0))
                                ? ((0U == (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_76))
                                    ? 0x50U : ((1U 
                                                == (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_76))
                                                ? 0x52U
                                                : (
                                                   (2U 
                                                    == (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_76))
                                                    ? 0x45U
                                                    : 0x56U)))
                                : ((1U == (IData)(__VdfgRegularize_h6e95ff9d_0_0))
                                    ? ((0U == (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_76))
                                        ? 0x42U : (
                                                   (1U 
                                                    == (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_76))
                                                    ? 0x41U
                                                    : 
                                                   ((2U 
                                                     == (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_76))
                                                     ? 0x43U
                                                     : 0x4bU)))
                                    : ((0U == (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_76))
                                        ? 0x4eU : (
                                                   (1U 
                                                    == (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_76))
                                                    ? 0x45U
                                                    : 
                                                   ((2U 
                                                     == (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_76))
                                                     ? 0x58U
                                                     : 0x54U))))) 
                              & (- (IData)((IData)(__VdfgRegularize_h6e95ff9d_0_116)))));
    }
    __VdfgRegularize_h6e95ff9d_0_174 = (0x0000000fU 
                                        & (((IData)(1U) 
                                            + ((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                               - (IData)(__VdfgRegularize_h6e95ff9d_0_72))) 
                                           >> 3U));
    __VdfgRegularize_h6e95ff9d_0_74 = (7U & ((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                             - (IData)(__VdfgRegularize_h6e95ff9d_0_72)));
    __VdfgRegularize_h6e95ff9d_0_119 = ((IData)(__VdfgRegularize_h6e95ff9d_0_37) 
                                        & (((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                            >= ((IData)(8U) 
                                                + (IData)(__VdfgRegularize_h6e95ff9d_0_72))) 
                                           & ((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                              < ((IData)(0x00000010U) 
                                                 + (IData)(__VdfgRegularize_h6e95ff9d_0_72)))));
    __VdfgRegularize_h6e95ff9d_0_120 = ((IData)(__VdfgRegularize_h6e95ff9d_0_37) 
                                        & (((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                            >= ((IData)(2U) 
                                                + (IData)(__VdfgRegularize_h6e95ff9d_0_72))) 
                                           & ((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                              < ((IData)(0x0000000aU) 
                                                 + (IData)(__VdfgRegularize_h6e95ff9d_0_72)))));
    __VdfgRegularize_h6e95ff9d_0_99 = ((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                       >= (IData)(__VdfgRegularize_h6e95ff9d_0_72));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_38 = ((~ 
                                                  ((IData)(__VdfgRegularize_h6e95ff9d_0_228) 
                                                   & ((~ (IData)(vlSelfRef.tb_a2o_visual__DOT__commands_page)) 
                                                      & (((IData)(__VdfgRegularize_h6e95ff9d_0_166) 
                                                          | ((IData)(__VdfgRegularize_h6e95ff9d_0_96) 
                                                             & (((IData)(0x0000000dU) 
                                                                 + (IData)(__VdfgRegularize_h6e95ff9d_0_95)) 
                                                                == (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)))) 
                                                         & (IData)(__VdfgRegularize_h6e95ff9d_0_22))))) 
                                                 & (IData)(__VdfgRegularize_h6e95ff9d_0_228));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_77 = (((3U 
                                                   > (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_8))
                                                   ? 
                                                  ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_81)
                                                    ? 
                                                   ((8U 
                                                     > 
                                                     (0x0000000fU 
                                                      & ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_23) 
                                                         - (IData)(4U)))) 
                                                    & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_108))
                                                    : 
                                                   ((8U 
                                                     > 
                                                     (0x0000000fU 
                                                      & ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_23) 
                                                         - (IData)(4U)))) 
                                                    & (IData)(__VdfgRegularize_h6e95ff9d_0_114)))
                                                   : 
                                                  ((8U 
                                                    > 
                                                    (0x0000000fU 
                                                     & ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_23) 
                                                        - (IData)(2U)))) 
                                                   & (IData)(__VdfgRegularize_h6e95ff9d_0_116))) 
                                                 & (0U 
                                                    != (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_109)));
    __VdfgRegularize_h6e95ff9d_0_118 = (0x0000000fU 
                                        & ((- (IData)(
                                                      (1U 
                                                       & (~ (IData)(__VdfgRegularize_h6e95ff9d_0_120))))) 
                                           & (((IData)(__VdfgRegularize_h6e95ff9d_0_119)
                                                ? 1U
                                                : (
                                                   (((IData)(__VdfgRegularize_h6e95ff9d_0_174) 
                                                     >= (IData)(__VdfgRegularize_h6e95ff9d_0_121))
                                                     ? 
                                                    ((IData)(__VdfgRegularize_h6e95ff9d_0_121) 
                                                     - (IData)(1U))
                                                     : (IData)(__VdfgRegularize_h6e95ff9d_0_174)) 
                                                   & (- (IData)((IData)(__VdfgRegularize_h6e95ff9d_0_99))))) 
                                              & (- (IData)(
                                                           ((~ (IData)(__VdfgRegularize_h6e95ff9d_0_22)) 
                                                            & (IData)(__VdfgRegularize_h6e95ff9d_0_73)))))));
    __VdfgRegularize_h6e95ff9d_0_175 = ((IData)(__VdfgRegularize_h6e95ff9d_0_99) 
                                        & ((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                           < ((IData)(8U) 
                                              + (IData)(__VdfgRegularize_h6e95ff9d_0_72))));
    __VdfgRegularize_h6e95ff9d_0_224 = ((IData)(__VdfgRegularize_h6e95ff9d_0_99) 
                                        & ((~ (IData)(__VdfgRegularize_h6e95ff9d_0_37)) 
                                           & ((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                              < (0x000003ffU 
                                                 & (((IData)(__VdfgRegularize_h6e95ff9d_0_121) 
                                                     << 3U) 
                                                    + (IData)(__VdfgRegularize_h6e95ff9d_0_72))))));
    if (__VdfgRegularize_h6e95ff9d_0_22) {
        __VdfgRegularize_h6e95ff9d_0_177 = ((IData)(__VdfgRegularize_h6e95ff9d_0_175) 
                                            & (IData)(__VdfgRegularize_h6e95ff9d_0_100));
        __VdfgRegularize_h6e95ff9d_0_24 = (7U & ((IData)(__VdfgRegularize_h6e95ff9d_0_74) 
                                                 & (- (IData)(
                                                              ((IData)(__VdfgRegularize_h6e95ff9d_0_100) 
                                                               & (IData)(__VdfgRegularize_h6e95ff9d_0_175))))));
    } else {
        __VdfgRegularize_h6e95ff9d_0_177 = (((IData)(__VdfgRegularize_h6e95ff9d_0_120) 
                                             | ((IData)(__VdfgRegularize_h6e95ff9d_0_224) 
                                                | (IData)(__VdfgRegularize_h6e95ff9d_0_119))) 
                                            & (IData)(__VdfgRegularize_h6e95ff9d_0_73));
        __VdfgRegularize_h6e95ff9d_0_24 = (7U & (((IData)(__VdfgRegularize_h6e95ff9d_0_224)
                                                   ? (IData)(__VdfgRegularize_h6e95ff9d_0_74)
                                                   : 
                                                  ((IData)(__VdfgRegularize_h6e95ff9d_0_120)
                                                    ? 
                                                   ((IData)(__VdfgRegularize_h6e95ff9d_0_74) 
                                                    - (IData)(2U))
                                                    : 
                                                   ((IData)(__VdfgRegularize_h6e95ff9d_0_74) 
                                                    & (- (IData)((IData)(__VdfgRegularize_h6e95ff9d_0_119)))))) 
                                                 & (- (IData)((IData)(__VdfgRegularize_h6e95ff9d_0_73)))));
    }
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_113 = ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_38) 
                                                  & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_5));
    __VdfgRegularize_h6e95ff9d_0_34 = VL_MATCHMASKED_I(32, (IData)(__VdfgRegularize_h6e95ff9d_0_118), Vtb_a2o_visual__ConstPool__CONST_hcad9ca82_0);
    __Vtemp_2 = VL_MATCHMASKED_I(32, (IData)(__VdfgRegularize_h6e95ff9d_0_118), Vtb_a2o_visual__ConstPool__CONST_hae712211_0);
    __Vtemp_3 = VL_MATCHMASKED_I(32, (IData)(__VdfgRegularize_h6e95ff9d_0_118), Vtb_a2o_visual__ConstPool__CONST_hb4617e49_0);
    __Vtemp_4 = VL_MATCHMASKED_I(32, (IData)(__VdfgRegularize_h6e95ff9d_0_0), Vtb_a2o_visual__ConstPool__CONST_h4e0cf568_0);
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_181 = (0x000000ffU 
                                                  & ((IData)(__VdfgRegularize_h6e95ff9d_0_123)
                                                      ? Vtb_a2o_visual__ConstPool__TABLE_hcc0e056a_0
                                                     [__Vtemp_2]
                                                      : 
                                                     ((IData)(__VdfgRegularize_h6e95ff9d_0_122)
                                                       ? 
                                                      ((0U 
                                                        == (IData)(__VdfgRegularize_h6e95ff9d_0_0))
                                                        ? Vtb_a2o_visual__ConstPool__TABLE_h377dfdb7_0
                                                       [__VdfgRegularize_h6e95ff9d_0_34]
                                                        : 
                                                       ((1U 
                                                         == (IData)(__VdfgRegularize_h6e95ff9d_0_0))
                                                         ? Vtb_a2o_visual__ConstPool__TABLE_h3c2d2cfc_0
                                                        [__VdfgRegularize_h6e95ff9d_0_34]
                                                         : 
                                                        ((2U 
                                                          == (IData)(__VdfgRegularize_h6e95ff9d_0_0))
                                                          ? Vtb_a2o_visual__ConstPool__TABLE_h4ab47f75_0
                                                         [__VdfgRegularize_h6e95ff9d_0_34]
                                                          : Vtb_a2o_visual__ConstPool__TABLE_he7a41c67_0
                                                         [__VdfgRegularize_h6e95ff9d_0_34])))
                                                       : 
                                                      (((0U 
                                                         == (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_8)) 
                                                        & (0U 
                                                           == (IData)(__VdfgRegularize_h6e95ff9d_0_0)))
                                                        ? 
                                                       ((0U 
                                                         == (IData)(__VdfgRegularize_h6e95ff9d_0_118))
                                                         ? 0x45U
                                                         : 
                                                        ((1U 
                                                          == (IData)(__VdfgRegularize_h6e95ff9d_0_118))
                                                          ? 0x73U
                                                          : 0x63U))
                                                        : 
                                                       (((0x0dU 
                                                          == (IData)(__VdfgRegularize_h6e95ff9d_0_0)) 
                                                         & (0U 
                                                            == (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_8)))
                                                         ? 
                                                        ((0U 
                                                          == (IData)(__VdfgRegularize_h6e95ff9d_0_118))
                                                          ? 0x44U
                                                          : 
                                                         ((1U 
                                                           == (IData)(__VdfgRegularize_h6e95ff9d_0_118))
                                                           ? 0x65U
                                                           : 0x6cU))
                                                         : 
                                                        (((0U 
                                                           == (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_8)) 
                                                          & (0x0eU 
                                                             == (IData)(__VdfgRegularize_h6e95ff9d_0_0)))
                                                          ? 
                                                         ((0U 
                                                           == (IData)(__VdfgRegularize_h6e95ff9d_0_118))
                                                           ? 0x43U
                                                           : 
                                                          ((1U 
                                                            == (IData)(__VdfgRegularize_h6e95ff9d_0_118))
                                                            ? 0x4dU
                                                            : 0x44U))
                                                          : 
                                                         ((IData)(__VdfgRegularize_h6e95ff9d_0_71)
                                                           ? 
                                                          ((0U 
                                                            == (IData)(__VdfgRegularize_h6e95ff9d_0_118))
                                                            ? 0x55U
                                                            : 0x5fU)
                                                           : 
                                                          ((IData)(__VdfgRegularize_h6e95ff9d_0_22)
                                                            ? 0x4dU
                                                            : 
                                                           ((IData)(__VdfgRegularize_h6e95ff9d_0_168)
                                                             ? Vtb_a2o_visual__ConstPool__TABLE_h017e8601_0
                                                            [__VdfgRegularize_h6e95ff9d_0_34]
                                                             : 
                                                            ((IData)(__VdfgRegularize_h6e95ff9d_0_37)
                                                              ? 
                                                             ((0U 
                                                               == (IData)(__VdfgRegularize_h6e95ff9d_0_118))
                                                               ? 0x46U
                                                               : 0x47U)
                                                              : 
                                                             ((IData)(__VdfgRegularize_h6e95ff9d_0_97)
                                                               ? 0x52U
                                                               : 
                                                              ((IData)(__VdfgRegularize_h6e95ff9d_0_169)
                                                                ? Vtb_a2o_visual__ConstPool__TABLE_h65facfda_0
                                                               [__Vtemp_3]
                                                                : 
                                                               ((IData)(__VdfgRegularize_h6e95ff9d_0_226)
                                                                 ? Vtb_a2o_visual__ConstPool__TABLE_hd44c1dd2_0
                                                                [__VdfgRegularize_h6e95ff9d_0_34]
                                                                 : 
                                                                (((1U 
                                                                   == (IData)(__VdfgRegularize_h6e95ff9d_0_0)) 
                                                                  & (4U 
                                                                     == (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_8)))
                                                                  ? 0x41U
                                                                  : 
                                                                 (((3U 
                                                                    == (IData)(__VdfgRegularize_h6e95ff9d_0_0)) 
                                                                   & (4U 
                                                                      == (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_8)))
                                                                   ? 0x40U
                                                                   : 
                                                                  ((4U 
                                                                    == (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_8))
                                                                    ? Vtb_a2o_visual__ConstPool__TABLE_h0f510cdb_0
                                                                   [__Vtemp_4]
                                                                    : 
                                                                   ((IData)(__VdfgRegularize_h6e95ff9d_0_101)
                                                                     ? 
                                                                    ((IData)(0x20U) 
                                                                     + (IData)(__VdfgRegularize_h6e95ff9d_0_4))
                                                                     : (IData)(__VdfgRegularize_h6e95ff9d_0_4))))))))))))))))));
    __VdfgRegularize_h6e95ff9d_0_187 = ((2U == (IData)(__VdfgRegularize_h6e95ff9d_0_24)) 
                                        | (4U == (IData)(__VdfgRegularize_h6e95ff9d_0_24)));
    __VdfgRegularize_h6e95ff9d_0_183 = (1U & ((IData)(vlSelfRef.tb_a2o_visual__DOT__font_data) 
                                              >> (IData)(__VdfgRegularize_h6e95ff9d_0_24)));
    __Vtemp_5 = VL_MATCHMASKED_I(32, (0x0000000fU & 
                                      ((((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y) 
                                         - (IData)(0x0eU)) 
                                        - (IData)(7U)) 
                                       - (IData)(6U))), Vtb_a2o_visual__ConstPool__CONST_h0c7e2d64_0);
    __Vtemp_6 = VL_MATCHMASKED_I(32, (0x0000001fU & 
                                      (((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y) 
                                        - (IData)(0x1eU)) 
                                       - (IData)(7U))), Vtb_a2o_visual__ConstPool__CONST_h56f7134d_0);
    __Vtemp_7 = VL_MATCHMASKED_I(32, (0x0000000fU & 
                                      ((((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y) 
                                         - (IData)(0x0eU)) 
                                        - (IData)(7U)) 
                                       - (IData)(7U))), Vtb_a2o_visual__ConstPool__CONST_h0c7e2d64_0);
    if (__VdfgRegularize_h6e95ff9d_0_79) {
        __VdfgRegularize_h6e95ff9d_0_25 = ((((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_55)
                                              ? (((IData)(vlSelfRef.tb_a2o_visual__DOT__font_data) 
                                                  >> (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_208)) 
                                                 & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_78))
                                              : (((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_54)
                                                   ? 
                                                  (((IData)(vlSelfRef.tb_a2o_visual__DOT__font_data) 
                                                    >> (IData)(__VdfgRegularize_h6e95ff9d_0_202)) 
                                                   & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_77))
                                                   : 
                                                  ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_33)
                                                    ? 
                                                   ((0U 
                                                     != (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_105)) 
                                                    & (((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_52)
                                                         ? (IData)(__VdfgRegularize_h6e95ff9d_0_220)
                                                         : (IData)(__VdfgRegularize_h6e95ff9d_0_221)) 
                                                       & ((IData)(vlSelfRef.tb_a2o_visual__DOT__font_data) 
                                                          >> (IData)(__VdfgRegularize_h6e95ff9d_0_192))))
                                                    : 
                                                   ((((IData)(__VdfgRegularize_h6e95ff9d_0_177) 
                                                      & (IData)(__VdfgRegularize_h6e95ff9d_0_171))
                                                      ? 
                                                     (((1U 
                                                        == 
                                                        (7U 
                                                         & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_176))) 
                                                       & (3U 
                                                          == (IData)(__VdfgRegularize_h6e95ff9d_0_24))) 
                                                      | (((2U 
                                                           == 
                                                           (7U 
                                                            & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_176))) 
                                                          & (IData)(__VdfgRegularize_h6e95ff9d_0_187)) 
                                                         | (((3U 
                                                              == 
                                                              (7U 
                                                               & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_176))) 
                                                             & ((1U 
                                                                 == (IData)(__VdfgRegularize_h6e95ff9d_0_24)) 
                                                                | (5U 
                                                                   == (IData)(__VdfgRegularize_h6e95ff9d_0_24)))) 
                                                            | (((4U 
                                                                 == 
                                                                 (7U 
                                                                  & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_176))) 
                                                                & (IData)(__VdfgRegularize_h6e95ff9d_0_187)) 
                                                               | ((5U 
                                                                   == 
                                                                   (7U 
                                                                    & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_176))) 
                                                                  & (3U 
                                                                     == (IData)(__VdfgRegularize_h6e95ff9d_0_24)))))))
                                                      : 
                                                     ((IData)(__VdfgRegularize_h6e95ff9d_0_177) 
                                                      & ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_104)
                                                          ? 
                                                         (~ (IData)(__VdfgRegularize_h6e95ff9d_0_183))
                                                          : (IData)(__VdfgRegularize_h6e95ff9d_0_183)))) 
                                                    & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_50)))) 
                                                 & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_38))) 
                                            & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_5))
                                            ? (((~ (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_55)) 
                                                & ((~ (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_54)) 
                                                   & (((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_33)
                                                        ? (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_52)
                                                        : 
                                                       ((~ 
                                                         ((IData)(__VdfgRegularize_h6e95ff9d_0_167) 
                                                          | (IData)(__VdfgRegularize_h6e95ff9d_0_71))) 
                                                        & (IData)(vlSelfRef.tb_a2o_visual__DOT__commands_page))) 
                                                      & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_113))))
                                                ? 0x008f8c84U
                                                : 0x00f2eee2U)
                                            : (((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_5) 
                                                & ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_38) 
                                                   & ((IData)(__VdfgRegularize_h6e95ff9d_0_165) 
                                                      & (IData)(__VdfgRegularize_h6e95ff9d_0_246))))
                                                ? ((IData)(__VdfgRegularize_h6e95ff9d_0_214)
                                                    ? 0x003b5148U
                                                    : 
                                                   ((IData)(__VdfgRegularize_h6e95ff9d_0_215)
                                                     ? 0x0066522fU
                                                     : 0x004f504cU))
                                                : ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_113)
                                                    ? 
                                                   ((IData)(__VdfgRegularize_h6e95ff9d_0_214)
                                                     ? 0x00506d61U
                                                     : 
                                                    ((IData)(__VdfgRegularize_h6e95ff9d_0_215)
                                                      ? 0x008a7040U
                                                      : 0x00343633U))
                                                    : 
                                                   (((~ (IData)(vlSelfRef.tb_a2o_visual__DOT__game_page)) 
                                                     & ((~ (IData)(vlSelfRef.tb_a2o_visual__DOT__commands_page)) 
                                                        & ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_6) 
                                                           & ((~ (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_18)) 
                                                              & ((0x0073U 
                                                                  <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)) 
                                                                 & ((~ (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_9)) 
                                                                    & ((~ (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_17)) 
                                                                       & ((~ (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_10)) 
                                                                          & ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_16) 
                                                                             & ((0x004eU 
                                                                                <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)) 
                                                                                & ((0x0058U 
                                                                                > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)) 
                                                                                & ((0x00adU 
                                                                                <= (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)) 
                                                                                & ((0x00b3U 
                                                                                > (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)) 
                                                                                & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_5))))))))))))))
                                                     ? 0x00a8d89aU
                                                     : 
                                                    ((((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_146) 
                                                       | (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_147)) 
                                                      & (IData)(__VdfgRegularize_h6e95ff9d_0_233))
                                                      ? 0x0020211fU
                                                      : 
                                                     ((IData)(__VdfgRegularize_h6e95ff9d_0_233)
                                                       ? 0x00656864U
                                                       : 
                                                      (((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_244) 
                                                        & ((~ 
                                                            (((0U 
                                                               == 
                                                               (0x0000001fU 
                                                                & ((((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                                                     - (IData)(4U)) 
                                                                    - (IData)(0x000001f3U)) 
                                                                   >> 1U))) 
                                                              | (0x13U 
                                                                 == 
                                                                 (0x0000001fU 
                                                                  & ((((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                                                       - (IData)(4U)) 
                                                                      - (IData)(0x000001f3U)) 
                                                                     >> 1U)))) 
                                                             & ((0U 
                                                                 == 
                                                                 (0x0000001fU 
                                                                  & (((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y) 
                                                                      - (IData)(0x1eU)) 
                                                                     - (IData)(7U)))) 
                                                                | (0x13U 
                                                                   == 
                                                                   (0x0000001fU 
                                                                    & (((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y) 
                                                                        - (IData)(0x1eU)) 
                                                                       - (IData)(7U))))))) 
                                                           & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_5)))
                                                        ? 
                                                       ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_5)
                                                         ? 
                                                        ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_244)
                                                          ? 
                                                         ((((4U 
                                                             == 
                                                             (0x0000001fU 
                                                              & (((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y) 
                                                                  - (IData)(0x1eU)) 
                                                                 - (IData)(7U)))) 
                                                            & ((0x0bU 
                                                                == 
                                                                (0x0000001fU 
                                                                 & ((((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                                                      - (IData)(4U)) 
                                                                     - (IData)(0x000001f3U)) 
                                                                    >> 1U))) 
                                                               | (0x0cU 
                                                                  == 
                                                                  (0x0000001fU 
                                                                   & ((((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                                                        - (IData)(4U)) 
                                                                       - (IData)(0x000001f3U)) 
                                                                      >> 1U))))) 
                                                           | ((0x0bU 
                                                               == 
                                                               (0x0000001fU 
                                                                & ((((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                                                     - (IData)(4U)) 
                                                                    - (IData)(0x000001f3U)) 
                                                                   >> 1U))) 
                                                              & (5U 
                                                                 == 
                                                                 (0x0000001fU 
                                                                  & (((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y) 
                                                                      - (IData)(0x1eU)) 
                                                                     - (IData)(7U))))))
                                                           ? 0x0063c65aU
                                                           : 
                                                          ((VL_LTES_III(32, 0U, 
                                                                        VL_EXTENDS_II(32,6, 
                                                                                (0x0000003fU 
                                                                                & ((0x0000001fU 
                                                                                & ((((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                                                                - (IData)(4U)) 
                                                                                - (IData)(0x000001f3U)) 
                                                                                >> 1U)) 
                                                                                - (IData)(5U))))) 
                                                            & (VL_GTS_III(32, 0x0000000aU, 
                                                                          VL_EXTENDS_II(32,6, 
                                                                                (0x0000003fU 
                                                                                & ((0x0000001fU 
                                                                                & ((((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                                                                - (IData)(4U)) 
                                                                                - (IData)(0x000001f3U)) 
                                                                                >> 1U)) 
                                                                                - (IData)(5U))))) 
                                                               & (VL_LTES_III(32, 0U, 
                                                                              VL_EXTENDS_II(32,6, 
                                                                                (0x0000003fU 
                                                                                & ((0x0000001fU 
                                                                                & (((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y) 
                                                                                - (IData)(0x1eU)) 
                                                                                - (IData)(7U))) 
                                                                                - (IData)(6U))))) 
                                                                  & (VL_GTS_III(32, 9U, 
                                                                                VL_EXTENDS_II(32,6, 
                                                                                (0x0000003fU 
                                                                                & ((0x0000001fU 
                                                                                & (((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y) 
                                                                                - (IData)(0x1eU)) 
                                                                                - (IData)(7U))) 
                                                                                - (IData)(6U))))) 
                                                                     & ((9U 
                                                                         >= 
                                                                         (0x0000000fU 
                                                                          & ((IData)(9U) 
                                                                             - 
                                                                             VL_EXTENDS_II(4,6, 
                                                                                (0x0000003fU 
                                                                                & ((0x0000001fU 
                                                                                & ((((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                                                                - (IData)(4U)) 
                                                                                - (IData)(0x000001f3U)) 
                                                                                >> 1U)) 
                                                                                - (IData)(5U))))))) 
                                                                        & (Vtb_a2o_visual__ConstPool__TABLE_h5a464ada_0
                                                                           [__Vtemp_5] 
                                                                           >> 
                                                                           (0x0000000fU 
                                                                            & ((IData)(9U) 
                                                                               - 
                                                                               VL_EXTENDS_II(4,6, 
                                                                                (0x0000003fU 
                                                                                & ((0x0000001fU 
                                                                                & ((((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                                                                - (IData)(4U)) 
                                                                                - (IData)(0x000001f3U)) 
                                                                                >> 1U)) 
                                                                                - (IData)(5U))))))))))))
                                                            ? Vtb_a2o_visual__ConstPool__TABLE_hcae29695_0
                                                           [__Vtemp_6]
                                                            : 
                                                           ((VL_LTES_III(32, 0U, 
                                                                         VL_EXTENDS_II(32,6, 
                                                                                (0x0000003fU 
                                                                                & ((0x0000001fU 
                                                                                & ((((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                                                                - (IData)(4U)) 
                                                                                - (IData)(0x000001f3U)) 
                                                                                >> 1U)) 
                                                                                - (IData)(6U))))) 
                                                             & (VL_GTS_III(32, 0x0000000aU, 
                                                                           VL_EXTENDS_II(32,6, 
                                                                                (0x0000003fU 
                                                                                & ((0x0000001fU 
                                                                                & ((((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                                                                - (IData)(4U)) 
                                                                                - (IData)(0x000001f3U)) 
                                                                                >> 1U)) 
                                                                                - (IData)(6U))))) 
                                                                & (VL_LTES_III(32, 0U, 
                                                                               VL_EXTENDS_II(32,6, 
                                                                                (0x0000003fU 
                                                                                & ((0x0000001fU 
                                                                                & (((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y) 
                                                                                - (IData)(0x1eU)) 
                                                                                - (IData)(7U))) 
                                                                                - (IData)(7U))))) 
                                                                   & (VL_GTS_III(32, 9U, 
                                                                                VL_EXTENDS_II(32,6, 
                                                                                (0x0000003fU 
                                                                                & ((0x0000001fU 
                                                                                & (((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y) 
                                                                                - (IData)(0x1eU)) 
                                                                                - (IData)(7U))) 
                                                                                - (IData)(7U))))) 
                                                                      & ((9U 
                                                                          >= 
                                                                          (0x0000000fU 
                                                                           & ((IData)(9U) 
                                                                              - 
                                                                              VL_EXTENDS_II(4,6, 
                                                                                (0x0000003fU 
                                                                                & ((0x0000001fU 
                                                                                & ((((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                                                                - (IData)(4U)) 
                                                                                - (IData)(0x000001f3U)) 
                                                                                >> 1U)) 
                                                                                - (IData)(6U))))))) 
                                                                         & (Vtb_a2o_visual__ConstPool__TABLE_h5a464ada_0
                                                                            [__Vtemp_7] 
                                                                            >> 
                                                                            (0x0000000fU 
                                                                             & ((IData)(9U) 
                                                                                - 
                                                                                VL_EXTENDS_II(4,6, 
                                                                                (0x0000003fU 
                                                                                & ((0x0000001fU 
                                                                                & ((((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                                                                - (IData)(4U)) 
                                                                                - (IData)(0x000001f3U)) 
                                                                                >> 1U)) 
                                                                                - (IData)(6U))))))))))))
                                                             ? 0x00161715U
                                                             : 
                                                            (((0U 
                                                               == 
                                                               (0x0000001fU 
                                                                & ((((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                                                     - (IData)(4U)) 
                                                                    - (IData)(0x000001f3U)) 
                                                                   >> 1U))) 
                                                              | (0U 
                                                                 == 
                                                                 (0x0000001fU 
                                                                  & (((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y) 
                                                                      - (IData)(0x1eU)) 
                                                                     - (IData)(7U)))))
                                                              ? 0x0020211fU
                                                              : 
                                                             (((0x13U 
                                                                == 
                                                                (0x0000001fU 
                                                                 & ((((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x) 
                                                                      - (IData)(4U)) 
                                                                     - (IData)(0x000001f3U)) 
                                                                    >> 1U))) 
                                                               | (0x13U 
                                                                  == 
                                                                  (0x0000001fU 
                                                                   & (((IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y) 
                                                                       - (IData)(0x1eU)) 
                                                                      - (IData)(7U)))))
                                                               ? 0x005b5d57U
                                                               : 0x00343633U)))))
                                                          : 0x00343633U)
                                                         : 0x00343633U)
                                                        : 
                                                       ((IData)(__VdfgRegularize_h6e95ff9d_0_245)
                                                         ? 
                                                        ((((0x0074U 
                                                            == (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)) 
                                                           | ((0x0085U 
                                                               == (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)) 
                                                              | ((0x00a7U 
                                                                  == (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y)) 
                                                                 | (0x0096U 
                                                                    == (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__video_y))))) 
                                                          & (IData)(__VdfgRegularize_h6e95ff9d_0_245))
                                                          ? 0x004f504cU
                                                          : 0x00686a65U)
                                                         : 
                                                        ((((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_247) 
                                                           | ((5U 
                                                               == (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)) 
                                                              | (0x022aU 
                                                                 == (IData)(vlSelfRef.tb_a2o_visual__DOT__dut__DOT__source_x)))) 
                                                          & (IData)(__VdfgRegularize_h6e95ff9d_0_79))
                                                          ? 0x00b8b8b0U
                                                          : 0x00d0c4b1U)))))))));
        vlSelfRef.tb_a2o_visual__DOT__rgb_out = ((1U 
                                                  == (IData)(vlSelfRef.tb_a2o_visual__DOT__transparency))
                                                  ? 
                                                 ((0x00ff0000U 
                                                   & (((IData)(0x0018U) 
                                                       + 
                                                       ((0x000001feU 
                                                         & (__VdfgRegularize_h6e95ff9d_0_25 
                                                            >> 0x0000000fU)) 
                                                        + 
                                                        (0x000000ffU 
                                                         & (__VdfgRegularize_h6e95ff9d_0_25 
                                                            >> 0x00000010U)))) 
                                                      << 0x0000000eU)) 
                                                  | ((0x0000ff00U 
                                                      & (((IData)(0x0024U) 
                                                          + 
                                                          ((0x000001feU 
                                                            & (__VdfgRegularize_h6e95ff9d_0_25 
                                                               >> 7U)) 
                                                           + 
                                                           (0x000000ffU 
                                                            & (__VdfgRegularize_h6e95ff9d_0_25 
                                                               >> 8U)))) 
                                                         << 6U)) 
                                                     | (0x000000ffU 
                                                        & (((IData)(0x0018U) 
                                                            + 
                                                            ((0x000001feU 
                                                              & (__VdfgRegularize_h6e95ff9d_0_25 
                                                                 << 1U)) 
                                                             + 
                                                             (0x000000ffU 
                                                              & __VdfgRegularize_h6e95ff9d_0_25))) 
                                                           >> 2U))))
                                                  : 
                                                 ((2U 
                                                   == (IData)(vlSelfRef.tb_a2o_visual__DOT__transparency))
                                                   ? 
                                                  ((0x00ff0000U 
                                                    & (((IData)(0x0cU) 
                                                        + 
                                                        (0x0000007fU 
                                                         & (__VdfgRegularize_h6e95ff9d_0_25 
                                                            >> 0x00000011U))) 
                                                       << 0x00000010U)) 
                                                   | ((0x0000ff00U 
                                                       & (((IData)(0x12U) 
                                                           + 
                                                           (0x0000007fU 
                                                            & (__VdfgRegularize_h6e95ff9d_0_25 
                                                               >> 9U))) 
                                                          << 8U)) 
                                                      | (0x000000ffU 
                                                         & ((IData)(0x0cU) 
                                                            + 
                                                            (0x0000007fU 
                                                             & (__VdfgRegularize_h6e95ff9d_0_25 
                                                                >> 1U))))))
                                                   : 
                                                  ((3U 
                                                    == (IData)(vlSelfRef.tb_a2o_visual__DOT__transparency))
                                                    ? 
                                                   ((0x00ff0000U 
                                                     & (((IData)(0x0048U) 
                                                         + 
                                                         (0x000000ffU 
                                                          & (__VdfgRegularize_h6e95ff9d_0_25 
                                                             >> 0x00000010U))) 
                                                        << 0x0000000eU)) 
                                                    | ((0x0000ff00U 
                                                        & (((IData)(0x006cU) 
                                                            + 
                                                            (0x000000ffU 
                                                             & (__VdfgRegularize_h6e95ff9d_0_25 
                                                                >> 8U))) 
                                                           << 6U)) 
                                                       | (0x000000ffU 
                                                          & (((IData)(0x0048U) 
                                                              + 
                                                              (0x000000ffU 
                                                               & __VdfgRegularize_h6e95ff9d_0_25)) 
                                                             >> 2U))))
                                                    : __VdfgRegularize_h6e95ff9d_0_25)));
    } else {
        __VdfgRegularize_h6e95ff9d_0_25 = 0x00d0c4b1U;
        vlSelfRef.tb_a2o_visual__DOT__rgb_out = 0x00182418U;
    }
}

VL_ATTR_COLD bool Vtb_a2o_visual___024root___eval_phase__stl(Vtb_a2o_visual___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_visual___024root___eval_phase__stl\n"); );
    Vtb_a2o_visual__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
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
        Vtb_a2o_visual___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
    }
#endif
    __VstlExecute = Vtb_a2o_visual___024root___trigger_anySet__stl(vlSelfRef.__VstlTriggered);
    if (__VstlExecute) {
        {
            // Inlined CFunc: _eval_stl
            if ((1ULL & vlSelfRef.__VstlTriggered[0U])) {
                Vtb_a2o_visual___024root___stl_sequent__TOP__0(vlSelf);
            }
        }
    }
    return (__VstlExecute);
}

bool Vtb_a2o_visual___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 2> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_a2o_visual___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 2> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_visual___024root___dump_triggers__act\n"); );
    // Body
    if ((1U & (~ (IData)(Vtb_a2o_visual___024root___trigger_anySet__act(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: @(posedge tb_a2o_visual.clk)\n");
    }
    if ((1U & (IData)(triggers[1U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 64 is active: @(negedge tb_a2o_visual.clk)\n");
    }
    if ((1U & (IData)((triggers[1U] >> 1U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 65 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
}
#endif  // VL_DEBUG

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_a2o_visual___024root___dump_triggers__act_ext(const VlUnpacked<QData/*63:0*/, 3> &ext, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_visual___024root___dump_triggers__act_ext\n"); );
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
    Vtb_a2o_visual___024root___dump_triggers__act(vec, tag);
    j = 0U;
    do {
        pre[j] = ext[j];
        j = ((IData)(1U) + j);
    } while ((1U > j));
    do {
        pre[j] = 0ULL;
        j = ((IData)(1U) + j);
    } while ((2U > j));
    Vtb_a2o_visual___024root___dump_triggers__act(pre, 
                                                  VL_CONCATN_NNN(tag, " pre"s));
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_a2o_visual___024root___ctor_var_reset(Vtb_a2o_visual___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_visual___024root___ctor_var_reset\n"); );
    Vtb_a2o_visual__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    const uint64_t __VscopeHash = VL_MURMUR64_HASH(vlSelf->vlNamep);
    vlSelf->tb_a2o_visual__DOT__font_data = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 7668845963061579003ull);
    vlSelf->tb_a2o_visual__DOT__rgb_out = VL_SCOPED_RAND_RESET_I(24, __VscopeHash, 1716662744466209294ull);
    VL_SCOPED_RAND_RESET_W(128, vlSelf->tb_a2o_visual__DOT__game_name_b, __VscopeHash, 10730642833783774034ull);
    VL_SCOPED_RAND_RESET_W(72, vlSelf->tb_a2o_visual__DOT__game_cmd_key_b, __VscopeHash, 14321714456079712848ull);
    VL_SCOPED_RAND_RESET_W(72, vlSelf->tb_a2o_visual__DOT__game_cmd_key2_b, __VscopeHash, 16059948119970828252ull);
    vlSelf->tb_a2o_visual__DOT__game_cmd_len_b = VL_SCOPED_RAND_RESET_Q(45, __VscopeHash, 9398271318390829791ull);
    VL_SCOPED_RAND_RESET_W(1152, vlSelf->tb_a2o_visual__DOT__game_cmd_lbl_b, __VscopeHash, 17747843482549215529ull);
    for (int __Vi0 = 0; __Vi0 < 192; ++__Vi0) {
        for (int __Vi1 = 0; __Vi1 < 560; ++__Vi1) {
            vlSelf->tb_a2o_visual__DOT__frame[__Vi0][__Vi1] = VL_SCOPED_RAND_RESET_I(24, __VscopeHash, 12003842292055263935ull);
        }
    }
    for (int __Vi0 = 0; __Vi0 < 192; ++__Vi0) {
        for (int __Vi1 = 0; __Vi1 < 560; ++__Vi1) {
            vlSelf->tb_a2o_visual__DOT__saved[__Vi0][__Vi1] = VL_SCOPED_RAND_RESET_I(24, __VscopeHash, 794398138959668181ull);
        }
    }
    vlSelf->tb_a2o_visual__DOT__y = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 2237171913118467204ull);
    vlSelf->tb_a2o_visual__DOT__x = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 7789388886172207320ull);
    for (int __Vi0 = 0; __Vi0 < 8192; ++__Vi0) {
        vlSelf->tb_a2o_visual__DOT__u_font__DOT__font_rom[__Vi0] = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 1414508074453860263ull);
    }
    vlSelf->__Vtask_tb_a2o_visual__DOT__cmp_rcol__27__nd = 0;
    vlSelf->__Vtask_tb_a2o_visual__DOT__cmp_rcol__36__nd = 0;
    vlSelf->__Vtask_tb_a2o_visual__DOT__dump__43__idx = 0;
    vlSelf->__Vtask_tb_a2o_visual__DOT__dump__43__f = 0;
    vlSelf->__Vtask_tb_a2o_visual__DOT__cmp_rcol__45__nd = 0;
    vlSelf->__Vtask_tb_a2o_visual__DOT__cmp_rcol__54__nd = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_3 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_5 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_6 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_8 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_9 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_10 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_11 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_12 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_13 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_14 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_15 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_16 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_17 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_18 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_21 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_23 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_27 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_28 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_29 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_30 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_33 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_38 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_41 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_42 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_43 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_44 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_46 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_47 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_48 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_50 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_52 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_54 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_55 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_57 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_58 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_59 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_60 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_61 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_62 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_63 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_64 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_65 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_66 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_67 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_76 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_77 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_78 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_80 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_81 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_82 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_83 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_84 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_85 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_86 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_91 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_94 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_104 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_105 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_108 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_109 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_110 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_112 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_113 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_125 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_127 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_146 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_147 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_155 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_156 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_158 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_161 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_162 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_176 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_181 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_195 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_208 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_218 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_219 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_235 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_236 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_237 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_238 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_244 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_247 = 0;
    vlSelf->__Vdly__tb_a2o_visual__DOT__dut__DOT__hblank_d = 0;
    vlSelf->__Vdly__tb_a2o_visual__DOT__dut__DOT__source_x = 0;
    vlSelf->__Vdly__tb_a2o_visual__DOT__dut__DOT__video_y = 0;
    vlSelf->__Vdly__tb_a2o_visual__DOT__font_data = 0;
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VstlTriggered[__Vi0] = 0;
    }
    for (int __Vi0 = 0; __Vi0 < 3; ++__Vi0) {
        vlSelf->__VactTriggered[__Vi0] = 0;
    }
    for (int __Vi0 = 0; __Vi0 < 2; ++__Vi0) {
        vlSelf->__VactTriggeredAcc[__Vi0] = 0;
    }
    vlSelf->__Vtrigprevexpr___TOP__tb_a2o_visual__DOT__clk__0 = 0;
    for (int __Vi0 = 0; __Vi0 < 2; ++__Vi0) {
        vlSelf->__VnbaTriggered[__Vi0] = 0;
    }
    vlSelf->__Vi = 0;
}
