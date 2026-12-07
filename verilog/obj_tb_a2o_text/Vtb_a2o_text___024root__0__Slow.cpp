// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_a2o_text.h for the primary calling header

#include "Vtb_a2o_text__pch.h"

void Vtb_a2o_text___024root___timing_ready(Vtb_a2o_text___024root* vlSelf);

VL_ATTR_COLD void Vtb_a2o_text___024root___eval_static(Vtb_a2o_text___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_text___024root___eval_static\n"); );
    Vtb_a2o_text__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    {
        // Inlined CFunc: _eval_static__TOP
        vlSelfRef.tb_a2o_text__DOT__clk_74a = 0U;
        vlSelfRef.tb_a2o_text__DOT__clk_m = 0U;
        vlSelfRef.tb_a2o_text__DOT__bridge_wr = 0U;
        vlSelfRef.tb_a2o_text__DOT__bridge_addr = 0U;
        vlSelfRef.tb_a2o_text__DOT__bridge_wr_data = 0U;
        vlSelfRef.tb_a2o_text__DOT__slot_size = 0U;
        vlSelfRef.tb_a2o_text__DOT__reset_m = 1U;
        vlSelfRef.tb_a2o_text__DOT__pg_idx = 0U;
        vlSelfRef.tb_a2o_text__DOT__nfail = 0U;
        vlSelfRef.tb_a2o_text__DOT__ncheck = 0U;
        vlSelfRef.tb_a2o_text__DOT__pub_toggle = 0U;
        vlSelfRef.tb_a2o_text__DOT__dut__DOT__cap_bank = 0U;
        vlSelfRef.tb_a2o_text__DOT__dut__DOT__wr_cnt = 0U;
        vlSelfRef.tb_a2o_text__DOT__dut__DOT__cap_run = 0U;
        vlSelfRef.tb_a2o_text__DOT__dut__DOT__req_tgl = 0U;
        vlSelfRef.tb_a2o_text__DOT__dut__DOT__req_len = 0U;
        vlSelfRef.tb_a2o_text__DOT__dut__DOT__req_bank = 0U;
        vlSelfRef.tb_a2o_text__DOT__dut__DOT__prot_bank_m = 0U;
        vlSelfRef.tb_a2o_text__DOT__dut__DOT__prot_s1 = 0U;
        vlSelfRef.tb_a2o_text__DOT__dut__DOT__prot_s2 = 0U;
        vlSelfRef.tb_a2o_text__DOT__dut__DOT__req_s1 = 0U;
        vlSelfRef.tb_a2o_text__DOT__dut__DOT__req_s2 = 0U;
        vlSelfRef.tb_a2o_text__DOT__dut__DOT__ack_tgl = 0U;
        vlSelfRef.tb_a2o_text__DOT__dut__DOT__sz_s1 = 0U;
        vlSelfRef.tb_a2o_text__DOT__dut__DOT__sz_s2 = 0U;
        vlSelfRef.tb_a2o_text__DOT__dut__DOT__sz_s3 = 0U;
        vlSelfRef.tb_a2o_text__DOT__dut__DOT__size_m = 0U;
        vlSelfRef.tb_a2o_text__DOT__dut__DOT__val_word = 0U;
        vlSelfRef.tb_a2o_text__DOT__dut__DOT__val_lane = 0U;
        vlSelfRef.tb_a2o_text__DOT__dut__DOT__byte_lane_q = 0U;
        vlSelfRef.tb_a2o_text__DOT__dut__DOT__pub_bank = 0U;
        vlSelfRef.tb_a2o_text__DOT__dut__DOT__v_bank = 0U;
        vlSelfRef.tb_a2o_text__DOT__dut__DOT__vstate = 0U;
        vlSelfRef.tb_a2o_text__DOT__dut__DOT__cursor = 0U;
        vlSelfRef.tb_a2o_text__DOT__dut__DOT__v_len = 0U;
        vlSelfRef.tb_a2o_text__DOT__dut__DOT__v_pages = 0U;
        vlSelfRef.tb_a2o_text__DOT__dut__DOT__v_pi = 0U;
        vlSelfRef.tb_a2o_text__DOT__dut__DOT__v_ci = 0U;
        vlSelfRef.tb_a2o_text__DOT__dut__DOT__v_rem = 0U;
        vlSelfRef.tb_a2o_text__DOT__dut__DOT__v_rec_start = 0U;
        vlSelfRef.tb_a2o_text__DOT__dut__DOT__v_cmd_off = 0U;
        vlSelfRef.tb_a2o_text__DOT__dut__DOT__v_key = 0U;
        vlSelfRef.tb_a2o_text__DOT__dut__DOT__v_key2 = 0U;
        vlSelfRef.tb_a2o_text__DOT__dut__DOT__v_klen = 1U;
        vlSelfRef.tb_a2o_text__DOT__dut__DOT__v_ki = 0U;
        vlSelfRef.tb_a2o_text__DOT__dut__DOT__v_reason = 0U;
        vlSelfRef.tb_a2o_text__DOT__dut__DOT__v_cmd_total = 0U;
        vlSelfRef.tb_a2o_text__DOT__dut__DOT__v_req = 0U;
        vlSelfRef.tb_a2o_text__DOT__dut__DOT__v_wait = 0U;
        vlSelfRef.tb_a2o_text__DOT__dut__DOT__pub_valid = 0U;
        vlSelfRef.tb_a2o_text__DOT__cache__DOT__state = 0U;
        vlSelfRef.tb_a2o_text__DOT__cache__DOT__cached_page = 0U;
        vlSelfRef.tb_a2o_text__DOT__cache__DOT__base = 0U;
        vlSelfRef.tb_a2o_text__DOT__cache__DOT__nlen = 0U;
        vlSelfRef.tb_a2o_text__DOT__cache__DOT__ni = 0U;
        vlSelfRef.tb_a2o_text__DOT__cache__DOT__cc = 0U;
        vlSelfRef.tb_a2o_text__DOT__cache__DOT__ci = 0U;
        vlSelfRef.tb_a2o_text__DOT__cache__DOT__klen = 0U;
        vlSelfRef.tb_a2o_text__DOT__cache__DOT__ki = 0U;
        vlSelfRef.tb_a2o_text__DOT__cache__DOT__llen = 0U;
        vlSelfRef.tb_a2o_text__DOT__cache__DOT__lj = 0U;
        vlSelfRef.tb_a2o_text__DOT__cache__DOT__coff = 0U;
        vlSelfRef.tb_a2o_text__DOT__cache__DOT__pt_sync = 0U;
    }
    vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_text__DOT__clk_74a__0 = 0U;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_text__DOT__clk_m__0 = 0U;
    Vtb_a2o_text___024root___timing_ready(vlSelf);
    do {
        vlSelfRef.__VactTriggeredAcc[vlSelfRef.__Vi] 
            = vlSelfRef.__VactTriggered[vlSelfRef.__Vi];
        vlSelfRef.__Vi = ((IData)(1U) + vlSelfRef.__Vi);
    } while ((1U >= vlSelfRef.__Vi));
}

