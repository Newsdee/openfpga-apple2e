// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_a2o_loader.h for the primary calling header

#include "Vtb_a2o_loader__pch.h"

VlCoroutine Vtb_a2o_loader___024root___eval_initial__TOP__Vtiming__3(Vtb_a2o_loader___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_loader___024root___eval_initial__TOP__Vtiming__3\n"); );
    Vtb_a2o_loader__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    co_await vlSelfRef.__VdlySched.delay(0x0000000ba43b7400ULL, 
                                         nullptr, "verilog/tb\\tb_a2o_loader.sv", 
                                         374);
    VL_WRITEF_NX("TB: A2O-LOADER FAIL (watchdog)\n",0);
    VL_FINISH_MT("verilog/tb\\tb_a2o_loader.sv", 376, "");
    co_return;
}

void Vtb_a2o_loader___024root___eval_triggers_ext__act(Vtb_a2o_loader___024root* vlSelf, const VlUnpacked<QData/*63:0*/, 2> &latched) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_loader___024root___eval_triggers_ext__act\n"); );
    Vtb_a2o_loader__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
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

bool Vtb_a2o_loader___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 2> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_loader___024root___trigger_anySet__act\n"); );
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

void Vtb_a2o_loader___024root___act_sequent__TOP__3(Vtb_a2o_loader___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_loader___024root___act_sequent__TOP__3\n"); );
    Vtb_a2o_loader__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*6:0*/ __VdlyVal__tb_a2o_loader__DOT__dut__DOT__ct_key__v0;
    __VdlyVal__tb_a2o_loader__DOT__dut__DOT__ct_key__v0 = 0;
    CData/*6:0*/ __VdlyDim0__tb_a2o_loader__DOT__dut__DOT__ct_key__v0;
    __VdlyDim0__tb_a2o_loader__DOT__dut__DOT__ct_key__v0 = 0;
    CData/*6:0*/ __VdlyVal__tb_a2o_loader__DOT__dut__DOT__ct_key2__v0;
    __VdlyVal__tb_a2o_loader__DOT__dut__DOT__ct_key2__v0 = 0;
    CData/*6:0*/ __VdlyDim0__tb_a2o_loader__DOT__dut__DOT__ct_key2__v0;
    __VdlyDim0__tb_a2o_loader__DOT__dut__DOT__ct_key2__v0 = 0;
    SData/*9:0*/ __VdlyVal__tb_a2o_loader__DOT__dut__DOT__ct_off__v0;
    __VdlyVal__tb_a2o_loader__DOT__dut__DOT__ct_off__v0 = 0;
    CData/*6:0*/ __VdlyDim0__tb_a2o_loader__DOT__dut__DOT__ct_off__v0;
    __VdlyDim0__tb_a2o_loader__DOT__dut__DOT__ct_off__v0 = 0;
    CData/*4:0*/ __VdlyVal__tb_a2o_loader__DOT__dut__DOT__ct_len__v0;
    __VdlyVal__tb_a2o_loader__DOT__dut__DOT__ct_len__v0 = 0;
    CData/*6:0*/ __VdlyDim0__tb_a2o_loader__DOT__dut__DOT__ct_len__v0;
    __VdlyDim0__tb_a2o_loader__DOT__dut__DOT__ct_len__v0 = 0;
    // Body
    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__byte_lane_q 
        = (3U & (IData)(vlSelfRef.tb_a2o_loader__DOT__byte_addr));
    vlSelfRef.__Vdly__tb_a2o_loader__DOT__pg_start 
        = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pt_start
        [vlSelfRef.tb_a2o_loader__DOT__pg_idx];
    vlSelfRef.__Vdly__tb_a2o_loader__DOT__pg_len = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pt_len
        [vlSelfRef.tb_a2o_loader__DOT__pg_idx];
    vlSelfRef.__Vdly__tb_a2o_loader__DOT__pg_count 
        = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pt_count
        [vlSelfRef.tb_a2o_loader__DOT__pg_idx];
    if ((0x47U >= (IData)(vlSelfRef.tb_a2o_loader__DOT__cmd_idx))) {
        vlSelfRef.__Vdly__tb_a2o_loader__DOT__cmd_key2 
            = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__ct_key2
            [vlSelfRef.tb_a2o_loader__DOT__cmd_idx];
        vlSelfRef.__Vdly__tb_a2o_loader__DOT__cmd_off 
            = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__ct_off
            [vlSelfRef.tb_a2o_loader__DOT__cmd_idx];
        vlSelfRef.__Vdly__tb_a2o_loader__DOT__cmd_key 
            = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__ct_key
            [vlSelfRef.tb_a2o_loader__DOT__cmd_idx];
        vlSelfRef.__Vdly__tb_a2o_loader__DOT__cmd_len 
            = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__ct_len
            [vlSelfRef.tb_a2o_loader__DOT__cmd_idx];
    } else {
        vlSelfRef.__Vdly__tb_a2o_loader__DOT__cmd_key2 = 0U;
        vlSelfRef.__Vdly__tb_a2o_loader__DOT__cmd_off = 0U;
        vlSelfRef.__Vdly__tb_a2o_loader__DOT__cmd_key = 0U;
        vlSelfRef.__Vdly__tb_a2o_loader__DOT__cmd_len = 0U;
    }
    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__b1_q 
        = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__u_bank1__DOT__mem
        [vlSelfRef.tb_a2o_loader__DOT__dut__DOT__rd_word];
    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__b0_q 
        = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__u_bank0__DOT__mem
        [vlSelfRef.tb_a2o_loader__DOT__dut__DOT__rd_word];
    if (vlSelfRef.tb_a2o_loader__DOT__reset_m) {
        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__vstate = 0U;
        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_wait = 0U;
    } else {
        if ((8U & (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__vstate))) {
            if ((4U & (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__vstate))) {
                vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__vstate = 0U;
            } else if ((2U & (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__vstate))) {
                if ((1U & (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__vstate))) {
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__pub_reason 
                        = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_reason;
                    if (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid) {
                        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__prot_bank_m 
                            = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_bank;
                    }
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__ack_tgl 
                        = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_req;
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__vstate = 0U;
                } else if (((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__cursor) 
                            != (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_len))) {
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_reason = 5U;
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__vstate = 0x0bU;
                } else {
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__pub_toggle 
                        = (1U & (~ (IData)(vlSelfRef.tb_a2o_loader__DOT__pub_toggle)));
                    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__ci_i = 0U;
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__pub_bank 
                        = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_bank;
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__pub_pages 
                        = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_pages;
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__pub_valid = 1U;
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__pub_reason = 0U;
                    vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_start__v0 
                        = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__sh_start[0U];
                    vlSelfRef.__VdlySet__tb_a2o_loader__DOT__dut__DOT__pt_start__v0 = 1U;
                    vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_len__v0 
                        = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__sh_len[0U];
                    vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_count__v0 
                        = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__sh_count[0U];
                    while (VL_GTS_III(32, 0x00000048U, vlSelfRef.tb_a2o_loader__DOT__dut__DOT__ci_i)) {
                        if (VL_LIKELY(((0x47U >= (0x0000007fU 
                                                  & vlSelfRef.tb_a2o_loader__DOT__dut__DOT__ci_i))))) {
                            __VdlyVal__tb_a2o_loader__DOT__dut__DOT__ct_key__v0 
                                = ((0x47U >= (0x0000007fU 
                                              & vlSelfRef.tb_a2o_loader__DOT__dut__DOT__ci_i))
                                    ? vlSelfRef.tb_a2o_loader__DOT__dut__DOT__sh_key
                                   [(0x0000007fU & vlSelfRef.tb_a2o_loader__DOT__dut__DOT__ci_i)]
                                    : 0U);
                            __VdlyDim0__tb_a2o_loader__DOT__dut__DOT__ct_key__v0 
                                = (0x0000007fU & vlSelfRef.tb_a2o_loader__DOT__dut__DOT__ci_i);
                            vlSelfRef.__VdlyCommitQueuetb_a2o_loader__DOT__dut__DOT__ct_key.enqueue(__VdlyVal__tb_a2o_loader__DOT__dut__DOT__ct_key__v0, (IData)(__VdlyDim0__tb_a2o_loader__DOT__dut__DOT__ct_key__v0));
                        }
                        if (VL_LIKELY(((0x47U >= (0x0000007fU 
                                                  & vlSelfRef.tb_a2o_loader__DOT__dut__DOT__ci_i))))) {
                            __VdlyVal__tb_a2o_loader__DOT__dut__DOT__ct_key2__v0 
                                = ((0x47U >= (0x0000007fU 
                                              & vlSelfRef.tb_a2o_loader__DOT__dut__DOT__ci_i))
                                    ? vlSelfRef.tb_a2o_loader__DOT__dut__DOT__sh_key2
                                   [(0x0000007fU & vlSelfRef.tb_a2o_loader__DOT__dut__DOT__ci_i)]
                                    : 0U);
                            __VdlyDim0__tb_a2o_loader__DOT__dut__DOT__ct_key2__v0 
                                = (0x0000007fU & vlSelfRef.tb_a2o_loader__DOT__dut__DOT__ci_i);
                            vlSelfRef.__VdlyCommitQueuetb_a2o_loader__DOT__dut__DOT__ct_key2.enqueue(__VdlyVal__tb_a2o_loader__DOT__dut__DOT__ct_key2__v0, (IData)(__VdlyDim0__tb_a2o_loader__DOT__dut__DOT__ct_key2__v0));
                        }
                        if (VL_LIKELY(((0x47U >= (0x0000007fU 
                                                  & vlSelfRef.tb_a2o_loader__DOT__dut__DOT__ci_i))))) {
                            __VdlyVal__tb_a2o_loader__DOT__dut__DOT__ct_off__v0 
                                = ((0x47U >= (0x0000007fU 
                                              & vlSelfRef.tb_a2o_loader__DOT__dut__DOT__ci_i))
                                    ? vlSelfRef.tb_a2o_loader__DOT__dut__DOT__sh_off
                                   [(0x0000007fU & vlSelfRef.tb_a2o_loader__DOT__dut__DOT__ci_i)]
                                    : 0U);
                            __VdlyDim0__tb_a2o_loader__DOT__dut__DOT__ct_off__v0 
                                = (0x0000007fU & vlSelfRef.tb_a2o_loader__DOT__dut__DOT__ci_i);
                            vlSelfRef.__VdlyCommitQueuetb_a2o_loader__DOT__dut__DOT__ct_off.enqueue(__VdlyVal__tb_a2o_loader__DOT__dut__DOT__ct_off__v0, (IData)(__VdlyDim0__tb_a2o_loader__DOT__dut__DOT__ct_off__v0));
                        }
                        if (VL_LIKELY(((0x47U >= (0x0000007fU 
                                                  & vlSelfRef.tb_a2o_loader__DOT__dut__DOT__ci_i))))) {
                            __VdlyVal__tb_a2o_loader__DOT__dut__DOT__ct_len__v0 
                                = ((0x47U >= (0x0000007fU 
                                              & vlSelfRef.tb_a2o_loader__DOT__dut__DOT__ci_i))
                                    ? vlSelfRef.tb_a2o_loader__DOT__dut__DOT__sh_llen
                                   [(0x0000007fU & vlSelfRef.tb_a2o_loader__DOT__dut__DOT__ci_i)]
                                    : 0U);
                            __VdlyDim0__tb_a2o_loader__DOT__dut__DOT__ct_len__v0 
                                = (0x0000007fU & vlSelfRef.tb_a2o_loader__DOT__dut__DOT__ci_i);
                            vlSelfRef.__VdlyCommitQueuetb_a2o_loader__DOT__dut__DOT__ct_len.enqueue(__VdlyVal__tb_a2o_loader__DOT__dut__DOT__ct_len__v0, (IData)(__VdlyDim0__tb_a2o_loader__DOT__dut__DOT__ct_len__v0));
                        }
                        vlSelfRef.tb_a2o_loader__DOT__dut__DOT__ci_i 
                            = ((IData)(1U) + vlSelfRef.tb_a2o_loader__DOT__dut__DOT__ci_i);
                    }
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__ack_tgl 
                        = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_req;
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__vstate = 0U;
                    vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_start__v1 
                        = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__sh_start[1U];
                    vlSelfRef.__VdlySet__tb_a2o_loader__DOT__dut__DOT__pt_start__v1 = 1U;
                    vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_len__v1 
                        = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__sh_len[1U];
                    vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_count__v1 
                        = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__sh_count[1U];
                    vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_start__v2 
                        = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__sh_start[2U];
                    vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_len__v2 
                        = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__sh_len[2U];
                    vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_count__v2 
                        = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__sh_count[2U];
                    vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_start__v3 
                        = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__sh_start[3U];
                    vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_len__v3 
                        = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__sh_len[3U];
                    vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_count__v3 
                        = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__sh_count[3U];
                    vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_start__v4 
                        = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__sh_start[4U];
                    vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_len__v4 
                        = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__sh_len[4U];
                    vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_count__v4 
                        = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__sh_count[4U];
                    vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_start__v5 
                        = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__sh_start[5U];
                    vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_len__v5 
                        = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__sh_len[5U];
                    vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_count__v5 
                        = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__sh_count[5U];
                    vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_start__v6 
                        = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__sh_start[6U];
                    vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_len__v6 
                        = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__sh_len[6U];
                    vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_count__v6 
                        = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__sh_count[6U];
                    vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_start__v7 
                        = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__sh_start[7U];
                    vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_len__v7 
                        = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__sh_len[7U];
                    vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_count__v7 
                        = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__sh_count[7U];
                }
            } else if ((1U & (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__vstate))) {
                if (((0x0000000fU & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_ci))) 
                     < vlSelfRef.tb_a2o_loader__DOT__dut__DOT__sh_count
                     [vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_pi])) {
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_ci 
                        = (0x0000000fU & ((IData)(1U) 
                                          + (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_ci)));
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_wait = 1U;
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__vstate = 5U;
                } else {
                    vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__sh_len__v0 
                        = (0x000003ffU & ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__cursor) 
                                          - (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_rec_start)));
                    vlSelfRef.__VdlyDim0__tb_a2o_loader__DOT__dut__DOT__sh_len__v0 
                        = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_pi;
                    vlSelfRef.__VdlySet__tb_a2o_loader__DOT__dut__DOT__sh_len__v0 = 1U;
                    if (((0x0000000fU & ((IData)(1U) 
                                         + (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_pi))) 
                         < (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_pages))) {
                        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_pi 
                            = (7U & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_pi)));
                        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_wait = 1U;
                        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__vstate = 2U;
                    } else {
                        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__vstate = 0x0aU;
                    }
                }
            } else if (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_wait) {
                vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_wait = 0U;
            } else if (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__have_byte) {
                if (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__byte_ok) {
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__val_lane 
                        = (3U & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_lane)));
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_rem 
                        = (0x0000001fU & ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_rem) 
                                          - (IData)(1U)));
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__cursor 
                        = (0x000003ffU & ((IData)(1U) 
                                          + (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__cursor)));
                    if ((3U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_lane))) {
                        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__val_word 
                            = (0x0000007fU & ((IData)(1U) 
                                              + (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_word)));
                    }
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_wait = 1U;
                    if ((1U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_rem))) {
                        if ((0x47U >= (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_cmd_total))) {
                            vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__sh_off__v0 
                                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_cmd_off;
                            vlSelfRef.__VdlyDim0__tb_a2o_loader__DOT__dut__DOT__sh_off__v0 
                                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_cmd_total;
                            vlSelfRef.__VdlySet__tb_a2o_loader__DOT__dut__DOT__sh_off__v0 = 1U;
                        }
                        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__vstate = 9U;
                        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_cmd_total 
                            = (0x0000007fU & ((IData)(1U) 
                                              + (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_cmd_total)));
                    }
                } else {
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_reason = 3U;
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__vstate = 0x0bU;
                }
            } else {
                vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_reason = 4U;
                vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__vstate = 0x0bU;
            }
        } else if ((4U & (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__vstate))) {
            if ((2U & (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__vstate))) {
                if ((1U & (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__vstate))) {
                    if (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_wait) {
                        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_wait = 0U;
                    } else if (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__have_byte) {
                        if (((1U > (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_byte)) 
                             | (0x10U < (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_byte)))) {
                            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_reason = 2U;
                            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__vstate = 0x0bU;
                        } else {
                            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__val_lane 
                                = (3U & ((IData)(1U) 
                                         + (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_lane)));
                            if ((3U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_lane))) {
                                vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__val_word 
                                    = (0x0000007fU 
                                       & ((IData)(1U) 
                                          + (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_word)));
                            }
                            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_cmd_off 
                                = (0x000003ffU & ((IData)(1U) 
                                                  + (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__cursor)));
                            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_rem 
                                = (0x0000001fU & (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_byte));
                            if ((0x47U >= (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_cmd_total))) {
                                vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__sh_key__v0 
                                    = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_key;
                                vlSelfRef.__VdlyDim0__tb_a2o_loader__DOT__dut__DOT__sh_key__v0 
                                    = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_cmd_total;
                                vlSelfRef.__VdlySet__tb_a2o_loader__DOT__dut__DOT__sh_key__v0 = 1U;
                                vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__sh_key2__v0 
                                    = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_key2;
                                vlSelfRef.__VdlyDim0__tb_a2o_loader__DOT__dut__DOT__sh_key2__v0 
                                    = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_cmd_total;
                                vlSelfRef.__VdlySet__tb_a2o_loader__DOT__dut__DOT__sh_key2__v0 = 1U;
                                vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__sh_llen__v0 
                                    = (0x0000001fU 
                                       & (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_byte));
                                vlSelfRef.__VdlyDim0__tb_a2o_loader__DOT__dut__DOT__sh_llen__v0 
                                    = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_cmd_total;
                                vlSelfRef.__VdlySet__tb_a2o_loader__DOT__dut__DOT__sh_llen__v0 = 1U;
                            }
                            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_wait = 1U;
                            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__vstate = 8U;
                            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__cursor 
                                = (0x000003ffU & ((IData)(1U) 
                                                  + (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__cursor)));
                        }
                    } else {
                        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_reason = 4U;
                        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__vstate = 0x0bU;
                    }
                } else if (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_wait) {
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_wait = 0U;
                } else if (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__have_byte) {
                    if (((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__byte_ok) 
                         | (0x1fU >= (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_byte)))) {
                        if (((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_ki) 
                             & (0U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_byte)))) {
                            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_reason = 3U;
                            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__vstate = 0x0bU;
                        } else {
                            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__val_lane 
                                = (3U & ((IData)(1U) 
                                         + (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_lane)));
                            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__cursor 
                                = (0x000003ffU & ((IData)(1U) 
                                                  + (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__cursor)));
                            if ((3U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_lane))) {
                                vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__val_word 
                                    = (0x0000007fU 
                                       & ((IData)(1U) 
                                          + (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_word)));
                            }
                            if (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_ki) {
                                vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_key2 
                                    = (0x0000007fU 
                                       & (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_byte));
                            } else {
                                vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_key 
                                    = (0x0000007fU 
                                       & (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_byte));
                            }
                            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_wait = 1U;
                            if (((2U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_klen)) 
                                 & (~ (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_ki)))) {
                                vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_ki = 1U;
                            } else {
                                vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__vstate = 7U;
                            }
                        }
                    } else {
                        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_reason = 3U;
                        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__vstate = 0x0bU;
                    }
                } else {
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_reason = 4U;
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__vstate = 0x0bU;
                }
            } else if ((1U & (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__vstate))) {
                if (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_wait) {
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_wait = 0U;
                } else if (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__have_byte) {
                    if (((0U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_byte)) 
                         | (8U < (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_byte)))) {
                        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_reason = 2U;
                        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__vstate = 0x0bU;
                    } else if ((2U < (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_byte))) {
                        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_reason = 7U;
                        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__vstate = 0x0bU;
                    } else {
                        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__val_lane 
                            = (3U & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_lane)));
                        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_ki = 0U;
                        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__cursor 
                            = (0x000003ffU & ((IData)(1U) 
                                              + (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__cursor)));
                        if ((3U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_lane))) {
                            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__val_word 
                                = (0x0000007fU & ((IData)(1U) 
                                                  + (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_word)));
                        }
                        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_klen 
                            = (3U & (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_byte));
                        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_key2 = 0U;
                        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_wait = 1U;
                        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__vstate = 6U;
                    }
                } else {
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_reason = 4U;
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__vstate = 0x0bU;
                }
            } else if (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_wait) {
                vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_wait = 0U;
            } else if (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__have_byte) {
                if (((1U > (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_byte)) 
                     | (9U < (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_byte)))) {
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_reason = 2U;
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__vstate = 0x0bU;
                } else {
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__val_lane 
                        = (3U & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_lane)));
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_ci = 0U;
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__cursor 
                        = (0x000003ffU & ((IData)(1U) 
                                          + (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__cursor)));
                    if ((3U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_lane))) {
                        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__val_word 
                            = (0x0000007fU & ((IData)(1U) 
                                              + (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_word)));
                    }
                    vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__sh_start__v0 
                        = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_rec_start;
                    vlSelfRef.__VdlyDim0__tb_a2o_loader__DOT__dut__DOT__sh_start__v0 
                        = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_pi;
                    vlSelfRef.__VdlySet__tb_a2o_loader__DOT__dut__DOT__sh_start__v0 = 1U;
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_wait = 1U;
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__vstate = 5U;
                    vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__sh_count__v0 
                        = (0x0000000fU & (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_byte));
                    vlSelfRef.__VdlyDim0__tb_a2o_loader__DOT__dut__DOT__sh_count__v0 
                        = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_pi;
                    vlSelfRef.__VdlySet__tb_a2o_loader__DOT__dut__DOT__sh_count__v0 = 1U;
                }
            } else {
                vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_reason = 4U;
                vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__vstate = 0x0bU;
            }
        } else if ((2U & (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__vstate))) {
            if ((1U & (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__vstate))) {
                if (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_wait) {
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_wait = 0U;
                } else if (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__have_byte) {
                    if (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__byte_ok) {
                        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__val_lane 
                            = (3U & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_lane)));
                        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_rem 
                            = (0x0000001fU & ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_rem) 
                                              - (IData)(1U)));
                        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__cursor 
                            = (0x000003ffU & ((IData)(1U) 
                                              + (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__cursor)));
                        if ((3U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_lane))) {
                            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__val_word 
                                = (0x0000007fU & ((IData)(1U) 
                                                  + (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_word)));
                        }
                        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_wait = 1U;
                        if ((1U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_rem))) {
                            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__vstate = 4U;
                        }
                    } else {
                        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_reason = 3U;
                        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__vstate = 0x0bU;
                    }
                } else {
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_reason = 4U;
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__vstate = 0x0bU;
                }
            } else if (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_wait) {
                vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_wait = 0U;
            } else if (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__have_byte) {
                if (((1U > (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_byte)) 
                     | (0x10U < (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_byte)))) {
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_reason = 2U;
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__vstate = 0x0bU;
                } else {
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__val_lane 
                        = (3U & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_lane)));
                    if ((3U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_lane))) {
                        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__val_word 
                            = (0x0000007fU & ((IData)(1U) 
                                              + (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_word)));
                    }
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_rec_start 
                        = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__cursor;
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_rem 
                        = (0x0000001fU & (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_byte));
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_wait = 1U;
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__vstate = 3U;
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__cursor 
                        = (0x000003ffU & ((IData)(1U) 
                                          + (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__cursor)));
                }
            } else {
                vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_reason = 4U;
                vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__vstate = 0x0bU;
            }
        } else if ((1U & (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__vstate))) {
            if (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_wait) {
                vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_wait = 0U;
            } else if (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__have_byte) {
                if ((0U == (3U & (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__cursor)))) {
                    if ((0x41U != (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_byte))) {
                        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_reason = 1U;
                        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__vstate = 0x0bU;
                    } else {
                        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__val_lane 
                            = (3U & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_lane)));
                        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__cursor 
                            = (0x000003ffU & ((IData)(1U) 
                                              + (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__cursor)));
                        if ((3U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_lane))) {
                            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__val_word 
                                = (0x0000007fU & ((IData)(1U) 
                                                  + (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_word)));
                        }
                        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_wait = 1U;
                    }
                } else if ((1U == (3U & (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__cursor)))) {
                    if ((0x32U != (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_byte))) {
                        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_reason = 1U;
                        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__vstate = 0x0bU;
                    } else {
                        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__val_lane 
                            = (3U & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_lane)));
                        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__cursor 
                            = (0x000003ffU & ((IData)(1U) 
                                              + (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__cursor)));
                        if ((3U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_lane))) {
                            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__val_word 
                                = (0x0000007fU & ((IData)(1U) 
                                                  + (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_word)));
                        }
                        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_wait = 1U;
                    }
                } else if ((2U == (3U & (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__cursor)))) {
                    if ((2U != (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_byte))) {
                        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_reason = 1U;
                        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__vstate = 0x0bU;
                    } else {
                        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__val_lane 
                            = (3U & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_lane)));
                        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__cursor 
                            = (0x000003ffU & ((IData)(1U) 
                                              + (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__cursor)));
                        if ((3U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_lane))) {
                            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__val_word 
                                = (0x0000007fU & ((IData)(1U) 
                                                  + (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_word)));
                        }
                        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_wait = 1U;
                    }
                } else if (((1U > (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_byte)) 
                            | (8U < (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_byte)))) {
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_reason = 1U;
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__vstate = 0x0bU;
                } else {
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__val_lane 
                        = (3U & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_lane)));
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_pi = 0U;
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__cursor 
                        = (0x000003ffU & ((IData)(1U) 
                                          + (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__cursor)));
                    if ((3U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_lane))) {
                        vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__val_word 
                            = (0x0000007fU & ((IData)(1U) 
                                              + (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_word)));
                    }
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_pages 
                        = (0x0000000fU & (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_byte));
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_wait = 1U;
                    vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__vstate = 2U;
                }
            } else {
                vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_reason = 4U;
                vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__vstate = 0x0bU;
            }
        } else if ((((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__req_s2) 
                     != (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__ack_tgl)) 
                    & ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__req_s2) 
                       == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__req_s1)))) {
            if ((0U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__req_len))) {
                vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__pub_valid = 0U;
                vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__pub_pages = 0U;
                vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__pub_reason = 0U;
                vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__ack_tgl 
                    = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__req_s2;
            } else {
                vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_cmd_total = 0U;
                vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__cursor = 0U;
                vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_len 
                    = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__req_len;
                vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_bank 
                    = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__req_bank;
                vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__prot_bank_m 
                    = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__req_bank;
                vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_req 
                    = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__req_s2;
                vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__val_word = 0U;
                vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__val_lane = 0U;
                vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_wait = 1U;
                vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_reason = 0U;
                vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__vstate = 1U;
            }
        }
        if ((0U == vlSelfRef.tb_a2o_loader__DOT__dut__DOT__size_m)) {
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__pub_valid = 0U;
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__pub_pages = 0U;
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__pub_reason = 0U;
        }
    }
}

