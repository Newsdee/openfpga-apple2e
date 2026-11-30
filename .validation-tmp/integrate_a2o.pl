#!/usr/bin/perl
# integrate_a2o.pl - wire the .a2o slot into data.json, the top, and the QSF.
# CRLF-safe (:raw), asserts exact replacement counts. Run from repo root.
use strict; use warnings;

sub patch {
    my ($file, @pairs) = @_;
    open my $fh, '<:raw', $file or die "$file: $!";
    local $/; my $s = <$fh>; close $fh;
    my $orig = $s;
    while (@pairs) {
        my ($old, $new) = (shift @pairs, shift @pairs);
        my $n = () = $s =~ /\Q$old\E/g;
        die "$file: pattern found $n times (want 1): $old\n" unless $n == 1;
        $s =~ s/\Q$old\E/$new/;
    }
    open my $out, '>:raw', $file or die "$file: $!";
    print $out $s; close $out;
    printf "%s: %d edits, CR %d -> %d\n", $file, scalar(@pairs)/2,
        ($orig =~ tr/\r//), ($s =~ tr/\r//);
}

my $CRLF = "\r\n";

# 1. data.json: add slot id 4 after the .a2k block
patch("sd_root/Cores/Newsdee.Apple2e/data.json",
    qq|                "size_maximum": 16,$CRLF                "parameters": 5$CRLF            }$CRLF        ]|,
    qq|                "size_maximum": 16,$CRLF                "parameters": 5$CRLF            },$CRLF            }$CRLF                "name": "Command Overlay",$CRLF                "id": 4,$CRLF                "required": false,$CRLF                "extensions": [ "a2o" ],$CRLF                "address": "0x01F20000",$CRLF                "size_maximum": 512,$CRLF                "parameters": 5$CRLF            }$CRLF        ]|,
);

# 2. apf_stream_video_top.v: poller extension + loader instance
patch("src/fpga/core/apple2e/apf_stream_video_top.v",
    # comment: slot count
    "We declare two slots, so the scan covers entries 0-1.",
    "We declare four slots, so the scan covers entries 0-3.",
    # entry index comment
    "reg  [2:0]  a2k_k = 3'd0;      // slot entry index (entries 0..2)",
    "reg  [2:0]  a2k_k = 3'd0;      // slot entry index (entries 0..3)",
    # a2o size latch declaration
    "reg  [31:0] hdv_size_q = 32'd0;  // HDV slot (id 2) size; 0 = not mounted$CRLF",
    "reg  [31:0] hdv_size_q = 32'd0;  // HDV slot (id 2) size; 0 = not mounted$CRLF" .
    "reg  [31:0] a2o_size_q = 32'd0;  // .a2o slot (id 4) size; 0 = absent$CRLF",
    # id-4 latch in the poller (after the HDV latch)
    "            if (a2k_id_q == 16'd2)$CRLF                hdv_size_q <= datatable_q;$CRLF",
    "            if (a2k_id_q == 16'd2)$CRLF                hdv_size_q <= datatable_q;$CRLF" .
    "            // .a2o command overlay (id 4): size feeds the loader's$CRLF" .
    "            // completion/eject logic; 0 = no file$CRLF" .
    "            if (a2k_id_q == 16'd4)$CRLF                a2o_size_q <= datatable_q;$CRLF",
    # scan terminal: 3 entries -> 4
    "            if (a2k_k == 3'd2)$CRLF                a2k_ps <= 3'd0;",
    "            if (a2k_k == 3'd3)$CRLF                a2k_ps <= 3'd0;",
    # loader instance after the a2k settle gate
    "wire a2k_stable_m   = (a2k_d1 == a2k_d2);${CRLF}wire a2k_present_m  = a2k_d1[128];$CRLF",
    "wire a2k_stable_m   = (a2k_d1 == a2k_d2);${CRLF}wire a2k_present_m  = a2k_d1[128];$CRLF" .
    $CRLF .
    "// ---- .a2o command overlay slot (id 4) ----$CRLF" .
    "// Direct load <=512 bytes to 0x01F20000 (write-only window, outside the$CRLF" .
    "// 0x01F0xxxx read wildcard and the .a2k 0x01F1xxxx window). The loader$CRLF" .
    "// captures the host DMA (big-endian words), validates format v1 against$CRLF" .
    "// the frozen length, and atomically publishes descriptors + file bytes$CRLF" .
    "// in the machine domain. Invalid/absent file -> no profile; the OSK CMD$CRLF" .
    "// key falls back to the System page. Format: tools/A2O_README.md.$CRLF" .
    "wire        a2o_valid_m;$CRLF" .
    "wire [3:0]  a2o_pages_m;$CRLF" .
    "wire [2:0]  a2o_reject_m;$CRLF" .
    "wire [9:0]  a2o_pg_start, a2o_pg_len;$CRLF" .
    "wire [2:0]  a2o_pg_count;$CRLF" .
    "wire [6:0]  a2o_cmd_key;$CRLF" .
    "wire [9:0]  a2o_cmd_off;$CRLF" .
    "wire [4:0]  a2o_cmd_len;$CRLF" .
    "wire [7:0]  a2o_byte_q;$CRLF" .
    "a2o_loader u_a2o_loader ($CRLF" .
    "    .clk_74a        ( clk_74a ),$CRLF" .
    "    .bridge_wr      ( bridge_wr ),$CRLF" .
    "    .bridge_addr    ( bridge_addr ),$CRLF" .
    "    .bridge_wr_data ( bridge_wr_data ),$CRLF" .
    "    .slot_size      ( a2o_size_q ),$CRLF" .
    "    .clk_m          ( clk_core_14318 ),$CRLF" .
    "    .reset_m        ( machine_reset ),$CRLF" .
    "    .profile_valid  ( a2o_valid_m ),$CRLF" .
    "    .page_count     ( a2o_pages_m ),$CRLF" .
    "    .reject_reason  ( a2o_reject_m ),$CRLF" .
    "    .pg_idx         ( 3'd0 ),$CRLF" .
    "    .pg_start       ( a2o_pg_start ),$CRLF" .
    "    .pg_len         ( a2o_pg_len ),$CRLF" .
    "    .pg_count       ( a2o_pg_count ),$CRLF" .
    "    .cmd_idx        ( 6'd0 ),$CRLF" .
    "    .cmd_key        ( a2o_cmd_key ),$CRLF" .
    "    .cmd_off        ( a2o_cmd_off ),$CRLF" .
    "    .cmd_len        ( a2o_cmd_len ),$CRLF" .
    "    .byte_addr      ( 9'd0 ),$CRLF" .
    "    .byte_q         ( a2o_byte_q )$CRLF" .
    ");$CRLF",
);

# 3. QSF source registration
patch("src/fpga/apf_apple2.qsf",
    "set_global_assignment -name VERILOG_FILE core/apple2e/speaker_i2s.v$CRLF",
    "set_global_assignment -name VERILOG_FILE core/apple2e/speaker_i2s.v$CRLF" .
    "set_global_assignment -name VERILOG_FILE core/apple2e/a2o_loader.v$CRLF",
);

print "INTEGRATE OK\n";