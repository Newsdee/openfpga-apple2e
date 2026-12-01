// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_a2o_render.h for the primary calling header

#include "Vtb_a2o_render__pch.h"

void Vtb_a2o_render___024root___timing_ready(Vtb_a2o_render___024root* vlSelf);

VL_ATTR_COLD void Vtb_a2o_render___024root___eval_static(Vtb_a2o_render___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_render___024root___eval_static\n"); );
    Vtb_a2o_render__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    {
        // Inlined CFunc: _eval_static__TOP
        vlSelfRef.tb_a2o_render__DOT__clk = 0U;
        vlSelfRef.tb_a2o_render__DOT__reset = 1U;
        vlSelfRef.tb_a2o_render__DOT__hblank = 1U;
        vlSelfRef.tb_a2o_render__DOT__vblank = 0U;
        vlSelfRef.tb_a2o_render__DOT__game_page = 1U;
        vlSelfRef.tb_a2o_render__DOT__game_cell = 0U;
        vlSelfRef.tb_a2o_render__DOT__game_cmd_count = 6U;
        vlSelfRef.tb_a2o_render__DOT__nfail = 0U;
        vlSelfRef.tb_a2o_render__DOT__ncheck = 0U;
        vlSelfRef.tb_a2o_render__DOT__dut__DOT__source_x = 0U;
        vlSelfRef.tb_a2o_render__DOT__dut__DOT__video_y = 0U;
        vlSelfRef.tb_a2o_render__DOT__dut__DOT__hblank_d = 1U;
    }
    vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_render__DOT__dut__DOT__rcol_chrome__0 
        = vlSelfRef.tb_a2o_render__DOT__dut__DOT__rcol_chrome;
    vlSelfRef.__VactTriggered[1U] = (1ULL | vlSelfRef.__VactTriggered[1U]);
    vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_render__DOT__clk__0 = 0U;
    Vtb_a2o_render___024root___timing_ready(vlSelf);
    do {
        vlSelfRef.__VactTriggeredAcc[vlSelfRef.__Vi] 
            = vlSelfRef.__VactTriggered[vlSelfRef.__Vi];
        vlSelfRef.__Vi = ((IData)(1U) + vlSelfRef.__Vi);
    } while ((1U >= vlSelfRef.__Vi));
}

