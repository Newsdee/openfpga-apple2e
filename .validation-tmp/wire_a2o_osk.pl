use strict; use warnings;
my $f = 'src/fpga/core/apple2e/apf_stream_video_top.v';
open my $in, '<:raw', $f or die $!;
local $/; my $s = <$in>; close $in;
my $CRLF = "\r\n";
my $cr0 = ($s =~ tr/\r//);
sub rep { my ($old,$new)=@_; my $n = () = $s =~ /\Q$old\E/g;
  die "pattern found $n times (want 1): $old\n" unless $n==1;
  $s =~ s/\Q$old\E/$new/; }
# 1. descriptor index wires
rep("wire [7:0]  a2o_byte_q;".$CRLF,
    "wire [7:0]  a2o_byte_q;".$CRLF."wire [2:0]  a2o_pg_idx;".$CRLF."wire [5:0]  a2o_cmd_idx;".$CRLF);
# 2. loader read indices driven by the game controller
rep("    .pg_idx         ( 3'd0 ),".$CRLF, "    .pg_idx         ( a2o_pg_idx ),".$CRLF);
rep("    .cmd_idx        ( 6'd0 ),".$CRLF, "    .cmd_idx        ( a2o_cmd_idx ),".$CRLF);
# 3. OSK descriptor ports (unique via osk_visible context)
rep("    .osk_visible(osk_visible),".$CRLF."    .joy_key_code(j2k_key_code),".$CRLF."    .joy_key_press(j2k_key_press)".$CRLF.");",
    "    .osk_visible(osk_visible),".$CRLF."    .joy_key_code(j2k_key_code),".$CRLF."    .joy_key_press(j2k_key_press),".$CRLF.
    "    .a2o_valid(a2o_valid_m),".$CRLF."    .a2o_page_count(a2o_pages_m),".$CRLF.
    "    .a2o_pg_count(a2o_pg_count),".$CRLF."    .a2o_cmd_key(a2o_cmd_key),".$CRLF.
    "    .a2o_pg_idx(a2o_pg_idx),".$CRLF."    .a2o_cmd_idx(a2o_cmd_idx)".$CRLF.");");
open my $out, '>:raw', $f or die $!; print $out $s; close $out;
my $cr1 = ($s =~ tr/\r//);
print "WIRE OK  CR $cr0 -> $cr1\n";
