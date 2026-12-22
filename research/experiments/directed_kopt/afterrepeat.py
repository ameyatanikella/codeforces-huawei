from orthoreadout import *
if __name__=='__main__':
 summarize(['lkortho_b'])
 summarize(['lkortho_a','lkortho_b'])
 track()
 from sequential import run
 run('effect_view crosscheck_effects transfer_effects extension_share cellprofile:profile_repaired validate_open orthobundle validate_orthobundle motion_design pilot_open root_design')