void Vtb_a2o_loader___024root___eval_act(Vtb_a2o_loader___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_loader___024root___eval_act\n"); );
    Vtb_a2o_loader__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1ULL & vlSelfRef.__VactTriggered[2U])) {
        {
            // Inlined CFunc: _act_sequent__TOP__0
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__req_tgl 
                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__req_tgl;
            vlSelfRef.__VdlySet__tb_a2o_loader__DOT__dut__DOT__u_bank1__DOT__mem__v0 = 0U;
            vlSelfRef.__VdlySet__tb_a2o_loader__DOT__dut__DOT__u_bank0__DOT__mem__v0 = 0U;
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__wr_cnt 
                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__wr_cnt;
        }
    }
    if ((2ULL & vlSelfRef.__VactTriggered[2U])) {
        {
            // Inlined CFunc: _act_sequent__TOP__1
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__sz_s3 
                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__sz_s3;
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__vstate 
                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__vstate;
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_wait 
                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_wait;
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__prot_bank_m 
                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__prot_bank_m;
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__ack_tgl 
                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__ack_tgl;
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_reason 
                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_reason;
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__pub_toggle 
                = vlSelfRef.tb_a2o_loader__DOT__pub_toggle;
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__pub_bank 
                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_bank;
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__pub_valid 
                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid;
            vlSelfRef.__VdlySet__tb_a2o_loader__DOT__dut__DOT__pt_start__v0 = 0U;
            vlSelfRef.__VdlySet__tb_a2o_loader__DOT__dut__DOT__pt_start__v1 = 0U;
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_ci 
                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_ci;
            vlSelfRef.__VdlySet__tb_a2o_loader__DOT__dut__DOT__sh_len__v0 = 0U;
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_pi 
                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_pi;
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__val_lane 
                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_lane;
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_rem 
                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_rem;
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__cursor 
                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__cursor;
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__val_word 
                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_word;
            vlSelfRef.__VdlySet__tb_a2o_loader__DOT__dut__DOT__sh_off__v0 = 0U;
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_cmd_total 
                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_cmd_total;
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_cmd_off 
                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_cmd_off;
            vlSelfRef.__VdlySet__tb_a2o_loader__DOT__dut__DOT__sh_key__v0 = 0U;
            vlSelfRef.__VdlySet__tb_a2o_loader__DOT__dut__DOT__sh_key2__v0 = 0U;
            vlSelfRef.__VdlySet__tb_a2o_loader__DOT__dut__DOT__sh_llen__v0 = 0U;
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_key2 
                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_key2;
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_key 
                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_key;
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_ki 
                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_ki;
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_klen 
                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_klen;
            vlSelfRef.__VdlySet__tb_a2o_loader__DOT__dut__DOT__sh_start__v0 = 0U;
            vlSelfRef.__VdlySet__tb_a2o_loader__DOT__dut__DOT__sh_count__v0 = 0U;
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_rec_start 
                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_rec_start;
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_pages 
                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_pages;
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_len 
                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_len;
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_bank 
                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_bank;
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_req 
                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_req;
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__byte_lane_q 
                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__byte_lane_q;
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__pg_start 
                = vlSelfRef.tb_a2o_loader__DOT__pg_start;
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__pg_len 
                = vlSelfRef.tb_a2o_loader__DOT__pg_len;
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__pg_count 
                = vlSelfRef.tb_a2o_loader__DOT__pg_count;
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__cmd_key2 
                = vlSelfRef.tb_a2o_loader__DOT__cmd_key2;
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__cmd_off 
                = vlSelfRef.tb_a2o_loader__DOT__cmd_off;
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__cmd_key 
                = vlSelfRef.tb_a2o_loader__DOT__cmd_key;
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__cmd_len 
                = vlSelfRef.tb_a2o_loader__DOT__cmd_len;
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__b1_q 
                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__b1_q;
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__b0_q 
                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__b0_q;
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__pub_reason 
                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason;
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__pub_pages 
                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_pages;
        }
    }
    if ((1ULL & vlSelfRef.__VactTriggered[0U])) {
        {
            // Inlined CFunc: _act_sequent__TOP__2
            if (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__cap_done) {
                vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__req_tgl 
                    = (1U & (~ (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__req_tgl)));
            }
            if (((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__cap_target) 
                 & (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__win_wr))) {
                vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__u_bank1__DOT__mem__v0 
                    = vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data;
                vlSelfRef.__VdlyDim0__tb_a2o_loader__DOT__dut__DOT__u_bank1__DOT__mem__v0 
                    = (0x0000007fU & (vlSelfRef.tb_a2o_loader__DOT__bridge_addr 
                                      >> 2U));
                vlSelfRef.__VdlySet__tb_a2o_loader__DOT__dut__DOT__u_bank1__DOT__mem__v0 = 1U;
            }
            if (((~ (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__cap_target)) 
                 & (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__win_wr))) {
                vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__u_bank0__DOT__mem__v0 
                    = vlSelfRef.tb_a2o_loader__DOT__bridge_wr_data;
                vlSelfRef.__VdlyDim0__tb_a2o_loader__DOT__dut__DOT__u_bank0__DOT__mem__v0 
                    = (0x0000007fU & (vlSelfRef.tb_a2o_loader__DOT__bridge_addr 
                                      >> 2U));
                vlSelfRef.__VdlySet__tb_a2o_loader__DOT__dut__DOT__u_bank0__DOT__mem__v0 = 1U;
            }
            if (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__wr_first) {
                vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__wr_cnt = 1U;
            } else if (((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__win_wr) 
                        & (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__cap_run))) {
                vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__wr_cnt 
                    = (0x000000ffU & ((IData)(1U) + (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__wr_cnt)));
            }
        }
    }
    if ((2ULL & vlSelfRef.__VactTriggered[0U])) {
        Vtb_a2o_loader___024root___act_sequent__TOP__3(vlSelf);
    }
    if (((7ULL & vlSelfRef.__VactTriggered[1U]) | (2ULL 
                                                   & vlSelfRef.__VactTriggered[0U]))) {
        {
            // Inlined CFunc: _act_comb__TOP__0
            vlSelfRef.tb_a2o_loader__DOT__dut__DOT__win_wr 
                = ((IData)(vlSelfRef.tb_a2o_loader__DOT__bridge_wr) 
                   & (0x0000f900U == (vlSelfRef.tb_a2o_loader__DOT__bridge_addr 
                                      >> 9U)));
            vlSelfRef.tb_a2o_loader__DOT__dut__DOT__rd_word 
                = (0x0000007fU & ((0U != (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__vstate))
                                   ? (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_word)
                                   : ((IData)(vlSelfRef.tb_a2o_loader__DOT__byte_addr) 
                                      >> 2U)));
        }
    }
    if ((1ULL & vlSelfRef.__VactTriggered[2U])) {
        {
            // Inlined CFunc: _act_sequent__TOP__4
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__cap_run 
                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__cap_run;
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__req_len 
                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__req_len;
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__req_bank 
                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__req_bank;
        }
    }
    if ((2ULL & vlSelfRef.__VactTriggered[2U])) {
        {
            // Inlined CFunc: _act_sequent__TOP__5
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__req_s2 
                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__req_s2;
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__size_m 
                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__size_m;
        }
    }
    if ((1ULL & vlSelfRef.__VactTriggered[0U])) {
        {
            // Inlined CFunc: _act_sequent__TOP__6
            if (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__wr_first) {
                vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__cap_run = 1U;
            }
            if (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__cap_done) {
                vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__cap_run = 0U;
                vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__req_len 
                    = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__size_clamped;
                vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__req_bank 
                    = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__cap_bank;
            }
        }
    }
    if ((2ULL & vlSelfRef.__VactTriggered[0U])) {
        {
            // Inlined CFunc: _act_sequent__TOP__7
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__req_s2 
                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__req_s1;
            if ((vlSelfRef.tb_a2o_loader__DOT__dut__DOT__sz_s2 
                 == vlSelfRef.tb_a2o_loader__DOT__dut__DOT__sz_s3)) {
                vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__size_m 
                    = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__sz_s2;
            }
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__sz_s3 
                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__sz_s2;
        }
    }
    if (((7ULL & vlSelfRef.__VactTriggered[1U]) | (2ULL 
                                                   & vlSelfRef.__VactTriggered[0U]))) {
        {
            // Inlined CFunc: _act_comb__TOP__1
            vlSelfRef.tb_a2o_loader__DOT__dut__DOT__size_clamped 
                = ((0x00000200U < vlSelfRef.tb_a2o_loader__DOT__slot_size)
                    ? 0x00000200U : (0x000003ffU & vlSelfRef.tb_a2o_loader__DOT__slot_size));
            vlSelfRef.tb_a2o_loader__DOT__dut__DOT__cap_done 
                = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__cap_run) 
                   & ((0U != vlSelfRef.tb_a2o_loader__DOT__slot_size) 
                      & ((0x00000200U >= vlSelfRef.tb_a2o_loader__DOT__slot_size) 
                         & ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__wr_cnt) 
                            >= (0x000000ffU & (((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__size_clamped) 
                                                >> 2U) 
                                               + (0U 
                                                  != 
                                                  (3U 
                                                   & (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__size_clamped)))))))));
        }
    }
    if ((1ULL & vlSelfRef.__VactTriggered[2U])) {
        {
            // Inlined CFunc: _act_sequent__TOP__8
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__cap_bank 
                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__cap_bank;
        }
    }
    if ((2ULL & vlSelfRef.__VactTriggered[2U])) {
        {
            // Inlined CFunc: _act_sequent__TOP__9
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__req_s1 
                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__req_s1;
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__sz_s2 
                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__sz_s2;
        }
    }
    if ((1ULL & vlSelfRef.__VactTriggered[0U])) {
        {
            // Inlined CFunc: _act_sequent__TOP__10
            if (vlSelfRef.tb_a2o_loader__DOT__dut__DOT__wr_first) {
                vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__cap_bank 
                    = (1U & (~ (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__prot_s2)));
            }
        }
    }
    if ((2ULL & vlSelfRef.__VactTriggered[0U])) {
        {
            // Inlined CFunc: _act_sequent__TOP__11
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__req_s1 
                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__req_tgl;
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__sz_s2 
                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__sz_s1;
        }
    }
    if (((7ULL & vlSelfRef.__VactTriggered[1U]) | (2ULL 
                                                   & vlSelfRef.__VactTriggered[0U]))) {
        {
            // Inlined CFunc: _act_comb__TOP__2
            vlSelfRef.tb_a2o_loader__DOT__dut__DOT__wr_first 
                = (IData)(((0U == (0x000001fcU & vlSelfRef.tb_a2o_loader__DOT__bridge_addr)) 
                           & (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__win_wr)));
            vlSelfRef.tb_a2o_loader__DOT__dut__DOT__cap_target 
                = (1U & ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__wr_first)
                          ? (~ (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__prot_s2))
                          : (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__cap_bank)));
        }
    }
    if ((1ULL & vlSelfRef.__VactTriggered[2U])) {
        {
            // Inlined CFunc: _act_sequent__TOP__12
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__prot_s2 
                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__prot_s2;
        }
    }
    if ((2ULL & vlSelfRef.__VactTriggered[2U])) {
        {
            // Inlined CFunc: _act_sequent__TOP__13
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__sz_s1 
                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__sz_s1;
        }
    }
    if ((1ULL & vlSelfRef.__VactTriggered[0U])) {
        {
            // Inlined CFunc: _act_sequent__TOP__14
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__prot_s2 
                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__prot_s1;
        }
    }
    if ((2ULL & vlSelfRef.__VactTriggered[0U])) {
        {
            // Inlined CFunc: _act_sequent__TOP__15
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__sz_s1 
                = vlSelfRef.tb_a2o_loader__DOT__slot_size;
        }
    }
    if ((1ULL & vlSelfRef.__VactTriggered[2U])) {
        {
            // Inlined CFunc: _act_sequent__TOP__16
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__prot_s1 
                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__prot_s1;
        }
    }
    if ((1ULL & vlSelfRef.__VactTriggered[0U])) {
        {
            // Inlined CFunc: _act_sequent__TOP__17
            vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__prot_s1 
                = vlSelfRef.tb_a2o_loader__DOT__dut__DOT__prot_bank_m;
        }
    }
}