VL_ATTR_COLD void Vtb_a2o_text___024root___eval_final(Vtb_a2o_text___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_text___024root___eval_final\n"); );
    Vtb_a2o_text__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_a2o_text___024root___dump_triggers__stl(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Vtb_a2o_text___024root___eval_phase__stl(Vtb_a2o_text___024root* vlSelf);

VL_ATTR_COLD void Vtb_a2o_text___024root___eval_settle(Vtb_a2o_text___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_text___024root___eval_settle\n"); );
    Vtb_a2o_text__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ __VstlIterCount;
    // Body
    __VstlIterCount = 0U;
    vlSelfRef.__VstlFirstIteration = 1U;
    do {
        if (VL_UNLIKELY(((0x00002710U < __VstlIterCount)))) {
#ifdef VL_DEBUG
            Vtb_a2o_text___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
#endif
            VL_FATAL_MT("verilog/tb\\tb_a2o_text.sv", 7, "", "DIDNOTCONVERGE: Settle region did not converge after '--converge-limit' of 10000 tries");
        }
        __VstlIterCount = ((IData)(1U) + __VstlIterCount);
        vlSelfRef.__VstlPhaseResult = Vtb_a2o_text___024root___eval_phase__stl(vlSelf);
        vlSelfRef.__VstlFirstIteration = 0U;
    } while (vlSelfRef.__VstlPhaseResult);
}

VL_ATTR_COLD bool Vtb_a2o_text___024root___trigger_anySet__stl(const VlUnpacked<QData/*63:0*/, 1> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_a2o_text___024root___dump_triggers__stl(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_text___024root___dump_triggers__stl\n"); );
    // Body
    if ((1U & (~ (IData)(Vtb_a2o_text___024root___trigger_anySet__stl(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: Internal 'stl' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD bool Vtb_a2o_text___024root___trigger_anySet__stl(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_text___024root___trigger_anySet__stl\n"); );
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

VL_ATTR_COLD void Vtb_a2o_text___024root___stl_sequent__TOP__0(Vtb_a2o_text___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_text___024root___stl_sequent__TOP__0\n"); );
    Vtb_a2o_text__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*1:0*/ tb_a2o_text__DOT__dut__DOT__pub_lane;
    tb_a2o_text__DOT__dut__DOT__pub_lane = 0;
    IData/*31:0*/ tb_a2o_text__DOT__dut__DOT__pub_q;
    tb_a2o_text__DOT__dut__DOT__pub_q = 0;
    IData/*31:0*/ tb_a2o_text__DOT__dut__DOT__val_q;
    tb_a2o_text__DOT__dut__DOT__val_q = 0;
    // Body
    vlSelfRef.tb_a2o_text__DOT__cmd_lbl_b[0U] = (((
                                                   ((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[3U]) 
                                                    << 8U) 
                                                   | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[2U]) 
                                                  << 0x00000010U) 
                                                 | (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[1U]) 
                                                     << 8U) 
                                                    | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[0U]));
    vlSelfRef.tb_a2o_text__DOT__cmd_lbl_b[1U] = (((
                                                   ((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[7U]) 
                                                    << 8U) 
                                                   | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[6U]) 
                                                  << 0x00000010U) 
                                                 | (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[5U]) 
                                                     << 8U) 
                                                    | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[4U]));
    vlSelfRef.tb_a2o_text__DOT__cmd_lbl_b[2U] = (((
                                                   ((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[11U]) 
                                                    << 8U) 
                                                   | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[10U]) 
                                                  << 0x00000010U) 
                                                 | (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[9U]) 
                                                     << 8U) 
                                                    | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[8U]));
    vlSelfRef.tb_a2o_text__DOT__cmd_lbl_b[3U] = (((
                                                   ((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[15U]) 
                                                    << 8U) 
                                                   | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[14U]) 
                                                  << 0x00000010U) 
                                                 | (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[13U]) 
                                                     << 8U) 
                                                    | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[12U]));
    vlSelfRef.tb_a2o_text__DOT__cmd_lbl_b[4U] = (((
                                                   ((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[19U]) 
                                                    << 8U) 
                                                   | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[18U]) 
                                                  << 0x00000010U) 
                                                 | (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[17U]) 
                                                     << 8U) 
                                                    | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[16U]));
    vlSelfRef.tb_a2o_text__DOT__cmd_lbl_b[5U] = (((
                                                   ((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[23U]) 
                                                    << 8U) 
                                                   | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[22U]) 
                                                  << 0x00000010U) 
                                                 | (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[21U]) 
                                                     << 8U) 
                                                    | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[20U]));
    vlSelfRef.tb_a2o_text__DOT__cmd_lbl_b[6U] = (((
                                                   ((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[27U]) 
                                                    << 8U) 
                                                   | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[26U]) 
                                                  << 0x00000010U) 
                                                 | (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[25U]) 
                                                     << 8U) 
                                                    | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[24U]));
    vlSelfRef.tb_a2o_text__DOT__cmd_lbl_b[7U] = (((
                                                   ((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[31U]) 
                                                    << 8U) 
                                                   | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[30U]) 
                                                  << 0x00000010U) 
                                                 | (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[29U]) 
                                                     << 8U) 
                                                    | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[28U]));
    vlSelfRef.tb_a2o_text__DOT__cmd_lbl_b[8U] = (((
                                                   ((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[35U]) 
                                                    << 8U) 
                                                   | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[34U]) 
                                                  << 0x00000010U) 
                                                 | (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[33U]) 
                                                     << 8U) 
                                                    | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[32U]));
    vlSelfRef.tb_a2o_text__DOT__cmd_lbl_b[9U] = (((
                                                   ((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[39U]) 
                                                    << 8U) 
                                                   | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[38U]) 
                                                  << 0x00000010U) 
                                                 | (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[37U]) 
                                                     << 8U) 
                                                    | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[36U]));
    vlSelfRef.tb_a2o_text__DOT__cmd_lbl_b[10U] = ((
                                                   (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[43U]) 
                                                     << 8U) 
                                                    | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[42U]) 
                                                   << 0x00000010U) 
                                                  | (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[41U]) 
                                                      << 8U) 
                                                     | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[40U]));
    vlSelfRef.tb_a2o_text__DOT__cmd_lbl_b[11U] = ((
                                                   (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[47U]) 
                                                     << 8U) 
                                                    | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[46U]) 
                                                   << 0x00000010U) 
                                                  | (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[45U]) 
                                                      << 8U) 
                                                     | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[44U]));
    vlSelfRef.tb_a2o_text__DOT__cmd_lbl_b[12U] = ((
                                                   (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[51U]) 
                                                     << 8U) 
                                                    | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[50U]) 
                                                   << 0x00000010U) 
                                                  | (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[49U]) 
                                                      << 8U) 
                                                     | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[48U]));
    vlSelfRef.tb_a2o_text__DOT__cmd_lbl_b[13U] = ((
                                                   (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[55U]) 
                                                     << 8U) 
                                                    | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[54U]) 
                                                   << 0x00000010U) 
                                                  | (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[53U]) 
                                                      << 8U) 
                                                     | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[52U]));
    vlSelfRef.tb_a2o_text__DOT__cmd_lbl_b[14U] = ((
                                                   (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[59U]) 
                                                     << 8U) 
                                                    | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[58U]) 
                                                   << 0x00000010U) 
                                                  | (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[57U]) 
                                                      << 8U) 
                                                     | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[56U]));
    vlSelfRef.tb_a2o_text__DOT__cmd_lbl_b[15U] = ((
                                                   (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[63U]) 
                                                     << 8U) 
                                                    | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[62U]) 
                                                   << 0x00000010U) 
                                                  | (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[61U]) 
                                                      << 8U) 
                                                     | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[60U]));
    vlSelfRef.tb_a2o_text__DOT__cmd_lbl_b[16U] = ((
                                                   (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[67U]) 
                                                     << 8U) 
                                                    | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[66U]) 
                                                   << 0x00000010U) 
                                                  | (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[65U]) 
                                                      << 8U) 
                                                     | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[64U]));
    vlSelfRef.tb_a2o_text__DOT__cmd_lbl_b[17U] = ((
                                                   (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[71U]) 
                                                     << 8U) 
                                                    | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[70U]) 
                                                   << 0x00000010U) 
                                                  | (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[69U]) 
                                                      << 8U) 
                                                     | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[68U]));
    vlSelfRef.tb_a2o_text__DOT__cmd_lbl_b[18U] = ((
                                                   (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[75U]) 
                                                     << 8U) 
                                                    | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[74U]) 
                                                   << 0x00000010U) 
                                                  | (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[73U]) 
                                                      << 8U) 
                                                     | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[72U]));
    vlSelfRef.tb_a2o_text__DOT__cmd_lbl_b[19U] = ((
                                                   (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[79U]) 
                                                     << 8U) 
                                                    | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[78U]) 
                                                   << 0x00000010U) 
                                                  | (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[77U]) 
                                                      << 8U) 
                                                     | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[76U]));
    vlSelfRef.tb_a2o_text__DOT__cmd_lbl_b[20U] = ((
                                                   (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[83U]) 
                                                     << 8U) 
                                                    | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[82U]) 
                                                   << 0x00000010U) 
                                                  | (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[81U]) 
                                                      << 8U) 
                                                     | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[80U]));
    vlSelfRef.tb_a2o_text__DOT__cmd_lbl_b[21U] = ((
                                                   (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[87U]) 
                                                     << 8U) 
                                                    | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[86U]) 
                                                   << 0x00000010U) 
                                                  | (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[85U]) 
                                                      << 8U) 
                                                     | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[84U]));
    vlSelfRef.tb_a2o_text__DOT__cmd_lbl_b[22U] = ((
                                                   (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[91U]) 
                                                     << 8U) 
                                                    | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[90U]) 
                                                   << 0x00000010U) 
                                                  | (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[89U]) 
                                                      << 8U) 
                                                     | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[88U]));
    vlSelfRef.tb_a2o_text__DOT__cmd_lbl_b[23U] = ((
                                                   (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[95U]) 
                                                     << 8U) 
                                                    | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[94U]) 
                                                   << 0x00000010U) 
                                                  | (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[93U]) 
                                                      << 8U) 
                                                     | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[92U]));
    vlSelfRef.tb_a2o_text__DOT__cmd_lbl_b[24U] = ((
                                                   (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[99U]) 
                                                     << 8U) 
                                                    | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[98U]) 
                                                   << 0x00000010U) 
                                                  | (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[97U]) 
                                                      << 8U) 
                                                     | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[96U]));
    vlSelfRef.tb_a2o_text__DOT__cmd_lbl_b[25U] = ((
                                                   (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[103U]) 
                                                     << 8U) 
                                                    | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[102U]) 
                                                   << 0x00000010U) 
                                                  | (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[101U]) 
                                                      << 8U) 
                                                     | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[100U]));
    vlSelfRef.tb_a2o_text__DOT__cmd_lbl_b[26U] = ((
                                                   (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[107U]) 
                                                     << 8U) 
                                                    | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[106U]) 
                                                   << 0x00000010U) 
                                                  | (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[105U]) 
                                                      << 8U) 
                                                     | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[104U]));
    vlSelfRef.tb_a2o_text__DOT__cmd_lbl_b[27U] = ((
                                                   (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[111U]) 
                                                     << 8U) 
                                                    | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[110U]) 
                                                   << 0x00000010U) 
                                                  | (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[109U]) 
                                                      << 8U) 
                                                     | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[108U]));
    vlSelfRef.tb_a2o_text__DOT__cmd_lbl_b[28U] = ((
                                                   (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[115U]) 
                                                     << 8U) 
                                                    | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[114U]) 
                                                   << 0x00000010U) 
                                                  | (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[113U]) 
                                                      << 8U) 
                                                     | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[112U]));
    vlSelfRef.tb_a2o_text__DOT__cmd_lbl_b[29U] = ((
                                                   (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[119U]) 
                                                     << 8U) 
                                                    | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[118U]) 
                                                   << 0x00000010U) 
                                                  | (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[117U]) 
                                                      << 8U) 
                                                     | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[116U]));
    vlSelfRef.tb_a2o_text__DOT__cmd_lbl_b[30U] = ((
                                                   (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[123U]) 
                                                     << 8U) 
                                                    | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[122U]) 
                                                   << 0x00000010U) 
                                                  | (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[121U]) 
                                                      << 8U) 
                                                     | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[120U]));
    vlSelfRef.tb_a2o_text__DOT__cmd_lbl_b[31U] = ((
                                                   (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[127U]) 
                                                     << 8U) 
                                                    | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[126U]) 
                                                   << 0x00000010U) 
                                                  | (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[125U]) 
                                                      << 8U) 
                                                     | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[124U]));
    vlSelfRef.tb_a2o_text__DOT__cmd_lbl_b[32U] = ((
                                                   (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[131U]) 
                                                     << 8U) 
                                                    | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[130U]) 
                                                   << 0x00000010U) 
                                                  | (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[129U]) 
                                                      << 8U) 
                                                     | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[128U]));
    vlSelfRef.tb_a2o_text__DOT__cmd_lbl_b[33U] = ((
                                                   (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[135U]) 
                                                     << 8U) 
                                                    | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[134U]) 
                                                   << 0x00000010U) 
                                                  | (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[133U]) 
                                                      << 8U) 
                                                     | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[132U]));
    vlSelfRef.tb_a2o_text__DOT__cmd_lbl_b[34U] = ((
                                                   (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[139U]) 
                                                     << 8U) 
                                                    | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[138U]) 
                                                   << 0x00000010U) 
                                                  | (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[137U]) 
                                                      << 8U) 
                                                     | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[136U]));
    vlSelfRef.tb_a2o_text__DOT__cmd_lbl_b[35U] = ((
                                                   (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[143U]) 
                                                     << 8U) 
                                                    | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[142U]) 
                                                   << 0x00000010U) 
                                                  | (((IData)(vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[141U]) 
                                                      << 8U) 
                                                     | vlSelfRef.tb_a2o_text__DOT__cache__DOT__lbl_mem[140U]));
    vlSelfRef.tb_a2o_text__DOT__dut__DOT__have_byte 
        = ((IData)(vlSelfRef.tb_a2o_text__DOT__dut__DOT__cursor) 
           < (IData)(vlSelfRef.tb_a2o_text__DOT__dut__DOT__v_len));
    if ((0U != (IData)(vlSelfRef.tb_a2o_text__DOT__dut__DOT__vstate))) {
        vlSelfRef.tb_a2o_text__DOT__dut__DOT__rd_word 
            = (0x0000007fU & (IData)(vlSelfRef.tb_a2o_text__DOT__dut__DOT__val_word));
        tb_a2o_text__DOT__dut__DOT__pub_lane = vlSelfRef.tb_a2o_text__DOT__dut__DOT__val_lane;
    } else {
        vlSelfRef.tb_a2o_text__DOT__dut__DOT__rd_word 
            = (0x0000007fU & ((IData)(vlSelfRef.tb_a2o_text__DOT__byte_addr) 
                              >> 2U));
        tb_a2o_text__DOT__dut__DOT__pub_lane = vlSelfRef.tb_a2o_text__DOT__dut__DOT__byte_lane_q;
    }
    vlSelfRef.tb_a2o_text__DOT__dut__DOT__size_clamped 
        = ((0x00000200U < vlSelfRef.tb_a2o_text__DOT__slot_size)
            ? 0x00000200U : (0x000003ffU & vlSelfRef.tb_a2o_text__DOT__slot_size));
    tb_a2o_text__DOT__dut__DOT__pub_q = ((IData)(vlSelfRef.tb_a2o_text__DOT__dut__DOT__pub_bank)
                                          ? vlSelfRef.tb_a2o_text__DOT__dut__DOT__b1_q
                                          : vlSelfRef.tb_a2o_text__DOT__dut__DOT__b0_q);
    tb_a2o_text__DOT__dut__DOT__val_q = ((IData)(vlSelfRef.tb_a2o_text__DOT__dut__DOT__v_bank)
                                          ? vlSelfRef.tb_a2o_text__DOT__dut__DOT__b1_q
                                          : vlSelfRef.tb_a2o_text__DOT__dut__DOT__b0_q);
    vlSelfRef.tb_a2o_text__DOT__dut__DOT__win_wr = 
        ((IData)(vlSelfRef.tb_a2o_text__DOT__bridge_wr) 
         & (0x0000f900U == (vlSelfRef.tb_a2o_text__DOT__bridge_addr 
                            >> 9U)));
    vlSelfRef.tb_a2o_text__DOT__dut__DOT__cap_done 
        = ((IData)(vlSelfRef.tb_a2o_text__DOT__dut__DOT__cap_run) 
           & ((0U != vlSelfRef.tb_a2o_text__DOT__slot_size) 
              & ((0x00000200U >= vlSelfRef.tb_a2o_text__DOT__slot_size) 
                 & ((IData)(vlSelfRef.tb_a2o_text__DOT__dut__DOT__wr_cnt) 
                    >= (0x000000ffU & (((IData)(vlSelfRef.tb_a2o_text__DOT__dut__DOT__size_clamped) 
                                        >> 2U) + (0U 
                                                  != 
                                                  (3U 
                                                   & (IData)(vlSelfRef.tb_a2o_text__DOT__dut__DOT__size_clamped)))))))));
    vlSelfRef.tb_a2o_text__DOT__dut__DOT__pub_byte 
        = (0x000000ffU & ((0U == (IData)(tb_a2o_text__DOT__dut__DOT__pub_lane))
                           ? (tb_a2o_text__DOT__dut__DOT__pub_q 
                              >> 0x00000018U) : ((1U 
                                                  == (IData)(tb_a2o_text__DOT__dut__DOT__pub_lane))
                                                  ? 
                                                 (tb_a2o_text__DOT__dut__DOT__pub_q 
                                                  >> 0x00000010U)
                                                  : 
                                                 ((2U 
                                                   == (IData)(tb_a2o_text__DOT__dut__DOT__pub_lane))
                                                   ? 
                                                  (tb_a2o_text__DOT__dut__DOT__pub_q 
                                                   >> 8U)
                                                   : tb_a2o_text__DOT__dut__DOT__pub_q))));
    vlSelfRef.tb_a2o_text__DOT__dut__DOT__val_byte 
        = (0x000000ffU & ((0U == (IData)(vlSelfRef.tb_a2o_text__DOT__dut__DOT__val_lane))
                           ? (tb_a2o_text__DOT__dut__DOT__val_q 
                              >> 0x00000018U) : ((1U 
                                                  == (IData)(vlSelfRef.tb_a2o_text__DOT__dut__DOT__val_lane))
                                                  ? 
                                                 (tb_a2o_text__DOT__dut__DOT__val_q 
                                                  >> 0x00000010U)
                                                  : 
                                                 ((2U 
                                                   == (IData)(vlSelfRef.tb_a2o_text__DOT__dut__DOT__val_lane))
                                                   ? 
                                                  (tb_a2o_text__DOT__dut__DOT__val_q 
                                                   >> 8U)
                                                   : tb_a2o_text__DOT__dut__DOT__val_q))));
    vlSelfRef.tb_a2o_text__DOT__dut__DOT__wr_first 
        = (IData)(((0U == (0x000001fcU & vlSelfRef.tb_a2o_text__DOT__bridge_addr)) 
                   & (IData)(vlSelfRef.tb_a2o_text__DOT__dut__DOT__win_wr)));
    vlSelfRef.tb_a2o_text__DOT__dut__DOT__byte_ok = 
        ((0x20U <= (IData)(vlSelfRef.tb_a2o_text__DOT__dut__DOT__val_byte)) 
         & (0x7eU >= (IData)(vlSelfRef.tb_a2o_text__DOT__dut__DOT__val_byte)));
    vlSelfRef.tb_a2o_text__DOT__dut__DOT__cap_target 
        = (1U & ((IData)(vlSelfRef.tb_a2o_text__DOT__dut__DOT__wr_first)
                  ? (~ (IData)(vlSelfRef.tb_a2o_text__DOT__dut__DOT__prot_s2))
                  : (IData)(vlSelfRef.tb_a2o_text__DOT__dut__DOT__cap_bank)));
}

