set -eu
d=research/experiments/aurora
python3 $d/validate.py test50 test51 holdout cross50 varied transfer50 sailtest reach50_paired meridianB_paired prospect forkfresh
python3 $d/compare_seeds.py panels/test50/holdout compass/test50/holdout tandem/cross50/transfer50 rapid/varied/transfer50
python3 $d/audit_stats.py audits bounds halfclock
python3 $d/limits.py pairdensity pairlimits expanded_density
python3 $d/audit_summary.py test50 test51 holdout cuts audits bounds cliffpack edgescheck varied cross50 transfer50 rapidstress rapidcliff rapidedge pairdensity pairlimits sailguard sailtest reach50_paired meridianA_paired meridianB_paired meridian_guard meridian_cliffs meridian_density timedelay clocktest sundialguard returnA returnB baseclock waypointguard prospect capstanguard capstan_cliffs capstan_density halfclock expanded_density diagwalk samework fixedcpu splits forkfresh forkguard tip_cliffs tip_density inspecttip diverge roots leveltest earlyguard early_cliffs early_density verifygate gem_A gem_B coasts tidal gemguard gem_cliffs gem_density gemcount coveguard cove_cliffs cove_density corethird corehalf tempoguard temposlow porttest portblind lockedpair
python3 $d/stability.py
python3 $d/paired_cpu.py reach_pair harbor/sail/reach50_paired:reach50_paired beacon/sail/reach50_paired:reach50_paired sail/summit+repeat/reach50_paired:reach50_paired
python3 $d/meridian_limits.py
python3 $d/paired_cpu.py meridian_evidence meridian/compass/meridianA_paired:sailtest meridian/summit+repeat/meridianA_paired:sailtest meridian/compass/meridianB_paired:meridianB_paired meridian/summit+repeat/meridianB_paired:meridianB_paired meridian/compass/meridianA_paired:sailtest,meridianB_paired:meridianB_paired meridian/summit+repeat/meridianA_paired:sailtest,meridianB_paired:meridianB_paired
python3 $d/clockstats.py
python3 $d/paired_cpu.py clock_evidence sundial/original/timedelay:timedelay sundial/original/clocktest:clocktest sundial/original/timedelay:timedelay,clocktest:clocktest
python3 $d/paired_cpu.py return_evidence zenith/waypoint/returnA:returnA zenith/waypoint/returnB:returnB zenith/waypoint/returnA:returnA,returnB:returnB capstan/waypoint/returnA:returnA capstan/waypoint/returnB:returnB capstan/waypoint/returnA:returnA,returnB:returnB capstan/meridian/returnA:meridianA_paired,returnB:meridianB_paired
python3 $d/paired_cpu.py baseclock_evidence waypoint/compass/baseclock:baseclock
python3 $d/paired_cpu.py prospect_evidence capstan/waypoint/prospect:prospect capstan/meridian/prospect:prospect capstan/summit+repeat/prospect:prospect capstan/waypoint/returnA:returnA,returnB:returnB,prospect:prospect
python3 $d/meridian_limits.py capstan
python3 $d/workread.py
python3 $d/equalwork.py samework fixedcpu > $d/replay_times.txt
python3 $d/paired_cpu.py splits_evidence root/capstan/splits:splits tip/capstan/splits:splits
python3 $d/paired_cpu.py fork_evidence tip/capstan/splits:splits tip/capstan/forkfresh:forkfresh tip/capstan/splits:splits,forkfresh:forkfresh tip/waypoint/forkfresh:forkfresh tip/summit+repeat/forkfresh:forkfresh
python3 $d/meridian_limits.py tip
python3 $d/rollback_stats.py
python3 $d/paired_cpu.py divergence bearing/compass/diverge:diverge bearing/tip/diverge:diverge sound/compass/diverge:diverge sound/tip/diverge:diverge spur/tip/diverge:diverge spur/compass/diverge:diverge tip/compass/diverge:diverge
python3 $d/paired_cpu.py roots_evidence recent/tip/roots:roots context/tip/roots:roots early/tip/roots:roots
python3 $d/finalpair.py
python3 $d/meridian_limits.py early
python3 $d/paired_cpu.py level_evidence early/tip/leveltest:leveltest early/tip/roots:roots,leveltest:leveltest early/compass/leveltest:leveltest early/context/leveltest:leveltest early/gate/leveltest:leveltest gate/tip/leveltest:leveltest
python3 $d/paired_cpu.py gate_evidence gate/tip/leveltest:leveltest gate/tip/verifygate:verifygate gate/compass/verifygate:verifygate gate/tip/leveltest:leveltest,verifygate:verifygate gate/compass/leveltest:leveltest,verifygate:verifygate tip/compass/leveltest:leveltest,verifygate:verifygate
python3 $d/paired_cpu.py gem_evidence gem/compass/gem_A:leveltest gem/compass/gem_B:verifygate gem/compass/gem_A:leveltest,gem_B:verifygate gem/tip/gem_A:leveltest,gem_B:verifygate
python3 $d/paired_cpu.py coast_evidence reef/tip/coasts:leveltest cove/tip/coasts:leveltest reef/gem/coasts:gem_A cove/gem/coasts:gem_A reef/compass/coasts:leveltest cove/compass/coasts:leveltest
python3 $d/paired_cpu.py tidal_evidence gem/compass/tidal:tidal gem/tip/tidal:tidal reef/gem/tidal:tidal cove/gem/tidal:tidal reef/tip/tidal:tidal cove/tip/tidal:tidal reef/compass/tidal:tidal cove/compass/tidal:tidal gem/tip/gem_A:leveltest,gem_B:verifygate,tidal:tidal gem/compass/gem_A:leveltest,gem_B:verifygate,tidal:tidal
python3 $d/meridian_limits.py gem
python3 $d/gemstats.py gemcount
python3 $d/matched_scores.py
python3 $d/meridian_limits.py cove
python3 $d/paired_cpu.py tempo_evidence tempo/cove/corethird:corethird tempo/cove/corehalf:corehalf
python3 $d/audit_stats.py temposlow
python3 $d/temporeport.py
python3 $d/paired_cpu.py port_evidence jetty/cove/porttest:porttest keel/cove/porttest:porttest jetty/gem/porttest:tidal keel/gem/porttest:tidal cove/gem/porttest:tidal
python3 $d/paired_cpu.py portblind_evidence cove/gem/portblind:portblind keel/cove/portblind:portblind keel/cove/porttest:porttest,portblind:portblind pier/cove/portblind:portblind keel/gem/portblind:portblind pier/gem/portblind:portblind cove/gem/tidal:tidal,portblind:portblind
python3 $d/portreport.py
python3 $d/locked_stats.py
