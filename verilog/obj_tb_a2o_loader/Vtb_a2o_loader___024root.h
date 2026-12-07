// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vtb_a2o_loader.h for the primary calling header

#ifndef VERILATED_VTB_A2O_LOADER___024ROOT_H_
#define VERILATED_VTB_A2O_LOADER___024ROOT_H_  // guard

#include "verilated.h"
#include "verilated_timing.h"


class Vtb_a2o_loader__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vtb_a2o_loader___024root final {
  public:

    // DESIGN SPECIFIC STATE
    // Anonymous structures to workaround compiler member-count bugs
    struct {
        CData/*0:0*/ tb_a2o_loader__DOT__clk_74a;
        CData/*0:0*/ tb_a2o_loader__DOT__clk_m;
        CData/*0:0*/ tb_a2o_loader__DOT__bridge_wr;
        CData/*0:0*/ tb_a2o_loader__DOT__reset_m;
        CData/*2:0*/ tb_a2o_loader__DOT__pg_idx;
        CData/*3:0*/ tb_a2o_loader__DOT__pg_count;
        CData/*6:0*/ tb_a2o_loader__DOT__cmd_idx;
        CData/*6:0*/ tb_a2o_loader__DOT__cmd_key;
        CData/*6:0*/ tb_a2o_loader__DOT__cmd_key2;
        CData/*4:0*/ tb_a2o_loader__DOT__cmd_len;
        CData/*0:0*/ tb_a2o_loader__DOT__pub_toggle;
        CData/*0:0*/ tb_a2o_loader__DOT__dut__DOT__win_wr;
        CData/*0:0*/ tb_a2o_loader__DOT__dut__DOT__wr_first;
        CData/*0:0*/ tb_a2o_loader__DOT__dut__DOT__cap_bank;
        CData/*7:0*/ tb_a2o_loader__DOT__dut__DOT__wr_cnt;
        CData/*0:0*/ tb_a2o_loader__DOT__dut__DOT__cap_run;
        CData/*0:0*/ tb_a2o_loader__DOT__dut__DOT__req_tgl;
        CData/*0:0*/ tb_a2o_loader__DOT__dut__DOT__req_bank;
        CData/*0:0*/ tb_a2o_loader__DOT__dut__DOT__cap_done;
        CData/*0:0*/ tb_a2o_loader__DOT__dut__DOT__prot_bank_m;
        CData/*0:0*/ tb_a2o_loader__DOT__dut__DOT__prot_s1;
        CData/*0:0*/ tb_a2o_loader__DOT__dut__DOT__prot_s2;
        CData/*0:0*/ tb_a2o_loader__DOT__dut__DOT__cap_target;
        CData/*0:0*/ tb_a2o_loader__DOT__dut__DOT__req_s1;
        CData/*0:0*/ tb_a2o_loader__DOT__dut__DOT__req_s2;
        CData/*0:0*/ tb_a2o_loader__DOT__dut__DOT__ack_tgl;
        CData/*6:0*/ tb_a2o_loader__DOT__dut__DOT__val_word;
        CData/*1:0*/ tb_a2o_loader__DOT__dut__DOT__val_lane;
        CData/*6:0*/ tb_a2o_loader__DOT__dut__DOT__rd_word;
        CData/*1:0*/ tb_a2o_loader__DOT__dut__DOT__byte_lane_q;
        CData/*1:0*/ tb_a2o_loader__DOT__dut__DOT__pub_lane;
        CData/*0:0*/ tb_a2o_loader__DOT__dut__DOT__pub_bank;
        CData/*0:0*/ tb_a2o_loader__DOT__dut__DOT__v_bank;
        CData/*7:0*/ tb_a2o_loader__DOT__dut__DOT__val_byte;
        CData/*3:0*/ tb_a2o_loader__DOT__dut__DOT__vstate;
        CData/*3:0*/ tb_a2o_loader__DOT__dut__DOT__v_pages;
        CData/*2:0*/ tb_a2o_loader__DOT__dut__DOT__v_pi;
        CData/*3:0*/ tb_a2o_loader__DOT__dut__DOT__v_ci;
        CData/*4:0*/ tb_a2o_loader__DOT__dut__DOT__v_rem;
        CData/*6:0*/ tb_a2o_loader__DOT__dut__DOT__v_key;
        CData/*6:0*/ tb_a2o_loader__DOT__dut__DOT__v_key2;
        CData/*1:0*/ tb_a2o_loader__DOT__dut__DOT__v_klen;
        CData/*0:0*/ tb_a2o_loader__DOT__dut__DOT__v_ki;
        CData/*2:0*/ tb_a2o_loader__DOT__dut__DOT__v_reason;
        CData/*6:0*/ tb_a2o_loader__DOT__dut__DOT__v_cmd_total;
        CData/*0:0*/ tb_a2o_loader__DOT__dut__DOT__v_req;
        CData/*0:0*/ tb_a2o_loader__DOT__dut__DOT__v_wait;
        CData/*0:0*/ tb_a2o_loader__DOT__dut__DOT__pub_valid;
        CData/*3:0*/ tb_a2o_loader__DOT__dut__DOT__pub_pages;
        CData/*2:0*/ tb_a2o_loader__DOT__dut__DOT__pub_reason;
        CData/*0:0*/ tb_a2o_loader__DOT__dut__DOT__byte_ok;
        CData/*0:0*/ tb_a2o_loader__DOT__dut__DOT__have_byte;
        CData/*0:0*/ __Vdly__tb_a2o_loader__DOT__dut__DOT__prot_s1;
        CData/*0:0*/ __Vdly__tb_a2o_loader__DOT__dut__DOT__prot_s2;
        CData/*0:0*/ __Vdly__tb_a2o_loader__DOT__dut__DOT__cap_bank;
        CData/*7:0*/ __Vdly__tb_a2o_loader__DOT__dut__DOT__wr_cnt;
        CData/*0:0*/ __Vdly__tb_a2o_loader__DOT__dut__DOT__cap_run;
        CData/*0:0*/ __Vdly__tb_a2o_loader__DOT__dut__DOT__req_bank;
        CData/*0:0*/ __Vdly__tb_a2o_loader__DOT__dut__DOT__req_tgl;
        CData/*0:0*/ __Vdly__tb_a2o_loader__DOT__dut__DOT__req_s1;
        CData/*0:0*/ __Vdly__tb_a2o_loader__DOT__dut__DOT__req_s2;
        CData/*1:0*/ __Vdly__tb_a2o_loader__DOT__dut__DOT__byte_lane_q;
        CData/*6:0*/ __Vdly__tb_a2o_loader__DOT__cmd_key2;
        CData/*3:0*/ __Vdly__tb_a2o_loader__DOT__pg_count;
    };
    struct {
        CData/*6:0*/ __Vdly__tb_a2o_loader__DOT__cmd_key;
        CData/*4:0*/ __Vdly__tb_a2o_loader__DOT__cmd_len;
        CData/*3:0*/ __Vdly__tb_a2o_loader__DOT__dut__DOT__vstate;
        CData/*0:0*/ __Vdly__tb_a2o_loader__DOT__dut__DOT__v_wait;
        CData/*2:0*/ __Vdly__tb_a2o_loader__DOT__dut__DOT__pub_reason;
        CData/*0:0*/ __Vdly__tb_a2o_loader__DOT__dut__DOT__prot_bank_m;
        CData/*0:0*/ __Vdly__tb_a2o_loader__DOT__dut__DOT__ack_tgl;
        CData/*2:0*/ __Vdly__tb_a2o_loader__DOT__dut__DOT__v_reason;
        CData/*0:0*/ __Vdly__tb_a2o_loader__DOT__pub_toggle;
        CData/*0:0*/ __Vdly__tb_a2o_loader__DOT__dut__DOT__pub_bank;
        CData/*3:0*/ __Vdly__tb_a2o_loader__DOT__dut__DOT__pub_pages;
        CData/*0:0*/ __Vdly__tb_a2o_loader__DOT__dut__DOT__pub_valid;
        CData/*3:0*/ __Vdly__tb_a2o_loader__DOT__dut__DOT__v_ci;
        CData/*2:0*/ __Vdly__tb_a2o_loader__DOT__dut__DOT__v_pi;
        CData/*1:0*/ __Vdly__tb_a2o_loader__DOT__dut__DOT__val_lane;
        CData/*4:0*/ __Vdly__tb_a2o_loader__DOT__dut__DOT__v_rem;
        CData/*6:0*/ __Vdly__tb_a2o_loader__DOT__dut__DOT__val_word;
        CData/*6:0*/ __Vdly__tb_a2o_loader__DOT__dut__DOT__v_cmd_total;
        CData/*6:0*/ __Vdly__tb_a2o_loader__DOT__dut__DOT__v_key2;
        CData/*6:0*/ __Vdly__tb_a2o_loader__DOT__dut__DOT__v_key;
        CData/*0:0*/ __Vdly__tb_a2o_loader__DOT__dut__DOT__v_ki;
        CData/*1:0*/ __Vdly__tb_a2o_loader__DOT__dut__DOT__v_klen;
        CData/*3:0*/ __Vdly__tb_a2o_loader__DOT__dut__DOT__v_pages;
        CData/*0:0*/ __Vdly__tb_a2o_loader__DOT__dut__DOT__v_bank;
        CData/*0:0*/ __Vdly__tb_a2o_loader__DOT__dut__DOT__v_req;
        CData/*6:0*/ __VdlyDim0__tb_a2o_loader__DOT__dut__DOT__u_bank1__DOT__mem__v0;
        CData/*0:0*/ __VdlySet__tb_a2o_loader__DOT__dut__DOT__u_bank1__DOT__mem__v0;
        CData/*6:0*/ __VdlyDim0__tb_a2o_loader__DOT__dut__DOT__u_bank0__DOT__mem__v0;
        CData/*0:0*/ __VdlySet__tb_a2o_loader__DOT__dut__DOT__u_bank0__DOT__mem__v0;
        CData/*0:0*/ __VdlySet__tb_a2o_loader__DOT__dut__DOT__pt_start__v0;
        CData/*3:0*/ __VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_count__v0;
        CData/*0:0*/ __VdlySet__tb_a2o_loader__DOT__dut__DOT__pt_start__v1;
        CData/*3:0*/ __VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_count__v1;
        CData/*3:0*/ __VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_count__v2;
        CData/*3:0*/ __VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_count__v3;
        CData/*3:0*/ __VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_count__v4;
        CData/*3:0*/ __VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_count__v5;
        CData/*3:0*/ __VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_count__v6;
        CData/*3:0*/ __VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_count__v7;
        CData/*2:0*/ __VdlyDim0__tb_a2o_loader__DOT__dut__DOT__sh_len__v0;
        CData/*0:0*/ __VdlySet__tb_a2o_loader__DOT__dut__DOT__sh_len__v0;
        CData/*6:0*/ __VdlyDim0__tb_a2o_loader__DOT__dut__DOT__sh_off__v0;
        CData/*0:0*/ __VdlySet__tb_a2o_loader__DOT__dut__DOT__sh_off__v0;
        CData/*6:0*/ __VdlyVal__tb_a2o_loader__DOT__dut__DOT__sh_key__v0;
        CData/*6:0*/ __VdlyDim0__tb_a2o_loader__DOT__dut__DOT__sh_key__v0;
        CData/*0:0*/ __VdlySet__tb_a2o_loader__DOT__dut__DOT__sh_key__v0;
        CData/*6:0*/ __VdlyVal__tb_a2o_loader__DOT__dut__DOT__sh_key2__v0;
        CData/*6:0*/ __VdlyDim0__tb_a2o_loader__DOT__dut__DOT__sh_key2__v0;
        CData/*0:0*/ __VdlySet__tb_a2o_loader__DOT__dut__DOT__sh_key2__v0;
        CData/*4:0*/ __VdlyVal__tb_a2o_loader__DOT__dut__DOT__sh_llen__v0;
        CData/*6:0*/ __VdlyDim0__tb_a2o_loader__DOT__dut__DOT__sh_llen__v0;
        CData/*0:0*/ __VdlySet__tb_a2o_loader__DOT__dut__DOT__sh_llen__v0;
        CData/*2:0*/ __VdlyDim0__tb_a2o_loader__DOT__dut__DOT__sh_start__v0;
        CData/*0:0*/ __VdlySet__tb_a2o_loader__DOT__dut__DOT__sh_start__v0;
        CData/*3:0*/ __VdlyVal__tb_a2o_loader__DOT__dut__DOT__sh_count__v0;
        CData/*2:0*/ __VdlyDim0__tb_a2o_loader__DOT__dut__DOT__sh_count__v0;
        CData/*0:0*/ __VdlySet__tb_a2o_loader__DOT__dut__DOT__sh_count__v0;
        CData/*0:0*/ __VstlFirstIteration;
        CData/*0:0*/ __VstlPhaseResult;
        CData/*0:0*/ __Vtrigprevexpr___TOP__tb_a2o_loader__DOT__clk_74a__0;
        CData/*0:0*/ __Vtrigprevexpr___TOP__tb_a2o_loader__DOT__clk_m__0;
        CData/*0:0*/ __VactPhaseResult;
        CData/*0:0*/ __VinactPhaseResult;
        CData/*0:0*/ __VnbaPhaseResult;
    };
    struct {
        SData/*9:0*/ tb_a2o_loader__DOT__pg_start;
        SData/*9:0*/ tb_a2o_loader__DOT__pg_len;
        SData/*9:0*/ tb_a2o_loader__DOT__cmd_off;
        SData/*8:0*/ tb_a2o_loader__DOT__byte_addr;
        SData/*9:0*/ tb_a2o_loader__DOT__dut__DOT__req_len;
        SData/*9:0*/ tb_a2o_loader__DOT__dut__DOT__size_clamped;
        SData/*9:0*/ tb_a2o_loader__DOT__dut__DOT__cursor;
        SData/*9:0*/ tb_a2o_loader__DOT__dut__DOT__v_len;
        SData/*9:0*/ tb_a2o_loader__DOT__dut__DOT__v_rec_start;
        SData/*9:0*/ tb_a2o_loader__DOT__dut__DOT__v_cmd_off;
        SData/*9:0*/ __Vdly__tb_a2o_loader__DOT__dut__DOT__req_len;
        SData/*9:0*/ __Vdly__tb_a2o_loader__DOT__pg_start;
        SData/*9:0*/ __Vdly__tb_a2o_loader__DOT__pg_len;
        SData/*9:0*/ __Vdly__tb_a2o_loader__DOT__cmd_off;
        SData/*9:0*/ __Vdly__tb_a2o_loader__DOT__dut__DOT__cursor;
        SData/*9:0*/ __Vdly__tb_a2o_loader__DOT__dut__DOT__v_cmd_off;
        SData/*9:0*/ __Vdly__tb_a2o_loader__DOT__dut__DOT__v_rec_start;
        SData/*9:0*/ __Vdly__tb_a2o_loader__DOT__dut__DOT__v_len;
        SData/*9:0*/ __VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_start__v0;
        SData/*9:0*/ __VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_len__v0;
        SData/*9:0*/ __VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_start__v1;
        SData/*9:0*/ __VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_len__v1;
        SData/*9:0*/ __VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_start__v2;
        SData/*9:0*/ __VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_len__v2;
        SData/*9:0*/ __VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_start__v3;
        SData/*9:0*/ __VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_len__v3;
        SData/*9:0*/ __VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_start__v4;
        SData/*9:0*/ __VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_len__v4;
        SData/*9:0*/ __VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_start__v5;
        SData/*9:0*/ __VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_len__v5;
        SData/*9:0*/ __VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_start__v6;
        SData/*9:0*/ __VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_len__v6;
        SData/*9:0*/ __VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_start__v7;
        SData/*9:0*/ __VdlyVal__tb_a2o_loader__DOT__dut__DOT__pt_len__v7;
        SData/*9:0*/ __VdlyVal__tb_a2o_loader__DOT__dut__DOT__sh_len__v0;
        SData/*9:0*/ __VdlyVal__tb_a2o_loader__DOT__dut__DOT__sh_off__v0;
        SData/*9:0*/ __VdlyVal__tb_a2o_loader__DOT__dut__DOT__sh_start__v0;
        IData/*31:0*/ tb_a2o_loader__DOT__bridge_addr;
        IData/*31:0*/ tb_a2o_loader__DOT__bridge_wr_data;
        IData/*31:0*/ tb_a2o_loader__DOT__slot_size;
        IData/*31:0*/ tb_a2o_loader__DOT__nfail;
        IData/*31:0*/ tb_a2o_loader__DOT__ncheck;
        IData/*31:0*/ tb_a2o_loader__DOT__dut__DOT__sz_s1;
        IData/*31:0*/ tb_a2o_loader__DOT__dut__DOT__sz_s2;
        IData/*31:0*/ tb_a2o_loader__DOT__dut__DOT__sz_s3;
        IData/*31:0*/ tb_a2o_loader__DOT__dut__DOT__size_m;
        IData/*31:0*/ tb_a2o_loader__DOT__dut__DOT__b0_q;
        IData/*31:0*/ tb_a2o_loader__DOT__dut__DOT__b1_q;
        IData/*31:0*/ tb_a2o_loader__DOT__dut__DOT__pub_q;
        IData/*31:0*/ tb_a2o_loader__DOT__dut__DOT__ci_i;
        IData/*31:0*/ __Vdly__tb_a2o_loader__DOT__dut__DOT__sz_s1;
        IData/*31:0*/ __Vdly__tb_a2o_loader__DOT__dut__DOT__sz_s2;
        IData/*31:0*/ __Vdly__tb_a2o_loader__DOT__dut__DOT__size_m;
        IData/*31:0*/ __Vdly__tb_a2o_loader__DOT__dut__DOT__sz_s3;
        IData/*31:0*/ __Vdly__tb_a2o_loader__DOT__dut__DOT__b1_q;
        IData/*31:0*/ __Vdly__tb_a2o_loader__DOT__dut__DOT__b0_q;
        IData/*31:0*/ __VdlyVal__tb_a2o_loader__DOT__dut__DOT__u_bank1__DOT__mem__v0;
        IData/*31:0*/ __VdlyVal__tb_a2o_loader__DOT__dut__DOT__u_bank0__DOT__mem__v0;
        IData/*31:0*/ __VactIterCount;
        IData/*31:0*/ __VinactIterCount;
        IData/*31:0*/ __Vi;
        VlUnpacked<CData/*7:0*/, 513> tb_a2o_loader__DOT__img;
        VlUnpacked<SData/*9:0*/, 8> tb_a2o_loader__DOT__dut__DOT__sh_start;
        VlUnpacked<SData/*9:0*/, 8> tb_a2o_loader__DOT__dut__DOT__sh_len;
    };
    struct {
        VlUnpacked<CData/*3:0*/, 8> tb_a2o_loader__DOT__dut__DOT__sh_count;
        VlUnpacked<CData/*6:0*/, 72> tb_a2o_loader__DOT__dut__DOT__sh_key;
        VlUnpacked<CData/*6:0*/, 72> tb_a2o_loader__DOT__dut__DOT__sh_key2;
        VlUnpacked<SData/*9:0*/, 72> tb_a2o_loader__DOT__dut__DOT__sh_off;
        VlUnpacked<CData/*4:0*/, 72> tb_a2o_loader__DOT__dut__DOT__sh_llen;
        VlUnpacked<SData/*9:0*/, 8> tb_a2o_loader__DOT__dut__DOT__pt_start;
        VlUnpacked<SData/*9:0*/, 8> tb_a2o_loader__DOT__dut__DOT__pt_len;
        VlUnpacked<CData/*3:0*/, 8> tb_a2o_loader__DOT__dut__DOT__pt_count;
        VlUnpacked<CData/*6:0*/, 72> tb_a2o_loader__DOT__dut__DOT__ct_key;
        VlUnpacked<CData/*6:0*/, 72> tb_a2o_loader__DOT__dut__DOT__ct_key2;
        VlUnpacked<SData/*9:0*/, 72> tb_a2o_loader__DOT__dut__DOT__ct_off;
        VlUnpacked<CData/*4:0*/, 72> tb_a2o_loader__DOT__dut__DOT__ct_len;
        VlUnpacked<IData/*31:0*/, 128> tb_a2o_loader__DOT__dut__DOT__u_bank1__DOT__mem;
        VlUnpacked<IData/*31:0*/, 128> tb_a2o_loader__DOT__dut__DOT__u_bank0__DOT__mem;
        VlUnpacked<QData/*63:0*/, 1> __VstlTriggered;
        VlUnpacked<QData/*63:0*/, 3> __VactTriggered;
        VlUnpacked<QData/*63:0*/, 2> __VactTriggeredAcc;
        VlUnpacked<QData/*63:0*/, 2> __VnbaTriggered;
    };
    VlNBACommitQueue<VlUnpacked<CData/*6:0*/, 72>, false, CData/*6:0*/, 1> __VdlyCommitQueuetb_a2o_loader__DOT__dut__DOT__ct_key;
    VlNBACommitQueue<VlUnpacked<CData/*6:0*/, 72>, false, CData/*6:0*/, 1> __VdlyCommitQueuetb_a2o_loader__DOT__dut__DOT__ct_key2;
    VlNBACommitQueue<VlUnpacked<SData/*9:0*/, 72>, false, SData/*9:0*/, 1> __VdlyCommitQueuetb_a2o_loader__DOT__dut__DOT__ct_off;
    VlNBACommitQueue<VlUnpacked<CData/*4:0*/, 72>, false, CData/*4:0*/, 1> __VdlyCommitQueuetb_a2o_loader__DOT__dut__DOT__ct_len;
    std::string __Vtask_tb_a2o_loader__DOT__load_hex__0__path;
    std::string __Vtask_tb_a2o_loader__DOT__chk__4__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__6__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__7__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__8__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__9__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__11__what;
    std::string __Vtask_tb_a2o_loader__DOT__load_ok__12__path;
    std::string __Vtask_tb_a2o_loader__DOT__load_hex__13__path;
    std::string __Vtask_tb_a2o_loader__DOT__chk__17__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__20__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__21__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__22__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__23__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__24__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__25__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__26__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__28__what;
    std::string __Vtask_tb_a2o_loader__DOT__load_ok__29__path;
    std::string __Vtask_tb_a2o_loader__DOT__load_hex__30__path;
    std::string __Vtask_tb_a2o_loader__DOT__chk__34__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__37__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__38__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__39__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__40__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__41__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__42__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__43__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__45__what;
    std::string __Vtask_tb_a2o_loader__DOT__load_ok__46__path;
    std::string __Vtask_tb_a2o_loader__DOT__load_hex__47__path;
    std::string __Vtask_tb_a2o_loader__DOT__chk__51__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__54__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__55__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__56__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__57__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__58__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__59__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__60__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__62__what;
    std::string __Vtask_tb_a2o_loader__DOT__load_ok__63__path;
    std::string __Vtask_tb_a2o_loader__DOT__load_hex__64__path;
    std::string __Vtask_tb_a2o_loader__DOT__chk__68__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__71__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__72__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__73__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__74__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__75__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__76__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__77__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__79__what;
    std::string __Vtask_tb_a2o_loader__DOT__load_ok__80__path;
    std::string __Vtask_tb_a2o_loader__DOT__load_hex__81__path;
    std::string __Vtask_tb_a2o_loader__DOT__chk__85__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__88__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__89__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__90__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__91__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__92__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__93__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__94__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__96__what;
    std::string __Vtask_tb_a2o_loader__DOT__load_ok__97__path;
    std::string __Vtask_tb_a2o_loader__DOT__load_hex__98__path;
    std::string __Vtask_tb_a2o_loader__DOT__chk__102__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__105__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__106__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__107__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__108__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__109__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__110__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__111__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__113__what;
    std::string __Vtask_tb_a2o_loader__DOT__load_hex__114__path;
    std::string __Vtask_tb_a2o_loader__DOT__chk__118__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__119__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__123__what;
    std::string __Vtask_tb_a2o_loader__DOT__load_reject__125__path;
    std::string __Vtask_tb_a2o_loader__DOT__load_hex__126__path;
    std::string __Vtask_tb_a2o_loader__DOT__chk__130__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__131__what;
    std::string __Vtask_tb_a2o_loader__DOT__load_reject__132__path;
    std::string __Vtask_tb_a2o_loader__DOT__load_hex__133__path;
    std::string __Vtask_tb_a2o_loader__DOT__chk__137__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__138__what;
    std::string __Vtask_tb_a2o_loader__DOT__load_reject__139__path;
    std::string __Vtask_tb_a2o_loader__DOT__load_hex__140__path;
    std::string __Vtask_tb_a2o_loader__DOT__chk__144__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__145__what;
    std::string __Vtask_tb_a2o_loader__DOT__load_reject__146__path;
    std::string __Vtask_tb_a2o_loader__DOT__load_hex__147__path;
    std::string __Vtask_tb_a2o_loader__DOT__chk__151__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__152__what;
    std::string __Vtask_tb_a2o_loader__DOT__load_reject__153__path;
    std::string __Vtask_tb_a2o_loader__DOT__load_hex__154__path;
    std::string __Vtask_tb_a2o_loader__DOT__chk__158__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__159__what;
    std::string __Vtask_tb_a2o_loader__DOT__load_reject__160__path;
    std::string __Vtask_tb_a2o_loader__DOT__load_hex__161__path;
    std::string __Vtask_tb_a2o_loader__DOT__chk__165__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__166__what;
    std::string __Vtask_tb_a2o_loader__DOT__load_reject__167__path;
    std::string __Vtask_tb_a2o_loader__DOT__load_hex__168__path;
    std::string __Vtask_tb_a2o_loader__DOT__chk__172__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__173__what;
    std::string __Vtask_tb_a2o_loader__DOT__load_reject__174__path;
    std::string __Vtask_tb_a2o_loader__DOT__load_hex__175__path;
    std::string __Vtask_tb_a2o_loader__DOT__chk__179__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__180__what;
    std::string __Vtask_tb_a2o_loader__DOT__load_reject__181__path;
    std::string __Vtask_tb_a2o_loader__DOT__load_hex__182__path;
    std::string __Vtask_tb_a2o_loader__DOT__chk__186__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__187__what;
    std::string __Vtask_tb_a2o_loader__DOT__load_reject__188__path;
    std::string __Vtask_tb_a2o_loader__DOT__load_hex__189__path;
    std::string __Vtask_tb_a2o_loader__DOT__chk__193__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__194__what;
    std::string __Vtask_tb_a2o_loader__DOT__load_reject__195__path;
    std::string __Vtask_tb_a2o_loader__DOT__load_hex__196__path;
    std::string __Vtask_tb_a2o_loader__DOT__chk__200__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__201__what;
    std::string __Vtask_tb_a2o_loader__DOT__load_reject__202__path;
    std::string __Vtask_tb_a2o_loader__DOT__load_hex__203__path;
    std::string __Vtask_tb_a2o_loader__DOT__chk__207__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__208__what;
    std::string __Vtask_tb_a2o_loader__DOT__load_reject__209__path;
    std::string __Vtask_tb_a2o_loader__DOT__load_hex__210__path;
    std::string __Vtask_tb_a2o_loader__DOT__chk__214__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__215__what;
    std::string __Vtask_tb_a2o_loader__DOT__load_reject__216__path;
    std::string __Vtask_tb_a2o_loader__DOT__load_hex__217__path;
    std::string __Vtask_tb_a2o_loader__DOT__chk__221__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__222__what;
    std::string __Vtask_tb_a2o_loader__DOT__load_reject__223__path;
    std::string __Vtask_tb_a2o_loader__DOT__load_hex__224__path;
    std::string __Vtask_tb_a2o_loader__DOT__chk__228__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__229__what;
    std::string __Vtask_tb_a2o_loader__DOT__load_reject__230__path;
    std::string __Vtask_tb_a2o_loader__DOT__load_hex__231__path;
    std::string __Vtask_tb_a2o_loader__DOT__chk__235__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__236__what;
    std::string __Vtask_tb_a2o_loader__DOT__load_reject__237__path;
    std::string __Vtask_tb_a2o_loader__DOT__load_hex__238__path;
    std::string __Vtask_tb_a2o_loader__DOT__chk__242__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__243__what;
    std::string __Vtask_tb_a2o_loader__DOT__load_reject__244__path;
    std::string __Vtask_tb_a2o_loader__DOT__load_hex__245__path;
    std::string __Vtask_tb_a2o_loader__DOT__chk__249__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__250__what;
    std::string __Vtask_tb_a2o_loader__DOT__load_reject__251__path;
    std::string __Vtask_tb_a2o_loader__DOT__load_hex__252__path;
    std::string __Vtask_tb_a2o_loader__DOT__chk__256__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__257__what;
    std::string __Vtask_tb_a2o_loader__DOT__load_reject__258__path;
    std::string __Vtask_tb_a2o_loader__DOT__load_hex__259__path;
    std::string __Vtask_tb_a2o_loader__DOT__chk__263__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__264__what;
    std::string __Vtask_tb_a2o_loader__DOT__load_reject__265__path;
    std::string __Vtask_tb_a2o_loader__DOT__load_hex__266__path;
    std::string __Vtask_tb_a2o_loader__DOT__chk__270__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__271__what;
    std::string __Vtask_tb_a2o_loader__DOT__load_reject__272__path;
    std::string __Vtask_tb_a2o_loader__DOT__load_hex__273__path;
    std::string __Vtask_tb_a2o_loader__DOT__chk__277__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__278__what;
    std::string __Vtask_tb_a2o_loader__DOT__load_hex__279__path;
    std::string __Vtask_tb_a2o_loader__DOT__chk__281__what;
    std::string __Vtask_tb_a2o_loader__DOT__load_ok__282__path;
    std::string __Vtask_tb_a2o_loader__DOT__load_hex__283__path;
    std::string __Vtask_tb_a2o_loader__DOT__chk__287__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__290__what;
    std::string __Vtask_tb_a2o_loader__DOT__load_hex__291__path;
    std::string __Vtask_tb_a2o_loader__DOT__chk__295__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__297__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__300__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__304__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__306__what;
    std::string __Vtask_tb_a2o_loader__DOT__load_hex__307__path;
    std::string __Vtask_tb_a2o_loader__DOT__load_hex__310__path;
    std::string __Vtask_tb_a2o_loader__DOT__chk__314__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__316__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__318__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__319__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__320__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__321__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__322__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__323__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__324__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__325__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__327__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__330__what;
    std::string __Vtask_tb_a2o_loader__DOT__load_hex__331__path;
    std::string __Vtask_tb_a2o_loader__DOT__chk__336__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__338__what;
    std::string __Vtask_tb_a2o_loader__DOT__load_hex__339__path;
    std::string __Vtask_tb_a2o_loader__DOT__chk__343__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__344__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__345__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__346__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__348__what;
    std::string __Vtask_tb_a2o_loader__DOT__load_ok__349__path;
    std::string __Vtask_tb_a2o_loader__DOT__load_hex__350__path;
    std::string __Vtask_tb_a2o_loader__DOT__chk__354__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__356__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__358__what;
    std::string __Vtask_tb_a2o_loader__DOT__load_ok__359__path;
    std::string __Vtask_tb_a2o_loader__DOT__load_hex__360__path;
    std::string __Vtask_tb_a2o_loader__DOT__chk__364__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__366__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__368__what;
    std::string __Vtask_tb_a2o_loader__DOT__load_reject__369__path;
    std::string __Vtask_tb_a2o_loader__DOT__load_hex__370__path;
    std::string __Vtask_tb_a2o_loader__DOT__chk__374__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__375__what;
    std::string __Vtask_tb_a2o_loader__DOT__load_reject__376__path;
    std::string __Vtask_tb_a2o_loader__DOT__load_hex__377__path;
    std::string __Vtask_tb_a2o_loader__DOT__chk__381__what;
    std::string __Vtask_tb_a2o_loader__DOT__chk__382__what;
    VlDelayScheduler __VdlySched;
    VlTriggerScheduler __VtrigSched_h31972cde__0;
    VlTriggerScheduler __VtrigSched_h6344d524__0;
    VlTriggerScheduler __VtrigSched_h31972c9f__0;

