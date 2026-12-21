"""Protect margin when the process gets less than 99% of a core."""
def reserve_time():
    global s
    assert s.count('wall*(4.75/4.92)')==2
    s=s.replace('wall*(4.75/4.92)','wall*(4.75/4.80)')
