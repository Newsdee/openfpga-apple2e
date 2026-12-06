#!/usr/bin/perl
# gen_qsf.pl - deterministic generator for fast/level_m2/level_m2.qsf
# from the shipping src/fpga/apf_apple2.qsf (byte-safe :raw, CRLF kept).
# Every transformation must match EXACTLY once; any miss fails nonzero
# without writing output (PLAN §4 generator contract).
use strict; use warnings;

my ($in, $out) = @ARGV;
die "usage: gen_qsf.pl <shipping.qsf> <out.qsf>\n" unless $in && $out;

open my $F, "<:raw", $in or die "open $in: $!";
local $/; my $s = <$F>; close $F;

my @removals = (
    # removed instances' sources (level_m2 scope, PLAN §1)
    'core/apple2e/a2o_loader.v',
    'core/apple2e/a2o_game_ctrl.v',
    'core/apple2e/a2o_text_cache.v',
    'core/apple2e/apple2e_osk.v',
    'core/mockingboard/mockingboard.v',
    'core/mockingboard/via6522.v',
    'core/mockingboard/YM2149.sv',
    'core/sound/hdv_seek_sound.sv',
    'core/hdd.v',
    'core/hdd_rom.v',
    'core/hdv_bridge.sv',
    'core/apple2e/sdram_woz_transport_mb.v',
    'machine/apple2_font_rom.v',
    'machine/osk/virtual_keyboard_overlay_q17.sv',
    # mouse (2026-12-06 re-derivation): barebones scope excludes the Apple
    # Mouse II card + its input converter (keyboard + WOZ disk path only)
    'core/apple2e/apple_mouse_in.sv',
    'core/mouse/applemouse.v',
    'core/mouse/pia6821.v',
    'core/mouse/applemouse_rom.v',
    'core/mouse/applemouse_mcu_rom.v',
    'core/mouse/jt6805/jt6805.v',
    'core/mouse/jt6805/jt6805_regs.v',
    'core/mouse/jt6805/jt6805_ctrl.v',
    'core/mouse/jt6805/jt6805_alu.v',
    'core/mouse/jt6805/jtframe_6805mcu.v',
);

# --- 1. swap the integration top for the two derivative files ---
my $top_old = "set_global_assignment -name VERILOG_FILE core/apple2e/apf_stream_video_top.v";
my $top_new = join("\r\n",
    "# level_m2 (PLAN \xa74): the derivative integration top (SAME module name",
    "# stream_video_core_top) REPLACES src/fpga/core/apple2e/apf_stream_video_top.v",
    "# - never register both (module collision). apple2e_kbd.v is the add-only",
    "# keyboard-path module it instantiates (OSK video overlay removed).",
    "set_global_assignment -name VERILOG_FILE stream_video_core_top.v",
    "set_global_assignment -name VERILOG_FILE apple2e_kbd.v",
);
my $n = ($s =~ s/\Q$top_old\E/$top_new/);
die "FATAL: integration-top line not found exactly once (n=$n)\n" unless $n == 1;

# --- 2. removals (the line + any immediately-preceding dedicated HDV comment) ---
for my $f (@removals) {
    my $re = qr/set_global_assignment -name (?:VERILOG|SYSTEMVERILOG)_FILE [^\r\n]*\Q$f\E\s*
?\n/;
    my $c = ($s =~ s/$re//g);
    die "FATAL: removal '$f' matched $c times (want 1)\n" unless $c == 1;
}

# --- 3. HDV comment block now describing removed files: replace with note ---
my $hdv_note = "set_global_assignment -name VERILOG_FILE core/hid_to_ps2.sv";
my $hdv_old_comment = qr/# HDV \(2026-10-28, PLAN_HDV_READONLY_2026-10-26\.md, H1\+H2\)\./;
if ($s =~ $hdv_old_comment) {
    # the 7-line comment block (line1 matches only its prefix - the rest of
    # line1 must be consumed too); after step 2 its hdd lines are gone and
    # lines 2..7 end exactly at the Docked-USB comment
    my $cnt = ($s =~ s/$hdv_old_comment[^\r\n]*\r?\n(?:[^\r\n]*\r?\n){6}(?=# Docked USB HID keyboard)//);
    die "FATAL: HDV comment block shape changed\n" unless $cnt == 1;
    my $note = join("\r\n",
        "# level_m2: hdd.v/hdd_rom.v/hdv_bridge.sv NOT registered (PLAN \xa71:",
        "# HDD/HDV removed from the derivative).",
        "",
    );
    $s =~ s/\Q$hdv_note\E/$note$hdv_note/ or die "FATAL: hid_to_ps2 anchor missing\n";
}

# --- 4. project-wide relocations (project dir = fast/level_m2, 2 deep - so
#        ../../machine/... paths are unchanged) ---
my %swap = (
    "set_global_assignment -name PROJECT_OUTPUT_DIRECTORY output_files_apple2e"
        => "set_global_assignment -name PROJECT_OUTPUT_DIRECTORY output_files_levelm2",
    'set_global_assignment -name PRE_FLOW_SCRIPT_FILE "quartus_sh:apf/build_id_gen.tcl"'
        => 'set_global_assignment -name PRE_FLOW_SCRIPT_FILE "quartus_sh:../../src/fpga/apf/build_id_gen.tcl"',
    "set_global_assignment -name QIP_FILE apf/apf_stream.qip"
        => "set_global_assignment -name QIP_FILE ../../src/fpga/apf/apf_stream.qip",
    "set_global_assignment -name USE_SIGNALTAP_FILE core/stp1.stp"
        => "set_global_assignment -name USE_SIGNALTAP_FILE ../../src/fpga/core/stp1.stp",
);
for my $o (keys %swap) {
    my $c = ($s =~ s/\Q$o\E/$swap{$o}/);
    die "FATAL: swap '$o' matched $c (want 1)\n" unless $c == 1;
}
# remaining src/fpga-relative source lines: prefix ../../src/fpga/
# (core/..., ip/...: VERILOG/SYSTEMVERILOG/SDC/SIGNALTAP assignments)
my $nsrc = ($s =~ s/set_global_assignment -name ((?:SYSTEM)?VERILOG|SDC|SIGNALTAP)_FILE ((?:core|ip))\//set_global_assignment -name $1_FILE ..\/..\/src\/fpga\/$2\//g);
warn "note: $nsrc src/fpga-relative source lines re-anchored\n";
# machine paths: ../../machine is the SAME depth from fast/level_m2 - assert
# the count so an accidental rewrite would show up in the log
my $nbad = () = $s =~ /-name (?:SYSTEM_)?VERILOG_FILE \.\.\/\.\.\/machine/g;
warn "note: $nbad ../../machine lines (kept verbatim)\n";

# --- 5. header note ---
my $hdr = join("\r\n",
    "# -------------------------------------------------------------------------- #",
    "# level_m2 BAREBONES derivative project (PLAN_level_m2_impl.md v3.2).",
    "# Motherboard + 128K RAM + Disk II/WOZ only: no OSK video, no HDD/HDV,",
    "# no Mockingboard, no a2o, no mouse. Top entity apf_top_apple2 (shared wrapper).",
    "# Generated by gen_qsf.pl from apf_apple2.qsf - do not hand-edit the",
    "# source list; regenerate instead. db/ + outputs live under fast/level_m2.",
    "# -------------------------------------------------------------------------- #",
    "",
);
$s = $hdr . $s;

open my $O, ">:raw", $out or die "open $out: $!";
print $O $s; close $O;
print "OK: wrote $out\n";
