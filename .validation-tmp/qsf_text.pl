use strict; use warnings;
my $f='src/fpga/apf_apple2.qsf';
open my $in,'<:raw',$f or die $!;my $s=do{local $/;<$in>};close $in;
my $cr0=()=$s=~/\r/g;my $C="\r\n";
my $o="set_global_assignment -name VERILOG_FILE core/apple2e/a2o_game_ctrl.v$C";
my $n=$o."set_global_assignment -name VERILOG_FILE core/apple2e/a2o_text_cache.v$C";
my $c=()=$s=~/\Q$o\E/g;die "count $c" unless $c==1;$s=~s{\Q$o\E}{$n};
open my $out,'>:raw',$f or die $!;print $out $s;close $out;
my $cr1=()=$s=~/\r/g;print "QSF TEXT OK CR $cr0 -> $cr1\n";
