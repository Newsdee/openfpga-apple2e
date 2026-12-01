// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vtb_a2o_render.h for the primary calling header

#ifndef VERILATED_VTB_A2O_RENDER___024ROOT_H_
#define VERILATED_VTB_A2O_RENDER___024ROOT_H_  // guard

#include "verilated.h"
#include "verilated_timing.h"
#include "verilated_force.h"


class Vtb_a2o_render__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vtb_a2o_render___024root final {
  public:

    // DESIGN SPECIFIC STATE
    // Anonymous structures to workaround compiler member-count bugs
    struct {
        CData/*0:0*/ tb_a2o_render__DOT__clk;
        CData/*0:0*/ tb_a2o_render__DOT__reset;
        CData/*0:0*/ tb_a2o_render__DOT__hblank;
        CData/*0:0*/ tb_a2o_render__DOT__vblank;
        CData/*0:0*/ tb_a2o_render__DOT__game_page;
        CData/*3:0*/ tb_a2o_render__DOT__game_cell;
        CData/*3:0*/ tb_a2o_render__DOT__game_cmd_count;
        CData/*0:0*/ tb_a2o_render__DOT__dut__DOT____VlemCall_15__has_symbol_pair;
        CData/*0:0*/ tb_a2o_render__DOT__dut__DOT____VlemCall_14__horizontal_edge;
        CData/*0:0*/ tb_a2o_render__DOT__dut__DOT____VlemCall_13__horizontal_edge;
        CData/*0:0*/ tb_a2o_render__DOT__dut__DOT____VlemCall_12__horizontal_edge;
        CData/*0:0*/ tb_a2o_render__DOT__dut__DOT____VlemCall_11__horizontal_edge;
        CData/*0:0*/ tb_a2o_render__DOT__dut__DOT____VlemCall_10__horizontal_edge;
        CData/*0:0*/ tb_a2o_render__DOT__dut__DOT____VlemCall_9__horizontal_edge;
        CData/*0:0*/ tb_a2o_render__DOT__dut__DOT____VlemCall_8__horizontal_edge;
        CData/*0:0*/ tb_a2o_render__DOT__dut__DOT____VlemCall_7__horizontal_edge;
        CData/*0:0*/ tb_a2o_render__DOT__dut__DOT____VlemCall_6__horizontal_edge;
        CData/*0:0*/ tb_a2o_render__DOT__dut__DOT____VlemCall_5__horizontal_edge;
        CData/*0:0*/ tb_a2o_render__DOT__dut__DOT____VlemCall_4__horizontal_edge;
        CData/*0:0*/ tb_a2o_render__DOT__dut__DOT____VlemCall_3__badge_logo_pixel;
        CData/*0:0*/ tb_a2o_render__DOT__dut__DOT____VlemCall_2__badge_logo_pixel;
        CData/*0:0*/ tb_a2o_render__DOT__dut__DOT____VlemCall_1__horizontal_edge;
        CData/*0:0*/ tb_a2o_render__DOT__dut__DOT____VlemCall_0__horizontal_edge;
        CData/*0:0*/ tb_a2o_render__DOT__dut__DOT__hblank_d;
        CData/*3:0*/ tb_a2o_render__DOT__dut__DOT__gcell;
        CData/*7:0*/ tb_a2o_render__DOT__dut__DOT__game_key2_sel;
        CData/*0:0*/ tb_a2o_render__DOT__dut__DOT__rcol_chrome;
        CData/*5:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_pixel__38__x;
        CData/*5:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_pixel__38__y;
        CData/*3:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_row__39__row;
        CData/*5:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_pixel__40__x;
        CData/*5:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_pixel__40__y;
        CData/*3:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_row__41__row;
        CData/*0:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_font_pixel__53__Vfuncout;
        CData/*2:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_font_pixel__53__column;
        CData/*0:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_font_pixel__54__Vfuncout;
        CData/*2:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_font_pixel__54__column;
        CData/*0:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_font_pixel__54__alternate;
        CData/*2:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__has_symbol_pair__55__row;
        CData/*3:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__has_symbol_pair__55__col;
        CData/*7:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__Vfuncout;
        CData/*2:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__row;
        CData/*3:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__col;
        CData/*0:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__shifted;
        CData/*0:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__caps;
        CData/*7:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__code;
        CData/*7:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__57__Vfuncout;
        CData/*2:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__57__row;
        CData/*3:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__57__col;
        CData/*7:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__Vfuncout;
        CData/*2:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__row;
        CData/*3:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__col;
        CData/*0:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__shifted;
        CData/*0:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__caps;
        CData/*7:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__code;
        CData/*7:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__59__Vfuncout;
        CData/*2:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__59__row;
        CData/*3:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__59__col;
        CData/*0:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_font_pixel__60__Vfuncout;
        CData/*2:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_font_pixel__60__column;
        CData/*2:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61__Vfuncout;
        CData/*2:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61__row;
        CData/*3:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61__col;
        CData/*0:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61__commands;
    };
    struct {
        CData/*2:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61____VlefCond_1;
        CData/*7:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61____VlefCall_0__key_character;
        CData/*7:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__62__Vfuncout;
        CData/*2:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__62__row;
        CData/*3:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__62__col;
        CData/*7:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__Vfuncout;
        CData/*2:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__row;
        CData/*3:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__col;
        CData/*3:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__slot;
        CData/*0:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__commands;
        CData/*7:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__Vfuncout;
        CData/*2:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__row;
        CData/*3:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__col;
        CData/*0:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__shifted;
        CData/*0:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__caps;
        CData/*7:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__code;
        CData/*7:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__65__Vfuncout;
        CData/*2:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__65__row;
        CData/*3:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__65__col;
        CData/*0:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_diamond_pixel__66__Vfuncout;
        CData/*2:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_diamond_pixel__66__x;
        CData/*2:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_diamond_pixel__66__y;
        CData/*0:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_diamond_pixel__66____VlefCall_0__diamond_pixel;
        CData/*0:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__diamond_pixel__67__Vfuncout;
        CData/*2:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__diamond_pixel__67__x;
        CData/*2:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__diamond_pixel__67__y;
        CData/*0:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_font_pixel__70__Vfuncout;
        CData/*2:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_font_pixel__70__column;
        CData/*0:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_font_pixel__70__alternate;
        CData/*1:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__blend_color__71__mode;
        CData/*0:0*/ __Vdly__tb_a2o_render__DOT__dut__DOT__hblank_d;
        CData/*0:0*/ __Vtrigprevexpr___TOP__tb_a2o_render__DOT__dut__DOT__rcol_chrome__0;
        CData/*0:0*/ __VstlDidInit;
        CData/*0:0*/ __VstlFirstIteration;
        CData/*0:0*/ __VstlPhaseResult;
        CData/*0:0*/ __Vtrigprevexpr___TOP__tb_a2o_render__DOT__clk__0;
        CData/*0:0*/ __VactPhaseResult;
        CData/*0:0*/ __VinactPhaseResult;
        CData/*0:0*/ __VnbaPhaseResult;
        SData/*9:0*/ tb_a2o_render__DOT__dut__DOT__source_x;
        SData/*9:0*/ tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS17;
        SData/*9:0*/ tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS16;
        SData/*9:0*/ tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS15;
        SData/*9:0*/ tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS14;
        SData/*9:0*/ tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS13;
        SData/*9:0*/ tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS12;
        SData/*9:0*/ tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS11;
        SData/*9:0*/ tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS10;
        SData/*9:0*/ tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS9;
        SData/*9:0*/ tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS8;
        SData/*9:0*/ tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS7;
        SData/*9:0*/ tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS6;
        SData/*9:0*/ tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS5;
        SData/*9:0*/ tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS4;
        SData/*9:0*/ tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS3;
        SData/*9:0*/ tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS2;
        SData/*9:0*/ tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS1;
        SData/*9:0*/ tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS0;
        SData/*8:0*/ tb_a2o_render__DOT__dut__DOT__video_y;
        SData/*8:0*/ tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS17;
        SData/*8:0*/ tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS16;
        SData/*8:0*/ tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS15;
        SData/*8:0*/ tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS14;
        SData/*8:0*/ tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS13;
    };
    struct {
        SData/*8:0*/ tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS12;
        SData/*8:0*/ tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS11;
        SData/*8:0*/ tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS10;
        SData/*8:0*/ tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS9;
        SData/*8:0*/ tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS8;
        SData/*8:0*/ tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS7;
        SData/*8:0*/ tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS6;
        SData/*8:0*/ tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS5;
        SData/*8:0*/ tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS4;
        SData/*8:0*/ tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS3;
        SData/*8:0*/ tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS2;
        SData/*8:0*/ tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS1;
        SData/*8:0*/ tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS0;
        SData/*9:0*/ tb_a2o_render__DOT__dut__DOT__video_x;
        SData/*10:0*/ tb_a2o_render__DOT__dut__DOT__label_right;
        SData/*10:0*/ tb_a2o_render__DOT__dut__DOT__badge_left;
        SData/*9:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_pixel__38__row_bits;
        SData/*9:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_row__39__Vfuncout;
        SData/*9:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_pixel__40__row_bits;
        SData/*9:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_row__41__Vfuncout;
        SData/*9:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__horizontal_edge__46__target;
        SData/*9:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__horizontal_edge__47__target;
        SData/*9:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__horizontal_edge__48__target;
        SData/*9:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__horizontal_edge__49__target;
        SData/*9:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__horizontal_edge__50__target;
        SData/*9:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__horizontal_edge__51__target;
        SData/*9:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__horizontal_edge__52__target;
        SData/*9:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__blend75__74__red_sum;
        SData/*9:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__blend75__74__green_sum;
        SData/*9:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__blend75__74__blue_sum;
        SData/*9:0*/ __Vdly__tb_a2o_render__DOT__dut__DOT__source_x;
        SData/*9:0*/ __VdlyMask__tb_a2o_render__DOT__dut__DOT__source_x;
        SData/*8:0*/ __Vdly__tb_a2o_render__DOT__dut__DOT__video_y;
        SData/*8:0*/ __VdlyMask__tb_a2o_render__DOT__dut__DOT__video_y;
        IData/*23:0*/ tb_a2o_render__DOT__rgb_out;
        VlWide<4>/*127:0*/ tb_a2o_render__DOT__game_name_b;
        VlWide<3>/*71:0*/ tb_a2o_render__DOT__game_cmd_key_b;
        VlWide<3>/*71:0*/ tb_a2o_render__DOT__game_cmd_key2_b;
        VlWide<36>/*1151:0*/ tb_a2o_render__DOT__game_cmd_lbl_b;
        IData/*31:0*/ tb_a2o_render__DOT__nfail;
        IData/*31:0*/ tb_a2o_render__DOT__ncheck;
        IData/*23:0*/ tb_a2o_render__DOT__dut__DOT____VlemCall_16__blend_color;
        IData/*31:0*/ __Vtask_tb_a2o_render__DOT__sample__0__x;
        IData/*31:0*/ __Vtask_tb_a2o_render__DOT__sample__0__y;
        IData/*31:0*/ __Vtask_tb_a2o_render__DOT__sample__2__x;
        IData/*31:0*/ __Vtask_tb_a2o_render__DOT__sample__2__y;
        IData/*31:0*/ __Vtask_tb_a2o_render__DOT__sample__4__x;
        IData/*31:0*/ __Vtask_tb_a2o_render__DOT__sample__4__y;
        IData/*31:0*/ __Vtask_tb_a2o_render__DOT__sample__6__x;
        IData/*31:0*/ __Vtask_tb_a2o_render__DOT__sample__6__y;
        IData/*31:0*/ __Vtask_tb_a2o_render__DOT__sample__8__x;
        IData/*31:0*/ __Vtask_tb_a2o_render__DOT__sample__8__y;
        IData/*31:0*/ __Vtask_tb_a2o_render__DOT__sample__10__x;
        IData/*31:0*/ __Vtask_tb_a2o_render__DOT__sample__10__y;
        IData/*31:0*/ __Vtask_tb_a2o_render__DOT__sample__12__x;
        IData/*31:0*/ __Vtask_tb_a2o_render__DOT__sample__12__y;
        IData/*31:0*/ __Vtask_tb_a2o_render__DOT__sample__14__x;
        IData/*31:0*/ __Vtask_tb_a2o_render__DOT__sample__14__y;
        IData/*31:0*/ __Vtask_tb_a2o_render__DOT__sample__16__x;
        IData/*31:0*/ __Vtask_tb_a2o_render__DOT__sample__16__y;
        IData/*31:0*/ __Vtask_tb_a2o_render__DOT__sample__18__x;
        IData/*31:0*/ __Vtask_tb_a2o_render__DOT__sample__18__y;
        IData/*31:0*/ __Vtask_tb_a2o_render__DOT__sample__20__x;
        IData/*31:0*/ __Vtask_tb_a2o_render__DOT__sample__20__y;
    };
    struct {
        IData/*31:0*/ __Vtask_tb_a2o_render__DOT__sample__22__x;
        IData/*31:0*/ __Vtask_tb_a2o_render__DOT__sample__22__y;
        IData/*31:0*/ __Vtask_tb_a2o_render__DOT__sample__24__x;
        IData/*31:0*/ __Vtask_tb_a2o_render__DOT__sample__24__y;
        IData/*31:0*/ __Vtask_tb_a2o_render__DOT__sample__26__x;
        IData/*31:0*/ __Vtask_tb_a2o_render__DOT__sample__26__y;
        IData/*31:0*/ __Vtask_tb_a2o_render__DOT__sample__28__x;
        IData/*31:0*/ __Vtask_tb_a2o_render__DOT__sample__28__y;
        IData/*31:0*/ __Vtask_tb_a2o_render__DOT__sample__30__x;
        IData/*31:0*/ __Vtask_tb_a2o_render__DOT__sample__30__y;
        IData/*31:0*/ __Vtask_tb_a2o_render__DOT__sample__32__x;
        IData/*31:0*/ __Vtask_tb_a2o_render__DOT__sample__32__y;
        IData/*31:0*/ __Vtask_tb_a2o_render__DOT__sample__34__x;
        IData/*31:0*/ __Vtask_tb_a2o_render__DOT__sample__34__y;
        IData/*23:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__blend_color__71__background;
        IData/*23:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__blend_color__71__foreground;
        IData/*23:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__blend50__73__background;
        IData/*23:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__blend50__73__foreground;
        IData/*23:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__blend75__74__background;
        IData/*23:0*/ __Vfunc_tb_a2o_render__DOT__dut__DOT__blend75__74__foreground;
        IData/*31:0*/ __VactIterCount;
        IData/*31:0*/ __VinactIterCount;
        IData/*31:0*/ __Vi;
        QData/*44:0*/ tb_a2o_render__DOT__game_cmd_len_b;
        VlUnpacked<QData/*63:0*/, 2> __VstlTriggered;
        VlUnpacked<QData/*63:0*/, 3> __VactTriggered;
        VlUnpacked<QData/*63:0*/, 2> __VactTriggeredAcc;
        VlUnpacked<QData/*63:0*/, 2> __VnbaTriggered;
    };
    VlForceVec tb_a2o_render__DOT__dut__DOT__source_x__VforceVec;
    VlForceVec tb_a2o_render__DOT__dut__DOT__video_y__VforceVec;
    std::string __Vtask_tb_a2o_render__DOT__chk__1__what;
    std::string __Vtask_tb_a2o_render__DOT__chk__3__what;
    std::string __Vtask_tb_a2o_render__DOT__chk__5__what;
    std::string __Vtask_tb_a2o_render__DOT__chk__7__what;
    std::string __Vtask_tb_a2o_render__DOT__chk__9__what;
    std::string __Vtask_tb_a2o_render__DOT__chk__11__what;
    std::string __Vtask_tb_a2o_render__DOT__chk__13__what;
    std::string __Vtask_tb_a2o_render__DOT__chk__15__what;
    std::string __Vtask_tb_a2o_render__DOT__chk__17__what;
    std::string __Vtask_tb_a2o_render__DOT__chk__19__what;
    std::string __Vtask_tb_a2o_render__DOT__chk__21__what;
    std::string __Vtask_tb_a2o_render__DOT__chk__23__what;
    std::string __Vtask_tb_a2o_render__DOT__chk__25__what;
    std::string __Vtask_tb_a2o_render__DOT__chk__27__what;
    std::string __Vtask_tb_a2o_render__DOT__chk__29__what;
    std::string __Vtask_tb_a2o_render__DOT__chk__31__what;
    std::string __Vtask_tb_a2o_render__DOT__chk__33__what;
    std::string __Vtask_tb_a2o_render__DOT__chk__35__what;
    VlDelayScheduler __VdlySched;
    VlTriggerScheduler __VtrigSched_h2127ded5__0;

    // INTERNAL VARIABLES
    Vtb_a2o_render__Syms* vlSymsp;
    const char* vlNamep;

    // CONSTRUCTORS
    Vtb_a2o_render___024root(Vtb_a2o_render__Syms* symsp, const char* namep);
    ~Vtb_a2o_render___024root();
    VL_UNCOPYABLE(Vtb_a2o_render___024root);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
};


#endif  // guard