    // INTERNAL VARIABLES
    Vtb_a2o_loader__Syms* vlSymsp;
    const char* vlNamep;

    // PARAMETERS
    static constexpr VlUnpacked<SData/*9:0*/, 1> tb_a2o_loader__DOT__DUNGEON_PGS = {{
        4U
    }};
    static constexpr VlUnpacked<SData/*9:0*/, 1> tb_a2o_loader__DOT__DUNGEON_PGL = {{
        0x0054U
    }};
    static constexpr VlUnpacked<CData/*3:0*/, 1> tb_a2o_loader__DOT__DUNGEON_PGC = {{
        6U
    }};
    static constexpr VlUnpacked<CData/*6:0*/, 6> tb_a2o_loader__DOT__DUNGEON_KEY = {{
        0x4bU, 0x4fU, 0x49U, 0x41U, 0x55U, 0x43U
    }};
    static constexpr VlUnpacked<SData/*9:0*/, 6> tb_a2o_loader__DOT__DUNGEON_OFF = {{
        0x0010U, 0x001fU, 0x002dU, 0x0036U, 0x003fU, 0x004eU
    }};
    static constexpr VlUnpacked<CData/*4:0*/, 6> tb_a2o_loader__DOT__DUNGEON_LEN = {{
        0x0cU, 0x0bU, 6U, 6U, 0x0cU, 0x0aU
    }};
    static constexpr VlUnpacked<SData/*9:0*/, 4> tb_a2o_loader__DOT__ULTIMA1_PGS = {{
        4U, 0x0048U, 0x0084U, 0x00c4U
    }};
    static constexpr VlUnpacked<SData/*9:0*/, 4> tb_a2o_loader__DOT__ULTIMA1_PGL = {{
        0x0044U, 0x003cU, 0x0040U, 0x002bU
    }};
    static constexpr VlUnpacked<CData/*3:0*/, 4> tb_a2o_loader__DOT__ULTIMA1_PGC = {{
        6U, 6U, 6U, 3U
    }};
    static constexpr VlUnpacked<CData/*6:0*/, 21> tb_a2o_loader__DOT__ULTIMA1_KEY = {{
        0x41U, 0x42U, 0x43U, 0x44U, 0x45U, 0x46U, 0x47U, 0x4bU,
        0x4cU, 0x4fU, 0x52U, 0x53U, 0x54U, 0x55U, 0x57U, 0x58U,
        0x59U, 0x49U, 0x20U, 0x51U, 0x5aU
    }};
    static constexpr VlUnpacked<SData/*9:0*/, 21> tb_a2o_loader__DOT__ULTIMA1_OFF = {{
        0x0012U, 0x001bU, 0x0028U, 0x0035U, 0x003cU, 0x0044U, 0x0053U, 0x0059U,
        0x0061U, 0x0068U, 0x006fU, 0x007eU, 0x008fU, 0x0096U, 0x009fU, 0x00aeU,
        0x00b4U, 0x00bbU, 0x00cfU, 0x00dcU, 0x00eaU
    }};
    static constexpr VlUnpacked<CData/*4:0*/, 21> tb_a2o_loader__DOT__ULTIMA1_LEN = {{
        6U, 0x0aU, 0x0aU, 4U, 5U, 4U, 3U, 5U,
        4U, 4U, 0x0cU, 6U, 4U, 6U, 0x0cU, 3U,
        4U, 9U, 0x0aU, 0x0bU, 5U
    }};
    static constexpr VlUnpacked<SData/*9:0*/, 8> tb_a2o_loader__DOT__MAXCNT_PGS = {{
        4U, 0x002bU, 0x0052U, 0x0079U, 0x00a0U, 0x00c7U, 0x00eeU, 0x0115U
    }};
    static constexpr VlUnpacked<SData/*9:0*/, 8> tb_a2o_loader__DOT__MAXCNT_PGL = {{
        0x0027U, 0x0027U, 0x0027U, 0x0027U, 0x0027U, 0x0027U, 0x0027U, 0x0027U
    }};
    static constexpr VlUnpacked<CData/*3:0*/, 8> tb_a2o_loader__DOT__MAXCNT_PGC = {{
        9U, 9U, 9U, 9U, 9U, 9U, 9U, 9U
    }};
    static constexpr VlUnpacked<CData/*6:0*/, 72> tb_a2o_loader__DOT__MAXCNT_KEY = {{
        0x61U, 0x62U, 0x63U, 0x64U, 0x65U, 0x66U, 0x67U, 0x68U,
        0x69U, 0x61U, 0x62U, 0x63U, 0x64U, 0x65U, 0x66U, 0x67U,
        0x68U, 0x69U, 0x61U, 0x62U, 0x63U, 0x64U, 0x65U, 0x66U,
        0x67U, 0x68U, 0x69U, 0x61U, 0x62U, 0x63U, 0x64U, 0x65U,
        0x66U, 0x67U, 0x68U, 0x69U, 0x61U, 0x62U, 0x63U, 0x64U,
        0x65U, 0x66U, 0x67U, 0x68U, 0x69U, 0x61U, 0x62U, 0x63U,
        0x64U, 0x65U, 0x66U, 0x67U, 0x68U, 0x69U, 0x61U, 0x62U,
        0x63U, 0x64U, 0x65U, 0x66U, 0x67U, 0x68U, 0x69U, 0x61U,
        0x62U, 0x63U, 0x64U, 0x65U, 0x66U, 0x67U, 0x68U, 0x69U
    }};
    static constexpr VlUnpacked<SData/*9:0*/, 72> tb_a2o_loader__DOT__MAXCNT_OFF = {{
        0x000aU, 0x000eU, 0x0012U, 0x0016U, 0x001aU, 0x001eU, 0x0022U, 0x0026U,
        0x002aU, 0x0031U, 0x0035U, 0x0039U, 0x003dU, 0x0041U, 0x0045U, 0x0049U,
        0x004dU, 0x0051U, 0x0058U, 0x005cU, 0x0060U, 0x0064U, 0x0068U, 0x006cU,
        0x0070U, 0x0074U, 0x0078U, 0x007fU, 0x0083U, 0x0087U, 0x008bU, 0x008fU,
        0x0093U, 0x0097U, 0x009bU, 0x009fU, 0x00a6U, 0x00aaU, 0x00aeU, 0x00b2U,
        0x00b6U, 0x00baU, 0x00beU, 0x00c2U, 0x00c6U, 0x00cdU, 0x00d1U, 0x00d5U,
        0x00d9U, 0x00ddU, 0x00e1U, 0x00e5U, 0x00e9U, 0x00edU, 0x00f4U, 0x00f8U,
        0x00fcU, 0x0100U, 0x0104U, 0x0108U, 0x010cU, 0x0110U, 0x0114U, 0x011bU,
        0x011fU, 0x0123U, 0x0127U, 0x012bU, 0x012fU, 0x0133U, 0x0137U, 0x013bU
    }};
    static constexpr VlUnpacked<CData/*4:0*/, 72> tb_a2o_loader__DOT__MAXCNT_LEN = {{
        1U, 1U, 1U, 1U, 1U, 1U, 1U, 1U,
        1U, 1U, 1U, 1U, 1U, 1U, 1U, 1U,
        1U, 1U, 1U, 1U, 1U, 1U, 1U, 1U,
        1U, 1U, 1U, 1U, 1U, 1U, 1U, 1U,
        1U, 1U, 1U, 1U, 1U, 1U, 1U, 1U,
        1U, 1U, 1U, 1U, 1U, 1U, 1U, 1U,
        1U, 1U, 1U, 1U, 1U, 1U, 1U, 1U,
        1U, 1U, 1U, 1U, 1U, 1U, 1U, 1U,
        1U, 1U, 1U, 1U, 1U, 1U, 1U, 1U
    }};
    static constexpr VlUnpacked<SData/*9:0*/, 4> tb_a2o_loader__DOT__MAXSTR_PGS = {{
        4U, 0x0075U, 0x00e6U, 0x0157U
    }};
    static constexpr VlUnpacked<SData/*9:0*/, 4> tb_a2o_loader__DOT__MAXSTR_PGL = {{
        0x0071U, 0x0071U, 0x0071U, 0x0071U
    }};
    static constexpr VlUnpacked<CData/*3:0*/, 4> tb_a2o_loader__DOT__MAXSTR_PGC = {{
        5U, 5U, 5U, 5U
    }};
    static constexpr VlUnpacked<CData/*6:0*/, 20> tb_a2o_loader__DOT__MAXSTR_KEY = {{
        0x41U, 0x42U, 0x43U, 0x44U, 0x45U, 0x41U, 0x42U, 0x43U,
        0x44U, 0x45U, 0x41U, 0x42U, 0x43U, 0x44U, 0x45U, 0x41U,
        0x42U, 0x43U, 0x44U, 0x45U
    }};
    static constexpr VlUnpacked<SData/*9:0*/, 20> tb_a2o_loader__DOT__MAXSTR_OFF = {{
        0x0019U, 0x002cU, 0x003fU, 0x0052U, 0x0065U, 0x008aU, 0x009dU, 0x00b0U,
        0x00c3U, 0x00d6U, 0x00fbU, 0x010eU, 0x0121U, 0x0134U, 0x0147U, 0x016cU,
        0x017fU, 0x0192U, 0x01a5U, 0x01b8U
    }};
    static constexpr VlUnpacked<CData/*4:0*/, 20> tb_a2o_loader__DOT__MAXSTR_LEN = {{
        0x10U, 0x10U, 0x10U, 0x10U, 0x10U, 0x10U, 0x10U, 0x10U,
        0x10U, 0x10U, 0x10U, 0x10U, 0x10U, 0x10U, 0x10U, 0x10U,
        0x10U, 0x10U, 0x10U, 0x10U
    }};
    static constexpr VlUnpacked<SData/*9:0*/, 3> tb_a2o_loader__DOT__EXACT512_PGS = {{
        4U, 0x00c1U, 0x017eU
    }};
    static constexpr VlUnpacked<SData/*9:0*/, 3> tb_a2o_loader__DOT__EXACT512_PGL = {{
        0x00bdU, 0x00bdU, 0x0082U
    }};
    static constexpr VlUnpacked<CData/*3:0*/, 3> tb_a2o_loader__DOT__EXACT512_PGC = {{
        9U, 9U, 6U
    }};
    static constexpr VlUnpacked<CData/*6:0*/, 24> tb_a2o_loader__DOT__EXACT512_KEY = {{
        0x4bU, 0x4bU, 0x4bU, 0x4bU, 0x4bU, 0x4bU, 0x4bU, 0x4bU,
        0x4bU, 0x4bU, 0x4bU, 0x4bU, 0x4bU, 0x4bU, 0x4bU, 0x4bU,
        0x4bU, 0x4bU, 0x4bU, 0x4bU, 0x4bU, 0x4bU, 0x4bU, 0x4bU
    }};
    static constexpr VlUnpacked<SData/*9:0*/, 24> tb_a2o_loader__DOT__EXACT512_OFF = {{
        0x0019U, 0x002cU, 0x003fU, 0x0052U, 0x0065U, 0x0078U, 0x008bU, 0x009eU,
        0x00b1U, 0x00d6U, 0x00e9U, 0x00fcU, 0x010fU, 0x0122U, 0x0135U, 0x0148U,
        0x015bU, 0x016eU, 0x0193U, 0x01a6U, 0x01b9U, 0x01ccU, 0x01dfU, 0x01f2U
    }};
    static constexpr VlUnpacked<CData/*4:0*/, 24> tb_a2o_loader__DOT__EXACT512_LEN = {{
        0x10U, 0x10U, 0x10U, 0x10U, 0x10U, 0x10U, 0x10U, 0x10U,
        0x10U, 0x10U, 0x10U, 0x10U, 0x10U, 0x10U, 0x10U, 0x10U,
        0x10U, 0x10U, 0x10U, 0x10U, 0x10U, 0x10U, 0x10U, 0x0eU
    }};
    static constexpr VlUnpacked<SData/*9:0*/, 2> tb_a2o_loader__DOT__REGR_PGS = {{
        4U, 0x0028U
    }};
    static constexpr VlUnpacked<SData/*9:0*/, 2> tb_a2o_loader__DOT__REGR_PGL = {{
        0x0024U, 0x0045U
    }};
    static constexpr VlUnpacked<CData/*3:0*/, 2> tb_a2o_loader__DOT__REGR_PGC = {{
        2U, 9U
    }};
    static constexpr VlUnpacked<CData/*6:0*/, 11> tb_a2o_loader__DOT__REGR_KEY = {{
        0x4bU, 0x4fU, 0x41U, 0x42U, 0x43U, 0x44U, 0x45U, 0x46U,
        0x47U, 0x48U, 0x49U
    }};
    static constexpr VlUnpacked<SData/*9:0*/, 11> tb_a2o_loader__DOT__REGR_OFF = {{
        0x000eU, 0x001dU, 0x0031U, 0x0038U, 0x003fU, 0x0046U, 0x004dU, 0x0054U,
        0x005bU, 0x0062U, 0x0069U
    }};
    static constexpr VlUnpacked<CData/*4:0*/, 11> tb_a2o_loader__DOT__REGR_LEN = {{
        0x0cU, 0x0bU, 4U, 4U, 4U, 4U, 4U, 4U,
        4U, 4U, 4U
    }};

    // CONSTRUCTORS
    Vtb_a2o_loader___024root(Vtb_a2o_loader__Syms* symsp, const char* namep);
    ~Vtb_a2o_loader___024root();
    VL_UNCOPYABLE(Vtb_a2o_loader___024root);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
};


#endif  // guard
