// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vtb_a2o_visual.h for the primary calling header

#ifndef VERILATED_VTB_A2O_VISUAL___024ROOT_H_
#define VERILATED_VTB_A2O_VISUAL___024ROOT_H_  // guard

#include "verilated.h"
#include "verilated_timing.h"


class Vtb_a2o_visual__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vtb_a2o_visual___024root final {
  public:

    // DESIGN SPECIFIC STATE
    // Anonymous structures to workaround compiler member-count bugs
    struct {
        CData/*0:0*/ tb_a2o_visual__DOT__clk;
        CData/*0:0*/ tb_a2o_visual__DOT__reset;
        CData/*0:0*/ tb_a2o_visual__DOT__commands_page;
        CData/*2:0*/ tb_a2o_visual__DOT__selected_row;
        CData/*3:0*/ tb_a2o_visual__DOT__selected_col;
        CData/*1:0*/ tb_a2o_visual__DOT__transparency;
        CData/*0:0*/ tb_a2o_visual__DOT__hblank;
        CData/*0:0*/ tb_a2o_visual__DOT__vblank;
        CData/*7:0*/ tb_a2o_visual__DOT__font_data;
        CData/*0:0*/ tb_a2o_visual__DOT__game_page;
        CData/*3:0*/ tb_a2o_visual__DOT__game_cell;
        CData/*3:0*/ tb_a2o_visual__DOT__game_cmd_count;
        CData/*0:0*/ tb_a2o_visual__DOT__dut__DOT__hblank_d;
        CData/*4:0*/ __Vtask_tb_a2o_visual__DOT__dump__43__idx;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_3;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_5;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_6;
        CData/*2:0*/ __VdfgRegularize_h6e95ff9d_0_8;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_9;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_10;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_11;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_12;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_13;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_14;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_15;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_16;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_17;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_18;
        CData/*3:0*/ __VdfgRegularize_h6e95ff9d_0_21;
        CData/*3:0*/ __VdfgRegularize_h6e95ff9d_0_23;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_27;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_28;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_29;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_30;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_33;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_38;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_41;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_42;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_43;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_44;
        CData/*2:0*/ __VdfgRegularize_h6e95ff9d_0_46;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_47;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_48;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_50;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_52;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_54;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_55;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_57;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_58;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_59;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_60;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_61;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_62;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_63;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_64;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_65;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_66;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_67;
        CData/*3:0*/ __VdfgRegularize_h6e95ff9d_0_76;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_77;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_78;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_80;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_81;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_82;
    };
    struct {
        CData/*3:0*/ __VdfgRegularize_h6e95ff9d_0_83;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_84;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_85;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_86;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_104;
        CData/*7:0*/ __VdfgRegularize_h6e95ff9d_0_105;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_108;
        CData/*7:0*/ __VdfgRegularize_h6e95ff9d_0_109;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_110;
        CData/*7:0*/ __VdfgRegularize_h6e95ff9d_0_112;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_113;
        CData/*3:0*/ __VdfgRegularize_h6e95ff9d_0_125;
        CData/*3:0*/ __VdfgRegularize_h6e95ff9d_0_127;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_146;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_147;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_156;
        CData/*3:0*/ __VdfgRegularize_h6e95ff9d_0_158;
        CData/*7:0*/ __VdfgRegularize_h6e95ff9d_0_161;
        CData/*3:0*/ __VdfgRegularize_h6e95ff9d_0_176;
        CData/*7:0*/ __VdfgRegularize_h6e95ff9d_0_181;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_195;
        CData/*2:0*/ __VdfgRegularize_h6e95ff9d_0_208;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_218;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_219;
        CData/*2:0*/ __VdfgRegularize_h6e95ff9d_0_235;
        CData/*7:0*/ __VdfgRegularize_h6e95ff9d_0_236;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_238;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_244;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_247;
        CData/*0:0*/ __Vdly__tb_a2o_visual__DOT__dut__DOT__hblank_d;
        CData/*7:0*/ __Vdly__tb_a2o_visual__DOT__font_data;
        CData/*0:0*/ __VstlFirstIteration;
        CData/*0:0*/ __VstlPhaseResult;
        CData/*0:0*/ __Vtrigprevexpr___TOP__tb_a2o_visual__DOT__clk__0;
        CData/*0:0*/ __VactPhaseResult;
        CData/*0:0*/ __VinactPhaseResult;
        CData/*0:0*/ __VnbaPhaseResult;
        SData/*9:0*/ tb_a2o_visual__DOT__dut__DOT__source_x;
        SData/*8:0*/ tb_a2o_visual__DOT__dut__DOT__video_y;
        SData/*8:0*/ __VdfgRegularize_h6e95ff9d_0_91;
        SData/*9:0*/ __VdfgRegularize_h6e95ff9d_0_94;
        SData/*9:0*/ __VdfgRegularize_h6e95ff9d_0_155;
        SData/*9:0*/ __VdfgRegularize_h6e95ff9d_0_237;
        SData/*9:0*/ __Vdly__tb_a2o_visual__DOT__dut__DOT__source_x;
        SData/*8:0*/ __Vdly__tb_a2o_visual__DOT__dut__DOT__video_y;
        IData/*23:0*/ tb_a2o_visual__DOT__rgb_out;
        VlWide<4>/*127:0*/ tb_a2o_visual__DOT__game_name_b;
        VlWide<3>/*71:0*/ tb_a2o_visual__DOT__game_cmd_key_b;
        VlWide<3>/*71:0*/ tb_a2o_visual__DOT__game_cmd_key2_b;
        VlWide<36>/*1151:0*/ tb_a2o_visual__DOT__game_cmd_lbl_b;
        IData/*31:0*/ tb_a2o_visual__DOT__y;
        IData/*31:0*/ tb_a2o_visual__DOT__x;
        IData/*31:0*/ tb_a2o_visual__DOT__nfail;
        IData/*31:0*/ tb_a2o_visual__DOT__ncheck;
        IData/*31:0*/ tb_a2o_visual__DOT__unnamedblk1__DOT__nink;
        IData/*31:0*/ tb_a2o_visual__DOT__unnamedblk1__DOT__nbadge;
        IData/*31:0*/ tb_a2o_visual__DOT__unnamedblk2__DOT__nbad;
        IData/*31:0*/ tb_a2o_visual__DOT__unnamedblk3__DOT__nink;
        IData/*31:0*/ __Vtask_tb_a2o_visual__DOT__cmp_rcol__27__nd;
        IData/*31:0*/ __Vtask_tb_a2o_visual__DOT__cmp_rcol__36__nd;
        IData/*31:0*/ __Vtask_tb_a2o_visual__DOT__dump__43__f;
        IData/*31:0*/ __Vtask_tb_a2o_visual__DOT__cmp_rcol__45__nd;
        IData/*31:0*/ __Vtask_tb_a2o_visual__DOT__cmp_rcol__54__nd;
        IData/*31:0*/ __VdfgRegularize_h6e95ff9d_0_162;
    };
    struct {
        IData/*31:0*/ __VactIterCount;
        IData/*31:0*/ __VinactIterCount;
        IData/*31:0*/ __Vi;
        QData/*44:0*/ tb_a2o_visual__DOT__game_cmd_len_b;
        VlUnpacked<VlUnpacked<IData/*23:0*/, 560>, 192> tb_a2o_visual__DOT__frame;
        VlUnpacked<VlUnpacked<IData/*23:0*/, 560>, 192> tb_a2o_visual__DOT__saved;
        VlUnpacked<CData/*7:0*/, 8192> tb_a2o_visual__DOT__u_font__DOT__font_rom;
        VlUnpacked<QData/*63:0*/, 1> __VstlTriggered;
        VlUnpacked<QData/*63:0*/, 3> __VactTriggered;
        VlUnpacked<QData/*63:0*/, 2> __VactTriggeredAcc;
        VlUnpacked<QData/*63:0*/, 2> __VnbaTriggered;
    };
    std::string __Vtask_tb_a2o_visual__DOT__chk__19__what;
    std::string __Vtask_tb_a2o_visual__DOT__chk__20__what;
    std::string __Vtask_tb_a2o_visual__DOT__chk__21__what;
    std::string __Vtask_tb_a2o_visual__DOT__chk__22__what;
    std::string __Vtask_tb_a2o_visual__DOT__chk__23__what;
    std::string __Vtask_tb_a2o_visual__DOT__cmp_rcol__27__what;
    std::string __Vtask_tb_a2o_visual__DOT__chk__28__what;
    std::string __Vtask_tb_a2o_visual__DOT__cmp_rcol__36__what;
    std::string __Vtask_tb_a2o_visual__DOT__chk__37__what;
    std::string __Vtask_tb_a2o_visual__DOT__cmp_rcol__45__what;
    std::string __Vtask_tb_a2o_visual__DOT__chk__46__what;
    std::string __Vtask_tb_a2o_visual__DOT__cmp_rcol__54__what;
    std::string __Vtask_tb_a2o_visual__DOT__chk__55__what;
    std::string __Vtask_tb_a2o_visual__DOT__chk__60__what;
    std::string __Vtask_tb_a2o_visual__DOT__chk__61__what;
    std::string __Vtask_tb_a2o_visual__DOT__chk__62__what;
    VlDelayScheduler __VdlySched;
    VlTriggerScheduler __VtrigSched_ha5254729__0;

    // INTERNAL VARIABLES
    Vtb_a2o_visual__Syms* vlSymsp;
    const char* vlNamep;

    // CONSTRUCTORS
    Vtb_a2o_visual___024root(Vtb_a2o_visual__Syms* symsp, const char* namep);
    ~Vtb_a2o_visual___024root();
    VL_UNCOPYABLE(Vtb_a2o_visual___024root);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
};


#endif  // guard