void Vtb_a2o_loader___024root___nba_sequent__TOP__1(Vtb_a2o_loader___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_loader___024root___nba_sequent__TOP__1\n"); );
    Vtb_a2o_loader__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ tb_a2o_loader__DOT__dut__DOT__val_q;
    tb_a2o_loader__DOT__dut__DOT__val_q = 0;
    // Body
    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__req_s1 
        = vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__req_s1;
    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__req_s2 
        = vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__req_s2;
    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__sz_s1 = vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__sz_s1;
    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__sz_s2 = vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__sz_s2;
    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__size_m 
        = vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__size_m;
    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__sz_s3 = vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__sz_s3;
    vlSelfRef.tb_a2o_loader__DOT__pg_start = vlSelfRef.__Vdly__tb_a2o_loader__DOT__pg_start;
    vlSelfRef.tb_a2o_loader__DOT__pg_len = vlSelfRef.__Vdly__tb_a2o_loader__DOT__pg_len;
    vlSelfRef.tb_a2o_loader__DOT__cmd_key2 = vlSelfRef.__Vdly__tb_a2o_loader__DOT__cmd_key2;
    vlSelfRef.tb_a2o_loader__DOT__pg_count = vlSelfRef.__Vdly__tb_a2o_loader__DOT__pg_count;
    vlSelfRef.tb_a2o_loader__DOT__cmd_off = vlSelfRef.__Vdly__tb_a2o_loader__DOT__cmd_off;
    vlSelfRef.tb_a2o_loader__DOT__cmd_key = vlSelfRef.__Vdly__tb_a2o_loader__DOT__cmd_key;
    vlSelfRef.tb_a2o_loader__DOT__cmd_len = vlSelfRef.__Vdly__tb_a2o_loader__DOT__cmd_len;
    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_wait 
        = vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_wait;
    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_reason 
        = vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__pub_reason;
    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__prot_bank_m 
        = vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__prot_bank_m;
    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__ack_tgl 
        = vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__ack_tgl;
    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_reason 
        = vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_reason;
    vlSelfRef.tb_a2o_loader__DOT__pub_toggle = vlSelfRef.__Vdly__tb_a2o_loader__DOT__pub_toggle;
    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_pages 
        = vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__pub_pages;
    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_valid 
        = vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__pub_valid;
    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_ci = vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_ci;
    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_pi = vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_pi;
    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_rem = vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_rem;
    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_cmd_total 
        = vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_cmd_total;
    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_cmd_off 
        = vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_cmd_off;
    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_key2 
        = vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_key2;
    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_key = vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_key;
    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_ki = vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_ki;
    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_klen 
        = vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_klen;
    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_rec_start 
        = vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_rec_start;
    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_pages 
        = vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_pages;
    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_req = vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_req;
    vlSelfRef.__VdlyCommitQueuetb_a2o_loader__DOT__dut__DOT__ct_key.commit(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__ct_key);
    vlSelfRef.__VdlyCommitQueuetb_a2o_loader__DOT__dut__DOT__ct_key2.commit(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__ct_key2);
    vlSelfRef.__VdlyCommitQueuetb_a2o_loader__DOT__dut__DOT__ct_off.commit(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__ct_off);
    vlSelfRef.__VdlyCommitQueuetb_a2o_loader__DOT__dut__DOT__ct_len.commit(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__ct_len);
    if (vlSelfRef.__VdlySet__tb_a2o_loader__DOT__dut__DOT__sh_len__v0) {
        vlSelfRef.tb_a2o_loader__DOT__dut__DOT__sh_len[vlSelfRef.__VdlyDim0__tb_a2o_loader__DOT__dut__DOT__sh_len__v0] 
            = vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__sh_len__v0;
    }
    if (vlSelfRef.__VdlySet__tb_a2o_loader__DOT__dut__DOT__sh_off__v0) {
        vlSelfRef.tb_a2o_loader__DOT__dut__DOT__sh_off[vlSelfRef.__VdlyDim0__tb_a2o_loader__DOT__dut__DOT__sh_off__v0] 
            = vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__sh_off__v0;
    }
    if (vlSelfRef.__VdlySet__tb_a2o_loader__DOT__dut__DOT__sh_key__v0) {
        vlSelfRef.tb_a2o_loader__DOT__dut__DOT__sh_key[vlSelfRef.__VdlyDim0__tb_a2o_loader__DOT__dut__DOT__sh_key__v0] 
            = vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__sh_key__v0;
    }
    if (vlSelfRef.__VdlySet__tb_a2o_loader__DOT__dut__DOT__sh_key2__v0) {
        vlSelfRef.tb_a2o_loader__DOT__dut__DOT__sh_key2[vlSelfRef.__VdlyDim0__tb_a2o_loader__DOT__dut__DOT__sh_key2__v0] 
            = vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__sh_key2__v0;
    }
    if (vlSelfRef.__VdlySet__tb_a2o_loader__DOT__dut__DOT__sh_llen__v0) {
        vlSelfRef.tb_a2o_loader__DOT__dut__DOT__sh_llen[vlSelfRef.__VdlyDim0__tb_a2o_loader__DOT__dut__DOT__sh_llen__v0] 
            = vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__sh_llen__v0;
    }
    if (vlSelfRef.__VdlySet__tb_a2o_loader__DOT__dut__DOT__sh_start__v0) {
        vlSelfRef.tb_a2o_loader__DOT__dut__DOT__sh_start[vlSelfRef.__VdlyDim0__tb_a2o_loader__DOT__dut__DOT__sh_start__v0] 
            = vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__sh_start__v0;
    }
    if (vlSelfRef.__VdlySet__tb_a2o_loader__DOT__dut__DOT__sh_count__v0) {
        vlSelfRef.tb_a2o_loader__DOT__dut__DOT__sh_count[vlSelfRef.__VdlyDim0__tb_a2o_loader__DOT__dut__DOT__sh_count__v0] 
            = vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__sh_count__v0;
    }
    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__cursor 
        = vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__cursor;
    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_len = vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_len;
    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__byte_lane_q 
        = vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__byte_lane_q;
    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_bank 
        = vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__pub_bank;
    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_word 
        = vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__val_word;
    if (vlSelfRef.__VdlySet__tb_a2o_loader__DOT__dut__DOT__pt_start__v0) {
        vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pt_start[0U] 
            = vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_start__v0;
        vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pt_len[0U] 
            = vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_len__v0;
        vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pt_count[0U] 
            = vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_count__v0;
    }
    if (vlSelfRef.__VdlySet__tb_a2o_loader__DOT__dut__DOT__pt_start__v1) {
        vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pt_start[1U] 
            = vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_start__v1;
        vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pt_start[2U] 
            = vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_start__v2;
        vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pt_start[3U] 
            = vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_start__v3;
        vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pt_start[4U] 
            = vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_start__v4;
        vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pt_start[5U] 
            = vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_start__v5;
        vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pt_start[6U] 
            = vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_start__v6;
        vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pt_start[7U] 
            = vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_start__v7;
        vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pt_len[1U] 
            = vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_len__v1;
        vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pt_len[2U] 
            = vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_len__v2;
        vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pt_len[3U] 
            = vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_len__v3;
        vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pt_len[4U] 
            = vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_len__v4;
        vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pt_len[5U] 
            = vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_len__v5;
        vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pt_len[6U] 
            = vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_len__v6;
        vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pt_len[7U] 
            = vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_len__v7;
        vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pt_count[1U] 
            = vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_count__v1;
        vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pt_count[2U] 
            = vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_count__v2;
        vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pt_count[3U] 
            = vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_count__v3;
        vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pt_count[4U] 
            = vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_count__v4;
        vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pt_count[5U] 
            = vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_count__v5;
        vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pt_count[6U] 
            = vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_count__v6;
        vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pt_count[7U] 
            = vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_count__v7;
    }
    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__vstate 
        = vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__vstate;
    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_lane 
        = vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__val_lane;
    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_bank 
        = vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__v_bank;
    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__b1_q = vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__b1_q;
    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__b0_q = vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__b0_q;
    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__have_byte 
        = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__cursor) 
           < (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_len));
    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_lane 
        = ((0U != (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__vstate))
            ? (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_lane)
            : (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__byte_lane_q));
    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_q = 
        ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__pub_bank)
          ? vlSelfRef.tb_a2o_loader__DOT__dut__DOT__b1_q
          : vlSelfRef.tb_a2o_loader__DOT__dut__DOT__b0_q);
    tb_a2o_loader__DOT__dut__DOT__val_q = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__v_bank)
                                            ? vlSelfRef.tb_a2o_loader__DOT__dut__DOT__b1_q
                                            : vlSelfRef.tb_a2o_loader__DOT__dut__DOT__b0_q);
    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_byte 
        = (0x000000ffU & ((0U == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_lane))
                           ? (tb_a2o_loader__DOT__dut__DOT__val_q 
                              >> 0x00000018U) : ((1U 
                                                  == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_lane))
                                                  ? 
                                                 (tb_a2o_loader__DOT__dut__DOT__val_q 
                                                  >> 0x00000010U)
                                                  : 
                                                 ((2U 
                                                   == (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_lane))
                                                   ? 
                                                  (tb_a2o_loader__DOT__dut__DOT__val_q 
                                                   >> 8U)
                                                   : tb_a2o_loader__DOT__dut__DOT__val_q))));
    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__byte_ok 
        = ((0x20U <= (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_byte)) 
           & (0x7eU >= (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_byte)));
}

