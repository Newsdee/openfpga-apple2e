// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vtb_a2o_game.h for the primary calling header

#ifndef VERILATED_VTB_A2O_GAME___024ROOT_H_
#define VERILATED_VTB_A2O_GAME___024ROOT_H_  // guard

#include "verilated.h"
#include "verilated_timing.h"


class Vtb_a2o_game__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vtb_a2o_game___024root final {
  public:

    // DESIGN SPECIFIC STATE
    // Anonymous structures to workaround compiler member-count bugs
    struct {
        CData/*0:0*/ tb_a2o_game__DOT__clk;
        CData/*0:0*/ tb_a2o_game__DOT__reset;
        CData/*0:0*/ tb_a2o_game__DOT__en_r;
        CData/*0:0*/ tb_a2o_game__DOT__en_set;
        CData/*0:0*/ tb_a2o_game__DOT__profile_valid;
        CData/*3:0*/ tb_a2o_game__DOT__page_count;
        CData/*0:0*/ tb_a2o_game__DOT__cache_valid;
        CData/*3:0*/ tb_a2o_game__DOT__cmd_count_r;
        CData/*0:0*/ tb_a2o_game__DOT__game_active;
        CData/*0:0*/ tb_a2o_game__DOT__game_nav_left;
        CData/*0:0*/ tb_a2o_game__DOT__game_nav_right;
        CData/*0:0*/ tb_a2o_game__DOT__game_nav_up;
        CData/*0:0*/ tb_a2o_game__DOT__game_confirm_pressed;
        CData/*6:0*/ tb_a2o_game__DOT__a2o_key;
        CData/*0:0*/ tb_a2o_game__DOT__a2o_press;
        CData/*0:0*/ tb_a2o_game__DOT__a2o_release;
        CData/*2:0*/ tb_a2o_game__DOT__page_idx;
        CData/*3:0*/ tb_a2o_game__DOT__gcell;
        CData/*0:0*/ tb_a2o_game__DOT__on_cmd;
        CData/*0:0*/ tb_a2o_game__DOT__active;
        CData/*0:0*/ tb_a2o_game__DOT__commands_page;
        CData/*2:0*/ tb_a2o_game__DOT__selected_row;
        CData/*3:0*/ tb_a2o_game__DOT__selected_col;
        CData/*0:0*/ tb_a2o_game__DOT__virtual_event;
        CData/*0:0*/ tb_a2o_game__DOT__virtual_pressed;
        CData/*6:0*/ tb_a2o_game__DOT__virtual_code;
        CData/*0:0*/ tb_a2o_game__DOT__enabled_toggle;
        CData/*3:0*/ tb_a2o_game__DOT__game__DOT__np;
        CData/*0:0*/ tb_a2o_game__DOT__game__DOT__multipage;
        CData/*0:0*/ tb_a2o_game__DOT__game__DOT__pending;
        CData/*2:0*/ tb_a2o_game__DOT__game__DOT__saved_page;
        CData/*0:0*/ tb_a2o_game__DOT__game__DOT__have_profile;
        CData/*3:0*/ tb_a2o_game__DOT__game__DOT__ncell;
        CData/*3:0*/ tb_a2o_game__DOT__game__DOT__gcell_col;
        CData/*3:0*/ tb_a2o_game__DOT__dut__DOT____VlemCall_2__row_last_col;
        CData/*3:0*/ tb_a2o_game__DOT__dut__DOT____VlemCall_1__row_last_col;
        CData/*3:0*/ tb_a2o_game__DOT__dut__DOT____VlemCall_0__row_last_col;
        CData/*0:0*/ tb_a2o_game__DOT__dut__DOT__shift_latched;
        CData/*0:0*/ tb_a2o_game__DOT__dut__DOT__control_latched;
        CData/*0:0*/ tb_a2o_game__DOT__dut__DOT__caps_latched;
        CData/*0:0*/ tb_a2o_game__DOT__dut__DOT__shift_active;
        CData/*0:0*/ tb_a2o_game__DOT__dut__DOT__control_active;
        CData/*0:0*/ tb_a2o_game__DOT__dut__DOT__open_apple;
        CData/*0:0*/ tb_a2o_game__DOT__dut__DOT__closed_apple;
        CData/*0:0*/ tb_a2o_game__DOT__dut__DOT__overlay_top;
        CData/*0:0*/ tb_a2o_game__DOT__dut__DOT__raw_toggle;
        CData/*0:0*/ tb_a2o_game__DOT__dut__DOT__virtual_key_down;
        CData/*2:0*/ tb_a2o_game__DOT__dut__DOT__command;
        CData/*0:0*/ tb_a2o_game__DOT__dut__DOT__game_page;
        CData/*0:0*/ tb_a2o_game__DOT__dut__DOT__saved_game;
        CData/*6:0*/ tb_a2o_game__DOT__dut__DOT__joystick_buttons_d;
        CData/*2:0*/ tb_a2o_game__DOT__dut__DOT__virtual_key_source;
        CData/*0:0*/ tb_a2o_game__DOT__dut__DOT__enabled_d;
        CData/*2:0*/ tb_a2o_game__DOT__dut__DOT__saved_row;
        CData/*3:0*/ tb_a2o_game__DOT__dut__DOT__saved_col;
        CData/*0:0*/ tb_a2o_game__DOT__dut__DOT__physical_left_shift;
        CData/*0:0*/ tb_a2o_game__DOT__dut__DOT__physical_right_shift;
        CData/*0:0*/ tb_a2o_game__DOT__dut__DOT__physical_control;
        CData/*2:0*/ tb_a2o_game__DOT__dut__DOT__direction;
        CData/*0:0*/ tb_a2o_game__DOT__dut__DOT__first_step_done;
        CData/*0:0*/ tb_a2o_game__DOT__dut__DOT__repeat_active;
        CData/*1:0*/ tb_a2o_game__DOT__dut__DOT__repeat_stage;
        CData/*0:0*/ tb_a2o_game__DOT__dut__DOT__snapped;
        CData/*0:0*/ tb_a2o_game__DOT__dut__DOT__back_repeat_active;
    };
    struct {
        CData/*1:0*/ tb_a2o_game__DOT__dut__DOT__back_repeat_stage;
        CData/*0:0*/ tb_a2o_game__DOT__dut__DOT__new_event;
        CData/*0:0*/ tb_a2o_game__DOT__dut__DOT__joystick_fire_pressed;
        CData/*0:0*/ tb_a2o_game__DOT__dut__DOT__joystick_fire_released;
        CData/*3:0*/ tb_a2o_game__DOT__dut__DOT__directions;
        CData/*2:0*/ tb_a2o_game__DOT__dut__DOT__next_direction;
        CData/*0:0*/ tb_a2o_game__DOT__dut__DOT__locked_direction_held;
        CData/*0:0*/ tb_a2o_game__DOT__dut__DOT__direction_press;
        CData/*1:0*/ tb_a2o_game__DOT__dut__DOT__effective_repeat_stage;
        CData/*0:0*/ tb_a2o_game__DOT__dut__DOT__navigation_snap_due;
        CData/*0:0*/ tb_a2o_game__DOT__dut__DOT__navigation_first_repeat_due;
        CData/*0:0*/ tb_a2o_game__DOT__dut__DOT__navigation_repeat_due;
        CData/*0:0*/ tb_a2o_game__DOT__dut__DOT__navigation_right;
        CData/*0:0*/ tb_a2o_game__DOT__dut__DOT__navigation_left;
        CData/*0:0*/ tb_a2o_game__DOT__dut__DOT__navigation_down;
        CData/*0:0*/ tb_a2o_game__DOT__dut__DOT__navigation_up;
        CData/*1:0*/ tb_a2o_game__DOT__dut__DOT__effective_back_repeat_stage;
        CData/*0:0*/ tb_a2o_game__DOT__dut__DOT__back_pressed;
        CData/*0:0*/ tb_a2o_game__DOT__dut__DOT__back_first_repeat_due;
        CData/*0:0*/ tb_a2o_game__DOT__dut__DOT__back_repeat_due;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_2;
        CData/*6:0*/ __VdfgRegularize_h6e95ff9d_0_4;
        CData/*0:0*/ __Vdly__tb_a2o_game__DOT__en_r;
        CData/*0:0*/ __Vdly__tb_a2o_game__DOT__a2o_press;
        CData/*0:0*/ __Vdly__tb_a2o_game__DOT__a2o_release;
        CData/*3:0*/ __Vdly__tb_a2o_game__DOT__gcell;
        CData/*2:0*/ __Vdly__tb_a2o_game__DOT__page_idx;
        CData/*0:0*/ __Vdly__tb_a2o_game__DOT__on_cmd;
        CData/*0:0*/ __Vdly__tb_a2o_game__DOT__game__DOT__pending;
        CData/*2:0*/ __Vdly__tb_a2o_game__DOT__game__DOT__saved_page;
        CData/*0:0*/ __Vdly__tb_a2o_game__DOT__game__DOT__have_profile;
        CData/*6:0*/ __Vdly__tb_a2o_game__DOT__a2o_key;
        CData/*3:0*/ __Vdly__tb_a2o_game__DOT__game__DOT__np;
        CData/*0:0*/ __Vdly__tb_a2o_game__DOT__game__DOT__multipage;
        CData/*0:0*/ __Vdly__tb_a2o_game__DOT__dut__DOT__raw_toggle;
        CData/*0:0*/ __Vdly__tb_a2o_game__DOT__dut__DOT__enabled_d;
        CData/*0:0*/ __Vdly__tb_a2o_game__DOT__enabled_toggle;
        CData/*0:0*/ __Vdly__tb_a2o_game__DOT__active;
        CData/*0:0*/ __Vdly__tb_a2o_game__DOT__commands_page;
        CData/*0:0*/ __Vdly__tb_a2o_game__DOT__dut__DOT__game_page;
        CData/*0:0*/ __Vdly__tb_a2o_game__DOT__dut__DOT__saved_game;
        CData/*2:0*/ __Vdly__tb_a2o_game__DOT__selected_row;
        CData/*3:0*/ __Vdly__tb_a2o_game__DOT__selected_col;
        CData/*2:0*/ __Vdly__tb_a2o_game__DOT__dut__DOT__saved_row;
        CData/*3:0*/ __Vdly__tb_a2o_game__DOT__dut__DOT__saved_col;
        CData/*0:0*/ __Vdly__tb_a2o_game__DOT__dut__DOT__shift_latched;
        CData/*0:0*/ __Vdly__tb_a2o_game__DOT__dut__DOT__control_latched;
        CData/*0:0*/ __Vdly__tb_a2o_game__DOT__dut__DOT__caps_latched;
        CData/*0:0*/ __Vdly__tb_a2o_game__DOT__dut__DOT__open_apple;
        CData/*0:0*/ __Vdly__tb_a2o_game__DOT__dut__DOT__closed_apple;
        CData/*0:0*/ __Vdly__tb_a2o_game__DOT__dut__DOT__overlay_top;
        CData/*0:0*/ __Vdly__tb_a2o_game__DOT__virtual_event;
        CData/*0:0*/ __Vdly__tb_a2o_game__DOT__virtual_pressed;
        CData/*6:0*/ __Vdly__tb_a2o_game__DOT__virtual_code;
        CData/*0:0*/ __Vdly__tb_a2o_game__DOT__dut__DOT__virtual_key_down;
        CData/*2:0*/ __Vdly__tb_a2o_game__DOT__dut__DOT__virtual_key_source;
        CData/*2:0*/ __Vdly__tb_a2o_game__DOT__dut__DOT__command;
        CData/*2:0*/ __Vdly__tb_a2o_game__DOT__dut__DOT__direction;
        CData/*0:0*/ __Vdly__tb_a2o_game__DOT__dut__DOT__first_step_done;
        CData/*0:0*/ __Vdly__tb_a2o_game__DOT__dut__DOT__repeat_active;
        CData/*1:0*/ __Vdly__tb_a2o_game__DOT__dut__DOT__repeat_stage;
        CData/*0:0*/ __Vdly__tb_a2o_game__DOT__dut__DOT__snapped;
        CData/*0:0*/ __Vdly__tb_a2o_game__DOT__dut__DOT__back_repeat_active;
        CData/*1:0*/ __Vdly__tb_a2o_game__DOT__dut__DOT__back_repeat_stage;
    };
    struct {
        CData/*0:0*/ __Vdly__tb_a2o_game__DOT__dut__DOT__physical_left_shift;
        CData/*0:0*/ __Vdly__tb_a2o_game__DOT__dut__DOT__physical_control;
        CData/*6:0*/ __Vdly__tb_a2o_game__DOT__dut__DOT__joystick_buttons_d;
        CData/*0:0*/ __Vdly__tb_a2o_game__DOT__dut__DOT__physical_right_shift;
        CData/*0:0*/ __VstlFirstIteration;
        CData/*0:0*/ __VstlPhaseResult;
        CData/*0:0*/ __Vtrigprevexpr___TOP__tb_a2o_game__DOT__clk__0;
        CData/*0:0*/ __Vtrigprevexpr___TOP__tb_a2o_game__DOT__virtual_event__0;
        CData/*0:0*/ __VactPhaseResult;
        CData/*0:0*/ __VinactPhaseResult;
        CData/*0:0*/ __VnbaPhaseResult;
        SData/*15:0*/ tb_a2o_game__DOT__joystick;
        SData/*10:0*/ tb_a2o_game__DOT__dut__DOT__filtered_ps2_key;
        SData/*10:0*/ tb_a2o_game__DOT__dut__DOT__reset_counter;
        SData/*13:0*/ tb_a2o_game__DOT__dut__DOT__ms_divider;
        SData/*10:0*/ __Vdly__tb_a2o_game__DOT__dut__DOT__filtered_ps2_key;
        SData/*10:0*/ __Vdly__tb_a2o_game__DOT__dut__DOT__reset_counter;
        SData/*13:0*/ __Vdly__tb_a2o_game__DOT__dut__DOT__ms_divider;
        VlWide<3>/*71:0*/ tb_a2o_game__DOT__cmd_key_b;
        IData/*31:0*/ tb_a2o_game__DOT__nfail;
        IData/*31:0*/ tb_a2o_game__DOT__ncheck;
        IData/*31:0*/ tb_a2o_game__DOT__ev_count;
        IData/*31:0*/ tb_a2o_game__DOT__dpad__Vstatic__b;
        IData/*31:0*/ tb_a2o_game__DOT__goto_cmd__Vstatic__g;
        IData/*31:0*/ tb_a2o_game__DOT__game_goto_cmd__Vstatic__g;
        IData/*31:0*/ tb_a2o_game__DOT__unnamedblk1__DOT__e0;
        IData/*16:0*/ tb_a2o_game__DOT__dut__DOT__hold_counter;
        IData/*31:0*/ tb_a2o_game__DOT__dut__DOT__hold_elapsed_ms;
        IData/*31:0*/ tb_a2o_game__DOT__dut__DOT__step_elapsed_ms;
        IData/*31:0*/ tb_a2o_game__DOT__dut__DOT__back_hold_elapsed_ms;
        IData/*31:0*/ tb_a2o_game__DOT__dut__DOT__back_step_elapsed_ms;
        IData/*31:0*/ tb_a2o_game__DOT__dut__DOT__next_hold_elapsed_ms;
        IData/*31:0*/ tb_a2o_game__DOT__dut__DOT__next_step_elapsed_ms;
        IData/*31:0*/ tb_a2o_game__DOT__dut__DOT__next_back_hold_elapsed_ms;
        IData/*31:0*/ tb_a2o_game__DOT__dut__DOT__next_back_step_elapsed_ms;
        IData/*16:0*/ __Vdly__tb_a2o_game__DOT__dut__DOT__hold_counter;
        IData/*31:0*/ __Vdly__tb_a2o_game__DOT__dut__DOT__hold_elapsed_ms;
        IData/*31:0*/ __Vdly__tb_a2o_game__DOT__dut__DOT__step_elapsed_ms;
        IData/*31:0*/ __Vdly__tb_a2o_game__DOT__dut__DOT__back_hold_elapsed_ms;
        IData/*31:0*/ __Vdly__tb_a2o_game__DOT__dut__DOT__back_step_elapsed_ms;
        IData/*31:0*/ __VactIterCount;
        IData/*31:0*/ __VinactIterCount;
        IData/*31:0*/ __Vi;
        VlUnpacked<QData/*63:0*/, 1> __VstlTriggered;
        VlUnpacked<QData/*63:0*/, 3> __VactTriggered;
        VlUnpacked<QData/*63:0*/, 2> __VactTriggeredAcc;
        VlUnpacked<QData/*63:0*/, 2> __VnbaTriggered;
    };
    std::string __Vtask_tb_a2o_game__DOT__chk__4__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__15__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__22__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__29__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__30__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__38__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__45__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__46__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__51__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__58__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__59__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__60__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__65__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__72__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__73__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__87__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__88__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__93__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__98__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__103__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__108__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__119__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__132__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__133__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__138__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__143__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__144__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__155__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__168__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__173__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__178__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__183__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__192__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__197__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__202__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__207__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__209__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__214__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__223__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__228__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__242__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__245__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__250__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__251__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__253__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__254__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__263__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__271__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__277__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__282__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__288__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__293__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__298__what;
    std::string __Vtask_tb_a2o_game__DOT__chk__305__what;
    VlDelayScheduler __VdlySched;
    VlTriggerScheduler __VtrigSched_h4359e607__0;
    VlTriggerScheduler __VtrigSched_h4359e6c6__0;

    // INTERNAL VARIABLES
    Vtb_a2o_game__Syms* vlSymsp;
    const char* vlNamep;

    // CONSTRUCTORS
    Vtb_a2o_game___024root(Vtb_a2o_game__Syms* symsp, const char* namep);
    ~Vtb_a2o_game___024root();
    VL_UNCOPYABLE(Vtb_a2o_game___024root);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
};


#endif  // guard
