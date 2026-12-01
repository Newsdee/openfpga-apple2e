use strict; use warnings;
my $f='src/fpga/core/apple2e/apf_stream_video_top.v';
open my $in,'<:raw',$f or die $!; my $s=do{local $/;<$in>};close $in;
my $cr0=()=$s=~/\r/g; my $C="\r\n";
sub rep{my($o,$n)=@_;my $c=()=$s=~/\Q$o\E/g;die "count $c: ".substr($o,0,40) unless $c==1;$s=~s{\Q$o\E}{$n};}
# wires
rep("wire [7:0]  a2o_byte_q;$C",
    "wire [7:0]  a2o_byte_q;${C}wire        a2o_byte_busy;${C}wire        a2o_pub_toggle;${C}wire [8:0]  a2o_byte_addr;$C");
# loader byte port
rep("    .byte_addr      ( 9'd0 ),$C    .byte_q         ( a2o_byte_q )$C",
    "    .byte_addr      ( a2o_byte_addr ),$C    .byte_q         ( a2o_byte_q ),$C    .byte_busy      ( a2o_byte_busy ),$C    .pub_toggle     ( a2o_pub_toggle )$C");
# osk pins
rep("    .a2o_cmd_idx(a2o_cmd_idx)$C);",
    "    .a2o_cmd_idx(a2o_cmd_idx),$C    .a2o_byte_busy(a2o_byte_busy),$C    .a2o_pub_toggle(a2o_pub_toggle),$C    .a2o_pg_start(a2o_pg_start),$C    .a2o_byte_q(a2o_byte_q),$C    .a2o_byte_addr(a2o_byte_addr)$C);");
open my $out,'>:raw',$f or die $!;print $out $s;close $out;
my $cr1=()=$s=~/\r/g; print "TEXT-TOP WIRE OK CR $cr0 -> $cr1\n";