void Vtb_a2o_loader___024root___timing_ready(Vtb_a2o_loader___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_loader___024root___timing_ready\n"); );
    Vtb_a2o_loader__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((2ULL & vlSelfRef.__VactTriggered[0U])) {
        vlSelfRef.__VtrigSched_h31972cde__0.ready("@(posedge tb_a2o_loader.clk_m)");
    }
    if ((2ULL & vlSelfRef.__VactTriggered[1U])) {
        vlSelfRef.__VtrigSched_h6344d524__0.ready("@(negedge tb_a2o_loader.clk_74a)");
    }
    if ((4ULL & vlSelfRef.__VactTriggered[1U])) {
        vlSelfRef.__VtrigSched_h31972c9f__0.ready("@(negedge tb_a2o_loader.clk_m)");
    }
}

void Vtb_a2o_loader___024root___timing_resume(Vtb_a2o_loader___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_loader___024root___timing_resume\n"); );
    Vtb_a2o_loader__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VtrigSched_h31972cde__0.moveToResumeQueue(
                                                          "@(posedge tb_a2o_loader.clk_m)");
    vlSelfRef.__VtrigSched_h6344d524__0.moveToResumeQueue(
                                                          "@(negedge tb_a2o_loader.clk_74a)");
    vlSelfRef.__VtrigSched_h31972c9f__0.moveToResumeQueue(
                                                          "@(negedge tb_a2o_loader.clk_m)");
    vlSelfRef.__VtrigSched_h31972cde__0.resume("@(posedge tb_a2o_loader.clk_m)");
    vlSelfRef.__VtrigSched_h6344d524__0.resume("@(negedge tb_a2o_loader.clk_74a)");
    vlSelfRef.__VtrigSched_h31972c9f__0.resume("@(negedge tb_a2o_loader.clk_m)");
    if ((1ULL & vlSelfRef.__VactTriggered[1U])) {
        vlSelfRef.__VdlySched.resume();
    }
}