VL_ATTR_COLD bool Vtb_a2o_text___024root___eval_phase__stl(Vtb_a2o_text___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_text___024root___eval_phase__stl\n"); );
    Vtb_a2o_text__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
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
        Vtb_a2o_text___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
    }
#endif
    __VstlExecute = Vtb_a2o_text___024root___trigger_anySet__stl(vlSelfRef.__VstlTriggered);
    if (__VstlExecute) {
        {
            // Inlined CFunc: _eval_stl
            if ((1ULL & vlSelfRef.__VstlTriggered[0U])) {
                Vtb_a2o_text___024root___stl_sequent__TOP__0(vlSelf);
            }
        }
    }
    return (__VstlExecute);
}

bool Vtb_a2o_text___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 2> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_a2o_text___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 2> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_text___024root___dump_triggers__act\n"); );
    // Body
    if ((1U & (~ (IData)(Vtb_a2o_text___024root___trigger_anySet__act(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: @(posedge tb_a2o_text.clk_74a)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 1U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 1 is active: @(posedge tb_a2o_text.clk_m)\n");
    }
    if ((1U & (IData)(triggers[1U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 64 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
    if ((1U & (IData)((triggers[1U] >> 1U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 65 is active: @(negedge tb_a2o_text.clk_74a)\n");
    }
}
#endif  // VL_DEBUG

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_a2o_text___024root___dump_triggers__act_ext(const VlUnpacked<QData/*63:0*/, 3> &ext, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_text___024root___dump_triggers__act_ext\n"); );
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
    Vtb_a2o_text___024root___dump_triggers__act(vec, tag);
    j = 0U;
    do {
        pre[j] = ext[j];
        j = ((IData)(1U) + j);
    } while ((1U > j));
    do {
        pre[j] = 0ULL;
        j = ((IData)(1U) + j);
    } while ((2U > j));
    Vtb_a2o_text___024root___dump_triggers__act(pre, 
                                                VL_CONCATN_NNN(tag, " pre"s));
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_a2o_text___024root___ctor_var_reset(Vtb_a2o_text___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_text___024root___ctor_var_reset\n"); );
    Vtb_a2o_text__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    const uint64_t __VscopeHash = VL_MURMUR64_HASH(vlSelf->vlNamep);
    vlSelf->tb_a2o_text__DOT__pg_start = VL_SCOPED_RAND_RESET_I(10, __VscopeHash, 7229473874361387994ull);
    vlSelf->tb_a2o_text__DOT__pg_idx_r = VL_SCOPED_RAND_RESET_I(3, __VscopeHash, 9035310954362240089ull);
    vlSelf->tb_a2o_text__DOT__byte_addr = VL_SCOPED_RAND_RESET_I(9, __VscopeHash, 10378011642334232666ull);
    vlSelf->tb_a2o_text__DOT__pub_toggle = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 13804081243057191026ull);
    vlSelf->tb_a2o_text__DOT__cache_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 850631162316161806ull);
    vlSelf->tb_a2o_text__DOT__name_len = VL_SCOPED_RAND_RESET_I(5, __VscopeHash, 17778993582372413245ull);
    VL_SCOPED_RAND_RESET_W(1152, vlSelf->tb_a2o_text__DOT__cmd_lbl_b, __VscopeHash, 10448973533698602625ull);
    vlSelf->tb_a2o_text__DOT____Vcellout__cache__cmd_count = 0;
    for (int __Vi0 = 0; __Vi0 < 513; ++__Vi0) {
        vlSelf->tb_a2o_text__DOT__img[__Vi0] = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 4278794363825677000ull);
    }
    vlSelf->tb_a2o_text__DOT__dut__DOT__win_wr = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 14146916719613264370ull);
    vlSelf->tb_a2o_text__DOT__dut__DOT__wr_first = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 400326505017759427ull);
    vlSelf->tb_a2o_text__DOT__dut__DOT__size_clamped = VL_SCOPED_RAND_RESET_I(10, __VscopeHash, 11479544521443892538ull);
    vlSelf->tb_a2o_text__DOT__dut__DOT__cap_done = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9111502114595178560ull);
    vlSelf->tb_a2o_text__DOT__dut__DOT__cap_target = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15567769116731834141ull);
    vlSelf->tb_a2o_text__DOT__dut__DOT__rd_word = VL_SCOPED_RAND_RESET_I(7, __VscopeHash, 11509389580653836038ull);
    vlSelf->tb_a2o_text__DOT__dut__DOT__b0_q = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 4621241995498780175ull);
    vlSelf->tb_a2o_text__DOT__dut__DOT__b1_q = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 11875859078347704910ull);
    vlSelf->tb_a2o_text__DOT__dut__DOT__pub_byte = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 5140206195338606595ull);
    vlSelf->tb_a2o_text__DOT__dut__DOT__val_byte = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 477874618035927280ull);
    for (int __Vi0 = 0; __Vi0 < 8; ++__Vi0) {
        vlSelf->tb_a2o_text__DOT__dut__DOT__sh_start[__Vi0] = VL_SCOPED_RAND_RESET_I(10, __VscopeHash, 393745963949656673ull);
    }
    for (int __Vi0 = 0; __Vi0 < 8; ++__Vi0) {
        vlSelf->tb_a2o_text__DOT__dut__DOT__sh_len[__Vi0] = VL_SCOPED_RAND_RESET_I(10, __VscopeHash, 3476652548968938438ull);
    }
    for (int __Vi0 = 0; __Vi0 < 8; ++__Vi0) {
        vlSelf->tb_a2o_text__DOT__dut__DOT__sh_count[__Vi0] = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 8252894122083907162ull);
    }
    for (int __Vi0 = 0; __Vi0 < 72; ++__Vi0) {
        vlSelf->tb_a2o_text__DOT__dut__DOT__sh_key[__Vi0] = VL_SCOPED_RAND_RESET_I(7, __VscopeHash, 3291069285823211107ull);
    }
    for (int __Vi0 = 0; __Vi0 < 72; ++__Vi0) {
        vlSelf->tb_a2o_text__DOT__dut__DOT__sh_key2[__Vi0] = VL_SCOPED_RAND_RESET_I(7, __VscopeHash, 3994819653363709580ull);
    }
    for (int __Vi0 = 0; __Vi0 < 72; ++__Vi0) {
        vlSelf->tb_a2o_text__DOT__dut__DOT__sh_off[__Vi0] = VL_SCOPED_RAND_RESET_I(10, __VscopeHash, 16374402760056586144ull);
    }
    for (int __Vi0 = 0; __Vi0 < 72; ++__Vi0) {
        vlSelf->tb_a2o_text__DOT__dut__DOT__sh_llen[__Vi0] = VL_SCOPED_RAND_RESET_I(5, __VscopeHash, 1261804982446383731ull);
    }
    for (int __Vi0 = 0; __Vi0 < 8; ++__Vi0) {
        vlSelf->tb_a2o_text__DOT__dut__DOT__pt_start[__Vi0] = VL_SCOPED_RAND_RESET_I(10, __VscopeHash, 2650689766062295334ull);
    }
    vlSelf->tb_a2o_text__DOT__dut__DOT__ci_i = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 14542167467043401907ull);
    vlSelf->tb_a2o_text__DOT__dut__DOT__byte_ok = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1481275895470292379ull);
    vlSelf->tb_a2o_text__DOT__dut__DOT__have_byte = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4449808229370749305ull);
    for (int __Vi0 = 0; __Vi0 < 128; ++__Vi0) {
        vlSelf->tb_a2o_text__DOT__dut__DOT__u_bank1__DOT__mem[__Vi0] = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 8762445232243899818ull);
    }
    for (int __Vi0 = 0; __Vi0 < 128; ++__Vi0) {
        vlSelf->tb_a2o_text__DOT__dut__DOT__u_bank0__DOT__mem[__Vi0] = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 10051856909006328702ull);
    }
    for (int __Vi0 = 0; __Vi0 < 16; ++__Vi0) {
        vlSelf->tb_a2o_text__DOT__cache__DOT__name_mem[__Vi0] = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 265131631745469518ull);
    }
    for (int __Vi0 = 0; __Vi0 < 9; ++__Vi0) {
        vlSelf->tb_a2o_text__DOT__cache__DOT__key_mem[__Vi0] = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 8352809373833167051ull);
    }
    for (int __Vi0 = 0; __Vi0 < 9; ++__Vi0) {
        vlSelf->tb_a2o_text__DOT__cache__DOT__key2_mem[__Vi0] = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 641045291607453646ull);
    }
    for (int __Vi0 = 0; __Vi0 < 9; ++__Vi0) {
        vlSelf->tb_a2o_text__DOT__cache__DOT__len_mem[__Vi0] = VL_SCOPED_RAND_RESET_I(5, __VscopeHash, 4091744250253314396ull);
    }
    for (int __Vi0 = 0; __Vi0 < 144; ++__Vi0) {
        vlSelf->tb_a2o_text__DOT__cache__DOT__lbl_mem[__Vi0] = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 4942989159264038919ull);
    }
    vlSelf->__Vdly__tb_a2o_text__DOT__dut__DOT__prot_s1 = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__dut__DOT__prot_s2 = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__dut__DOT__cap_bank = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__dut__DOT__wr_cnt = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__dut__DOT__cap_run = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__dut__DOT__req_len = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__dut__DOT__req_bank = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__dut__DOT__req_tgl = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__dut__DOT__req_s1 = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__dut__DOT__req_s2 = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__dut__DOT__sz_s1 = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__dut__DOT__sz_s2 = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__dut__DOT__size_m = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__dut__DOT__sz_s3 = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__dut__DOT__byte_lane_q = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__pg_idx_r = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__pg_start = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__dut__DOT__vstate = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__dut__DOT__v_wait = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__dut__DOT__prot_bank_m = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__dut__DOT__ack_tgl = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__dut__DOT__v_reason = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__pub_toggle = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__dut__DOT__pub_bank = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__dut__DOT__pub_valid = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__dut__DOT__v_ci = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__dut__DOT__v_pi = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__dut__DOT__val_lane = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__dut__DOT__v_rem = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__dut__DOT__cursor = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__dut__DOT__val_word = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__dut__DOT__v_cmd_total = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__dut__DOT__v_cmd_off = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__dut__DOT__v_key2 = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__dut__DOT__v_key = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__dut__DOT__v_ki = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__dut__DOT__v_klen = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__dut__DOT__v_rec_start = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__dut__DOT__v_pages = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__dut__DOT__v_len = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__dut__DOT__v_bank = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__dut__DOT__v_req = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__dut__DOT__b1_q = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__dut__DOT__b0_q = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__cache__DOT__pt_sync = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__cache__DOT__state = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__cache_valid = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__cache__DOT__cached_page = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__name_len = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT____Vcellout__cache__cmd_count = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__byte_addr = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__cache__DOT__coff = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__cache__DOT__ci = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__cache__DOT__lj = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__cache__DOT__llen = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__cache__DOT__ki = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__cache__DOT__klen = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__cache__DOT__cc = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__cache__DOT__ni = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__cache__DOT__nlen = 0;
    vlSelf->__Vdly__tb_a2o_text__DOT__cache__DOT__base = 0;
    vlSelf->__VdlyVal__tb_a2o_text__DOT__dut__DOT__u_bank1__DOT__mem__v0 = 0;
    vlSelf->__VdlyDim0__tb_a2o_text__DOT__dut__DOT__u_bank1__DOT__mem__v0 = 0;
    vlSelf->__VdlySet__tb_a2o_text__DOT__dut__DOT__u_bank1__DOT__mem__v0 = 0;
    vlSelf->__VdlyVal__tb_a2o_text__DOT__dut__DOT__u_bank0__DOT__mem__v0 = 0;
    vlSelf->__VdlyDim0__tb_a2o_text__DOT__dut__DOT__u_bank0__DOT__mem__v0 = 0;
    vlSelf->__VdlySet__tb_a2o_text__DOT__dut__DOT__u_bank0__DOT__mem__v0 = 0;
    vlSelf->__VdlyVal__tb_a2o_text__DOT__dut__DOT__pt_start__v0 = 0;
    vlSelf->__VdlySet__tb_a2o_text__DOT__dut__DOT__pt_start__v0 = 0;
    vlSelf->__VdlyVal__tb_a2o_text__DOT__dut__DOT__pt_len__v0 = 0;
    vlSelf->__VdlyVal__tb_a2o_text__DOT__dut__DOT__pt_count__v0 = 0;
    vlSelf->__VdlyVal__tb_a2o_text__DOT__dut__DOT__pt_start__v1 = 0;
    vlSelf->__VdlySet__tb_a2o_text__DOT__dut__DOT__pt_start__v1 = 0;
    vlSelf->__VdlyVal__tb_a2o_text__DOT__dut__DOT__pt_len__v1 = 0;
    vlSelf->__VdlyVal__tb_a2o_text__DOT__dut__DOT__pt_count__v1 = 0;
    vlSelf->__VdlyVal__tb_a2o_text__DOT__dut__DOT__pt_start__v2 = 0;
    vlSelf->__VdlyVal__tb_a2o_text__DOT__dut__DOT__pt_len__v2 = 0;
    vlSelf->__VdlyVal__tb_a2o_text__DOT__dut__DOT__pt_count__v2 = 0;
    vlSelf->__VdlyVal__tb_a2o_text__DOT__dut__DOT__pt_start__v3 = 0;
    vlSelf->__VdlyVal__tb_a2o_text__DOT__dut__DOT__pt_len__v3 = 0;
    vlSelf->__VdlyVal__tb_a2o_text__DOT__dut__DOT__pt_count__v3 = 0;
    vlSelf->__VdlyVal__tb_a2o_text__DOT__dut__DOT__pt_start__v4 = 0;
    vlSelf->__VdlyVal__tb_a2o_text__DOT__dut__DOT__pt_len__v4 = 0;
    vlSelf->__VdlyVal__tb_a2o_text__DOT__dut__DOT__pt_count__v4 = 0;
    vlSelf->__VdlyVal__tb_a2o_text__DOT__dut__DOT__pt_start__v5 = 0;
    vlSelf->__VdlyVal__tb_a2o_text__DOT__dut__DOT__pt_len__v5 = 0;
    vlSelf->__VdlyVal__tb_a2o_text__DOT__dut__DOT__pt_count__v5 = 0;
    vlSelf->__VdlyVal__tb_a2o_text__DOT__dut__DOT__pt_start__v6 = 0;
    vlSelf->__VdlyVal__tb_a2o_text__DOT__dut__DOT__pt_len__v6 = 0;
    vlSelf->__VdlyVal__tb_a2o_text__DOT__dut__DOT__pt_count__v6 = 0;
    vlSelf->__VdlyVal__tb_a2o_text__DOT__dut__DOT__pt_start__v7 = 0;
    vlSelf->__VdlyVal__tb_a2o_text__DOT__dut__DOT__pt_len__v7 = 0;
    vlSelf->__VdlyVal__tb_a2o_text__DOT__dut__DOT__pt_count__v7 = 0;
    vlSelf->__VdlyVal__tb_a2o_text__DOT__dut__DOT__sh_len__v0 = 0;
    vlSelf->__VdlyDim0__tb_a2o_text__DOT__dut__DOT__sh_len__v0 = 0;
    vlSelf->__VdlySet__tb_a2o_text__DOT__dut__DOT__sh_len__v0 = 0;
    vlSelf->__VdlyVal__tb_a2o_text__DOT__dut__DOT__sh_off__v0 = 0;
    vlSelf->__VdlyDim0__tb_a2o_text__DOT__dut__DOT__sh_off__v0 = 0;
    vlSelf->__VdlySet__tb_a2o_text__DOT__dut__DOT__sh_off__v0 = 0;
    vlSelf->__VdlyVal__tb_a2o_text__DOT__dut__DOT__sh_key__v0 = 0;
    vlSelf->__VdlyDim0__tb_a2o_text__DOT__dut__DOT__sh_key__v0 = 0;
    vlSelf->__VdlySet__tb_a2o_text__DOT__dut__DOT__sh_key__v0 = 0;
    vlSelf->__VdlyVal__tb_a2o_text__DOT__dut__DOT__sh_key2__v0 = 0;
    vlSelf->__VdlyDim0__tb_a2o_text__DOT__dut__DOT__sh_key2__v0 = 0;
    vlSelf->__VdlySet__tb_a2o_text__DOT__dut__DOT__sh_key2__v0 = 0;
    vlSelf->__VdlyVal__tb_a2o_text__DOT__dut__DOT__sh_llen__v0 = 0;
    vlSelf->__VdlyDim0__tb_a2o_text__DOT__dut__DOT__sh_llen__v0 = 0;
    vlSelf->__VdlySet__tb_a2o_text__DOT__dut__DOT__sh_llen__v0 = 0;
    vlSelf->__VdlyVal__tb_a2o_text__DOT__dut__DOT__sh_start__v0 = 0;
    vlSelf->__VdlyDim0__tb_a2o_text__DOT__dut__DOT__sh_start__v0 = 0;
    vlSelf->__VdlySet__tb_a2o_text__DOT__dut__DOT__sh_start__v0 = 0;
    vlSelf->__VdlyVal__tb_a2o_text__DOT__dut__DOT__sh_count__v0 = 0;
    vlSelf->__VdlyDim0__tb_a2o_text__DOT__dut__DOT__sh_count__v0 = 0;
    vlSelf->__VdlySet__tb_a2o_text__DOT__dut__DOT__sh_count__v0 = 0;
    vlSelf->__VdlyVal__tb_a2o_text__DOT__cache__DOT__lbl_mem__v0 = 0;
    vlSelf->__VdlyDim0__tb_a2o_text__DOT__cache__DOT__lbl_mem__v0 = 0;
    vlSelf->__VdlySet__tb_a2o_text__DOT__cache__DOT__lbl_mem__v0 = 0;
    vlSelf->__VdlyVal__tb_a2o_text__DOT__cache__DOT__len_mem__v0 = 0;
    vlSelf->__VdlyDim0__tb_a2o_text__DOT__cache__DOT__len_mem__v0 = 0;
    vlSelf->__VdlySet__tb_a2o_text__DOT__cache__DOT__len_mem__v0 = 0;
    vlSelf->__VdlyVal__tb_a2o_text__DOT__cache__DOT__key_mem__v0 = 0;
    vlSelf->__VdlyDim0__tb_a2o_text__DOT__cache__DOT__key_mem__v0 = 0;
    vlSelf->__VdlySet__tb_a2o_text__DOT__cache__DOT__key_mem__v0 = 0;
    vlSelf->__VdlyVal__tb_a2o_text__DOT__cache__DOT__key2_mem__v0 = 0;
    vlSelf->__VdlyDim0__tb_a2o_text__DOT__cache__DOT__key2_mem__v0 = 0;
    vlSelf->__VdlySet__tb_a2o_text__DOT__cache__DOT__key2_mem__v0 = 0;
    vlSelf->__VdlyDim0__tb_a2o_text__DOT__cache__DOT__key2_mem__v1 = 0;
    vlSelf->__VdlySet__tb_a2o_text__DOT__cache__DOT__key2_mem__v1 = 0;
    vlSelf->__VdlyVal__tb_a2o_text__DOT__cache__DOT__name_mem__v0 = 0;
    vlSelf->__VdlyDim0__tb_a2o_text__DOT__cache__DOT__name_mem__v0 = 0;
    vlSelf->__VdlySet__tb_a2o_text__DOT__cache__DOT__name_mem__v0 = 0;
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VstlTriggered[__Vi0] = 0;
    }
    for (int __Vi0 = 0; __Vi0 < 3; ++__Vi0) {
        vlSelf->__VactTriggered[__Vi0] = 0;
    }
    for (int __Vi0 = 0; __Vi0 < 2; ++__Vi0) {
        vlSelf->__VactTriggeredAcc[__Vi0] = 0;
    }
    vlSelf->__Vtrigprevexpr___TOP__tb_a2o_text__DOT__clk_74a__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__tb_a2o_text__DOT__clk_m__0 = 0;
    for (int __Vi0 = 0; __Vi0 < 2; ++__Vi0) {
        vlSelf->__VnbaTriggered[__Vi0] = 0;
    }
    vlSelf->__Vi = 0;
}