VL_ATTR_COLD void Vtb_a2o_render___024root___eval_final(Vtb_a2o_render___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_render___024root___eval_final\n"); );
    Vtb_a2o_render__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_a2o_render___024root___dump_triggers__stl(const VlUnpacked<QData/*63:0*/, 2> &triggers, const std::string &tag);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Vtb_a2o_render___024root___eval_phase__stl(Vtb_a2o_render___024root* vlSelf);

VL_ATTR_COLD void Vtb_a2o_render___024root___eval_settle(Vtb_a2o_render___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_render___024root___eval_settle\n"); );
    Vtb_a2o_render__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ __VstlIterCount;
    // Body
    __VstlIterCount = 0U;
    vlSelfRef.__VstlFirstIteration = 1U;
    do {
        if (VL_UNLIKELY(((0x00002710U < __VstlIterCount)))) {
#ifdef VL_DEBUG
            Vtb_a2o_render___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
#endif
            VL_FATAL_MT("verilog/tb\\tb_a2o_render.sv", 7, "", "DIDNOTCONVERGE: Settle region did not converge after '--converge-limit' of 10000 tries");
        }
        __VstlIterCount = ((IData)(1U) + __VstlIterCount);
        vlSelfRef.__VstlPhaseResult = Vtb_a2o_render___024root___eval_phase__stl(vlSelf);
        vlSelfRef.__VstlFirstIteration = 0U;
    } while (vlSelfRef.__VstlPhaseResult);
}

VL_ATTR_COLD bool Vtb_a2o_render___024root___trigger_anySet__stl(const VlUnpacked<QData/*63:0*/, 2> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_a2o_render___024root___dump_triggers__stl(const VlUnpacked<QData/*63:0*/, 2> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_render___024root___dump_triggers__stl\n"); );
    // Body
    if ((1U & (~ (IData)(Vtb_a2o_render___024root___trigger_anySet__stl(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: @([hybrid] tb_a2o_render.dut.rcol_chrome)\n");
    }
    if ((1U & (IData)(triggers[1U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 64 is active: Internal 'stl' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD bool Vtb_a2o_render___024root___trigger_anySet__stl(const VlUnpacked<QData/*63:0*/, 2> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_render___024root___trigger_anySet__stl\n"); );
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

void Vtb_a2o_render___024root___act_comb__TOP__0(Vtb_a2o_render___024root* vlSelf);
void Vtb_a2o_render___024root___act_comb__TOP__1(Vtb_a2o_render___024root* vlSelf);

VL_ATTR_COLD bool Vtb_a2o_render___024root___eval_phase__stl(Vtb_a2o_render___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_render___024root___eval_phase__stl\n"); );
    Vtb_a2o_render__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VstlExecute;
    // Body
    {
        // Inlined CFunc: _eval_triggers_vec__stl
        vlSelfRef.__VstlTriggered[1U] = ((0xfffffffffffffffeULL 
                                          & vlSelfRef.__VstlTriggered[1U]) 
                                         | (IData)((IData)(vlSelfRef.__VstlFirstIteration)));
        vlSelfRef.__VstlTriggered[0U] = (QData)((IData)(
                                                        ((IData)(vlSelfRef.tb_a2o_render__DOT__dut__DOT__rcol_chrome) 
                                                         != (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_render__DOT__dut__DOT__rcol_chrome__0))));
        vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_render__DOT__dut__DOT__rcol_chrome__0 
            = vlSelfRef.tb_a2o_render__DOT__dut__DOT__rcol_chrome;
        if (VL_UNLIKELY(((1U & (~ (IData)(vlSelfRef.__VstlDidInit)))))) {
            vlSelfRef.__VstlDidInit = 1U;
            vlSelfRef.__VstlTriggered[0U] = (1ULL | vlSelfRef.__VstlTriggered[0U]);
        }
    }
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_a2o_render___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
    }
#endif
    __VstlExecute = Vtb_a2o_render___024root___trigger_anySet__stl(vlSelfRef.__VstlTriggered);
    if (__VstlExecute) {
        {
            // Inlined CFunc: _eval_stl
            if ((1ULL & vlSelfRef.__VstlTriggered[1U])) {
                Vtb_a2o_render___024root___act_comb__TOP__0(vlSelf);
            }
            if ((1ULL & (vlSelfRef.__VstlTriggered[1U] 
                         | vlSelfRef.__VstlTriggered[0U]))) {
                Vtb_a2o_render___024root___act_comb__TOP__1(vlSelf);
            }
        }
    }
    return (__VstlExecute);
}

bool Vtb_a2o_render___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 2> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_a2o_render___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 2> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_render___024root___dump_triggers__act\n"); );
    // Body
    if ((1U & (~ (IData)(Vtb_a2o_render___024root___trigger_anySet__act(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: @(posedge tb_a2o_render.clk)\n");
    }
    if ((1U & (IData)(triggers[1U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 64 is active: @([hybrid] tb_a2o_render.dut.rcol_chrome)\n");
    }
    if ((1U & (IData)((triggers[1U] >> 1U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 65 is active: @(negedge tb_a2o_render.clk)\n");
    }
    if ((1U & (IData)((triggers[1U] >> 2U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 66 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
}
#endif  // VL_DEBUG

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_a2o_render___024root___dump_triggers__act_ext(const VlUnpacked<QData/*63:0*/, 3> &ext, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_render___024root___dump_triggers__act_ext\n"); );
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
    Vtb_a2o_render___024root___dump_triggers__act(vec, tag);
    j = 0U;
    do {
        pre[j] = ext[j];
        j = ((IData)(1U) + j);
    } while ((1U > j));
    do {
        pre[j] = 0ULL;
        j = ((IData)(1U) + j);
    } while ((2U > j));
    Vtb_a2o_render___024root___dump_triggers__act(pre, 
                                                  VL_CONCATN_NNN(tag, " pre"s));
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_a2o_render___024root___ctor_var_reset(Vtb_a2o_render___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_render___024root___ctor_var_reset\n"); );
    Vtb_a2o_render__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    const uint64_t __VscopeHash = VL_MURMUR64_HASH(vlSelf->vlNamep);
    vlSelf->tb_a2o_render__DOT__rgb_out = VL_SCOPED_RAND_RESET_I(24, __VscopeHash, 16724533226656698155ull);
    VL_SCOPED_RAND_RESET_W(128, vlSelf->tb_a2o_render__DOT__game_name_b, __VscopeHash, 7973320372487758761ull);
    VL_SCOPED_RAND_RESET_W(72, vlSelf->tb_a2o_render__DOT__game_cmd_key_b, __VscopeHash, 2929163881958342277ull);
    VL_SCOPED_RAND_RESET_W(72, vlSelf->tb_a2o_render__DOT__game_cmd_key2_b, __VscopeHash, 6350708787473635360ull);
    vlSelf->tb_a2o_render__DOT__game_cmd_len_b = VL_SCOPED_RAND_RESET_Q(45, __VscopeHash, 15195504747799279990ull);
    VL_SCOPED_RAND_RESET_W(1152, vlSelf->tb_a2o_render__DOT__game_cmd_lbl_b, __VscopeHash, 16877716839327567865ull);
    vlSelf->tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS17 = VL_SCOPED_RAND_RESET_I(10, __VscopeHash, 11408408952344213779ull);
    vlSelf->tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS16 = VL_SCOPED_RAND_RESET_I(10, __VscopeHash, 9890129559143359921ull);
    vlSelf->tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS15 = VL_SCOPED_RAND_RESET_I(10, __VscopeHash, 11463583024158539767ull);
    vlSelf->tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS14 = VL_SCOPED_RAND_RESET_I(10, __VscopeHash, 13404902972357752027ull);
    vlSelf->tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS13 = VL_SCOPED_RAND_RESET_I(10, __VscopeHash, 14324539053284731067ull);
    vlSelf->tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS12 = VL_SCOPED_RAND_RESET_I(10, __VscopeHash, 2680633951609303631ull);
    vlSelf->tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS11 = VL_SCOPED_RAND_RESET_I(10, __VscopeHash, 2075758151473098575ull);
    vlSelf->tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS10 = VL_SCOPED_RAND_RESET_I(10, __VscopeHash, 14696474511164152036ull);
    vlSelf->tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS9 = VL_SCOPED_RAND_RESET_I(10, __VscopeHash, 12012128787670987757ull);
    vlSelf->tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS8 = VL_SCOPED_RAND_RESET_I(10, __VscopeHash, 14558396540605444349ull);
    vlSelf->tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS7 = VL_SCOPED_RAND_RESET_I(10, __VscopeHash, 13541787952157158930ull);
    vlSelf->tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS6 = VL_SCOPED_RAND_RESET_I(10, __VscopeHash, 5979993527065419181ull);
    vlSelf->tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS5 = VL_SCOPED_RAND_RESET_I(10, __VscopeHash, 5942269459253022598ull);
    vlSelf->tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS4 = VL_SCOPED_RAND_RESET_I(10, __VscopeHash, 1111620548206804758ull);
    vlSelf->tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS3 = VL_SCOPED_RAND_RESET_I(10, __VscopeHash, 4055352084785351994ull);
    vlSelf->tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS2 = VL_SCOPED_RAND_RESET_I(10, __VscopeHash, 1589943115599187599ull);
    vlSelf->tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS1 = VL_SCOPED_RAND_RESET_I(10, __VscopeHash, 3523811885506221945ull);
    vlSelf->tb_a2o_render__DOT__dut__DOT__source_x__VforceRHS0 = VL_SCOPED_RAND_RESET_I(10, __VscopeHash, 16000525008451511122ull);
    vlSelf->tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS17 = VL_SCOPED_RAND_RESET_I(9, __VscopeHash, 18087620918454013491ull);
    vlSelf->tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS16 = VL_SCOPED_RAND_RESET_I(9, __VscopeHash, 2482298497819526831ull);
    vlSelf->tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS15 = VL_SCOPED_RAND_RESET_I(9, __VscopeHash, 12689540088394365073ull);
    vlSelf->tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS14 = VL_SCOPED_RAND_RESET_I(9, __VscopeHash, 10725915396322254048ull);
    vlSelf->tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS13 = VL_SCOPED_RAND_RESET_I(9, __VscopeHash, 2070155714738714271ull);
    vlSelf->tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS12 = VL_SCOPED_RAND_RESET_I(9, __VscopeHash, 18314945296831273490ull);
    vlSelf->tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS11 = VL_SCOPED_RAND_RESET_I(9, __VscopeHash, 1425242744502511994ull);
    vlSelf->tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS10 = VL_SCOPED_RAND_RESET_I(9, __VscopeHash, 16470254878227470547ull);
    vlSelf->tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS9 = VL_SCOPED_RAND_RESET_I(9, __VscopeHash, 2706171509185406170ull);
    vlSelf->tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS8 = VL_SCOPED_RAND_RESET_I(9, __VscopeHash, 7189242479536421336ull);
    vlSelf->tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS7 = VL_SCOPED_RAND_RESET_I(9, __VscopeHash, 1897548077578921449ull);
    vlSelf->tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS6 = VL_SCOPED_RAND_RESET_I(9, __VscopeHash, 9399393043688758061ull);
    vlSelf->tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS5 = VL_SCOPED_RAND_RESET_I(9, __VscopeHash, 14477369787928173048ull);
    vlSelf->tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS4 = VL_SCOPED_RAND_RESET_I(9, __VscopeHash, 7974509407819346401ull);
    vlSelf->tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS3 = VL_SCOPED_RAND_RESET_I(9, __VscopeHash, 5821672626367338817ull);
    vlSelf->tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS2 = VL_SCOPED_RAND_RESET_I(9, __VscopeHash, 2232345133451500053ull);
    vlSelf->tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS1 = VL_SCOPED_RAND_RESET_I(9, __VscopeHash, 6660498452837291873ull);
    vlSelf->tb_a2o_render__DOT__dut__DOT__video_y__VforceRHS0 = VL_SCOPED_RAND_RESET_I(9, __VscopeHash, 11793392848042006941ull);
    vlSelf->tb_a2o_render__DOT__dut__DOT__video_x = VL_SCOPED_RAND_RESET_I(10, __VscopeHash, 6324457203728729444ull);
    vlSelf->tb_a2o_render__DOT__dut__DOT__gcell = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 10895655375990950022ull);
    vlSelf->tb_a2o_render__DOT__dut__DOT__label_right = VL_SCOPED_RAND_RESET_I(11, __VscopeHash, 10214200594547415365ull);
    vlSelf->tb_a2o_render__DOT__dut__DOT__badge_left = VL_SCOPED_RAND_RESET_I(11, __VscopeHash, 6037335337203132407ull);
    vlSelf->tb_a2o_render__DOT__dut__DOT__game_key2_sel = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 13892118996295075923ull);
    vlSelf->tb_a2o_render__DOT__dut__DOT__rcol_chrome = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6699444260252793248ull);
    vlSelf->__Vtask_tb_a2o_render__DOT__sample__0__x = 0;
    vlSelf->__Vtask_tb_a2o_render__DOT__sample__0__y = 0;
    vlSelf->__Vtask_tb_a2o_render__DOT__sample__2__x = 0;
    vlSelf->__Vtask_tb_a2o_render__DOT__sample__2__y = 0;
    vlSelf->__Vtask_tb_a2o_render__DOT__sample__4__x = 0;
    vlSelf->__Vtask_tb_a2o_render__DOT__sample__4__y = 0;
    vlSelf->__Vtask_tb_a2o_render__DOT__sample__6__x = 0;
    vlSelf->__Vtask_tb_a2o_render__DOT__sample__6__y = 0;
    vlSelf->__Vtask_tb_a2o_render__DOT__sample__8__x = 0;
    vlSelf->__Vtask_tb_a2o_render__DOT__sample__8__y = 0;
    vlSelf->__Vtask_tb_a2o_render__DOT__sample__10__x = 0;
    vlSelf->__Vtask_tb_a2o_render__DOT__sample__10__y = 0;
    vlSelf->__Vtask_tb_a2o_render__DOT__sample__12__x = 0;
    vlSelf->__Vtask_tb_a2o_render__DOT__sample__12__y = 0;
    vlSelf->__Vtask_tb_a2o_render__DOT__sample__14__x = 0;
    vlSelf->__Vtask_tb_a2o_render__DOT__sample__14__y = 0;
    vlSelf->__Vtask_tb_a2o_render__DOT__sample__16__x = 0;
    vlSelf->__Vtask_tb_a2o_render__DOT__sample__16__y = 0;
    vlSelf->__Vtask_tb_a2o_render__DOT__sample__18__x = 0;
    vlSelf->__Vtask_tb_a2o_render__DOT__sample__18__y = 0;
    vlSelf->__Vtask_tb_a2o_render__DOT__sample__20__x = 0;
    vlSelf->__Vtask_tb_a2o_render__DOT__sample__20__y = 0;
    vlSelf->__Vtask_tb_a2o_render__DOT__sample__22__x = 0;
    vlSelf->__Vtask_tb_a2o_render__DOT__sample__22__y = 0;
    vlSelf->__Vtask_tb_a2o_render__DOT__sample__24__x = 0;
    vlSelf->__Vtask_tb_a2o_render__DOT__sample__24__y = 0;
    vlSelf->__Vtask_tb_a2o_render__DOT__sample__26__x = 0;
    vlSelf->__Vtask_tb_a2o_render__DOT__sample__26__y = 0;
    vlSelf->__Vtask_tb_a2o_render__DOT__sample__28__x = 0;
    vlSelf->__Vtask_tb_a2o_render__DOT__sample__28__y = 0;
    vlSelf->__Vtask_tb_a2o_render__DOT__sample__30__x = 0;
    vlSelf->__Vtask_tb_a2o_render__DOT__sample__30__y = 0;
    vlSelf->__Vtask_tb_a2o_render__DOT__sample__32__x = 0;
    vlSelf->__Vtask_tb_a2o_render__DOT__sample__32__y = 0;
    vlSelf->__Vtask_tb_a2o_render__DOT__sample__34__x = 0;
    vlSelf->__Vtask_tb_a2o_render__DOT__sample__34__y = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_pixel__38__x = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_pixel__38__y = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_pixel__38__row_bits = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_row__39__Vfuncout = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_row__39__row = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_pixel__40__x = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_pixel__40__y = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_pixel__40__row_bits = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_row__41__Vfuncout = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__badge_logo_row__41__row = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__horizontal_edge__46__target = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__horizontal_edge__47__target = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__horizontal_edge__48__target = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__horizontal_edge__49__target = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__horizontal_edge__50__target = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__horizontal_edge__51__target = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__horizontal_edge__52__target = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_font_pixel__53__Vfuncout = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_font_pixel__53__column = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_font_pixel__54__Vfuncout = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_font_pixel__54__column = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_font_pixel__54__alternate = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__has_symbol_pair__55__row = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__has_symbol_pair__55__col = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__Vfuncout = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__row = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__col = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__shifted = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__caps = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__56__code = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__57__Vfuncout = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__57__row = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__57__col = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__Vfuncout = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__row = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__col = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__shifted = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__caps = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__58__code = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__59__Vfuncout = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__59__row = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__59__col = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_font_pixel__60__Vfuncout = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_font_pixel__60__column = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61__Vfuncout = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61__row = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61__col = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61__commands = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61____VlefCond_1 = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__label_length__61____VlefCall_0__key_character = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__62__Vfuncout = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__62__row = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__62__col = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__Vfuncout = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__row = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__col = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__slot = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__label_character__63__commands = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__Vfuncout = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__row = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__col = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__shifted = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__caps = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__shown_character__64__code = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__65__Vfuncout = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__65__row = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__key_character__65__col = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_diamond_pixel__66__Vfuncout = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_diamond_pixel__66__x = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_diamond_pixel__66__y = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_diamond_pixel__66____VlefCall_0__diamond_pixel = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__diamond_pixel__67__Vfuncout = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__diamond_pixel__67__x = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__diamond_pixel__67__y = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_font_pixel__70__Vfuncout = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_font_pixel__70__column = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__rendered_font_pixel__70__alternate = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__blend_color__71__background = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__blend_color__71__foreground = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__blend_color__71__mode = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__blend50__73__background = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__blend50__73__foreground = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__blend75__74__background = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__blend75__74__foreground = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__blend75__74__red_sum = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__blend75__74__green_sum = 0;
    vlSelf->__Vfunc_tb_a2o_render__DOT__dut__DOT__blend75__74__blue_sum = 0;
    vlSelf->__Vdly__tb_a2o_render__DOT__dut__DOT__hblank_d = 0;
    vlSelf->__Vdly__tb_a2o_render__DOT__dut__DOT__source_x = 0;
    vlSelf->__VdlyMask__tb_a2o_render__DOT__dut__DOT__source_x = 0;
    vlSelf->__Vdly__tb_a2o_render__DOT__dut__DOT__video_y = 0;
    vlSelf->__VdlyMask__tb_a2o_render__DOT__dut__DOT__video_y = 0;
    for (int __Vi0 = 0; __Vi0 < 2; ++__Vi0) {
        vlSelf->__VstlTriggered[__Vi0] = 0;
    }
    vlSelf->__Vtrigprevexpr___TOP__tb_a2o_render__DOT__dut__DOT__rcol_chrome__0 = 0;
    vlSelf->__VstlDidInit = 0;
    for (int __Vi0 = 0; __Vi0 < 3; ++__Vi0) {
        vlSelf->__VactTriggered[__Vi0] = 0;
    }
    for (int __Vi0 = 0; __Vi0 < 2; ++__Vi0) {
        vlSelf->__VactTriggeredAcc[__Vi0] = 0;
    }
    vlSelf->__Vtrigprevexpr___TOP__tb_a2o_render__DOT__clk__0 = 0;
    for (int __Vi0 = 0; __Vi0 < 2; ++__Vi0) {
        vlSelf->__VnbaTriggered[__Vi0] = 0;
    }
    vlSelf->__Vi = 0;
}