void Vtb_a2o_loader___024root___trigger_orInto__act_vec_ext(VlUnpacked<QData/*63:0*/, 3> &out, const VlUnpacked<QData/*63:0*/, 2> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_loader___024root___trigger_orInto__act_vec_ext\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = (out[n] | in[n]);
        n = ((IData)(1U) + n);
    } while ((1U >= n));
}

void Vtb_a2o_loader___024root___trigger_orInto__act_ext_vec(VlUnpacked<QData/*63:0*/, 2> &out, const VlUnpacked<QData/*63:0*/, 3> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_loader___024root___trigger_orInto__act_ext_vec\n"); );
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
VL_ATTR_COLD void Vtb_a2o_loader___024root___dump_triggers__act_ext(const VlUnpacked<QData/*63:0*/, 3> &ext, const std::string &tag);
#endif  // VL_DEBUG
bool Vtb_a2o_loader___024root___trigger_anySet__act_ext(const VlUnpacked<QData/*63:0*/, 3> &in);

bool Vtb_a2o_loader___024root___eval_phase__act(Vtb_a2o_loader___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_loader___024root___eval_phase__act\n"); );
    Vtb_a2o_loader__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VactExecute;
    // Body
    {
        // Inlined CFunc: _eval_triggers_vec__act
        vlSelfRef.__VactTriggered[0U] = (QData)((IData)(
                                                        ((((IData)(vlSelfRef.tb_a2o_loader__DOT__clk_m) 
                                                           & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_loader__DOT__clk_m__0))) 
                                                          << 1U) 
                                                         | ((IData)(vlSelfRef.tb_a2o_loader__DOT__clk_74a) 
                                                            & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_loader__DOT__clk_74a__0))))));
        vlSelfRef.__VactTriggered[1U] = (QData)((IData)(
                                                        ((((~ (IData)(vlSelfRef.tb_a2o_loader__DOT__clk_m)) 
                                                           & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_loader__DOT__clk_m__0)) 
                                                          << 2U) 
                                                         | ((((~ (IData)(vlSelfRef.tb_a2o_loader__DOT__clk_74a)) 
                                                              & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_loader__DOT__clk_74a__0)) 
                                                             << 1U) 
                                                            | vlSelfRef.__VdlySched.awaitingCurrentTime()))));
        vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_loader__DOT__clk_74a__0 
            = vlSelfRef.tb_a2o_loader__DOT__clk_74a;
        vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_loader__DOT__clk_m__0 
            = vlSelfRef.tb_a2o_loader__DOT__clk_m;
    }
    Vtb_a2o_loader___024root___timing_ready(vlSelf);
    Vtb_a2o_loader___024root___trigger_orInto__act_vec_ext(vlSelfRef.__VactTriggered, vlSelfRef.__VactTriggeredAcc);
    Vtb_a2o_loader___024root___eval_triggers_ext__act(vlSelf, vlSelfRef.__VnbaTriggered);
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_a2o_loader___024root___dump_triggers__act_ext(vlSelfRef.__VactTriggered, "act"s);
    }
#endif
    Vtb_a2o_loader___024root___trigger_orInto__act_ext_vec(vlSelfRef.__VnbaTriggered, vlSelfRef.__VactTriggered);
    __VactExecute = Vtb_a2o_loader___024root___trigger_anySet__act_ext(vlSelfRef.__VactTriggered);
    if (__VactExecute) {
        vlSelfRef.__VactTriggeredAcc.fill(0ULL);
        Vtb_a2o_loader___024root___timing_resume(vlSelf);
        Vtb_a2o_loader___024root___eval_act(vlSelf);
    }
    return (__VactExecute);
}

bool Vtb_a2o_loader___024root___trigger_anySet__act_ext(const VlUnpacked<QData/*63:0*/, 3> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_loader___024root___trigger_anySet__act_ext\n"); );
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

bool Vtb_a2o_loader___024root___eval_phase__inact(Vtb_a2o_loader___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_loader___024root___eval_phase__inact\n"); );
    Vtb_a2o_loader__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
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

void Vtb_a2o_loader___024root___trigger_clear__act(VlUnpacked<QData/*63:0*/, 2> &out) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_loader___024root___trigger_clear__act\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = 0ULL;
        n = ((IData)(1U) + n);
    } while ((2U > n));
}

bool Vtb_a2o_loader___024root___eval_phase__nba(Vtb_a2o_loader___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_loader___024root___eval_phase__nba\n"); );
    Vtb_a2o_loader__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = Vtb_a2o_loader___024root___trigger_anySet__act(vlSelfRef.__VnbaTriggered);
    if (__VnbaExecute) {
        {
            // Inlined CFunc: _eval_nba
            if ((1ULL & vlSelfRef.__VnbaTriggered[0U])) {
                {
                    // Inlined CFunc: _nba_sequent__TOP__0
                    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__prot_s1 
                        = vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__prot_s1;
                    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__req_len 
                        = vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__req_len;
                    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__req_bank 
                        = vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__req_bank;
                    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__req_tgl 
                        = vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__req_tgl;
                    if (vlSelfRef.__VdlySet__tb_a2o_loader__DOT__dut__DOT__u_bank1__DOT__mem__v0) {
                        vlSelfRef.tb_a2o_loader__DOT__dut__DOT__u_bank1__DOT__mem[vlSelfRef.__VdlyDim0__tb_a2o_loader__DOT__dut__DOT__u_bank1__DOT__mem__v0] 
                            = vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__u_bank1__DOT__mem__v0;
                    }
                    if (vlSelfRef.__VdlySet__tb_a2o_loader__DOT__dut__DOT__u_bank0__DOT__mem__v0) {
                        vlSelfRef.tb_a2o_loader__DOT__dut__DOT__u_bank0__DOT__mem[vlSelfRef.__VdlyDim0__tb_a2o_loader__DOT__dut__DOT__u_bank0__DOT__mem__v0] 
                            = vlSelfRef.__VdlyVal__tb_a2o_loader__DOT__dut__DOT__u_bank0__DOT__mem__v0;
                    }
                    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__prot_s2 
                        = vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__prot_s2;
                    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__cap_bank 
                        = vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__cap_bank;
                    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__wr_cnt 
                        = vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__wr_cnt;
                    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__cap_run 
                        = vlSelfRef.__Vdly__tb_a2o_loader__DOT__dut__DOT__cap_run;
                    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__cap_target 
                        = (1U & ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__wr_first)
                                  ? (~ (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__prot_s2))
                                  : (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__cap_bank)));
                }
            }
            if ((2ULL & vlSelfRef.__VnbaTriggered[0U])) {
                Vtb_a2o_loader___024root___nba_sequent__TOP__1(vlSelf);
            }
            if (((7ULL & vlSelfRef.__VnbaTriggered[1U]) 
                 | (3ULL & vlSelfRef.__VnbaTriggered[0U]))) {
                {
                    // Inlined CFunc: _nba_comb__TOP__0
                    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__cap_done 
                        = ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__cap_run) 
                           & ((0U != vlSelfRef.tb_a2o_loader__DOT__slot_size) 
                              & ((0x00000200U >= vlSelfRef.tb_a2o_loader__DOT__slot_size) 
                                 & ((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__wr_cnt) 
                                    >= (0x000000ffU 
                                        & (((IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__size_clamped) 
                                            >> 2U) 
                                           + (0U != 
                                              (3U & (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__size_clamped)))))))));
                }
            }
            if (((7ULL & vlSelfRef.__VnbaTriggered[1U]) 
                 | (2ULL & vlSelfRef.__VnbaTriggered[0U]))) {
                {
                    // Inlined CFunc: _nba_comb__TOP__1
                    vlSelfRef.tb_a2o_loader__DOT__dut__DOT__rd_word 
                        = (0x0000007fU & ((0U != (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__vstate))
                                           ? (IData)(vlSelfRef.tb_a2o_loader__DOT__dut__DOT__val_word)
                                           : ((IData)(vlSelfRef.tb_a2o_loader__DOT__byte_addr) 
                                              >> 2U)));
                }
            }
        }
        Vtb_a2o_loader___024root___trigger_clear__act(vlSelfRef.__VnbaTriggered);
    }
    return (__VnbaExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_a2o_loader___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 2> &triggers, const std::string &tag);
#endif  // VL_DEBUG

void Vtb_a2o_loader___024root___eval(Vtb_a2o_loader___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_loader___024root___eval\n"); );
    Vtb_a2o_loader__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ __VnbaIterCount;
    // Body
    __VnbaIterCount = 0U;
    do {
        if (VL_UNLIKELY(((0x00002710U < __VnbaIterCount)))) {
#ifdef VL_DEBUG
            Vtb_a2o_loader___024root___dump_triggers__act(vlSelfRef.__VnbaTriggered, "nba"s);
#endif
            VL_FATAL_MT("verilog/tb\\tb_a2o_loader.sv", 18, "", "DIDNOTCONVERGE: NBA region did not converge after '--converge-limit' of 10000 tries");
        }
        __VnbaIterCount = ((IData)(1U) + __VnbaIterCount);
        vlSelfRef.__VinactIterCount = 0U;
        do {
            if (VL_UNLIKELY(((0x00002710U < vlSelfRef.__VinactIterCount)))) {
                VL_FATAL_MT("verilog/tb\\tb_a2o_loader.sv", 18, "", "DIDNOTCONVERGE: Inactive region did not converge after '--converge-limit' of 10000 tries");
            }
            vlSelfRef.__VinactIterCount = ((IData)(1U) 
                                           + vlSelfRef.__VinactIterCount);
            vlSelfRef.__VactIterCount = 0U;
            do {
                if (VL_UNLIKELY(((0x00002710U < vlSelfRef.__VactIterCount)))) {
#ifdef VL_DEBUG
                    Vtb_a2o_loader___024root___dump_triggers__act_ext(vlSelfRef.__VactTriggered, "act"s);
#endif
                    VL_FATAL_MT("verilog/tb\\tb_a2o_loader.sv", 18, "", "DIDNOTCONVERGE: Active region did not converge after '--converge-limit' of 10000 tries");
                }
                vlSelfRef.__VactIterCount = ((IData)(1U) 
                                             + vlSelfRef.__VactIterCount);
                vlSelfRef.__VactPhaseResult = Vtb_a2o_loader___024root___eval_phase__act(vlSelf);
            } while (vlSelfRef.__VactPhaseResult);
            vlSelfRef.__VinactPhaseResult = Vtb_a2o_loader___024root___eval_phase__inact(vlSelf);
        } while (vlSelfRef.__VinactPhaseResult);
        vlSelfRef.__VnbaPhaseResult = Vtb_a2o_loader___024root___eval_phase__nba(vlSelf);
    } while (vlSelfRef.__VnbaPhaseResult);
}

void Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0(Vtb_a2o_loader___024root* vlSelf, const char* __VeventDescription) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_loader___024root____VbeforeTrig_h31972cde__0\n"); );
    Vtb_a2o_loader__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    VlUnpacked<QData/*63:0*/, 2> __VTmp;
    // Body
    __VTmp[0U] = (QData)((IData)((((IData)(vlSelfRef.tb_a2o_loader__DOT__clk_m) 
                                   & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_loader__DOT__clk_m__0))) 
                                  << 1U)));
    __VTmp[1U] = (QData)((IData)((((~ (IData)(vlSelfRef.tb_a2o_loader__DOT__clk_m)) 
                                   & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_loader__DOT__clk_m__0)) 
                                  << 2U)));
    vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_loader__DOT__clk_m__0 
        = vlSelfRef.tb_a2o_loader__DOT__clk_m;
    if ((2ULL & __VTmp[0U])) {
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
    }
    if ((4ULL & __VTmp[1U])) {
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
    }
    vlSelfRef.__VactTriggeredAcc[0U] = (vlSelfRef.__VactTriggeredAcc[0U] 
                                        | __VTmp[0U]);
    vlSelfRef.__VactTriggeredAcc[1U] = (vlSelfRef.__VactTriggeredAcc[1U] 
                                        | __VTmp[1U]);
}

void Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0(Vtb_a2o_loader___024root* vlSelf, const char* __VeventDescription) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_loader___024root____VbeforeTrig_h6344d524__0\n"); );
    Vtb_a2o_loader__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    VlUnpacked<QData/*63:0*/, 2> __VTmp;
    // Body
    __VTmp[0U] = 0ULL;
    __VTmp[1U] = (QData)((IData)((((~ (IData)(vlSelfRef.tb_a2o_loader__DOT__clk_74a)) 
                                   & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_loader__DOT__clk_74a__0)) 
                                  << 1U)));
    vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_loader__DOT__clk_74a__0 
        = vlSelfRef.tb_a2o_loader__DOT__clk_74a;
    if ((2ULL & __VTmp[1U])) {
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h6344d524__0.ready(__VeventDescription);
    }
    vlSelfRef.__VactTriggeredAcc[1U] = (vlSelfRef.__VactTriggeredAcc[1U] 
                                        | __VTmp[1U]);
}

void Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0(Vtb_a2o_loader___024root* vlSelf, const char* __VeventDescription) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_loader___024root____VbeforeTrig_h31972c9f__0\n"); );
    Vtb_a2o_loader__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    VlUnpacked<QData/*63:0*/, 2> __VTmp;
    // Body
    __VTmp[0U] = (QData)((IData)((((IData)(vlSelfRef.tb_a2o_loader__DOT__clk_m) 
                                   & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_loader__DOT__clk_m__0))) 
                                  << 1U)));
    __VTmp[1U] = (QData)((IData)((((~ (IData)(vlSelfRef.tb_a2o_loader__DOT__clk_m)) 
                                   & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_loader__DOT__clk_m__0)) 
                                  << 2U)));
    vlSelfRef.__Vtrigprevexpr___TOP__tb_a2o_loader__DOT__clk_m__0 
        = vlSelfRef.tb_a2o_loader__DOT__clk_m;
    if ((2ULL & __VTmp[0U])) {
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972cde__0.ready(__VeventDescription);
    }
    if ((4ULL & __VTmp[1U])) {
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h31972c9f__0.ready(__VeventDescription);
    }
    vlSelfRef.__VactTriggeredAcc[0U] = (vlSelfRef.__VactTriggeredAcc[0U] 
                                        | __VTmp[0U]);
    vlSelfRef.__VactTriggeredAcc[1U] = (vlSelfRef.__VactTriggeredAcc[1U] 
                                        | __VTmp[1U]);
}

#ifdef VL_DEBUG
void Vtb_a2o_loader___024root___eval_debug_assertions(Vtb_a2o_loader___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_a2o_loader___024root___eval_debug_assertions\n"); );
    Vtb_a2o_loader__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}
#endif  // VL_DEBUG
